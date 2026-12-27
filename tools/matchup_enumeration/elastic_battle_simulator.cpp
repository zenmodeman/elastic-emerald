// C++17 enumeration model for Hitmonchan vs Silvally-Ground. See README.md.
// Build: g++ -O3 -std=c++17 elastic_battle_simulator.cpp -o sim
// Run ./sim --help. All EVs are actual EVs, not stat points.
// The opponent always uses Multi-Attack. Player actions are chosen BEFORE
// observing the current turn's RNG; subsequent turns can adapt.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

enum Move { DRAIN, ICE, MACH, FAKE };
enum Item { NONE, GLOVE, ORB, SITRUS, BAND, HELMET, LEFTOVERS, ROOT,
            SCARF, BELT, METRONOME, SHELL, CUSTAP, EXPERT, GEM, LIECHI };
const array<string,4> moveName = {"Drain Punch","Ice Punch","Mach Punch","Fake Out"};
const array<string,16> itemName = {"none","glove","orb","sitrus","band","helmet",
    "leftovers","root","scarf","belt","metronome","shell","custap","expert","gem","liechi"};
enum Objective { WIN, ROBUST, STRESS };
using Dist = vector<pair<int,double>>;
// Level 100, 31 IVs, base 95, Jolly. EV order: HP, Attack, Defense, Speed.
struct Foe {
    array<int,4> ev{116,140,0,252};
    int hp() const { return 331 + ev[0]/4; }
    int atk() const { return 226 + ev[1]/4; }
    int def() const { return 226 + ev[2]/4; }
    int speed() const { return (226 + ev[3]/4)*11/10; }
};
constexpr double CRIT=1.0/24, FREEZE=.10, THAW=.20;

int rhd(int x,int n,int d) { return (2*x*n+d-1)/(2*d); }
int damage(int a,int d,int bp,bool stab,int type,int roll,bool crit,
           int finalN=1,int finalD=1) {
    int z=42*bp*a/d/50+2;
    if(crit) z=rhd(z,3,2);
    z=z*roll/100;
    if(stab) z=rhd(z,3,2);
    return max(1,rhd(z*type,finalN,finalD));
}
Dist dist(int a,int d,int bp,bool stab,int type,int fn=1,int fd=1) {
    map<int,double> p;
    for(int r=85;r<=100;++r)
        for(int c=0;c<2;++c)
            p[damage(a,d,bp,stab,type,r,c,fn,fd)]+=(c?CRIT:1-CRIT)/16;
    return Dist(p.begin(),p.end());
}

struct Set {
    Foe foe;
    bool historical=false;
    Item item=GLOVE;
    bool adamant=false, fake=true;
    int lock=-1;               // -1: choice item picks move dynamically on turn 1
    array<int,4> ev={0,0,0,0}; // HP, attack, defense, speed in stat points (EV/4)
    int hp()const{return 261+ev[0];}
    int atk()const{return (246+ev[1])*(adamant?11:10)/10;}
    int def()const{
        int tenths=(fake?13:14)+(item==GLOVE);
        if(historical)return rhd(194+ev[2],tenths,10);
        // Boxer's Guard rounds the modifier to Q4.12 before applying it.
        return rhd(194+ev[2],(4096*tenths+5)/10,4096);
    }
    int speed()const{return item==SCARF?rhd(188+ev[3],3,2):188+ev[3];}
    bool choice()const{return item==BAND||item==SCARF;}
};
// State at the start of a turn. v = consumed/activated for berries and gem;
// Metronome v=1+5*lastMove+(streak-1), 0 means no previous move.
// locked = -1 until first selection for Choice items. fr = foe frozen.
struct State {
    int h,f,v=0,locked=-1;
    bool fr=false,first=true;
};
struct Value {
    double loss=1, hp=0; // probability of loss; unconditional expected final HP
    int worst=0;        // lowest final HP across possible outcomes (0 if any loss)
};
struct Entry { Value val; int move=-1; };

class Simulator {
    Set s;
    Objective objective;
    Dist incoming;
    array<array<Dist,21>,4> out;
    unordered_map<uint64_t,Entry> memo;
    uint64_t key(State x)const {
        return (((((uint64_t(x.h)*(s.foe.hp()+1)+x.f)*21+x.v)*5+x.locked+1)
                  *2+x.fr)*2+x.first);
    }
    bool available(State x,int m) const {
        if(m==FAKE && (!s.fake||!x.first))return false;
        if(s.choice() && x.locked>=0 && x.locked!=m)return false;
        // Fake Out was not considered a sensible Choice lock in the original problem.
        if(s.choice()&&m==FAKE)return false;
        return true;
    }
    Dist makeOut(int m,int v)const {
        int a=s.atk(), bp=m==DRAIN||m==ICE?75:40, fn=1,fd=1;
        bool stab=m==DRAIN||m==MACH;
        if(s.item==BAND)a=rhd(a,3,2);
        if(s.item==LIECHI&&v)a=a*3/2;
        if(s.item==GLOVE&&m!=FAKE)bp=s.historical?rhd(bp,115,100):rhd(bp,4710,4096);
        if(s.item==BELT&&stab)bp=rhd(bp,12,10);
        if(s.item==GEM&&stab&&!v)bp=rhd(bp,13,10);
        if(s.item==ORB){fn=5324;fd=4096;}
        if(s.item==EXPERT&&m==ICE){fn=4915;fd=4096;}
        if(s.item==METRONOME&&v&&(v-1)/5==m) {
            // 1st use 1x, 2nd 1.2x, ..., 6th and later 2x.
            fn=5+(v-1)%5+1;fd=5;
        }
        return dist(a,s.foe.def(),bp,stab,m==ICE?2:1,fn,fd);
    }
    template<class F> void rolls(const Dist& d,bool enemy,F f)const {
        if(objective==STRESS){f(enemy?d.back().first:d.front().first,1.);return;}
        for(auto [dmg,p]:d)f(dmg,p);
    }
    State takeHit(State x,int d)const {
        x.h-=d;
        if(x.h<=0)return x; // a fainted holder is not a successful Nuzlocke line
        if(s.item==HELMET)x.f-=s.foe.hp()/6;
        if(s.item==SITRUS&&!x.v&&2*x.h<=s.hp()){
            x.v=1;x.h=min(s.hp(),x.h+s.hp()/4);
        }
        if(s.item==LIECHI&&!x.v&&4*x.h<=s.hp())x.v=1;
        return x;
    }
    State attack(State x,int m,int d)const {
        int dealt=min(x.f,d);
        x.f-=dealt;
        if(m==DRAIN){
            int heal=(dealt+1)/2;
            if(s.item==ROOT)heal=s.historical?rhd(heal,14,10):heal*14/10;
            x.h=min(s.hp(),x.h+heal);
        }
        if(s.item==SHELL)x.h=min(s.hp(),x.h+max(1,dealt/6));
        if(s.item==ORB)x.h-=s.hp()/10;
        if(s.item==GEM&&(m==DRAIN||m==MACH))x.v=1;
        if(s.item==METRONOME){
            if(x.v&&(x.v-1)/5==m)x.v=1+5*m+min(4,(x.v-1)%5+1);
            else x.v=1+5*m;
        }
        return x;
    }
    template<class F> void enemy(State x,double p,F next)const {
        if(x.h<=0||x.f<=0){next(x,p);return;}
        if(x.fr && objective!=STRESS){
            next(x,p*(1-THAW));p*=THAW;
        }
        x.fr=false;
        rolls(incoming,true,[&](int d,double q){next(takeHit(x,d),p*q);});
    }
    template<class F> void player(State x,int m,double p,F next)const {
        if(x.h<=0||x.f<=0){next(x,p);return;}
        rolls(out[m][x.v],false,[&](int d,double q){
            State y=attack(x,m,d);
            if(m==ICE&&!y.fr&&y.h>0&&y.f>0&&objective!=STRESS){
                next(y,p*q*(1-FREEZE));y.fr=true;next(y,p*q*FREEZE);
            }else next(y,p*q);
        });
    }
    bool better(Value a,Value b)const {
        if(objective==STRESS||objective==ROBUST){
            if(a.worst!=b.worst)return a.worst>b.worst;
        }
        // Compute LOSS directly rather than subtracting near-identical doubles.
        if(a.loss!=b.loss){
            double scale=max(a.loss,b.loss);
            if(abs(a.loss-b.loss)>1e-13*scale)return a.loss<b.loss;
        }
        if(a.worst!=b.worst)return a.worst>b.worst;
        return a.hp>b.hp+1e-10;
    }
public:
    Simulator(Set set,Objective o=WIN):s(set),objective(o) {
        incoming=dist(s.foe.atk(),s.def(),120,true,1);
        for(int m=0;m<4;++m)
            for(int v=0;v<21;++v)out[m][v]=makeOut(m,v);
    }
    State initial()const{return {s.hp(),s.foe.hp(),0,s.lock,false,true};}
    // Enumerates full turn transitions. No action can see that turn's damage roll.
    template<class F> void transitions(State x,int m,F emit)const {
        if(!available(x,m))throw runtime_error("illegal action");
        if(s.choice()&&x.locked<0)x.locked=m;
        int speed=s.speed(), other=s.foe.speed();
        if(s.item==CUSTAP&&!x.v&&4*x.h<=s.hp()){x.v=1;speed=other+1;}
        auto end=[&](State y,double p){
            if(y.h>0&&y.f>0&&s.item==LEFTOVERS)y.h=min(s.hp(),y.h+s.hp()/16);
            y.h=max(0,y.h);y.f=max(0,y.f);
            y.first=false;emit(y,p);
        };
        if(m==FAKE){
            player(x,m,1.,end);
            return;
        }
        double first=(m==MACH||speed>other)?1.:(speed==other?.5:0.);
        if(first>0)player(x,m,first,[&](State y,double p){enemy(y,p,end);});
        if(first<1)enemy(x,1.-first,[&](State y,double p){player(y,m,p,end);});
    }
    Entry solve(State x){
        if(x.h<=0)return {{1,0,0},-1};
        if(x.f<=0)return {{0,double(x.h),x.h},-1};
        uint64_t k=key(x);
        if(auto it=memo.find(k);it!=memo.end())return it->second;
        Entry best;
        // Prefer Drain Punch on exact ties. All moves always damage HP, so the
        // recursion terminates (even when frozen or when healing to full).
        for(int m:{DRAIN,ICE,MACH,FAKE})if(available(x,m)){
            Value z=evaluate(x,m);
            if(best.move<0||better(z,best.val))best={z,m};
        }
        if(best.move<0)throw runtime_error("no legal move");
        return memo.emplace(k,best).first->second;
    }
    Value evaluate(State x,int m){
        Value z{0,0,s.hp()};
        transitions(x,m,[&](State y,double p){
            Value v=solve(y).val;
            z.loss+=p*v.loss;z.hp+=p*v.hp;z.worst=min(z.worst,v.worst);
        });
        return z;
    }
    void printPolicy(State x){
        Entry e=solve(x);
        cout<<"State: HP "<<x.h<<", foe HP "<<x.f<<", item state "<<x.v
            <<", frozen "<<x.fr<<", first "<<x.first<<"\n";
        if(e.move<0){cout<<"Terminal state\n";return;}
        for(int m=0;m<4;++m)if(available(x,m)){
            Value v=evaluate(x,m);
            cout<<(m==e.move?" * ":"   ")<<moveName[m]<<": loss "<<setprecision(12)
                <<v.loss<<", worst HP "<<v.worst<<", expected final HP "<<v.hp<<"\n";
        }
    }
    // Exact mass of every sequence under the optimal state-dependent policy.
    // Merge states reached by the same sequence before expanding next turn.
    void sequences(int top){
        struct Node{State state;double p;};
        map<string,unordered_map<uint64_t,Node>> frontier;
        State start=initial();
        frontier[""][key(start)]={start,1};
        map<string,array<double,2>> result;
        while(!frontier.empty()){
            map<string,unordered_map<uint64_t,Node>> nxt;
            for(auto& [seq,nodes]:frontier)for(auto& [k,n]:nodes){
                auto x=n.state;
                if(x.h<=0||x.f<=0){result[seq][x.h>0]+=n.p;continue;}
                int m=solve(x).move;
                string ns=seq+string(1,"DIMF"[m]);
                transitions(x,m,[&](State y,double p){
                    auto& a=nxt[ns][key(y)];a.state=y;a.p+=n.p*p;
                });
            }
            frontier.swap(nxt);
        }
        vector<pair<string,array<double,2>>> rows(result.begin(),result.end());
        sort(rows.begin(),rows.end(),[](auto& a,auto& b){return a.second[1]>b.second[1];});
        cout<<"Most common selected move sequences (unconditional winning / losing mass):\n";
        for(int i=0;i<min(top,int(rows.size()));++i){
            auto& [seq,p]=rows[i];
            cout<<"  "<<seq<<"  "<<setprecision(10)<<p[1]<<" / "<<p[0]<<"\n";
        }
        double loss=0,win=0;for(auto& [seq,p]:rows){loss+=p[0];win+=p[1];}
        double expected=solve(start).val.loss;
        if(!(abs(win+loss-1)<1e-9 && abs(loss-expected)<=1e-9*max(loss,expected)))
            throw runtime_error("sequence mass disagrees with policy");
        cout<<"Sequence mass check: win "<<win<<", loss "<<loss<<"\n";
        cout<<"D=Drain Punch, I=Ice Punch, M=Mach Punch, F=Fake Out\n";
    }
};

struct Result {Set set;Value val;};
bool betterResult(const Result& a,const Result& b,Objective o){
    double aw=double(a.val.worst)/a.set.hp(),bw=double(b.val.worst)/b.set.hp();
    if(o!=WIN&&aw!=bw)return aw>bw;
    double p=a.val.loss,q=b.val.loss;
    if(p!=q)return p<q;
    if(aw!=bw)return aw>bw;
    return a.val.hp/a.set.hp()>b.val.hp/b.set.hp();
}
bool legal(array<int,4> e){
    int sum=0;
    for(int x:e){if(x<0||x>63)return false;sum+=x;}
    return sum<=127;
}
vector<int> speedOptions(Set s){
    // Retain the cheapest spread in each reachable turn-order class.
    vector<int> options;
    int previous=-2;
    for(int i=0;i<=63;++i){
        s.ev[3]=i;
        int order=(s.speed()>s.foe.speed())-(s.speed()<s.foe.speed());
        if(order!=previous)options.push_back(i);
        previous=order;
    }
    return options;
}
Result search(Set base,Objective o,bool exhaustive){
    map<array<int,4>,Value> cache;
    map<array<int,4>,bool> tested;
    Result best{base,{1,0,0}};
    bool have=false;
    set<int> evaluatedSpeeds;
    auto test=[&](array<int,4> e){
        if(!legal(e))return;
        if(tested.count(e))return;
        tested[e]=true;
        Set set=base;set.ev=e;
        // A single legal adversarial RNG path bounds the true worst HP above.
        // Once a guaranteed candidate is known, skip spreads that cannot match
        // its worst-HP fraction even under optimal play in that stress path.
        // This is safe even for threshold berries and Rocky Helmet.
        if(o!=STRESS && have && best.val.loss==0){
            Simulator stress(set,STRESS);
            int upper=stress.solve(stress.initial()).val.worst;
            // Keep at least one evaluated candidate for each speed, for refinement.
            if(evaluatedSpeeds.count(e[3]) && (upper==0 || double(upper)/set.hp()<
                    double(best.val.worst)/best.set.hp()))return;
        }
        Simulator sim(set,o);Value v=sim.solve(sim.initial()).val;
        evaluatedSpeeds.insert(e[3]);
        cache[e]=v;
        Result r{set,v};
        if(!have||betterResult(r,best,o)){best=r;have=true;}
    };
    for(int sp:speedOptions(base)){
        if(exhaustive){
            for(int h=0;h<=63;++h)for(int a=0;a<=63;++a)for(int d=0;d<=63;++d)
                if(h+a+d+sp<=127)test({h,a,d,sp});
        }else{
            vector<int> grid={0,12,24,36,48,60,63};
            for(int a:grid)for(int d:grid){
                int h=min(63,127-a-d-sp);
                if(h>=0)test({h,a,d,sp});
            }
            // Refine around the best candidate at each speed separately.
            // All stat-point transfers and increases/decreases are eligible.
            bool got=false;Result local;
            for(auto& [e,v]:cache)if(e[3]==sp){
                Set t=base;t.ev=e;Result r{t,v};
                if(!got||betterResult(r,local,o)){local=r;got=true;}
            }
            for(int step:{6,3,1}){
                bool changed=true;
                while(changed){
                    auto prev=local.set.ev;
                    for(int i=0;i<3;++i)for(int j=-1;j<3;++j)if(i!=j){
                        auto e=prev;e[i]+=step;if(j>=0)e[j]-=step;test(e);
                        e=prev;e[i]-=step;if(j>=0)e[j]+=step;test(e);
                    }
                    for(auto& [e,v]:cache)if(e[3]==sp){
                        Set t=base;t.ev=e;Result r{t,v};
                        if(betterResult(r,local,o))local=r;
                    }
                    changed=prev!=local.set.ev;
                }
            }
        }
    }
    cerr<<"Evaluated "<<cache.size()<<" exact/stress solves out of "<<tested.size()<<" candidate EV spreads for "
        <<itemName[base.item]<<", Fake Out "<<base.fake<<"\n";
    return best;
}
void print(Result r,Objective objective){
    auto s=r.set;auto v=r.val;
    cout<<itemName[s.item]<<" / "<<(s.adamant?"Adamant":"Neutral")
        <<" / "<<(s.fake?"Fake Out + 3 punches":"4 punches")<<"\n";
    cout<<"EVs (HP/Atk/Def/Spe): ";for(int x:s.ev)cout<<4*x<<" ";cout<<"\n";
    cout<<"Stats: HP "<<s.hp()<<", Atk "<<s.atk()<<", effective Def "<<s.def()
        <<", effective Speed "<<s.speed()<<"\n";
    cout<<setprecision(15);
    if(objective==STRESS)cout<<"Stress scenario: "<<(v.loss==0?"won":"lost")<<" (not a probability estimate)\n";
    else {
        cout<<"Loss probability: "<<v.loss<<"\n";
        if(v.loss>0)cout<<"Failure: 1 in "<<1/v.loss<<"\n";
        else cout<<"Guaranteed under model\n";
    }
    cout<<"Worst remaining HP: "<<v.worst<<" / "<<s.hp()<<" ("
        <<100.*v.worst/s.hp()<<"%)\n";
    if(objective!=STRESS&&v.loss<1)cout<<"Mean HP conditional on victory: "<<v.hp/(1-v.loss)<<"\n";
}
int main(int argc,char** argv){
    try{
        Set base;bool all=false,fixed=false,exhaustive=false;
        string fake="auto";Objective obj=WIN;int top=8;
        bool evless=false,query=false;State qs{};
        auto flag=[](int v){
            if(v!=0&&v!=1)throw runtime_error("state flags must be 0 or 1");
            return v==1;
        };
        auto arg=[&](int& i){if(++i>=argc)throw runtime_error("missing argument");return string(argv[i]);};
        for(int i=1;i<argc;++i){
            string a=argv[i];
            if(a=="--help"){
                cout<<"Level 100 Hitmonchan vs Jolly Silvally-Ground using Multi-Attack only\n"
                    <<"--profile project|historical (default project, approximate model)\n"
                    <<"--evless (zero EVs on both sides, replaces --ev and search)\n"
                    <<"--item none|glove|orb|sitrus|band|helmet|leftovers|root|scarf|belt|metronome|shell|custap|expert|gem|liechi|all\n"
                    <<"--nature neutral|adamant --fake-out auto|yes|no\n"
                    <<"--ev HP ATK DEF SPE (otherwise search) --exhaustive (very slow)\n"
                    <<"--objective win|robust|stress --lock auto|drain|ice|mach\n"
                    <<"--top N (0 skips exact sequence distribution)\n"
                    <<"--state HP FOE_HP ITEM_STATE FROZEN FIRST LOCK (-1=unlocked, 0=D,1=I,2=M)\n"
                    <<"Use --state with fixed EVs and explicit --fake-out.\n"
                    <<"win = max probability; robust = max minimum HP over all rolls;\n"
                    <<"stress = opponent max-roll crit, player min-roll noncrit, no freeze.\n";
                return 0;
            }else if(a=="--profile"){
                string v=arg(i);
                if(v!="project"&&v!="historical")throw runtime_error("unknown profile");
                base.historical=v=="historical";
            }else if(a=="--evless")evless=true;
            else if(a=="--item"){
                string v=arg(i);if(v=="all")all=true;else{
                    auto it=find(itemName.begin(),itemName.end(),v);
                    if(it==itemName.end())throw runtime_error("unknown item");
                    base.item=Item(it-itemName.begin());
                }
            }else if(a=="--nature"){
                string v=arg(i);if(v!="neutral"&&v!="adamant")throw runtime_error("unknown nature");
                base.adamant=v=="adamant";
            }else if(a=="--fake-out"){
                fake=arg(i);if(fake!="auto"&&fake!="yes"&&fake!="no")throw runtime_error("unknown moveset");
            }else if(a=="--ev"){
                fixed=true;for(auto& x:base.ev){int v=stoi(arg(i));if(v<0||v%4)throw runtime_error("EVs must be nonnegative multiples of 4");x=v/4;}
                if(!legal(base.ev))throw runtime_error("illegal EV spread");
            }else if(a=="--objective"){
                string v=arg(i);
                if(v=="win")obj=WIN;else if(v=="robust")obj=ROBUST;
                else if(v=="stress")obj=STRESS;else throw runtime_error("unknown objective");
            }else if(a=="--lock"){
                string v=arg(i);if(v=="auto")base.lock=-1;else if(v=="drain")base.lock=DRAIN;
                else if(v=="ice")base.lock=ICE;else if(v=="mach")base.lock=MACH;else throw runtime_error("unknown lock");
            }else if(a=="--exhaustive")exhaustive=true;
            else if(a=="--top")top=stoi(arg(i));
            else if(a=="--state"){
                query=true;qs.h=stoi(arg(i));qs.f=stoi(arg(i));qs.v=stoi(arg(i));
                qs.fr=flag(stoi(arg(i)));qs.first=flag(stoi(arg(i)));qs.locked=stoi(arg(i));
            }else throw runtime_error("unknown option "+a);
        }
        if(evless){
            if(fixed)throw runtime_error("--evless conflicts with --ev");
            base.foe.ev.fill(0);
            fixed=true;
        }
        if(fixed&&exhaustive)throw runtime_error("--exhaustive requires EV search");
        if(top<0)throw runtime_error("--top must be nonnegative");
        if(query&&base.lock>=0)throw runtime_error("use the lock field of --state instead of --lock");
        if(query&&(!fixed||all||fake=="auto"))throw runtime_error("--state requires fixed EVs, one item and explicit moveset");
        cout<<"Approximate "<<(base.historical?"historical":"project")<<" model, level 100 Hitmonchan vs Jolly Silvally-Ground (Multi-Attack only)\n"
            <<"Foe HP/Atk/Def/Spe "<<base.foe.hp()<<"/"<<base.foe.atk()<<"/"<<base.foe.def()<<"/"<<base.foe.speed()
            <<" | "<<(fixed?"fixed EVs":exhaustive?"exhaustive EV search":"heuristic EV search")
            <<" | "<<(obj==WIN?"win":obj==ROBUST?"robust":"stress")<<"\n";
        vector<Result> results;
        for(int it=all?0:int(base.item);it<=(all?int(itemName.size())-1:int(base.item));++it){
            Set set=base;set.item=Item(it);
            if(!set.choice()&&set.lock>=0)throw runtime_error("--lock requires a Choice item");
            Result best;bool have=false;
            for(bool f:{false,true}){
                if((fake=="yes"&&!f)||(fake=="no"&&f)||(fake=="auto"&&set.choice()&&f))continue;
                set.fake=f;
                Result r;
                if(fixed){
                    Simulator sim(set,obj);
                    if(query){
                        int maxV=set.item==METRONOME?20:
                            (set.item==SITRUS||set.item==GEM||set.item==CUSTAP||set.item==LIECHI);
                        if(qs.h<0||qs.h>set.hp()||qs.f<0||qs.f>set.foe.hp()||qs.v<0||qs.v>maxV
                           ||qs.locked<-1||qs.locked>2||(!set.choice()&&qs.locked!=-1))
                            throw runtime_error("invalid state");
                        sim.printPolicy(qs);
                        return 0;
                    }
                    r={set,sim.solve(sim.initial()).val};
                }else r=search(set,obj,exhaustive);
                if(!have||betterResult(r,best,obj)){best=r;have=true;}
            }
            results.push_back(best);
        }
        stable_sort(results.begin(),results.end(),[&](auto& a,auto& b){return betterResult(a,b,obj);});
        for(auto& r:results){
            cout<<"\n";print(r,obj);
            Simulator sim(r.set,obj);
            sim.printPolicy(sim.initial());
            if(top>0)sim.sequences(top);
        }
    }catch(const exception& e){cerr<<"Error: "<<e.what()<<"\n";return 1;}
}
