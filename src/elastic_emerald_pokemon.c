#include "global.h"
#include "event_data.h"
#include "field_specials.h"
#include "move_relearner.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "constants/abilities.h"
#include "constants/flags.h"
#include "constants/species.h"
#include "constants/vars.h"

EWRAM_DATA u32 gExcessTierPoints = 0;

bool8 DepositPartyMonToPC_Auto(u8 partyId)
{
    s32 boxNo, boxPos;

    SetPCBoxToSendMon(VarGet(VAR_PC_BOX_TO_SEND_MON));
    boxNo = StorageGetCurrentBox();

    do {
        for (boxPos = 0; boxPos < IN_BOX_COUNT; boxPos++) {
            struct BoxPokemon *slot = GetBoxedMonPtr(boxNo, boxPos);
            if (GetBoxMonData(slot, MON_DATA_SPECIES, NULL) == SPECIES_NONE) {
                CopyMon(slot, &gParties[B_TRAINER_PLAYER][partyId].box, sizeof(gParties[B_TRAINER_PLAYER][partyId].box));

                // Move all slots after the boxed mon back by 1 slot
                for (u8 i = partyId; i + 1 < gPartiesCount[B_TRAINER_PLAYER]; i++)
                    CopyMon(&gParties[B_TRAINER_PLAYER][i], &gParties[B_TRAINER_PLAYER][i + 1], sizeof(struct Pokemon));
                ZeroMonData(&gParties[B_TRAINER_PLAYER][--gPartiesCount[B_TRAINER_PLAYER]]);

                gSpecialVar_MonBoxId  = boxNo;
                gSpecialVar_MonBoxPos = boxPos;

                if (GetPCBoxToSendMon() != boxNo)
                    FlagClear(FLAG_SHOWN_BOX_WAS_FULL_MESSAGE);
                VarSet(VAR_PC_BOX_TO_SEND_MON, boxNo);
                return TRUE;
            }
        }
        boxNo++;
        if (boxNo == TOTAL_BOXES_COUNT)
            boxNo = 0;
    } while (boxNo != StorageGetCurrentBox());

    return FALSE;
}


u8 GetMonoType(void)
{
    u8 varValue = VarGet(VAR_MONOTYPE);

    if (varValue == 0 || varValue >= NUMBER_OF_MON_TYPES)
        return TYPE_NONE;
    if (varValue >= 10)
        return varValue + 1;
    return varValue;
}

enum Type GetCustomTeraType(enum Species species, u32 personality)
{

    u32 monotype = GetMonoType();
    //Get a value of 0 to TYPE_FAIRY - 1; add 1 since 0 is TYPE_NONE, to get values between TYPE_NORMAL and TYPE_FAIRY
    u32 randomTeraType = (personality % TYPE_FAIRY) + 1;

    //Easiest way to deal with TYPE_MYSTERY is to just replace it with Stellar
    if (randomTeraType == TYPE_MYSTERY){
        randomTeraType = TYPE_STELLAR;
    }

    if (!FlagGet(FLAG_CURATED_TERA)){
        return randomTeraType;
    }

    //In monotype mode, bypass curated tera considerations if the random type is Monotype compatible
    //Note that because of a different check in `CanTerastallize`, this will only apply to Pokemon that don't exceed the Tier Points cap
    if (monotype != TYPE_NONE){
        if (randomTeraType == TYPE_STELLAR || randomTeraType == monotype){
            return randomTeraType;
        }
    }
/*
List of Tera Types: Normal Fire Water Electric Grass Ice Fighting Poison Ground Flying Psychic Bug Rock Ghost Dragon Dark Steel Fairy Stellar
*/


    //Standardize species for certain forms
    if (species >= SPECIES_ALCREMIE_STRAWBERRY_RUBY_CREAM && species <= SPECIES_ALCREMIE_STRAWBERRY_RAINBOW_SWIRL){
        species = SPECIES_ALCREMIE;
    }
    if (species >= SPECIES_ALCREMIE_BERRY_VANILLA_CREAM && species <= SPECIES_ALCREMIE_RIBBON_RAINBOW_SWIRL){
        species = SPECIES_ALCREMIE;
    }
    if (species >= SPECIES_MINIOR_ORANGE && species <= SPECIES_MINIOR_CORE_VIOLET){
        species = SPECIES_MINIOR;
    }
    if (species >= SPECIES_SILVALLY_FIGHTING && species <= SPECIES_SILVALLY_FAIRY){
        species = SPECIES_SILVALLY;
    }

    switch(species){
        //Pure Water Tera Types
        /*Not given a Tera Type because of points: Vaporeon, Suicune, Milotic, Floatzel, Manaphy, Greninja, Inteleon, Dondozo, Palafin
        */

        case SPECIES_SQUIRTLE: case SPECIES_WARTORTLE: case SPECIES_BLASTOISE:
            return TYPE_DARK; //Dark Pulse; Steel might be a little too good
        case SPECIES_PSYDUCK:
            return TYPE_PSYCHIC;
        case SPECIES_GOLDUCK:
            return TYPE_GHOST;
        case SPECIES_POLIWAG: case SPECIES_POLIWHIRL:
            return TYPE_NORMAL;
        case SPECIES_POLITOED:
            return TYPE_FAIRY;
        case SPECIES_SHELLDER:
            return TYPE_ICE;
        case SPECIES_KRABBY: case SPECIES_KINGLER:
            return TYPE_ROCK;
        case SPECIES_GOLDEEN: case SPECIES_SEAKING:
            return TYPE_FLYING;
        case SPECIES_STARYU:
            return TYPE_NORMAL;
        case SPECIES_MAGIKARP:
            return TYPE_DRAGON;
        case SPECIES_TOTODILE: case SPECIES_CROCONAW: case SPECIES_FERALIGATR:
            return TYPE_PSYCHIC; //Psychic Fangs
        case SPECIES_REMORAID: case SPECIES_OCTILLERY:
            return TYPE_NORMAL; //Wring Out
        case SPECIES_WAILMER: case SPECIES_WAILORD:
            return TYPE_GRASS;
        case SPECIES_CASTFORM_RAINY:
            return TYPE_STELLAR;
        case SPECIES_FEEBAS:
            return TYPE_ELECTRIC;
        case SPECIES_LUVDISC:
            return TYPE_FAIRY;
        case SPECIES_HUNTAIL:
            return TYPE_FIRE;
        case SPECIES_GOREBYSS:
            return TYPE_BUG;
        case SPECIES_PIPLUP: case SPECIES_PRINPLUP:
            return TYPE_ICE;
        case SPECIES_BUIZEL:
            return TYPE_GHOST;
        case SPECIES_SHELLOS:
            return TYPE_BUG;
        case SPECIES_FINNEON: case SPECIES_LUMINEON:
            return TYPE_STELLAR;
        case SPECIES_PHIONE:
            return TYPE_WATER;
        case SPECIES_PANPOUR: case SPECIES_SIMIPOUR:
            return TYPE_STELLAR;
        case SPECIES_FROAKIE: case SPECIES_FROGADIER:
            return TYPE_ICE;
        case SPECIES_CLAUNCHER: case SPECIES_CLAWITZER:
            return TYPE_FIGHTING;
        case SPECIES_WISHIWASHI:
            return TYPE_GROUND;
        case SPECIES_SOBBLE: case SPECIES_DRIZZILE:
            return TYPE_DRAGON;
        case SPECIES_WIGLETT: case SPECIES_WUGTRIO: //Maybe do Tera Water Dugtrio-Alola as a complement
            return TYPE_STEEL;

        //Pure Normal Tera Types
        /*Not given a Tera Type because of points: Chansey, Blissey, Tauros (Rock if returned), Porygon2, PorygonZ, Snorlax,
         Ursaring (Fighting if returned), Ambipom, Zangoose, Cinccino, Maushold
        */
        case SPECIES_RATTATA: case SPECIES_RATICATE:
            return TYPE_ICE; //Ice Beam or Tera Blast; but mainly to keep the Fighting weakness. Was Bug for U-Turn beforehand
            //Wanted to tone down the Tera type because of 3-point shakiness
        case SPECIES_MEOWTH: case SPECIES_PERSIAN:
            return TYPE_FLYING; //Technician Aerial Ace
        case SPECIES_LICKITUNG: case SPECIES_LICKILICKY:
            return TYPE_STELLAR; //Various coverage and giving a one-time boost to Wring Out
        case SPECIES_HAPPINY:
            return TYPE_ICE;
        case SPECIES_KANGASKHAN:
            return TYPE_FIGHTING;
        case SPECIES_DITTO:
            return TYPE_STELLAR;
        case SPECIES_EEVEE:
            return TYPE_NORMAL;
        case SPECIES_PORYGON:
            return TYPE_ELECTRIC;
        case SPECIES_MUNCHLAX:
            return TYPE_GRASS; //Thick Fat and Seed Bomb
        case SPECIES_SENTRET: case SPECIES_FURRET:
            return TYPE_FAIRY;
        case SPECIES_STANTLER:
            return TYPE_GRASS; //Sap Sipper and Energy Ball + Trailblaze
        case SPECIES_DUNSPARCE: case SPECIES_DUDUNSPARCE:
            return TYPE_DRAGON; //Scale Shot, Dragon Tail, e.t.c.
        //Teddiursa line pivots the curated Tera Type
        case SPECIES_TEDDIURSA:
            return TYPE_BUG;
        case SPECIES_AIPOM:
            return TYPE_DARK; //Technician Beat Up for the earlier game
        case SPECIES_SMEARGLE:
            return TYPE_PSYCHIC; //Might return to Ghost if Watchog is given a non-Ghost Tera
        case SPECIES_MILTANK:
            return TYPE_FAIRY; //Play Rough
        case SPECIES_ZIGZAGOON: case  SPECIES_LINOONE:
            return TYPE_NORMAL;
        case SPECIES_SLAKOTH: case SPECIES_VIGOROTH:
        case SPECIES_SLAKING: //Keeping the Tera Type for Stomping Tantrum & Truant synergy purposes though it cannot tera in Restricted Mode
            return TYPE_GROUND;
        case SPECIES_WHISMUR: case SPECIES_LOUDRED: case SPECIES_EXPLOUD:
            return TYPE_FIRE; //Overheat
        case SPECIES_SKITTY: case SPECIES_DELCATTY:
            return TYPE_NORMAL; //To double-up with Normalize
        case SPECIES_SPINDA:
            return TYPE_PSYCHIC; //Psybeam and Psychic
        case SPECIES_CASTFORM:
            return TYPE_STELLAR;
        case SPECIES_KECLEON:
            return TYPE_GHOST;
        case SPECIES_BUNEARY: case SPECIES_LOPUNNY:
            return TYPE_FLYING; //Bounce and Acrobatics
        case SPECIES_GLAMEOW: case SPECIES_PURUGLY:
            return TYPE_BUG; //U-Turn
        case SPECIES_REGIGIGAS:
            return TYPE_FIGHTING; //Hammer Arm
        case SPECIES_WATCHOG: case SPECIES_PATRAT:
            return TYPE_GHOST; //Potential also for Stellar or Psychic
        case SPECIES_MINCCINO:
            return TYPE_WATER; //Aqua Tail
        case SPECIES_LILLIPUP: case SPECIES_HERDIER: case SPECIES_STOUTLAND:
            return TYPE_FAIRY; //Play Rough
        case SPECIES_AUDINO:
            return TYPE_NORMAL; //More damage output
        case SPECIES_BOUFFALANT:
            return TYPE_BUG; //Megahorn
        case SPECIES_FURFROU:
            return TYPE_WATER; //Defensive Type + Surf
        case SPECIES_YUNGOOS: case SPECIES_GUMSHOOS:
            return TYPE_STEEL; //with Iron Head and Iron Tail, and will probably give it Hard Press
        case SPECIES_KOMALA:
            return TYPE_POISON; //Poison Jab and Gunk Shot
        case SPECIES_TYPE_NULL: case SPECIES_SILVALLY:
            return TYPE_STELLAR;
        case SPECIES_SKWOVET: case SPECIES_GREEDENT:
            return TYPE_FIGHTING; //Body Press which synergizes with Stuff Cheeks
        case SPECIES_DUBWOOL: case SPECIES_WOOLOO:
            return TYPE_FLYING; //Bounce
        case SPECIES_LECHONK:  case SPECIES_OINKOLOGNE: case SPECIES_OINKOLOGNE_F:
            return TYPE_GROUND; //High Horsepower and Dig
        case SPECIES_TANDEMAUS:
            return TYPE_GRASS; //Technican Bullet Seed

        //Pure Grass
        /*
        Not given a Tera Type because of points: Tangrowth, Shaymin, Rillaboom, Eldagoss, Ogerpon
        */
        case SPECIES_TANGELA:
            return TYPE_ROCK; //Ancient Power, Rock Slide, Rock Tomb
        case SPECIES_CHIKORITA: case SPECIES_BAYLEEF: case SPECIES_MEGANIUM:
            return TYPE_DRAGON; //Dragon Tail and Outrage
        case SPECIES_BELLOSSOM:
            return TYPE_STELLAR;
        case SPECIES_SUNKERN: case SPECIES_SUNFLORA:
            return TYPE_GROUND; //Earth Power
        case SPECIES_TREECKO: case SPECIES_GROVYLE: case SPECIES_SCEPTILE:
            return TYPE_ELECTRIC; //Thunder Punch; adjacency to mega evolving Lightning Rod
        case SPECIES_SEEDOT:
            return TYPE_FLYING;
        case SPECIES_SHROOMISH:
            return TYPE_BUG;
        case SPECIES_CACNEA:
            return TYPE_POISON;
        case SPECIES_TURTWIG: case SPECIES_GROTLE:
            return TYPE_DARK; //Crunch
        case SPECIES_CHERUBI: case SPECIES_CHERRIM: case SPECIES_CHERRIM_SUNSHINE:
            return TYPE_FIRE;
        case SPECIES_CARNIVINE:
            return TYPE_STEEL; //Levitate synergy
        case SPECIES_LEAFEON:
            return TYPE_GROUND; //Dig
        case SPECIES_SNIVY: case SPECIES_SERVINE: case SPECIES_SERPERIOR:
            return TYPE_NORMAL; //For Wring Out, but Water is an alternative
        case SPECIES_PANSAGE: case SPECIES_SIMISAGE:
            return TYPE_STELLAR;
        case SPECIES_PETILIL: case SPECIES_LILLIGANT:
            return TYPE_FAIRY;
        case SPECIES_MARACTUS:
            return TYPE_ROCK; //Water Absorb/Storm Drain synergy
        case SPECIES_CHESPIN: case SPECIES_QUILLADIN:
            return TYPE_ROCK;
        case SPECIES_GOGOAT:
            return TYPE_FIGHTING; //Body Press
        case SPECIES_FOMANTIS: case SPECIES_LURANTIS:
            return TYPE_DARK; //Knock Off, Fling, Night Slash
        case SPECIES_BOUNSWEET: case SPECIES_STEENEE: case SPECIES_TSAREENA:
            return TYPE_ICE; //Triple Axel; resisting Ice beam and being immune to freeze at the same time is pretty nice
        case SPECIES_GROOKEY: case SPECIES_THWACKEY:
            return TYPE_NORMAL;
        case SPECIES_GOSSIFLEUR:
            return TYPE_BUG;
        case SPECIES_SPRIGATITO: case SPECIES_FLORAGATO:
            return TYPE_PSYCHIC;
        case SPECIES_CAPSAKID:
            return TYPE_FIRE; //Until it evolves
        case SPECIES_OGERPON:
            return TYPE_GRASS; //The Tera is banned in restricted mode, but defining this because it's necessary for Ogerpon

        //Pure Psychic
        /*
        Not given a Tera Type because of points: Alakazam, Mew, Espeon, Azelf, Cresselia, Reuniclus, Necrozma
        */
        case SPECIES_ABRA: case SPECIES_KADABRA:
            return TYPE_GHOST; //Shadow Ball
        case SPECIES_DROWZEE: case SPECIES_HYPNO:
            return TYPE_FIGHTING;
        case SPECIES_UNOWN:
            return TYPE_STELLAR;
        case SPECIES_WYNAUT: case SPECIES_WOBBUFFET:
            return TYPE_NORMAL;
        case SPECIES_SPOINK: case SPECIES_GRUMPIG:
            return TYPE_GROUND;
        case SPECIES_CHINGLING: case SPECIES_CHIMECHO:
            return TYPE_STEEL; //Levitate synergy
        case SPECIES_DEOXYS_DEFENSE:
            return TYPE_DRAGON;
        case SPECIES_UXIE:
            return TYPE_GHOST; //Change that doesn't alter its weaknesses
        case SPECIES_MESPRIT:
            return TYPE_FIGHTING; //Drain Punch and newly gained Revenge
        case SPECIES_MUNNA: case SPECIES_MUSHARNA:
            return TYPE_ROCK;
        case SPECIES_GOTHITA: case SPECIES_GOTHORITA: case SPECIES_GOTHITELLE:
            return TYPE_BUG; //type distribution coverage
        case SPECIES_SOLOSIS: case SPECIES_DUOSION:
            return TYPE_WATER;
        case SPECIES_ELGYEM: case SPECIES_BEHEEYEM:
            return TYPE_STELLAR;
        case SPECIES_ESPURR:
            return TYPE_STELLAR; //Pivot type
        case SPECIES_MEOWSTIC:
            return TYPE_GRASS; //Energy Ball + Defensive Type
        case SPECIES_MEOWSTIC_F:
            return TYPE_PSYCHIC; //Extra damage
        case SPECIES_PONYTA_GALAR:
            return TYPE_DRAGON;
        case SPECIES_SLOWPOKE_GALAR:
            return TYPE_POISON; //Because of evos
        case SPECIES_HATENNA: case SPECIES_HATTREM:
            return TYPE_DARK;
        case SPECIES_FLITTLE: case SPECIES_ESPATHRA:
            return TYPE_FLYING; //Brave Bird physical option

        //Pure Fire
        /*
        Not given a Tera Type because of points: Arcanine, Typhlosion, Entei, Cinderace
        */
        case SPECIES_CHARMANDER: case SPECIES_CHARMELEON:
            return TYPE_DRAGON;
        case SPECIES_VULPIX: case SPECIES_NINETALES:
            return TYPE_GHOST; //One of the rare Pure Fires to get Shadow Ball
        case SPECIES_GROWLITHE:
            return TYPE_STEEL; //Iron Head and Iron Tail
        case SPECIES_PONYTA: case SPECIES_RAPIDASH:
            return TYPE_FAIRY; //Play Rough
        case SPECIES_FLAREON:
            return TYPE_NORMAL; //For Facade Guts
        case SPECIES_MAGBY: case SPECIES_MAGMAR: case SPECIES_MAGMORTAR:
            return TYPE_ELECTRIC; //Thunderbolt
        case SPECIES_CYNDAQUIL: case SPECIES_QUILAVA:
            return TYPE_GROUND;
        case SPECIES_SLUGMA:
            return TYPE_ROCK; //To get Rock STAB before evolution
        case SPECIES_TORKOAL:
            return TYPE_BUG; //For type distributions
        case SPECIES_CASTFORM_SUNNY:
            return TYPE_STELLAR;
        case SPECIES_CHIMCHAR:
            return TYPE_FIGHTING; //Fighting STAB before Evo
        case SPECIES_TEPIG:
            return TYPE_ROCK;
        case SPECIES_PANSEAR: case SPECIES_SIMISEAR:
            return TYPE_STELLAR;
        case SPECIES_DARUMAKA: case SPECIES_DARMANITAN:
            return TYPE_PSYCHIC; //Tera exception for Zen Mode
        case SPECIES_HEATMOR:
            return TYPE_GRASS; //Giga Drain; and Flash Fire synergy
        case SPECIES_FENNEKIN: case SPECIES_BRAIXEN:
            return TYPE_PSYCHIC; //For Evo
        case SPECIES_LITTEN: case SPECIES_TORRACAT:
            return TYPE_BUG;
        case SPECIES_SCORBUNNY: case SPECIES_RABOOT:
            return TYPE_NORMAL;
        case SPECIES_FUECOCO: case SPECIES_CROCALOR:
            return TYPE_GHOST; //For Evo
        case SPECIES_CHARCADET:
            return TYPE_FIRE; //Extra power until it evolves

        //Pure Electric
        /*
        Not given a Tera Type because of points: Raikou, Xurkitree, Zeraora, Regieleki, Bellibolt
        */
        case SPECIES_PICHU: case SPECIES_PIKACHU: case SPECIES_RAICHU:
            return TYPE_WATER; //Surf
        case SPECIES_VOLTORB: case SPECIES_ELECTRODE:
            return TYPE_STEEL; //Gains Flash Cannon; doesn't invert the weakness, but enables lead Volt Switch Tera into later pivoting
        case SPECIES_JOLTEON:
            return TYPE_FIRE;
        case SPECIES_ELEKID: case SPECIES_ELECTABUZZ: case SPECIES_ELECTIVIRE:
            return TYPE_DARK; //Darkest Lariat
        case SPECIES_MAREEP: case SPECIES_FLAAFFY: case SPECIES_AMPHAROS:
            return TYPE_DRAGON; //Dragon Pulse, Mega
        case SPECIES_ELECTRIKE: case SPECIES_MANECTRIC:
            return TYPE_ICE; //Ice Fang and Tera Blast; would be Tera Fire if it weren't for the Overheat plan
        case SPECIES_PLUSLE:
            return TYPE_ELECTRIC; //Damage output
        case SPECIES_MINUN:
            return TYPE_GRASS; //Grass Knot
        case SPECIES_SHINX: case SPECIES_LUXIO: case SPECIES_LUXRAY:
            return TYPE_FIGHTING; //Superpower
        case SPECIES_PACHIRISU:
            return TYPE_FAIRY; //Mainly defensive
        case SPECIES_BLITZLE: case SPECIES_ZEBSTRIKA:
            return TYPE_FLYING; //Bounce
        case SPECIES_TYNAMO: case SPECIES_EELEKTRIK: case SPECIES_EELEKTROSS:
            return TYPE_STELLAR; //Coverage machine
        case SPECIES_YAMPER: case SPECIES_BOLTUND:
            return TYPE_PSYCHIC; //Psychic Fangs
        case SPECIES_PINCURCHIN:
            return TYPE_POISON; //Poison Jab
        case SPECIES_PAWMI:
            return TYPE_FIGHTING; //Pre-evo typing grant
        case SPECIES_TADBULB:
            return TYPE_WATER;

        //Pure Fighting
        case SPECIES_MANKEY:
        // case SPECIES_PRIMEAPE:
            return TYPE_FLYING; //Acrobatics
        case SPECIES_MACHOP: case SPECIES_MACHOKE: case SPECIES_MACHAMP:
            return TYPE_STELLAR; //Ideally I'd want to do Fighting, but that seems too insane with Machamp's stats, so opting for Stellar instead
        case SPECIES_TYROGUE:
            return TYPE_FIGHTING;
        case SPECIES_HITMONLEE:
            return TYPE_NORMAL; //Reckless Double-Edge
        case SPECIES_HITMONCHAN:
            return TYPE_STEEL; //Good Defensive typing; Bullet Punch Iron Fist; also pairs nicely with the Meteor Mash addition
        case SPECIES_HITMONTOP:
            return TYPE_FAIRY; //Technician Covet
        case SPECIES_MAKUHITA: case SPECIES_HARIYAMA:
            return TYPE_GROUND; //Headlong Rush and Thick Fat
        case SPECIES_RIOLU:
            return TYPE_STEEL; //for evo type
        case SPECIES_TIMBURR: case SPECIES_GURDURR:
            return TYPE_ROCK;
        // case SPECIES_CONKELDURR:
            // return TYPE_STEEL; //Hard Press
        case SPECIES_THROH:
            return TYPE_FIRE; //Fire Punch
        // case SPECIES_SAWK:
        //     return TYPE_ROCK; //Rock Slide
        case SPECIES_MIENFOO:
            return TYPE_BUG; //U-Turn
        // case SPECIES_MIENSHAO:
        // return TYPE_FIRE; //Blaze Kick
        case SPECIES_PANCHAM:
            return TYPE_DARK; //Evo type
        case SPECIES_CRABRAWLER:
            return TYPE_ICE; //Evo type
        case SPECIES_PASSIMIAN:
            return TYPE_POISON; //Gunk Shot
        case SPECIES_CLOBBOPUS:
            return TYPE_WATER; //Liquidation and new move of Aqua Jet
        case SPECIES_GRAPPLOCT:
            return TYPE_DARK; //Technician Beat Up
        case SPECIES_FARFETCHD_GALAR: case SPECIES_SIRFETCHD:
            return TYPE_GRASS; //Leek Leaf Blade
        // case SPECIES_FALINKS:
        //     return TYPE_BUG; //First Impression, Lunge, Megahorn
        case SPECIES_KUBFU:
            return TYPE_FIGHTING; //Just a buff
        // case SPECIES_TAUROS_PALDEA_COMBAT:
        //     return TYPE_PSYCHIC; //Zen Headbutt

        //Normal/Flying
        case SPECIES_PIDGEY: case SPECIES_PIDGEOTTO:
            return TYPE_NORMAL; //Uproar
        case SPECIES_PIDGEOT:
            return TYPE_FIRE; //Heat Wave
        case SPECIES_SPEAROW: case SPECIES_FEAROW:
            return TYPE_BUG; //U-Turn
        case SPECIES_FARFETCHD:
            return TYPE_NORMAL; //Extra power
        case SPECIES_DODUO: case SPECIES_DODRIO:
            return TYPE_GROUND; //Stomping Tantrum; will also get High Horsepower by Tutor
        case SPECIES_HOOTHOOT: case SPECIES_NOCTOWL:
            return TYPE_FAIRY; //Moonblast
        case SPECIES_TAILLOW:
            return TYPE_DARK; //Pursuit
        // case SPECIES_SWELLOW:
            // return TYPE_WATER; //Filler Tera
        case SPECIES_SWABLU:
            return TYPE_DRAGON; //Evo type
        case SPECIES_STARLY: case SPECIES_STARAVIA:
        // case SPECIES_STARAPTOR:
            return TYPE_ICE; //Retains weakness to Rock
        case SPECIES_CHATOT:
            return TYPE_STEEL; //Get a lot of resistances
        case SPECIES_PIDOVE: case SPECIES_TRANQUILL: case SPECIES_UNFEZANT:
            return TYPE_DARK; //Night Slash
        case SPECIES_RUFFLET: case SPECIES_BRAVIARY:
            return TYPE_FIGHTING; //Superpower / Close Combat
        case SPECIES_FLETCHLING:
            return TYPE_FIRE;
        case SPECIES_PIKIPEK: case SPECIES_TRUMBEAK: case SPECIES_TOUCANNON:
            return TYPE_ROCK; //Rock Blast
        case SPECIES_SQUAWKABILLY: case SPECIES_SQUAWKABILLY_BLUE: case SPECIES_SQUAWKABILLY_WHITE: case SPECIES_SQUAWKABILLY_YELLOW:
            return TYPE_ELECTRIC;

        //Pure Bug
        case SPECIES_CATERPIE: case SPECIES_METAPOD:
            return TYPE_ELECTRIC; //Electroweb
        case SPECIES_PINSIR:
            return TYPE_FIGHTING; //Abundant fighting moves
        case SPECIES_PINECO:
            return TYPE_STEEL; //Evo type
        case SPECIES_WURMPLE:
            return TYPE_STELLAR; //Neutral type
        case SPECIES_SILCOON:
            return TYPE_FLYING; //Evo type
        case SPECIES_CASCOON:
            return TYPE_POISON; //Evo type
        case SPECIES_VOLBEAT:
            return TYPE_ELECTRIC; //Thunderbolt
        case SPECIES_ILLUMISE:
            return TYPE_FAIRY; //Draining Kiss
        case SPECIES_KRICKETOT: case SPECIES_KRICKETUNE:
            return TYPE_FLYING; //Aerial Ace
        case SPECIES_BURMY: case SPECIES_BURMY_SANDY: case SPECIES_BURMY_TRASH:
            return TYPE_BUG;
        case SPECIES_KARRABLAST:
            return TYPE_BUG;
        case SPECIES_SHELMET:
            return TYPE_STEEL;
        case SPECIES_ACCELGOR:
            return TYPE_POISON; //Sludge Bomb
        case SPECIES_SCATTERBUG: case SPECIES_SPEWPA:
            return TYPE_GRASS; //To align with Vivillon
        case SPECIES_GRUBBIN:
            return TYPE_ELECTRIC; //Evo type
        case SPECIES_BLIPBUG:
            return TYPE_PSYCHIC; //Evo type
        case SPECIES_TAROUNTULA: case SPECIES_SPIDOPS:
            return TYPE_STELLAR; //Boosted First Impression, Sucker Punch, Revenge, and so forth
        case SPECIES_RELLOR:
            return TYPE_GROUND;

        //Pure Fairy
        /*Excluded because of Tier Points: Clefable, Florges, Sylveon
        */
        case SPECIES_CLEFFA: case SPECIES_CLEFAIRY: case SPECIES_CLEFABLE:
            return TYPE_NORMAL;
        case SPECIES_TOGEPI:
            return TYPE_FLYING; //Evo type
        case SPECIES_SNUBBULL: case SPECIES_GRANBULL:
            return TYPE_FIGHTING; //Close
        case SPECIES_MILCERY: case SPECIES_ALCREMIE:
            return TYPE_FIRE;
        case SPECIES_FLABEBE: case SPECIES_FLABEBE_BLUE: case SPECIES_FLABEBE_ORANGE:
        case SPECIES_FLABEBE_WHITE: case SPECIES_FLABEBE_YELLOW: case SPECIES_FLOETTE: case SPECIES_FLOETTE_BLUE:
        case SPECIES_FLOETTE_ORANGE: case SPECIES_FLOETTE_WHITE: case SPECIES_FLOETTE_YELLOW:
            return TYPE_GRASS;
        case SPECIES_SPRITZEE: case SPECIES_AROMATISSE:
            return TYPE_STELLAR;
        case SPECIES_COMFEY:
            return TYPE_GRASS;
            // return TYPE_FLYING; //Has acrobatics, though doesn't have the Atk to use it
        case SPECIES_FIDOUGH: case SPECIES_DACHSBUN:
            return TYPE_ICE; //Ice Fang and Well Baked Body synergy

        //Pure Ice
        case SPECIES_CASTFORM_SNOWY:
            return TYPE_STELLAR;
        case SPECIES_SNORUNT: case SPECIES_GLALIE:
            return TYPE_GROUND;
        case SPECIES_REGICE:
            return TYPE_ELECTRIC;
        case SPECIES_GLACEON:
            return TYPE_FAIRY;
        case SPECIES_VANILLITE: case SPECIES_VANILLISH:  case SPECIES_VANILLUXE:
            return TYPE_POISON;
        case SPECIES_CUBCHOO: case SPECIES_BEARTIC:
            return TYPE_FIGHTING;
        case SPECIES_CRYOGONAL:
            return TYPE_FIRE;
        case SPECIES_BERGMITE: case SPECIES_AVALUGG:
            return TYPE_ICE;
        case SPECIES_VULPIX_ALOLA:
            return TYPE_FAIRY;
        case SPECIES_DARUMAKA_GALAR: case SPECIES_DARMANITAN_GALAR:
            return TYPE_NORMAL; //Tera banned in Restricted mode
        case SPECIES_EISCUE: case SPECIES_EISCUE_NOICE:
            return TYPE_WATER;
        case SPECIES_GLASTRIER:
            return TYPE_DARK;
        case SPECIES_CETODDLE: case SPECIES_CETITAN:
            return TYPE_STEEL;

        //Pure Ground
        case SPECIES_SANDSHREW: case SPECIES_SANDSLASH:
            return TYPE_FAIRY;
        case SPECIES_DIGLETT: case SPECIES_DUGTRIO:
            return TYPE_FLYING; //Aerial Ace
        case SPECIES_CUBONE: case SPECIES_MAROWAK:
            return TYPE_FIGHTING; //Low Kick, Brick Break
        case SPECIES_PHANPY: case SPECIES_DONPHAN:
            return TYPE_FIRE;
        case SPECIES_TRAPINCH:
            return TYPE_BUG;
        case SPECIES_HIPPOPOTAS: case SPECIES_HIPPOWDON:
            return TYPE_WATER; //Muddy Water and such
        case SPECIES_DRILBUR:
            return TYPE_STEEL; //Evo type
        case SPECIES_MUDBRAY: case SPECIES_MUDSDALE:
            return TYPE_ROCK; //Rock coverage
        case SPECIES_SILICOBRA: case SPECIES_SANDACONDA:
            return TYPE_DRAGON; //Scale Shot, Outrage, Dragon Rush

        //Pure Rock
        case SPECIES_BONSLY: case SPECIES_SUDOWOODO:
            return TYPE_GRASS;
        case SPECIES_NOSEPASS:
            return TYPE_ELECTRIC;
        case SPECIES_REGIROCK:
            return TYPE_ICE; //Ice Punch; Regice
        case SPECIES_CRANIDOS: case SPECIES_RAMPARDOS:
            return TYPE_PSYCHIC; //Zen Headbutt
        case SPECIES_ROGGENROLA: case SPECIES_BOLDORE: case SPECIES_GIGALITH:
            return TYPE_STELLAR;
        case SPECIES_ROCKRUFF: case SPECIES_ROCKRUFF_OWN_TEMPO:
            return TYPE_NORMAL;
        case SPECIES_LYCANROC_MIDDAY:
            return TYPE_FLYING;
        case SPECIES_LYCANROC_DUSK:
            return TYPE_DRAGON; //Outrage
        case SPECIES_LYCANROC_MIDNIGHT:
            return TYPE_GHOST; //Shadow Claw
        case SPECIES_ROLYCOLY:
            return TYPE_FIRE; //Evo Type
        case SPECIES_STONJOURNER:
            return TYPE_GROUND; //standard ground moves
        case SPECIES_KLAWF:
            return TYPE_WATER; //Crabhammer

        //Pure Ghost
        case SPECIES_MISDREAVUS: case SPECIES_MISMAGIUS:
            return TYPE_FAIRY; //Flutter Mane basis
        case SPECIES_SHUPPET: case SPECIES_BANETTE:
            return TYPE_DARK; //covering both its weaknesses and STAB Knock Off + Sucker Punch
        case SPECIES_DUSKULL: case SPECIES_DUSCLOPS: case SPECIES_DUSKNOIR:
            return TYPE_FIGHTING; //Leech Life
        case SPECIES_YAMASK:
        case SPECIES_COFAGRIGUS:
            return TYPE_POISON;
        case SPECIES_CORSOLA_GALAR: case SPECIES_CURSOLA:
            return TYPE_NORMAL;
        case SPECIES_SINISTEA: case SPECIES_SINISTEA_ANTIQUE: case SPECIES_POLTEAGEIST: case SPECIES_POLTEAGEIST_ANTIQUE:
            return TYPE_GRASS; //Giga Drain
        case SPECIES_GREAVARD: case SPECIES_HOUNDSTONE:
            return TYPE_STELLAR;

        //Pure Poison
        case SPECIES_EKANS: case SPECIES_ARBOK:
            return TYPE_DRAGON; //Breaking Swipe and Scale Shot
        case SPECIES_NIDORAN_M: case SPECIES_NIDORAN_F: case SPECIES_NIDORINO: case SPECIES_NIDORINA:
            return TYPE_GROUND; //Evo basis
        case SPECIES_GRIMER: case SPECIES_MUK:
            return TYPE_WATER; //Also giving it Dive
        case SPECIES_KOFFING: case SPECIES_WEEZING:
            return TYPE_FIRE;
        case SPECIES_GULPIN: case SPECIES_SWALOT:
            return TYPE_GRASS; //Giga Drain
        case SPECIES_SEVIPER:
            return TYPE_STELLAR;
        case SPECIES_GARBODOR: case SPECIES_TRUBBISH:
            return TYPE_STEEL; //Also give it Hard Press

        //Pure Dark
        case SPECIES_UMBREON:
            return TYPE_POISON; //Alongside Acid Spray
        case SPECIES_POOCHYENA: case SPECIES_MIGHTYENA:
            return TYPE_GHOST; //Get Fighting Immunity
        case SPECIES_ABSOL:
            return TYPE_FAIRY; //Play Rough
        case SPECIES_PURRLOIN: case SPECIES_LIEPARD:
            return TYPE_STELLAR;
        case SPECIES_ZORUA: case SPECIES_ZOROARK:
            return TYPE_PSYCHIC; //Psychic(move)
        case SPECIES_MEOWTH_ALOLA: case SPECIES_PERSIAN_ALOLA:
            return TYPE_GRASS; //Seed Bomb
        case SPECIES_NICKIT: case SPECIES_THIEVUL:
            return TYPE_FIRE; //Burning Jealousy
        case SPECIES_MASCHIFF: case SPECIES_MABOSSTIFF:
            return TYPE_ELECTRIC; //Wild Charge

        //Bug/Flying

        case SPECIES_BUTTERFREE:
            return TYPE_FLYING; //Really strong Compoundeyes Hurricanes
        case SPECIES_SCYTHER:
            return TYPE_NORMAL; //Technician Double Hit
        case SPECIES_LEDYBA: case SPECIES_LEDIAN:
            return TYPE_FAIRY; //Gets a Dark resistance for Rattled; also is added Dazzling Gleam by tutor.
        case SPECIES_YANMA: case SPECIES_YANMEGA:
            return TYPE_GHOST;
        case SPECIES_BEAUTIFLY:
            return TYPE_GROUND; //Great type synergy but reliant on Tera Blast; also given Mud-Slap for slightly more utility.
        case SPECIES_MASQUERAIN:
            return TYPE_WATER; //Regain its Water type
        case SPECIES_NINJASK:
            return TYPE_ICE; //Night Slash
        case SPECIES_MOTHIM:
            return TYPE_ELECTRIC; //Electroweb
        case SPECIES_COMBEE: case SPECIES_VESPIQUEN:
            return TYPE_STEEL; //Defensive typing
        case SPECIES_VIVILLON:
            return TYPE_GRASS;

        //Grass/Poison
        case SPECIES_BULBASAUR: case SPECIES_IVYSAUR: case SPECIES_VENUSAUR:
            return TYPE_GROUND;
        case SPECIES_ODDISH: case SPECIES_GLOOM:
            return TYPE_POISON; //Keep going with the poison theme
        case SPECIES_VILEPLUME:
            return TYPE_FAIRY;
        case SPECIES_BELLSPROUT: case SPECIES_WEEPINBELL: case SPECIES_VICTREEBEL:
            return TYPE_DARK;
        case SPECIES_BUDEW: case SPECIES_ROSELIA: case SPECIES_ROSERADE:
            return TYPE_BUG; //Technician Pin Missile
        case SPECIES_FOONGUS: case SPECIES_AMOONGUSS:
            return TYPE_STELLAR; //More offensive possibility, and also as a counterbalance to Regenerator longevity

        //Pure Dragon
        /*Not included because of tier points: Haxorus, Goodra, Regidrago
        */
        case SPECIES_DRATINI: case SPECIES_DRAGONAIR:
            return TYPE_WATER;
        case SPECIES_BAGON: case SPECIES_SHELGON:
            return TYPE_FIRE; //Fire moves
        case SPECIES_AXEW: case SPECIES_FRAXURE:
            return TYPE_BUG; //First Impression
        case SPECIES_DRUDDIGON:
            return TYPE_FAIRY; //Just for type distributions.
        case SPECIES_GOOMY: case SPECIES_SLIGGOO:
            return TYPE_WATER; //Hydration and several water moves
        case SPECIES_JANGMO_O:
            return TYPE_FIGHTING; //Evo Basis

        //Pure Steel
        case SPECIES_REGISTEEL:
            return TYPE_ICE; //Ice Punch and Ice Spinner
        case SPECIES_KLINK: case SPECIES_KLANG: case SPECIES_KLINKLANG:
            return TYPE_FLYING; //Type inversion
        case SPECIES_MELMETAL:
            return TYPE_NORMAL;
        case SPECIES_CUFANT: case SPECIES_COPPERAJAH:
            return TYPE_FIRE; // Heat Crash
        case SPECIES_PERRSERKER:
            return TYPE_DARK; //Foul Play and Knock Off
        case SPECIES_ORTHWORM:
            return TYPE_ROCK; //Still gets the Earth Eater immunity to an otherwise weakness

        //Bug/Poison
        case SPECIES_WEEDLE: case SPECIES_KAKUNA:
            return TYPE_POISON; //stronger Poison Sting
        case SPECIES_BEEDRILL:
            return TYPE_DARK; //Knock Off, Throat Chop, Payback, Psychic immunity
        case SPECIES_VENONAT: case SPECIES_VENOMOTH:
            return TYPE_PSYCHIC; //Psychic move, and Psychic resistance
        case SPECIES_SPINARAK: case SPECIES_ARIADOS:
            return TYPE_POISON; //Boosted Poison moves alongside Merciless
        case SPECIES_SKORUPI:
            return TYPE_DARK; //Evo type
        case SPECIES_VENIPEDE: case SPECIES_WHIRLIPEDE: case SPECIES_SCOLIPEDE:
            return TYPE_GROUND; //Stomping Tantrum and EQ
        case SPECIES_DUSTOX:
            return TYPE_NORMAL; //baseline defensive type for Shield Dust, and is normally a Fighting quad Resist.
        //Rock/Water
        case SPECIES_OMANYTE: case SPECIES_OMASTAR:
            return TYPE_ELECTRIC;
        case SPECIES_KABUTO: case SPECIES_KABUTOPS:
            return TYPE_BUG; //Leech Life
        case SPECIES_CORSOLA:
            return TYPE_GRASS; //dodge quad resistance
        case SPECIES_RELICANTH:
            return TYPE_ROCK; //Power Boost and for Rock Head Head Smash
        case SPECIES_TIRTOUGA: case SPECIES_CARRACOSTA:
            return TYPE_DRAGON;
        case SPECIES_BINACLE: case SPECIES_BARBARACLE:
            return TYPE_FIGHTING; //Mega basis
        case SPECIES_DREDNAW:
            return TYPE_ICE; //Ice Spinner

        //Ghost/Grass
        case SPECIES_PHANTUMP: case SPECIES_TREVENANT:
            return TYPE_GROUND; //Earthquake
        case SPECIES_PUMPKABOO: case SPECIES_PUMPKABOO_LARGE: case SPECIES_PUMPKABOO_SMALL: case SPECIES_PUMPKABOO_SUPER:
        case SPECIES_GOURGEIST: case SPECIES_GOURGEIST_LARGE: case SPECIES_GOURGEIST_SMALL: case SPECIES_GOURGEIST_SUPER:
            return TYPE_FIRE; //Flamethrower, Flame Charge
        case SPECIES_DECIDUEYE:
            return TYPE_FLYING; //Mimic former flying type
        case SPECIES_DHELMISE:
            return TYPE_WATER; //Liquidation
        case SPECIES_BRAMBLIN: case SPECIES_BRAMBLEGHAST:
            return TYPE_BUG; //Pounce and Skitter Smack
        case SPECIES_POLTCHAGEIST: case SPECIES_POLTCHAGEIST_ARTISAN:
        case SPECIES_SINISTCHA: case SPECIES_SINISTCHA_MASTERPIECE:
            return TYPE_PSYCHIC; //Filler type

        //Rock/Ground
        case SPECIES_GEODUDE: case SPECIES_GRAVELER: case SPECIES_GOLEM:
            return TYPE_STEEL;
        case SPECIES_ONIX:
            return TYPE_DRAGON; //Dragon Breath; could also be Steel depending on overlap factors
        case SPECIES_RHYHORN: case SPECIES_RHYDON: case SPECIES_RHYPERIOR:
            return TYPE_NORMAL; //Rock Head Double-Edge
        case SPECIES_LARVITAR: case SPECIES_PUPITAR:
            return TYPE_DARK; //Evo basis

        //Steel/Psychic
        case SPECIES_BELDUM: case SPECIES_METANG: case SPECIES_METAGROSS:
            return TYPE_NORMAL; //Take Down for Beldum; Explosion for Metang
        case SPECIES_JIRACHI:
            return TYPE_FAIRY; //Moonblast
        case SPECIES_BRONZOR: case SPECIES_BRONZONG:
            return TYPE_GRASS; //Heatproof synergy
        case SPECIES_IRON_CROWN:
            return TYPE_FIGHTING; //Filler type

        //Water/Ground
        case SPECIES_WOOPER: case SPECIES_QUAGSIRE:
            return TYPE_ICE; //Avalanche
        case SPECIES_MARSHTOMP: case SPECIES_SWAMPERT:
            return TYPE_ROCK; //Rock Slide and such
        case SPECIES_GASTRODON:
            return TYPE_PSYCHIC;
        case SPECIES_PALPITOAD: case SPECIES_SEISMITOAD:
            return TYPE_FIGHTING; //Drain Punch
        case SPECIES_BARBOACH: case SPECIES_WHISCASH:
            return TYPE_STELLAR; //Additional Power boost

        //Psychic/Flying
        case SPECIES_NATU: case SPECIES_XATU:
            return TYPE_DARK; //Sucker Punch and Foul Play
        case SPECIES_WOOBAT: case SPECIES_SWOOBAT:
            return TYPE_PSYCHIC; //Extra damage
        case SPECIES_SIGILYPH:
            return TYPE_POISON;
        case SPECIES_ORICORIO_PAU:
            return TYPE_FAIRY; //Make all Oricorios Fairy type since forms can be swapped
        case SPECIES_ARTICUNO_GALAR:
            return TYPE_ICE;
        case SPECIES_BRAVIARY_HISUI:
            return TYPE_NORMAL; //Regular Braviary homage

        //Psychic/Fairy
        /*Tier points exclusion: Gardevoir, Hatterene, Tapu Lele, Scream Tail
        */
        case SPECIES_MIME_JR:  case SPECIES_MR_MIME:
            return TYPE_ELECTRIC; //Thunderbolt, Technician Charge Beam
        case SPECIES_RALTS: case SPECIES_KIRLIA:
            return TYPE_GRASS; //Energy Ball
        case SPECIES_RAPIDASH_GALAR:
            return TYPE_DRAGON;

        //Ghost/Fire
        case SPECIES_LITWICK: case SPECIES_LAMPENT: case SPECIES_CHANDELURE:
            return TYPE_DARK; //Dark Pulse

        //The below is whatever since these are all restricted mode banned.
        case SPECIES_MAROWAK_ALOLA:
            return TYPE_DRAGON; //Outrage
        case SPECIES_TYPHLOSION_HISUI:
            return TYPE_GROUND;
        case SPECIES_SKELEDIRGE:
            return TYPE_FAIRY;
        case SPECIES_CERULEDGE:
            return TYPE_FIGHTING;
        //Not bothering with Blacephalon since it's probably not available

        //Water/Flying
        case SPECIES_GYARADOS:
            return TYPE_DARK; //Mega basis
        case SPECIES_MANTYKE: case SPECIES_MANTINE:
            return TYPE_ICE; //Blizzard
        case SPECIES_DUCKLETT: case SPECIES_SWANNA:
            return TYPE_FAIRY; //Alluring Voice
        case SPECIES_CRAMORANT:
            return TYPE_POISON; //Belch

        //Water/Ice
        case SPECIES_DEWGONG:
            return TYPE_BUG; //Megahorn
        case SPECIES_CLOYSTER:
            return TYPE_NORMAL; //Spike Cannon; potential Tier Points 4+ mon, but currently not yet
        case SPECIES_LAPRAS:
            return TYPE_PSYCHIC; //Psychic Noise
        case SPECIES_SPHEAL: case SPECIES_SEALEO: case SPECIES_WALREIN:
            return TYPE_GROUND; //Earthquake/Stomping Tantrum
        case SPECIES_ARCTOVISH:
            return TYPE_ROCK; //Rock Blast

        //Dark/Flying
        /*Not included because of Tier Points: Mandibuzz, Moltres-Galar, Iron Jugulis
        */
        case SPECIES_MURKROW: case SPECIES_HONCHKROW:
            return TYPE_FIGHTING; //Superpower
        case SPECIES_VULLABY:
            return TYPE_ROCK; //More power in Monotype
        case SPECIES_BOMBIRDIER:
            return TYPE_NORMAL; //Rocky Payload
        //Not including Yveltal

        //Poison/Dark
        case SPECIES_STUNKY: case SPECIES_SKUNTANK:
            return TYPE_FIRE; //Temper Flare, Fire Blast
        case SPECIES_DRAPION:
            return TYPE_BUG; //pre-evo basis
        case SPECIES_MUK_ALOLA:
            return TYPE_ROCK; //Rock Slide
        case SPECIES_QWILFISH_HISUI: case SPECIES_OVERQWIL:
            return TYPE_ICE;

        //Steel/Rock
        case SPECIES_ARON: case SPECIES_LAIRON: case SPECIES_AGGRON:
            return TYPE_NORMAL; //Rock Head
        case SPECIES_SHIELDON: case SPECIES_BASTIODON:
            return TYPE_DARK; //Foul Play boost
        case SPECIES_PROBOPASS:
            return TYPE_ELECTRIC; //A lot of electric moves

        //Steel/Fairy
        case SPECIES_MAWILE:
            return TYPE_DARK; //Sucker Punch
        case SPECIES_KLEFKI:
            return TYPE_ELECTRIC;
        case SPECIES_MAGEARNA:
            return TYPE_PSYCHIC;
        case SPECIES_TINKATON:
            return TYPE_ROCK;

        //Fire/Fighting
        case SPECIES_COMBUSKEN:  case SPECIES_BLAZIKEN:
            return TYPE_FLYING; //Brave Bird
        case SPECIES_MONFERNO: case SPECIES_INFERNAPE:
            return TYPE_POISON; //Gunk Shot
        case SPECIES_EMBOAR:
            return TYPE_ROCK; //Reckless Head Smash
        case SPECIES_TAUROS_PALDEA_BLAZE:
            return TYPE_NORMAL; //Regular Tauros basis

        //Grass/Flying
        case SPECIES_HOPPIP: case SPECIES_SKIPLOOM: case SPECIES_JUMPLUFF:
            return TYPE_FLYING; //More power
        case SPECIES_TROPIUS:
            return TYPE_FIRE; //Sun Weather Ball
        case SPECIES_SHAYMIN_SKY:
            return TYPE_BUG;
        case SPECIES_ROWLET: case SPECIES_DARTRIX:
            return TYPE_GHOST; // Evo basis

        //Grass/Dragon
        /*Not included because of Tier Points: Dipplin, Hydrapple
        */
        case SPECIES_EXEGGUTOR_ALOLA:
            return TYPE_PSYCHIC; //Exeggcute basis
        case SPECIES_FLAPPLE:
            return TYPE_FLYING; //Acrobatics and Fly
        case SPECIES_APPLIN:
            return TYPE_BUG;
        case SPECIES_APPLETUN:
            return TYPE_FIGHTING; //Body Press and Superpower

        //Grass/Dark
        case SPECIES_CACTURNE:
            return TYPE_DARK; //Boosted Payback and Sucker Punch
            //Water Absorb + Shedding the Grass Type makes it quite good against Water types with Ice moves
        case SPECIES_NUZLEAF:
            return TYPE_FIGHTING;
        case SPECIES_SHIFTRY:
            return TYPE_FLYING; //Air Slash and Hurricane Shiftry
        case SPECIES_ZARUDE:
            return TYPE_NORMAL; //Filler type
        case SPECIES_MEOWSCARADA:
            return TYPE_ELECTRIC; //Not much thought put into it since it can't tera in restricted mode
        case SPECIES_BRUTE_BONNET:
            return TYPE_FIGHTING;
        case SPECIES_WO_CHIEN:
            return TYPE_POISON;

        //Electric/Flying
        /*Not included because of tier points: Zapdos, Thundurus
        */
        case SPECIES_ROTOM_FAN:
            return TYPE_GHOST;
        case SPECIES_EMOLGA:
            return TYPE_STEEL; //Resists both of the types SE against it
        case SPECIES_ORICORIO_POM_POM:
            return TYPE_FAIRY; //ALl Oricorios will have the same type
        case SPECIES_WATTREL: case SPECIES_KILOWATTREL:
            return TYPE_WATER; //Rain Dance synergy

        //Normal/Psychic
        case SPECIES_GIRAFARIG: case SPECIES_FARIGIRAF:
            return TYPE_WATER;
        case SPECIES_MELOETTA:
            return TYPE_GHOST;
        case SPECIES_ORANGURU:
            return TYPE_GRASS; //Energy Ball
        case SPECIES_WYRDEER:
            return TYPE_GROUND; //Sap Sipper synergy
        case SPECIES_INDEEDEE_F: case SPECIES_INDEEDEE_M:
            return TYPE_FIGHTING;

        //Ghost/Ground
        case SPECIES_GOLETT: case SPECIES_GOLURK:
            return TYPE_FIGHTING; //Iron Fist
        case SPECIES_SANDYGAST: case SPECIES_PALOSSAND:
            return TYPE_GRASS; //Giga Drain and Water Compaction synergy
        case SPECIES_YAMASK_GALAR: case SPECIES_RUNERIGUS:
            return TYPE_ROCK;

        //Ground/Dragon
        /*Not included because of Tier points: Garchomp, Zygarde
        */
        case SPECIES_VIBRAVA: case SPECIES_FLYGON:
            return TYPE_BUG; //Based on all of Flygon's bug moves
        case SPECIES_GIBLE: case SPECIES_GABITE:
            return TYPE_FIRE;
        case SPECIES_ZYGARDE_10:
            return TYPE_DARK; //Crunch

        //Bug/Rock
        case SPECIES_SHUCKLE:
            return TYPE_BUG; //Choosing to not give Shuckle a new defensive type
        case SPECIES_ANORITH: case SPECIES_ARMALDO:
            return TYPE_NORMAL;
        case SPECIES_DWEBBLE: case SPECIES_CRUSTLE:
            return TYPE_GROUND;
        case SPECIES_KLEAVOR:
            return TYPE_FLYING; //Scyther basis

        //Bug/Steel
        case SPECIES_FORRETRESS:
            return TYPE_GROUND;
        case SPECIES_SCIZOR:
            return TYPE_ROCK; //Kleavor basis
        case SPECIES_WORMADAM_TRASH:
            return TYPE_ICE; //Retains the fire weakness
        case SPECIES_ESCAVALIER:
            return TYPE_WATER; //Razor Shell
        case SPECIES_DURANT:
            return TYPE_DARK;
        case SPECIES_GENESECT:
            return TYPE_ROCK;

        //Bug/Grass
        case SPECIES_PARAS: case SPECIES_PARASECT:
            return TYPE_GROUND; //Dry Skin synergy
        case SPECIES_WORMADAM_PLANT:
            return TYPE_GHOST; //Shadow Ball
        case SPECIES_SEWADDLE: case SPECIES_SWADLOON: case SPECIES_LEAVANNY:
            return TYPE_DRAGON;

        //Steel/Ground
        /*Not included because of Tier Points: Steelix, Excadrill, Dugtrio-Alola, Iron Treads
        */
        case SPECIES_DIGLETT_ALOLA:
            return TYPE_WATER; //Relation to Wugtrio
        case SPECIES_STUNFISK_GALAR:
            return TYPE_GHOST; //Payback and Crunch

        //Fire/Flying
        /*Not included because of Tier Points: Charizard, Moltres, Talonflame
        */
        case SPECIES_FLETCHINDER:
            return TYPE_BUG; //U-Turn
        case SPECIES_ORICORIO_BAILE:
            return TYPE_FAIRY; //Same tera type for each Oricorio form

        //Water/Poison
        /*Not included because of Tier Points: Toxapex
        */
        case SPECIES_TENTACOOL: case SPECIES_TENTACRUEL:
            return TYPE_FIGHTING; //Mainly just choosing a type that isn't the most useful; keeps Psychic weakness
        case SPECIES_QWILFISH:
            return TYPE_POISON; //Extra damage output compared to Qwilfish-Hisui
        case SPECIES_SKRELP:
            return TYPE_ELECTRIC; //Thunderbolt
        case SPECIES_MAREANIE:
            return TYPE_DARK;

        //Water/Psychic
        /*Not included because of Tier Points: Slowbro, Slowking, Starmie,
        */
        case SPECIES_SLOWPOKE:
            return TYPE_GRASS; //Grass Knot
        case SPECIES_BRUXISH:
            return TYPE_ICE; //Strong Jaw boosted Ice Fang
        case SPECIES_VELUZA:
            return TYPE_DARK; //Sharpness Night Slash

        //Water/Dragon
        /*Not included because of Tier Points: Kingdra, Palkia, Dracovish, Walking Wake
        */
        case SPECIES_TATSUGIRI: case SPECIES_TATSUGIRI_DROOPY: case SPECIES_TATSUGIRI_STRETCHY:
            return TYPE_ICE; //boosted Icy Wind

        //Water/Dark
        /*Not included because of Tier Points: Greninja, Samurott-Hisui
        */
        case SPECIES_CARVANHA: case SPECIES_SHARPEDO:
            return TYPE_PSYCHIC; //Zen Headbutt
        case SPECIES_CRAWDAUNT:
            return TYPE_POISON; //Increase the incentive to use Sludge Bomb or Sludge Wave

        //Grass/Fairy
        /*Not included because of Tier Points: Whimsicott, Tapu Bulu
        */
        case SPECIES_COTTONEE:
            return TYPE_GRASS; //Power boost and parallel with Petilil
        case SPECIES_MORELULL:
        case SPECIES_SHIINOTIC:
            return TYPE_WATER; //Rain Dish Weather Ball

        //Dragon/Flying
        /*Not included because of Tier Points: Dragonite, Salamence, Noivern
        */
        case SPECIES_NOIBAT:
            return TYPE_ELECTRIC; //WIld Charge
        case SPECIES_ALTARIA:
            return TYPE_GRASS; //Solarbeam

        //Normal/Grass
        /*Not included because of Tier Points: Arboliva
        */
        case SPECIES_DEERLING: case SPECIES_DEERLING_AUTUMN: case SPECIES_DEERLING_SUMMER: case SPECIES_DEERLING_WINTER:
        case SPECIES_SAWSBUCK: case SPECIES_SAWSBUCK_AUTUMN: case SPECIES_SAWSBUCK_SUMMER: case SPECIES_SAWSBUCK_WINTER:
            return TYPE_WATER; //Sap Sipper synergy
        case SPECIES_SMOLIV: case SPECIES_DOLLIV:
            return TYPE_GROUND;

        //Normal/Fairy
        case SPECIES_IGGLYBUFF: case SPECIES_JIGGLYPUFF: case SPECIES_WIGGLYTUFF:
            return TYPE_STEEL; //Gyro Ball and Steel Roller
        case SPECIES_AZURILL:
            return TYPE_WATER; //Evo basis

        //Poison/Fighting
        /*Not included because of Tier Points: Sneasler, Okidogi
        */
        case SPECIES_CROAGUNK: case SPECIES_TOXICROAK:
            return TYPE_ELECTRIC; //Thunder Punch

        //Bug/Water
        /*Not included because of Tier Points: Araquanid, Golisopod
        */
        case SPECIES_SURSKIT:
            return TYPE_FAIRY;
        case SPECIES_DEWPIDER:
            return TYPE_DARK; //Bite

        //Steel/Dragon
        /*Not included because of Tier Points: Goodra-Hisui, Archaludon
        */
        case SPECIES_DURALUDON:
            return TYPE_ELECTRIC;
        case SPECIES_SLIGGOO_HISUI:
            return TYPE_ROCK; //Keeps the same weaknesses


        //Fire/Rock
        /*Not included because of Tier Points: Coalossal and Arcanine-Hisui
        */
        case SPECIES_MAGCARGO:
            return TYPE_GRASS; //Defensive type, though there's also Solarbeam
        case SPECIES_CARKOL:
            return TYPE_WATER; //Scald
        case SPECIES_GROWLITHE_HISUI:
            return TYPE_STEEL;

        //Water/Fighting
        /*Not included because of Tier Points: Urshifu-Rapid, Tauros-Paldea-Aqua, Quaquaval, Keldeo
        */
        case SPECIES_POLIWRATH:
            return TYPE_PSYCHIC; //For Fighting-type Tera coverage

        //Grass/Fighting
        /*/*Not included because of Tier Points: Chesnaught, Lilligant-Hisui,
        */
        case SPECIES_BRELOOM:
            return TYPE_BUG;
        case SPECIES_VIRIZION:
            return TYPE_FLYING; //Slightly stronger Aerial Ace
        case SPECIES_DECIDUEYE_HISUI:
            return TYPE_GHOST; //Leveraging a lot of the Ghost moves the Rowlet line can learn

        //Grass/Psychic
        /*/*Not included because of Tier Points: Celebi, Iron Leaves
        */
        case SPECIES_EXEGGCUTE: case SPECIES_EXEGGUTOR:
            return TYPE_FIGHTING; //Low Kick
        case SPECIES_CALYREX:
            return TYPE_GRASS; //extra power

        //Ice/Psychic
        case SPECIES_SMOOCHUM: case SPECIES_JYNX:
            return TYPE_FAIRY; //Draining Kiss and also give Alluring Voice
        case SPECIES_MR_MIME_GALAR: case SPECIES_MR_RIME:
            return TYPE_GRASS; //Grass Knot

        //All Dragon/Electric mons are currently 4+ points so no curated teras included

        //Normal/Dark
        /*Not included because of Tier Points: Obstagoon
        */
        case SPECIES_RATTATA_ALOLA: case SPECIES_RATICATE_ALOLA:
            return TYPE_BUG; //Resists Fighting and Thick Fat basis
        case SPECIES_ZIGZAGOON_GALAR: case SPECIES_LINOONE_GALAR:
            return TYPE_POISON; //Gunk Shot and Cross Poison

        //Dark/Dragon
        /*Not included because of Tier Points: Hydreigon, Roaring Moon
        */
        case SPECIES_DEINO: case SPECIES_ZWEILOUS:
            return TYPE_FIGHTING; //Superpower
        case SPECIES_GUZZLORD:
            return TYPE_GROUND; //Earthquake

        //Normal/Fighting
        /*Not included because of Tier Points: Bewear, Meloetta-Pirouette
        */
        case SPECIES_STUFFUL:
            return TYPE_ROCK; //Rock Slide and Fluffy synergy

        //Fighting/Psychic
        /*Not included because of Tier Points: Gallade
        */
        case SPECIES_MEDITITE: case SPECIES_MEDICHAM:
            return TYPE_ICE; //Ice Punch


        //Poison/Ground
        /*Not included because of Tier Points: Nidoking, Clodsire
        */
        case SPECIES_NIDOQUEEN:
            return TYPE_FIGHTING; //Superpower
        case SPECIES_WOOPER_PALDEA:
            return TYPE_ROCK;

        //Ground/Dark
        /*Not included because of Tier Points: Krookodile, Ting-Lu
        */
        case SPECIES_SANDILE: case SPECIES_KROKOROK:
            return TYPE_WATER; //Aqua Tail

        //Rock/Flying
        /*Not included because of Tier Points: Aerodactyl, Archeops
        */
        case SPECIES_ARCHEN:
            return TYPE_GHOST;
        case SPECIES_MINIOR:
            return TYPE_STELLAR;

        //Rock/Electric
        /*Not included because of Tier Points: Iron Thorns
        */
        case SPECIES_GEODUDE_ALOLA: case SPECIES_GRAVELER_ALOLA: case SPECIES_GOLEM_ALOLA:
            return TYPE_FIRE; //Fire Punch

        //All Bug/Fighting mons exceed the curated tera tier points

        //Bug/Fire
        /*Not included because of Tier Points: Volcarona
        */
        case SPECIES_LARVESTA:
            return TYPE_FIGHTING; //Slither Wing basis
        case SPECIES_SIZZLIPEDE: case SPECIES_CENTISKORCH:
            return TYPE_DARK; //Knock Off and Crunch

        //Bug/Electric
        case SPECIES_JOLTIK: case SPECIES_GALVANTULA:
            return TYPE_POISON;
        case SPECIES_CHARJABUG: case SPECIES_VIKAVOLT:
            return TYPE_GRASS; //Energy Ball

        //Ghost/Poison
        /*Not included because of Tier Points: Gengar and Pecharunt
        */
        case SPECIES_GASTLY: case SPECIES_HAUNTER:
            return TYPE_ELECTRIC; //Thunderbolt

        //Ghost/Dragon
        /*Not included because of Tier Points: Dragapult
        */
        case SPECIES_DREEPY: case SPECIES_DRAKLOAK:
            return TYPE_WATER; //Dive

        //Steel/Ghost
        /*Not included because of Tier Points: Aegislash and Gholdengo
        */
        case SPECIES_HONEDGE: case SPECIES_DOUBLADE:
            return TYPE_ROCK; //Couples with the Head Smash addition, which pairs with No Guard

        //Dragon/Fire
        /*Not included because of Tier Points: Gouging Fire
        */
        case SPECIES_TURTONATOR:
            return TYPE_STEEL;

        //Water/Grass
        case SPECIES_LOTAD: case SPECIES_LOMBRE: case SPECIES_LUDICOLO:
            return TYPE_NORMAL; //Hyper Voice
        case SPECIES_OGERPON_WELLSPRING:
            return TYPE_WATER; //A necessity for Wellspring, but it can't tera in Restricted mode

        //Water/Fairy
        /*Not included because of Tier Points: Primarina and Tapu Fini
        */
        case SPECIES_MARILL: //Dig
        case SPECIES_AZUMARILL:
            return TYPE_GROUND;

        //Electric/Steel
        /*Not included because of Tier Points: Magneton, Magnezone, Togedemaru
        */
        case SPECIES_MAGNEMITE:
            return TYPE_BUG;

        //All Psychic/Ghost mons exceed the Tier Points threshold

        //Fire/Psychic
        /*Not included because of Tier Points: Victini, Delphox, Armarouge
        */
        case SPECIES_DARMANITAN_ZEN:
            return TYPE_PSYCHIC; //Gets an extra power boost

        //Dark/Fighting
        /*Not included because of Tier Points: Urshifu-Single-Strike
        */
        case SPECIES_SCRAGGY: case SPECIES_SCRAFTY:
            return TYPE_DRAGON; //Dragon Claw
        case SPECIES_PANGORO:
            return TYPE_DARK; //Extra power and shedding Fighting weaknesses

        //Dark/Fire
        /*Not included because of Tier Points: Incineroar
        */
        case SPECIES_HOUNDOUR: case SPECIES_HOUNDOOM:
            return TYPE_PSYCHIC; //Psychic Fangs

        //Dragon/Ice
        /*Not included because of Tier Points: Baxcalibur
        */
        case SPECIES_ARCTIBAX: case SPECIES_FRIGIBAX:
            return TYPE_DARK; //Crunch

        //Fairy/Flying
        /*Not included because of Tier Points: Togekiss and Enamorus
        */
        case SPECIES_TOGETIC:
            return TYPE_NORMAL; //Old normal type basis

        //Pure Flying
        case SPECIES_ROOKIDEE: case SPECIES_CORVISQUIRE:
            return TYPE_STEEL; //Evo basis

        //Fighting/Flying mons all have excess Tier Points

        //Fighting/Steel mons all have excess Tier Points

        //Poison/Flying
        /*Not included because of Tier Points: Crobat
        */
        case SPECIES_ZUBAT: case SPECIES_GOLBAT:
            return TYPE_GHOST; //Astonish, Shadow Ball, and Curse

        //Poison/Fire
        /*Not included because of Tier Points: Salazzle and Iron Moth
        */
        case SPECIES_SALANDIT:
            return TYPE_POISON; //Extra poison prowess

        //Poison/Psychic mons all have excess Tier Points

        //Poison/Dragon
        case SPECIES_DRAGALGE:
            return TYPE_WATER; //pre-evo basis

        //Ground/Flying
        /*Not included because of Tier Points: Gliscor and Landorus
        */
        case SPECIES_GLIGAR:
            return TYPE_BUG;

        //Rock/Poison
        /*Not included because of Tier Points: Nihilego and Glimmora
        */
        case SPECIES_GLIMMET:
            return TYPE_GROUND; //Earth Power

        //Rock/Grass
        case SPECIES_LILEEP: case SPECIES_CRADILY:
            return TYPE_POISON; //Sludge Bomb
        case SPECIES_OGERPON_CORNERSTONE:
            return TYPE_ROCK; //Added out of necessity but not applicable for Restricted Mode

        //Rock/Psychic
        /*Not included because of Tier Points: Iron Boulder
        */
        case SPECIES_LUNATONE:
            return TYPE_FAIRY; //Moonblast
        case SPECIES_SOLROCK:
            return TYPE_FIRE; //Flare Blitz

        //Rock/Ice
        case SPECIES_AMAURA: case SPECIES_AURORUS:
            return TYPE_ELECTRIC; //Thunderbolt
        case SPECIES_AVALUGG_HISUI:
            return TYPE_ROCK;


        //Bug/Psychic
        case SPECIES_DOTTLER: case SPECIES_ORBEETLE:
            return TYPE_NORMAL; //Ghost immunity
        case SPECIES_RABSCA:
            return TYPE_FIRE;

        //Ghost/Flying
        case SPECIES_DRIFLOON: case SPECIES_DRIFBLIM:
            return TYPE_DRAGON; //Type Distribution purposes
        case SPECIES_ORICORIO_SENSU:
            return TYPE_FAIRY; //Same tera type for each Oricorio

        //ALl Steel/Flying mons exceed Tier Points

        //Fire/Ground
        case SPECIES_NUMEL: case SPECIES_CAMERUPT:
            return TYPE_WATER; //Just for type distributions

        //Water/Ghost
        /*Not included because of Tier Points: Basculegion
        */
        case SPECIES_FRILLISH: case SPECIES_JELLICENT:
            return TYPE_ICE; //Ice Beam

        //Water/Electric
        /*Not included because of Tier Points: Rotom-Wash
        */
        case SPECIES_CHINCHOU: case SPECIES_LANTURN:
            return TYPE_BUG; //Signal Beam

        //Grass/Ground
        /*Not included because of Tier Points: Torterra
        */
        case SPECIES_TOEDSCOOL: case SPECIES_TOEDSCRUEL:
            return TYPE_POISON;

        //Grass/Steel
        /*Not included because of Tier Points: Ferrothorn, Kartana
        */
        case SPECIES_FERROSEED:
            return TYPE_DARK;

        //Electric/Fighting
        /*Not included because of Tier Points: Pawmot, Iron Hands
        */
        case SPECIES_PAWMO:
            return TYPE_GROUND;

        //Electric/Grass
        case SPECIES_ROTOM_MOW:
            return TYPE_GHOST;
        case SPECIES_VOLTORB_HISUI: case SPECIES_ELECTRODE_HISUI:
            return TYPE_BUG; //Signal Beam

        //Ice/Ground
        case SPECIES_SWINUB: case SPECIES_PILOSWINE: case SPECIES_MAMOSWINE:
            return TYPE_FLYING; //Thick Fat inversion - Fire becomes resisted and Ice becomes neutral

        //Dragon/Fighting
        /*Not included because of Tier Points: Kommo-o
        */
        case SPECIES_HAKAMO_O:
            return TYPE_DARK;

        //All Dragon/Psychic mons are above Tier Points

        //Dark/Steel
        /*Not included because of Tier Points: Bisharp, Kingambit
        */
        case SPECIES_PAWNIARD:
            return TYPE_FIGHTING;

        //Dark/Psychic
        /*Not included because of Tier Points: Hoopa-Unbound
        */
        case SPECIES_INKAY: case SPECIES_MALAMAR:
            return TYPE_WATER; //Liquidation

        //Dark/Ice
        /*Not included because of Tier Points: Weavile and Chien-Pao
        */
        case SPECIES_SNEASEL:
            return TYPE_GHOST; //Shadow Claw

        //Dark/Fairy
        case SPECIES_IMPIDIMP: case SPECIES_MORGREM: case SPECIES_GRIMMSNARL:
            return TYPE_BUG;

        //Normal/Ground
        /*Not included because of Tier Points: Ursaluna
        */
        case SPECIES_DIGGERSBY:
            return TYPE_FIGHTING; //Superpower

        //Normal/Ghost
        /*Not included because of Tier Points: Zoroark-Hisui
        */
        case SPECIES_ZORUA_HISUI:
            return TYPE_GHOST;

        //Normal/Dragon
        /*Not included because of Tier Points: Cyclizar
        */
        case SPECIES_DRAMPA:
            return TYPE_FIRE; //Flamethrower

        //All Fighting/Ghost mons exceed Tier Points

        //Poison/Normal
        case SPECIES_SHROODLE: case SPECIES_GRAFAIAI:
            return TYPE_FLYING; //Acrobatics

        //Poison/Fairy
        /*Not included because of Tier Points: Fezandipiti
        */
        case SPECIES_WEEZING_GALAR:
            return TYPE_ROCK;

        //Ground/Electric
        /*Not included because of Tier Points: Sandy Shocks
        */
        case SPECIES_STUNFISK:
            return TYPE_STEEL;

        //Ground/Psychic
        case SPECIES_BALTOY: case SPECIES_CLAYDOL:
            return TYPE_ELECTRIC; //Levitate synergy

        //All Rock/Fighting mons exceed Tier Points

        //Rock/Dragon
        case SPECIES_TYRUNT: case SPECIES_TYRANTRUM:
            return TYPE_POISON; //Tera Poison Poison Fang Strong Jaw

        //Rock/Fairy
        /*Not included because of Tier Points: Diancie
        */
        case SPECIES_CARBINK:
            return TYPE_GHOST;

        //Bug/Ground
        case SPECIES_NINCADA:
            return TYPE_GHOST;
        case SPECIES_WORMADAM_SANDY:
            return TYPE_ROCK;

        //Bug/Fairy
        case SPECIES_CUTIEFLY: case SPECIES_RIBOMBEE:
            return TYPE_PSYCHIC; //Psychic move

        //All Ghost/Fairy mons exceed Tier Points

        //Steel/Poison
        case SPECIES_VAROOM: case SPECIES_REVAVROOM:
            return TYPE_GROUND; //High Horsepower

        //Normal/Fire
        case SPECIES_LITLEO: case SPECIES_PYROAR:
            return TYPE_FLYING; //Acrobatics for Moxie lines

        //Grass/Fire
        case SPECIES_SCOVILLAIN:
            return TYPE_DRAGON;
        case SPECIES_OGERPON_HEARTHFLAME:
            return TYPE_FIRE; //Added for necessity but not available for Restricted Mode

        //Grass/Ice
        case SPECIES_SNOVER: case SPECIES_ABOMASNOW:
            return TYPE_DRAGON; //Outrage

        //Electric/Normal
        case SPECIES_HELIOPTILE: case SPECIES_HELIOLISK:
            return TYPE_WATER; //Surf

        //Electric/Poison
        case SPECIES_TOXEL:
            return TYPE_STELLAR;
        case SPECIES_TOXTRICITY_AMPED: case SPECIES_TOXTRICITY_LOW_KEY:
            return TYPE_NORMAL; //Boomburst

        //Electric/Ice
        case SPECIES_ROTOM_FROST:
            return TYPE_GHOST;
        case SPECIES_ARCTOZOLT:
            return TYPE_ROCK; //Rock Slide and Meteor Beam

        //Electric/Fairy
        /*Not included because of Tier Points: Tapu Koko
        */
        case SPECIES_DEDENNE:
            return TYPE_GROUND;

        //Ice/Flying
        case SPECIES_ARTICUNO:
            return TYPE_ROCK; //Ancient Power and weakness Inversion
        case SPECIES_DELIBIRD:
            return TYPE_STELLAR; //Coverage machine

        //Ice/Bug
        case SPECIES_SNOM: case SPECIES_FROSMOTH:
            return TYPE_FLYING; //Air Slash

        //Ice/Steel
        case SPECIES_SANDSHREW_ALOLA: case SPECIES_SANDSLASH_ALOLA:
            return TYPE_FIGHTING;

        //Dark/Ghost
        case SPECIES_SABLEYE:
            return TYPE_STEEL; //Gyro Ball
        case SPECIES_SPIRITOMB:
            return TYPE_GHOST; //Power Boost

        //Normal/Water
        case SPECIES_BIBAREL:
            return TYPE_GROUND; //Dig

        //Ice/Fighting
        case SPECIES_CRABOMINABLE:
            return TYPE_WATER; //Crabhammer

        //All Ground/Fighting mons exceed tier points

        //All Rock/Dark mons exceed tier points

        //All Bug/Ghost mons exceed tier points

        //All Bug/Dark mons exceed tier points

        //All Fire/Steel mons exceed tier points

        //All Fire/Water mons exceed tier points

        //All Water/Steel mons exceed tier points

        //Electric/Ghost
        case SPECIES_ROTOM:
            return TYPE_ELECTRIC; //Power boost

        //Electric/Fire
        case SPECIES_ROTOM_HEAT:
            return TYPE_GHOST;

        //Electric/Psychic
        case SPECIES_RAICHU_ALOLA:
            return TYPE_NORMAL; //Fake Out and Extreme Speed

        //Electric/Dark
        case SPECIES_MORPEKO: case SPECIES_MORPEKO_HANGRY:
            return TYPE_STELLAR; //Boosting both moves

        //Ice/Ghost
        case SPECIES_FROSLASS:
            return TYPE_NORMAL;

        //All Ice/Fire mons exceed tier points

        //Ice/Fairy
        case SPECIES_NINETALES_ALOLA:
            return TYPE_POISON;

        //Dragon/Fairy mons are mega-only

        //All Fairy/Fighting mons exceed tier points
        default:
            return randomTeraType;
    }
}


enum Type GetTeraTypeFromPersonality(struct Pokemon *mon)
{
    return GetCustomTeraType(GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_PERSONALITY));
}

u32 CalcTierPointsAfterEvolution(u8 partyId, u16 newSpecies)
{
    u32 total = 0;
    struct Pokemon tempMon;
    for (u8 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++) {
        if (i == partyId) {
            // Create temporary mon with new species to calculate points
            tempMon = gParties[B_TRAINER_PLAYER][i];
            SetMonData(&tempMon, MON_DATA_SPECIES, &newSpecies);
            total += GetMonTierPoints(&tempMon);
        } else {
            total += GetMonTierPoints(&gParties[B_TRAINER_PLAYER][i]);
        }
    }
    return total;
}

u32 CalcTierPointsAfterAbilityChange(u8 partyId, u8 newAbilityNum)
{
    u32 total = 0;
    struct Pokemon tempMon;
    for (u8 i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++) {
        if (i == partyId) {
            tempMon = gParties[B_TRAINER_PLAYER][i];
            SetMonData(&tempMon, MON_DATA_ABILITY_NUM, &newAbilityNum);
            total += GetMonTierPoints(&tempMon);
        } else {
            total += GetMonTierPoints(&gParties[B_TRAINER_PLAYER][i]);
        }
    }
    return total;
}

static u8 GetSpeciesAbilityTierPoints(u16 species, u32 ability);

u8 GetMonTierPoints(struct Pokemon *mon){
    u16 species;
    u8 abilityNum;

    if (mon == NULL){
        return 3; //Default
    }
    //Treating eggs as 0 until they hatch
    if (GetMonData(mon, MON_DATA_IS_EGG)){
        return 0;
    }
    species = GetMonData(mon, MON_DATA_SPECIES, NULL);
    abilityNum = GetMonData(mon, MON_DATA_ABILITY_NUM, NULL);
    return GetSpeciesAbilityTierPoints(species, GetAbilityBySpecies(species, abilityNum));
}

// Gameplay checks individual flags even when badges were obtained out of order.
#define TIER_BADGES_CURRENT (NUM_BADGES + 1)

static bool32 HasTierBadge(u32 badgeCount, u16 flag)
{
    if (badgeCount == TIER_BADGES_CURRENT)
        return FlagGet(flag);
    return badgeCount >= flag - FLAG_BADGE01_GET + 1u;
}

static u8 GetSpeciesAbilityTierPoints(u16 species, u32 ability)
{
    return GetTierPointsAtBadgeCount(species, ability, TIER_BADGES_CURRENT);
}

u8 GetTierPointsAtBadgeCount(u16 species, u32 ability, u32 badgeCount)
{
    //Start with default point value
    u8 defaultPointValue = 3;
    //species simplification
    if (species >= SPECIES_SAWSBUCK_SUMMER && species <= SPECIES_SAWSBUCK_WINTER){
        species = SPECIES_SAWSBUCK;
    }
    else if (species >= SPECIES_SCATTERBUG_POLAR && species <= SPECIES_SCATTERBUG_POKEBALL){
        species = SPECIES_SCATTERBUG;
    }
    else if (species >= SPECIES_SPEWPA_POLAR && species <= SPECIES_SPEWPA_POKEBALL){
        species = SPECIES_SPEWPA;
    }
    else if (species >= SPECIES_VIVILLON_POLAR && species <= SPECIES_VIVILLON_POKEBALL){
        species = SPECIES_VIVILLON;
    }else if  (species >= SPECIES_MINIOR_ORANGE && species <= SPECIES_MINIOR_CORE_VIOLET){
        species = SPECIES_MINIOR;
    }else if (species >= SPECIES_SILVALLY_FIGHTING && species <= SPECIES_SILVALLY_FAIRY){
        species = SPECIES_SILVALLY;
    }else if (species >= SPECIES_ALCREMIE_STRAWBERRY_RUBY_CREAM && species <= SPECIES_ALCREMIE_STRAWBERRY_RAINBOW_SWIRL){
        species = SPECIES_ALCREMIE;
    }
    else if (species >= SPECIES_ALCREMIE_BERRY_VANILLA_CREAM && species <= SPECIES_ALCREMIE_RIBBON_RAINBOW_SWIRL){
        species = SPECIES_ALCREMIE;
    }else if (species >= SPECIES_SQUAWKABILLY_GREEN && species <= SPECIES_SQUAWKABILLY_WHITE){
        species = SPECIES_SQUAWKABILLY;
    }else if (species >= SPECIES_PUMPKABOO_SMALL && species <= SPECIES_PUMPKABOO_SUPER){
        species = SPECIES_PUMPKABOO;
    }else if (species >= SPECIES_GOURGEIST_SMALL && species <= SPECIES_GOURGEIST_SUPER){
        species = SPECIES_GOURGEIST;
    }else if (species >= SPECIES_FLABEBE_YELLOW && species <= SPECIES_FLABEBE_WHITE){
        species = SPECIES_FLABEBE;
    }
    else if (species >= SPECIES_FLOETTE_YELLOW && species <= SPECIES_FLOETTE_WHITE){
        species = SPECIES_FLOETTE;
    }else if (species >= SPECIES_FLORGES_YELLOW && species <= SPECIES_FLORGES_WHITE){
        species = SPECIES_FLORGES;
    }


    switch(species){
        case SPECIES_TORCHIC:
            if (ability == ABILITY_SPEED_BOOST)
            {
                if (HasTierBadge(badgeCount, FLAG_BADGE07_GET))
                    return 1;
                if (HasTierBadge(badgeCount, FLAG_BADGE04_GET))
                    return 2;
                if (HasTierBadge(badgeCount, FLAG_BADGE03_GET))
                    return 3;
                if (HasTierBadge(badgeCount, FLAG_BADGE02_GET))
                    return 4;
                return 5;
            }
            if (HasTierBadge(badgeCount, FLAG_BADGE04_GET))
                return 1;
            if (HasTierBadge(badgeCount, FLAG_BADGE03_GET))
                return 2;
            return 3;

        case SPECIES_BLAZIKEN:
            return ability == ABILITY_SPEED_BOOST ? 5 : 4;
        case SPECIES_GIGALITH:
            return ability == ABILITY_SAND_STREAM ? 5 : 4;

        //Special Ability Logic: Drizzle
        case SPECIES_POLITOED:
            if (ability == ABILITY_DRIZZLE){
                return 6;
            }else{
                return 3;
            }
        case SPECIES_PELIPPER:
            if (ability == ABILITY_DRIZZLE){
                return 6;
            }else{
                if (HasTierBadge(badgeCount, FLAG_BADGE05_GET)){
                return 2;
                }else{
                return 3;
                }
            }

        //Special Ability Logic: Drought
        case SPECIES_VULPIX:
            if (ability == ABILITY_DROUGHT){
                if (HasTierBadge(badgeCount, FLAG_BADGE08_GET)){
                    return 5;
                }else{
                    return 6;
                }

            }else{
                if (HasTierBadge(badgeCount, FLAG_BADGE04_GET)){
                    return 1;
                }else if (HasTierBadge(badgeCount, FLAG_BADGE03_GET)){
                    return 2;
                }else{
                    return 3;
                }
            }
        case SPECIES_NINETALES:
            if (ability == ABILITY_DROUGHT){
                return 6;
            }else{
                return 3;
            }


        //Special Ability Logic: Toxic Debris
        case SPECIES_GLIMMORA:
            return ability == ABILITY_TOXIC_DEBRIS ? 6 : 3;
        case SPECIES_GLIMMET:
            if (ability == ABILITY_TOXIC_DEBRIS)
                return 5;
            if (HasTierBadge(badgeCount, FLAG_BADGE06_GET))
                return 1;
            if (HasTierBadge(badgeCount, FLAG_BADGE03_GET))
                return 2;
            return 3;

        // Darmanitan's Tier Points depends on its baseline ability
        case SPECIES_DARMANITAN_GALAR:
        case SPECIES_DARMANITAN_GALAR_ZEN:
            return ability == ABILITY_GORILLA_TACTICS ? 6 : 5;
        case SPECIES_DARMANITAN:
        case SPECIES_DARMANITAN_ZEN:
            return ability == ABILITY_ZEN_MODE ? 3 : 5;

        //6 Points Kanto
        case SPECIES_SLOWBRO_MEGA: case SPECIES_KANGASKHAN_MEGA:
        case SPECIES_CHARIZARD_MEGA_Y: //Inaccessible in Restricted Mode
        case SPECIES_CHANSEY:

        //6 Points Johto
        case SPECIES_BLISSEY:

        //6 Points Hoenn
        case SPECIES_SHEDINJA: case SPECIES_SALAMENCE_MEGA: case SPECIES_METAGROSS_MEGA:

        //6 Points Sinnoh
        case SPECIES_LUCARIO_MEGA: case SPECIES_DARKRAI:

        //6 Points Kalos / Regionals
        case SPECIES_AEGISLASH: case SPECIES_GOODRA_HISUI:

        //6 Points Alola
        case SPECIES_MARSHADOW: case SPECIES_MAGEARNA: case SPECIES_MELMETAL:
        case SPECIES_PHEROMOSA: case SPECIES_KARTANA: case SPECIES_BLACEPHALON:

        //6 Points Galar
        case SPECIES_DRAGAPULT: case SPECIES_URSHIFU_SINGLE_STRIKE: case SPECIES_URSHIFU_RAPID_STRIKE:

        //6 Points Paldea
        case SPECIES_PALAFIN: case SPECIES_ARCHALUDON: case SPECIES_ANNIHILAPE:
        case SPECIES_IRON_HANDS: case SPECIES_FLUTTER_MANE: case SPECIES_IRON_BUNDLE:
        case SPECIES_CHI_YU: case SPECIES_CHIEN_PAO:

        //6 Points Past Paradox
        case SPECIES_GOUGING_FIRE: case SPECIES_RAGING_BOLT: case SPECIES_WALKING_WAKE: case SPECIES_GREAT_TUSK: case SPECIES_ROARING_MOON:

        //6 Points Future Paradox
        case SPECIES_IRON_VALIANT:
            return 6;

        //5 Points Kanto / Regionals
        case SPECIES_ARCANINE_HISUI: case SPECIES_SLOWBRO: case SPECIES_SNORLAX: case SPECIES_ZAPDOS: case SPECIES_DRAGONITE:

        //5 Points Kanto Megas
        case SPECIES_VENUSAUR_MEGA: case SPECIES_CHARIZARD_MEGA_X: case SPECIES_BEEDRILL_MEGA: case SPECIES_PINSIR_MEGA:
        case SPECIES_GYARADOS_MEGA: case SPECIES_AERODACTYL_MEGA:
        case SPECIES_ALAKAZAM_MEGA: case SPECIES_GENGAR_MEGA: //Potentially move these two to 4 points; under review

        //5 Points Johto / Regionals
        case SPECIES_TYPHLOSION_HISUI: case SPECIES_CROBAT: case SPECIES_SLOWKING: case SPECIES_SLOWKING_GALAR:
        case SPECIES_SCIZOR: case SPECIES_STEELIX: case SPECIES_SKARMORY: case SPECIES_TYRANITAR:

        //5 Points Johto Megas
        case SPECIES_STEELIX_MEGA: case SPECIES_SCIZOR_MEGA: case SPECIES_HOUNDOOM_MEGA: case SPECIES_TYRANITAR_MEGA:

        //5 Points Hoenn
        case SPECIES_MILOTIC: case SPECIES_SALAMENCE: case SPECIES_LATIAS: case SPECIES_LATIOS:

        //5 Points Hoenn Megas
        case SPECIES_SCEPTILE_MEGA: case SPECIES_SWAMPERT_MEGA: case SPECIES_BLAZIKEN_MEGA:
        case SPECIES_LATIAS_MEGA: case SPECIES_LATIOS_MEGA: case SPECIES_MEDICHAM_MEGA: case SPECIES_AGGRON_MEGA: case SPECIES_MAWILE_MEGA:
        case SPECIES_SHARPEDO_MEGA: case SPECIES_SABLEYE_MEGA: case SPECIES_GARDEVOIR_MEGA:

        //5 Points Sinnoh
        case SPECIES_INFERNAPE: case SPECIES_GARCHOMP: case SPECIES_TANGROWTH: case SPECIES_TOGEKISS: case SPECIES_AZELF: case SPECIES_HEATRAN:
        case SPECIES_MANAPHY: case SPECIES_SHAYMIN_SKY:

        //5 Points Sinnoh Megas
        case SPECIES_GARCHOMP_MEGA: case SPECIES_LOPUNNY_MEGA: case SPECIES_GALLADE_MEGA:

        //5 Points Unova / Regionals
        case SPECIES_EXCADRILL: case SPECIES_AMOONGUSS: case SPECIES_ALOMOMOLA:
        case SPECIES_FERROTHORN: case SPECIES_VOLCARONA:
        case SPECIES_TERRAKION: case SPECIES_TORNADUS_THERIAN: case SPECIES_LANDORUS_INCARNATE: case SPECIES_LANDORUS_THERIAN: case SPECIES_GENESECT:

        //5 Points Kalos / Regionals
        case SPECIES_GRENINJA: case SPECIES_HAWLUCHA:
        case SPECIES_FLORGES: case SPECIES_FLORGES_BLUE: case SPECIES_FLORGES_ORANGE: case SPECIES_FLORGES_WHITE: case SPECIES_FLORGES_YELLOW:
        case SPECIES_ZYGARDE:

        //5 Points Kalos Megas
        case SPECIES_DIANCIE_MEGA:

        //5 Points Alola
        case SPECIES_PRIMARINA: case SPECIES_TOXAPEX: case SPECIES_GOLISOPOD: case SPECIES_MIMIKYU:
        case SPECIES_TAPU_KOKO: case SPECIES_TAPU_FINI: case SPECIES_TAPU_LELE: case SPECIES_NIHILEGO:
        case SPECIES_BUZZWOLE: case SPECIES_CELESTEELA: case SPECIES_ZERAORA: case SPECIES_NAGANADEL:

        //5 Points Galar
        case SPECIES_RILLABOOM: case SPECIES_CINDERACE: case SPECIES_CORVIKNIGHT: case SPECIES_OBSTAGOON: case SPECIES_DRACOVISH:

        //5 Points Hisui
        case SPECIES_URSALUNA: case SPECIES_BASCULEGION_M: case SPECIES_BASCULEGION_F: case SPECIES_SNEASLER: case SPECIES_ENAMORUS:

        //5 Points Paldea
        case SPECIES_MEOWSCARADA: case SPECIES_SKELEDIRGE: case SPECIES_GARGANACL: case SPECIES_DONDOZO: case SPECIES_GHOLDENGO: case SPECIES_KINGAMBIT:
        case SPECIES_IRON_MOTH: case SPECIES_BAXCALIBUR: case SPECIES_TING_LU:
        case SPECIES_URSALUNA_BLOODMOON: case SPECIES_IRON_BOULDER: case SPECIES_IRON_CROWN: case SPECIES_PECHARUNT:
        case SPECIES_HYDRAPPLE: case SPECIES_DIPPLIN: case SPECIES_OGERPON: case SPECIES_OGERPON_CORNERSTONE: case SPECIES_OGERPON_HEARTHFLAME: case SPECIES_OGERPON_WELLSPRING:
            return 5;

        //4 Points Kanto/Regionals
        case SPECIES_VENUSAUR: case SPECIES_CHARIZARD: case SPECIES_ARCANINE: case SPECIES_SLOWBRO_GALAR: case SPECIES_CLEFABLE:
        case SPECIES_ALAKAZAM: case SPECIES_MAROWAK: case SPECIES_MAROWAK_ALOLA:
        case SPECIES_MUK_ALOLA: case SPECIES_GENGAR: case SPECIES_TAUROS: case SPECIES_TAUROS_PALDEA_AQUA: case SPECIES_TAUROS_PALDEA_BLAZE:
        case SPECIES_TAUROS_PALDEA_COMBAT: case SPECIES_SCYTHER: case SPECIES_GYARADOS: case SPECIES_LAPRAS: case SPECIES_VAPOREON:
        case SPECIES_AERODACTYL: case SPECIES_ARTICUNO_GALAR: case SPECIES_ZAPDOS_GALAR:
        case SPECIES_MOLTRES_GALAR: case SPECIES_MOLTRES: case SPECIES_STARMIE: case SPECIES_MEW: case SPECIES_CLOYSTER:
        //4 Points Kanto Eviolite
        case SPECIES_PRIMEAPE: case SPECIES_MAGNETON: case SPECIES_RHYDON:

        //4 Points Kanto Megas
        case SPECIES_BLASTOISE_MEGA: case SPECIES_PIDGEOT_MEGA:

        //4 Points Johto
        case SPECIES_TYPHLOSION: case SPECIES_AZUMARILL: case SPECIES_JUMPLUFF: case SPECIES_FORRETRESS: case SPECIES_ESPEON: case SPECIES_UMBREON: case SPECIES_HERACROSS: case SPECIES_KINGDRA:
        case SPECIES_URSARING: case SPECIES_PORYGON2: case SPECIES_RAIKOU: case SPECIES_ENTEI: case SPECIES_SUICUNE: case SPECIES_CELEBI:

        //4 Points Johto Megas
        case SPECIES_AMPHAROS_MEGA: case SPECIES_HERACROSS_MEGA:

        //4 Points Hoenn
        case SPECIES_SWAMPERT: case SPECIES_SWELLOW: case SPECIES_GARDEVOIR: case SPECIES_SLAKING:
        case SPECIES_ZANGOOSE: case SPECIES_METAGROSS: case SPECIES_REGISTEEL: case SPECIES_JIRACHI:
        case SPECIES_MEDICHAM:

        //4 Points Hoenn Megas
        case SPECIES_GLALIE_MEGA: case SPECIES_BANETTE_MEGA: case SPECIES_ABSOL_MEGA: case SPECIES_MANECTRIC_MEGA: case SPECIES_CAMERUPT_MEGA: case SPECIES_ALTARIA_MEGA:

        //4 Points Sinnoh
        case SPECIES_TORTERRA: case SPECIES_EMPOLEON: case SPECIES_STARAPTOR: case SPECIES_ROSERADE: case SPECIES_BRONZONG: case SPECIES_LUCARIO: case SPECIES_HIPPOWDON:
        case SPECIES_DRAPION: case SPECIES_WEAVILE: case SPECIES_MAGNEZONE: case SPECIES_RHYPERIOR: case SPECIES_GLISCOR: case SPECIES_MAMOSWINE: case SPECIES_GALLADE:
        case SPECIES_AMBIPOM: case SPECIES_FLOATZEL: case SPECIES_PORYGON_Z: case SPECIES_ROTOM_WASH: case SPECIES_CRESSELIA: case SPECIES_SHAYMIN:
        case SPECIES_MISMAGIUS:

        //4 Points Sinnoh Megas
        case SPECIES_ABOMASNOW_MEGA:

        //4 Points Unova/Regionals
        case SPECIES_VICTINI: case SPECIES_SAMUROTT: case SPECIES_SAMUROTT_HISUI: case SPECIES_CONKELDURR: case SPECIES_SAWK:
        case SPECIES_WHIMSICOTT: case SPECIES_LILLIGANT_HISUI: case SPECIES_KROOKODILE:
        case SPECIES_ZOROARK: case SPECIES_ZOROARK_HISUI: case SPECIES_REUNICLUS: case SPECIES_ARCHEOPS: case SPECIES_ESCAVALIER:
        case SPECIES_CHANDELURE: case SPECIES_HAXORUS: case SPECIES_MIENSHAO: case SPECIES_MANDIBUZZ: case SPECIES_DURANT: case SPECIES_HYDREIGON: case SPECIES_COBALION:
        case SPECIES_CINCCINO: case SPECIES_TORNADUS: case SPECIES_KELDEO: case SPECIES_MELOETTA: case SPECIES_MELOETTA_PIROUETTE:
        case SPECIES_BISHARP: //Eviolite basis

        //4 Points Unova Megas
        case SPECIES_AUDINO_MEGA:

        //4 Points Kalos
        case SPECIES_CHESNAUGHT: case SPECIES_DELPHOX: case SPECIES_DIGGERSBY: case SPECIES_TALONFLAME: case SPECIES_SYLVEON: case SPECIES_GOODRA: case SPECIES_KLEFKI:
        case SPECIES_AVALUGG: case SPECIES_AVALUGG_HISUI: case SPECIES_NOIVERN: case SPECIES_DIANCIE: case SPECIES_HOOPA: case SPECIES_VOLCANION:
        //4 Points Kalos/Regionals Eviolite Mons
        case SPECIES_SLIGGOO_HISUI:

        //4 Points Alola
        case SPECIES_INCINEROAR: case SPECIES_MUDSDALE: case SPECIES_ARAQUANID: case SPECIES_SALAZZLE: case SPECIES_TOGEDEMARU: case SPECIES_TAPU_BULU: case SPECIES_KOMMO_O:
        case SPECIES_XURKITREE: case SPECIES_STAKATAKA: case SPECIES_NECROZMA: case SPECIES_SILVALLY:

        //4 Points Galar
        case SPECIES_POLTEAGEIST_PHONY: case SPECIES_POLTEAGEIST_ANTIQUE:
        case SPECIES_INTELEON: case SPECIES_ELDEGOSS: case SPECIES_DREDNAW: case SPECIES_BARRASKEWDA: case SPECIES_COALOSSAL: case SPECIES_HATTERENE: case SPECIES_GRIMMSNARL:
        case SPECIES_PERRSERKER: case SPECIES_EISCUE: case SPECIES_INDEEDEE_F: case SPECIES_INDEEDEE_M: case SPECIES_FALINKS:
        case SPECIES_DRACOZOLT: case SPECIES_GLASTRIER: case SPECIES_ZARUDE: case SPECIES_REGIELEKI: case SPECIES_REGIDRAGO:

        //4 Points Hisui
        case SPECIES_KLEAVOR: case SPECIES_ENAMORUS_THERIAN:

        //4 Points Paldea
        case SPECIES_QUAQUAVAL: case SPECIES_BELLIBOLT: case SPECIES_LOKIX: case SPECIES_PAWMOT: case SPECIES_MAUSHOLD_THREE: case SPECIES_MAUSHOLD_FOUR: case SPECIES_DACHSBUN:
        case SPECIES_ARBOLIVA: case SPECIES_TINKATON: case SPECIES_ARMAROUGE: case SPECIES_CERULEDGE: case SPECIES_CYCLIZAR: case SPECIES_ORTHWORM: case SPECIES_FLAMIGO:
        case SPECIES_FARIGIRAF: case SPECIES_CLODSIRE: case SPECIES_WO_CHIEN: case SPECIES_BRUTE_BONNET: case SPECIES_SCREAM_TAIL: case SPECIES_SANDY_SHOCKS: case SPECIES_IRON_TREADS:
        case SPECIES_IRON_JUGULIS: case SPECIES_IRON_THORNS: case SPECIES_SLITHER_WING: case SPECIES_TERAPAGOS: case SPECIES_IRON_LEAVES:
        case SPECIES_FEZANDIPITI: case SPECIES_MUNKIDORI: case SPECIES_OKIDOGI:
            return 4;

        //3 Points Kanto/Regionals
        case SPECIES_BLASTOISE: case SPECIES_RATICATE: case SPECIES_RAICHU: case SPECIES_RAICHU_ALOLA: case SPECIES_SANDSLASH: case SPECIES_NIDOQUEEN:
        case SPECIES_NINETALES_ALOLA: case SPECIES_VILEPLUME: case SPECIES_PERSIAN_ALOLA: case SPECIES_DUGTRIO: case SPECIES_POLIWRATH: case SPECIES_MACHAMP:
        case SPECIES_TENTACRUEL: case SPECIES_GOLEM: case SPECIES_GOLEM_ALOLA: case SPECIES_MUK: case SPECIES_ELECTRODE_HISUI: case SPECIES_KINGLER:
        case SPECIES_DODRIO: case SPECIES_EXEGGUTOR: case SPECIES_EXEGGUTOR_ALOLA: case SPECIES_HITMONLEE: case SPECIES_HITMONCHAN:
        case SPECIES_WEEZING: case SPECIES_WEEZING_GALAR: case SPECIES_KANGASKHAN: case SPECIES_JYNX: case SPECIES_PINSIR: case SPECIES_MR_MIME: case SPECIES_MR_MIME_GALAR:
        case SPECIES_JOLTEON: case SPECIES_ARTICUNO: case SPECIES_RAPIDASH: case SPECIES_RAPIDASH_GALAR: case SPECIES_WIGGLYTUFF:

        //3 Points Kanto Eviolite
        case SPECIES_DRAGONAIR: case SPECIES_GOLBAT: case SPECIES_GRAVELER: case SPECIES_GRAVELER_ALOLA: case SPECIES_MACHOKE:
        case SPECIES_TANGELA: case SPECIES_ELECTABUZZ: case SPECIES_MAGMAR:
            return 3;

        //3 Points Johto/Regionals
        case SPECIES_MEGANIUM: case SPECIES_LANTURN: case SPECIES_FERALIGATR: case SPECIES_AMPHAROS: case SPECIES_BELLOSSOM: case SPECIES_SUDOWOODO:
        case SPECIES_WOBBUFFET: case SPECIES_SHUCKLE: case SPECIES_MANTINE: case SPECIES_HOUNDOOM: case SPECIES_DONPHAN:
        case SPECIES_SMEARGLE: case SPECIES_HITMONTOP: case SPECIES_MILTANK:
        //3 Points Johto/Regionals Eviolite
        case SPECIES_GLIGAR: case SPECIES_PUPITAR: case SPECIES_SNEASEL: case SPECIES_SNEASEL_HISUI:
        case SPECIES_QWILFISH_HISUI: case SPECIES_TOGETIC: case SPECIES_SKIPLOOM: case SPECIES_CORSOLA_GALAR: case SPECIES_GIRAFARIG:
            return 3;

        //3 Points Hoenn/Regionals
        case SPECIES_SCEPTILE: case SPECIES_LUDICOLO: case SPECIES_BRELOOM: case SPECIES_HARIYAMA: case SPECIES_NINJASK:
        case SPECIES_MANECTRIC: case SPECIES_TORKOAL: case SPECIES_GRUMPIG: case SPECIES_FLYGON:
        case SPECIES_CRAWDAUNT: case SPECIES_KECLEON: case SPECIES_WALREIN: case SPECIES_GOREBYSS:
        case SPECIES_RELICANTH: case SPECIES_REGICE: case SPECIES_REGIROCK: case SPECIES_DEOXYS_DEFENSE:
        //3 Points Hoenn/Regionals Eviolite
        case SPECIES_METANG: case SPECIES_SHELGON: case SPECIES_LAIRON: case SPECIES_VIGOROTH: case SPECIES_DUSCLOPS:
            return 3;

        //3 Points Sinnoh/Regionals
        case SPECIES_LUXRAY: case SPECIES_BASTIODON: case SPECIES_GASTRODON: case SPECIES_GASTRODON_EAST:
        case SPECIES_DRIFBLIM: case SPECIES_TOXICROAK: case SPECIES_LICKILICKY: case SPECIES_ELECTIVIRE: case SPECIES_MAGMORTAR:
        case SPECIES_DUSKNOIR: case SPECIES_PROBOPASS: case SPECIES_FROSLASS: case SPECIES_ROTOM_HEAT: case SPECIES_ROTOM_FAN:
        case SPECIES_ROTOM_MOW:  case SPECIES_ROTOM: case SPECIES_MESPRIT: case SPECIES_UXIE: case SPECIES_REGIGIGAS:
        case SPECIES_WORMADAM_TRASH: case SPECIES_SPIRITOMB:

        //3 Points Sinnoh Eviolite
        case SPECIES_MUNCHLAX: case SPECIES_GABITE:
            return 3;

        //3 Points Unova/Regionals
        case SPECIES_SERPERIOR: case SPECIES_EMBOAR: case SPECIES_STOUTLAND: case SPECIES_MUSHARNA: case SPECIES_UNFEZANT:
        case SPECIES_ZEBSTRIKA: case SPECIES_SEISMITOAD: case SPECIES_THROH: case SPECIES_LILLIGANT: case SPECIES_SIGILYPH:
        case SPECIES_COFAGRIGUS: case SPECIES_CARRACOSTA: case SPECIES_SAWSBUCK: case SPECIES_JELLICENT: case SPECIES_GOTHITELLE:
        case SPECIES_GALVANTULA: case SPECIES_KLINKLANG: case SPECIES_ACCELGOR: case SPECIES_STUNFISK: case SPECIES_STUNFISK_GALAR:
        case SPECIES_GOLURK: case SPECIES_BRAVIARY: case SPECIES_BRAVIARY_HISUI: case SPECIES_VIRIZION:
        //3 Points Unova Eviolite
        case SPECIES_ZWEILOUS: case SPECIES_FOONGUS: case SPECIES_FERROSEED: case SPECIES_VULLABY:
        case SPECIES_BOLDORE: case SPECIES_GURDURR: case SPECIES_COTTONEE:
            return 3;

        //3 Points Kalos/Regionals
        case SPECIES_VIVILLON: case SPECIES_PYROAR: case SPECIES_GOGOAT: case SPECIES_PANGORO: case SPECIES_FURFROU:
        case SPECIES_MEOWSTIC: case SPECIES_MEOWSTIC_F: case SPECIES_AURORUS: case SPECIES_TYRANTRUM:
        case SPECIES_SLURPUFF: case SPECIES_BARBARACLE: case SPECIES_DRAGALGE: case SPECIES_HELIOLISK: case SPECIES_CARBINK:
        case SPECIES_TREVENANT: case SPECIES_ZYGARDE_10:

        //3 Points Kalos Eviolite Mons
        case SPECIES_DOUBLADE: case SPECIES_SLIGGOO: case SPECIES_FLOETTE:
            return 3;

        //3 Points Alola
        case SPECIES_DECIDUEYE_HISUI: case SPECIES_DECIDUEYE: case SPECIES_VIKAVOLT:
        case SPECIES_ORICORIO_POM_POM: case SPECIES_ORICORIO_BAILE: case SPECIES_ORICORIO_PAU: case SPECIES_ORICORIO_SENSU:
        case SPECIES_RIBOMBEE: case SPECIES_LYCANROC_DUSK: case SPECIES_LYCANROC_MIDDAY:
        case SPECIES_WISHIWASHI: case SPECIES_WISHIWASHI_SCHOOL: case SPECIES_SHIINOTIC: case SPECIES_BEWEAR:
        case SPECIES_TSAREENA: case SPECIES_COMFEY: case SPECIES_PASSIMIAN: case SPECIES_PALOSSAND: case SPECIES_PYUKUMUKU:
        case SPECIES_MINIOR: case SPECIES_KOMALA: case SPECIES_TURTONATOR: case SPECIES_DRAMPA:
        case SPECIES_BRUXISH: case SPECIES_GUZZLORD:
        //4 Points Alola Eviolite Mons
        case SPECIES_HAKAMO_O: case SPECIES_MAREANIE: case SPECIES_WIMPOD: case SPECIES_TYPE_NULL:
            return 3;
        //3 Points Galar
        case SPECIES_GREEDENT: case SPECIES_ORBEETLE: case SPECIES_DUBWOOL: case SPECIES_BOLTUND:
        case SPECIES_APPLETUN: case SPECIES_SANDACONDA: case SPECIES_GRAPPLOCT: case SPECIES_CENTISKORCH:
        case SPECIES_CURSOLA: case SPECIES_TOXTRICITY_AMPED: case SPECIES_TOXTRICITY_LOW_KEY: case SPECIES_SIRFETCHD:
        case SPECIES_RUNERIGUS: case SPECIES_COPPERAJAH: case SPECIES_ALCREMIE: case SPECIES_FROSMOTH:
        case SPECIES_STONJOURNER: case SPECIES_MORPEKO: case SPECIES_ARCTOVISH: case SPECIES_ARCTOZOLT: case SPECIES_CALYREX:
        case SPECIES_MR_RIME:
        //3 Points Galar Eviolite
        case SPECIES_DURALUDON: case SPECIES_DRAKLOAK: case SPECIES_GOSSIFLEUR: case SPECIES_LINOONE_GALAR:
            return 3;

        //3 Points Hisui
        case SPECIES_OVERQWIL:
            return 3;

        //3 Points Paldea
        case SPECIES_OINKOLOGNE_F: case SPECIES_OINKOLOGNE_M: case SPECIES_TOEDSCRUEL: case SPECIES_SQUAWKABILLY: case SPECIES_MABOSSTIFF: case SPECIES_KILOWATTREL: case SPECIES_BOMBIRDIER:
        case SPECIES_REVAVROOM: case SPECIES_HOUNDSTONE: case SPECIES_TATSUGIRI: case SPECIES_TATSUGIRI_DROOPY: case SPECIES_TATSUGIRI_STRETCHY:
        case SPECIES_VELUZA: case SPECIES_DUDUNSPARCE_THREE_SEGMENT: case SPECIES_DUDUNSPARCE_TWO_SEGMENT: case SPECIES_CETITAN:
        case SPECIES_SINISTCHA_MASTERPIECE: case SPECIES_SINISTCHA_UNREMARKABLE: case SPECIES_BRAMBLEGHAST:

        //3 Points Paldea Eviolite Mons
        case SPECIES_ARCTIBAX: case SPECIES_TINKATUFF: case SPECIES_NACLSTACK:
            return 3;

        //Terminal 3 points after 8 badges; starting 4 points
        case SPECIES_YANMEGA: case SPECIES_CRUSTLE: case SPECIES_ARMALDO: case SPECIES_SHARPEDO: case SPECIES_ESPATHRA:
        case SPECIES_KABUTOPS: case SPECIES_OMASTAR: case SPECIES_SCOLIPEDE: case SPECIES_NIDOKING:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE08_GET)){
                return 3;
            }else{
                return 4;
            }
        }

        //Terminal 3 points after 7 badges; starting 4 points
        case SPECIES_AGGRON: case SPECIES_KLAWF: case SPECIES_DUGTRIO_ALOLA:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE07_GET)){
                return 3;
            }else{
                return 4;
            }
        }

        //Terminal 3 Points after 5 badges; Starting 4 points
        case SPECIES_IVYSAUR:
        case SPECIES_MARSHTOMP: case SPECIES_COMBUSKEN:
        case SPECIES_GROTLE: case SPECIES_MONFERNO:
        case SPECIES_FROGADIER:
        case SPECIES_RABOOT: case SPECIES_THWACKEY:
        case SPECIES_FLORAGATO:
        case SPECIES_KADABRA: case SPECIES_HAUNTER: case SPECIES_DUOSION:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE05_GET)){
                return 3;
            }else{
                return 4;
            }
        }

        //Terminal 3 Points after 4 Badges; Starting 4 Points
        case SPECIES_AROMATISSE:
            if (HasTierBadge(badgeCount, FLAG_BADGE04_GET))
                return 3;
            return 4;

        //Terminal 2 Points after 4 Badges; starting 4 Points
        case SPECIES_BUTTERFREE:
        case SPECIES_DUSTOX:
        case SPECIES_TRUMBEAK: case SPECIES_STARAVIA:
        case SPECIES_LOMBRE: case SPECIES_NUZLEAF:
        case SPECIES_FLAAFFY: case SPECIES_LUXIO:
            {
                if (HasTierBadge(badgeCount, FLAG_BADGE04_GET)){
                    return 2;
                }else if (HasTierBadge(badgeCount, FLAG_BADGE02_GET)){
                    return 3;
                }else{
                    return 4;
                }
            }


        //Terminal 2 Points after 5 Badges; starting 4 Points
        case SPECIES_QUILAVA:
            {
                if (HasTierBadge(badgeCount, FLAG_BADGE05_GET)){
                    return 2;
                }else if (HasTierBadge(badgeCount, FLAG_BADGE02_GET)){
                    return 3;
                }else{
                    return 4;
                }
            }
        //Terminal 2 Points after 6 Badges; starting 3 Points
        case SPECIES_CLAYDOL:
        case SPECIES_EELEKTROSS:
        case SPECIES_CRYOGONAL:
        case SPECIES_DHELMISE:
        case SPECIES_VIBRAVA:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE06_GET)){
                return 2;
            }else{
                return 3;
            }
        }
        //Terminal 2 Points after 5 Badges; starting 3 Points
        case SPECIES_SWALOT: case SPECIES_CAMERUPT: case SPECIES_ALTARIA: case SPECIES_RAMPARDOS:
        case SPECIES_ABOMASNOW: case SPECIES_LEAFEON:
        case SPECIES_ROTOM_FROST: case SPECIES_SCRAFTY: case SPECIES_GARBODOR: case SPECIES_VANILLUXE:
        case SPECIES_BEHEEYEM: case SPECIES_BEARTIC: case SPECIES_DRUDDIGON: case SPECIES_BOUFFALANT:
        case SPECIES_STANTLER: case SPECIES_WYRDEER: case SPECIES_CLAWITZER: case SPECIES_DEDENNE:
        case SPECIES_GOURGEIST: case SPECIES_LYCANROC_MIDNIGHT: case SPECIES_LURANTIS: case SPECIES_ORANGURU:
        case SPECIES_GRAFAIAI: case SPECIES_SCOVILLAIN:
        case SPECIES_CHARMELEON: case SPECIES_WARTORTLE: case SPECIES_BAYLEEF: case SPECIES_CROCONAW:
        case SPECIES_GROVYLE: case SPECIES_PRINPLUP: case SPECIES_SERVINE: case SPECIES_PIGNITE: case SPECIES_DEWOTT:
        case SPECIES_QUILLADIN:  case SPECIES_BRAIXEN: case SPECIES_DARTRIX: case SPECIES_TORRACAT: case SPECIES_BRIONNE:
        case SPECIES_DRIZZILE: case SPECIES_CROCALOR: case SPECIES_QUAXWELL:
        case SPECIES_LARVESTA: case SPECIES_RUFFLET: case SPECIES_CORVISQUIRE:
        case SPECIES_CARKOL: case SPECIES_POLIWHIRL: case SPECIES_PALPITOAD:
        case SPECIES_MUDBRAY: case SPECIES_HIPPOPOTAS: case SPECIES_DWEBBLE:
        case SPECIES_KOFFING: case SPECIES_VANILLISH: case SPECIES_DOLLIV:
        case SPECIES_GRIMER: case SPECIES_GRIMER_ALOLA: case SPECIES_TRUBBISH: case SPECIES_SILICOBRA:
        case SPECIES_CROAGUNK: case SPECIES_TIRTOUGA: case SPECIES_ARCHEN: case SPECIES_LILEEP:
        case SPECIES_BERGMITE: case SPECIES_KLINK: case SPECIES_FRAXURE: case SPECIES_SCRAGGY:
        case SPECIES_EELEKTRIK: case SPECIES_BINACLE: case SPECIES_TYRUNT: case SPECIES_AMAURA:
        case SPECIES_PONYTA: case SPECIES_PONYTA_GALAR: case SPECIES_OMANYTE: case SPECIES_KABUTO:
        case SPECIES_ANORITH: case SPECIES_SKORUPI: case SPECIES_SNOVER: case SPECIES_FRILLISH:
        case SPECIES_VAROOM: case SPECIES_LAMPENT: case SPECIES_RHYHORN: case SPECIES_SANDYGAST:
        case SPECIES_GOLETT: case SPECIES_SKRELP: case SPECIES_MIENFOO: case SPECIES_PAWNIARD:
        case SPECIES_PIKACHU: case SPECIES_EXEGGCUTE: case SPECIES_VOLTORB_HISUI: case SPECIES_CLEFAIRY:
        case SPECIES_STARYU: case SPECIES_ROSELIA: case SPECIES_MISDREAVUS: case SPECIES_CETODDLE:
        case SPECIES_SHELMET: case SPECIES_PHANTUMP: case SPECIES_LICKITUNG: case SPECIES_AIPOM:
        case SPECIES_YANMA: case SPECIES_DUNSPARCE:
        case SPECIES_WORMADAM_SANDY: case SPECIES_HEATMOR:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE05_GET)){
                return 2;
            }else{
                return 3;
            }
        }

        //Terminal 2 Points after 4 Badges; starting 3 Points
        case SPECIES_PERSIAN: case SPECIES_HYPNO:
        case SPECIES_WEEPINBELL: case SPECIES_VICTREEBEL:
        case SPECIES_FEAROW: case SPECIES_ARBOK: case SPECIES_SANDSLASH_ALOLA:
        case SPECIES_VENOMOTH: case SPECIES_DEWGONG: case SPECIES_ELECTRODE:
        case SPECIES_FLAREON: case SPECIES_NOCTOWL: case SPECIES_XATU: case SPECIES_GRANBULL:
        case SPECIES_OCTILLERY: case SPECIES_MASQUERAIN:
        case SPECIES_SABLEYE: case SPECIES_MAWILE: case SPECIES_VOLBEAT: case SPECIES_ILLUMISE:
        case SPECIES_CACTURNE: case SPECIES_SOLROCK: case SPECIES_LUNATONE: case SPECIES_WHISCASH:
        case SPECIES_ABSOL: case SPECIES_TROPIUS: case SPECIES_CHIMECHO: case SPECIES_HUNTAIL:
        case SPECIES_VESPIQUEN: case SPECIES_CHERRIM: case SPECIES_LOPUNNY: case SPECIES_HONCHKROW:
        case SPECIES_PURUGLY: case SPECIES_SKUNTANK: case SPECIES_GLACEON: case SPECIES_LIEPARD:
        case SPECIES_SIMISAGE: case SPECIES_SIMISEAR: case SPECIES_SIMIPOUR: case SPECIES_AUDINO:
        case SPECIES_SWADLOON: case SPECIES_LEAVANNY: case SPECIES_WHIRLIPEDE: case SPECIES_CHARJABUG:
        case SPECIES_BASCULIN: case SPECIES_MARACTUS: case SPECIES_SWANNA: case SPECIES_EMOLGA:
        case SPECIES_RATICATE_ALOLA: case SPECIES_MALAMAR: case SPECIES_TOUCANNON:
        case SPECIES_GUMSHOOS:  case SPECIES_CRABOMINABLE: case SPECIES_CRAMORANT: case SPECIES_THIEVUL:
        case SPECIES_FLAPPLE: case SPECIES_WUGTRIO: case SPECIES_RABSCA: case SPECIES_KROKOROK:
        case SPECIES_SEADRA: case SPECIES_SEALEO: case SPECIES_GLOOM:
        case SPECIES_DEWPIDER: case SPECIES_CHEWTLE: case SPECIES_STUFFUL: case SPECIES_MEOWTH_GALAR:
        case SPECIES_KRABBY: case SPECIES_CUBONE: case SPECIES_DRIFLOON: case SPECIES_TRANQUILL:
        case SPECIES_HATTREM: case SPECIES_MORGREM: case SPECIES_PILOSWINE: case SPECIES_BRONZOR:

        {
            if (HasTierBadge(badgeCount, FLAG_BADGE04_GET)){
                return 2;
            }else{
                return 3;
            }
        }

        //Terminal 2 Points after 3 Badges; starting 3 Points
        case SPECIES_PIDGEOTTO: case SPECIES_FLETCHINDER: case SPECIES_LOUDRED: case SPECIES_WAILMER:
        case SPECIES_SLOWPOKE: case SPECIES_SLOWPOKE_GALAR: case SPECIES_HONEDGE:
        case SPECIES_GROWLITHE: case SPECIES_GROWLITHE_HISUI:
        case SPECIES_ONIX: case SPECIES_NOSEPASS: case SPECIES_SHIELDON:
        case SPECIES_HOUNDOUR:
        case SPECIES_CARVANHA:
        case SPECIES_KIRLIA: case SPECIES_GOTHORITA:
        case SPECIES_DRILBUR:
        case SPECIES_DARUMAKA: case SPECIES_DARUMAKA_GALAR:
        case SPECIES_NIDORINO: case SPECIES_NIDORINA:
        case SPECIES_HERDIER:
        case SPECIES_STEENEE:
        case SPECIES_PAWMO:
        case SPECIES_BUIZEL: case SPECIES_ARROKUDA:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE03_GET)){
                return 2;
            }else{
                return 3;
            }
        }

        //Terminal 2 Points
        case SPECIES_GOLDUCK:
        case SPECIES_PIDGEOT:
        case SPECIES_DITTO:
        case SPECIES_EXPLOUD:
        case SPECIES_WAILORD:
        case SPECIES_CRADILY:
        case SPECIES_FINIZEN:
            return 2;


    //Terminal 1 Point after 5 Badges; starting 4 Points
        case SPECIES_BEEDRILL:
        case SPECIES_FURRET:
        case SPECIES_BEAUTIFLY:
        case SPECIES_BIBAREL:
        case SPECIES_KRICKETUNE:
        case SPECIES_SPIDOPS:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE05_GET)){
                return 1;
            }else if (HasTierBadge(badgeCount, FLAG_BADGE03_GET)){
                return 2;
            }else if (HasTierBadge(badgeCount, FLAG_BADGE02_GET)){
                return 3;
            }else{
                return 4;
            }
        }

    //Terminal 1 Point after 4 Badges; starting 4 Points
    case SPECIES_BULBASAUR:
    case SPECIES_MUDKIP:
    case SPECIES_TURTWIG:
    case SPECIES_FROAKIE:
    case SPECIES_SCORBUNNY: case SPECIES_GROOKEY:
    case SPECIES_SPRIGATITO:
    {
        if (HasTierBadge(badgeCount, FLAG_BADGE04_GET)){
            return 1;
        }
        if (HasTierBadge(badgeCount, FLAG_BADGE03_GET)){
            return 2;
        }
        else if(HasTierBadge(badgeCount, FLAG_BADGE02_GET)){
            return 3;
        }else{
            return 4;
        }
    }

    //Terminal 1 Point after 5 Badges; starting 3 Points
        case SPECIES_PARASECT: case SPECIES_SEAKING:
        case SPECIES_LEDIAN: case SPECIES_ARIADOS: case SPECIES_SUNFLORA: case SPECIES_QWILFISH:
        case SPECIES_CORSOLA: case SPECIES_MAGCARGO: case SPECIES_DELIBIRD:
        case SPECIES_MIGHTYENA: case SPECIES_LINOONE: case SPECIES_DELCATTY: case SPECIES_PLUSLE:
        case SPECIES_MINUN: case SPECIES_SPINDA: case SPECIES_SEVIPER: case SPECIES_CASTFORM:
        case SPECIES_BANETTE: case SPECIES_LUVDISC: case SPECIES_WORMADAM_PLANT:
        case SPECIES_MOTHIM: case SPECIES_PACHIRISU: case SPECIES_CHATOT: case SPECIES_CARNIVINE:
        case SPECIES_LUMINEON: case SPECIES_PHIONE: case SPECIES_SWOOBAT: case SPECIES_WATCHOG:
        case SPECIES_UNOWN: case SPECIES_TRAPINCH: case SPECIES_SWABLU: case SPECIES_LITLEO:
        case SPECIES_JOLTIK: case SPECIES_AXEW: case SPECIES_LITWICK: case SPECIES_VANILLITE:
        case SPECIES_CLAMPERL: case SPECIES_SPRITZEE: case SPECIES_SWIRLIX: case SPECIES_MILCERY:
        case SPECIES_PORYGON: case SPECIES_MINCCINO:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE05_GET)){
                return 1;
            }else if (HasTierBadge(badgeCount, FLAG_BADGE04_GET)){
                return 2;
            }else{
                return 3;
            }
        }
    //Terminal 1 Point after 4 Badges; starting 3 Points
        case SPECIES_NUMEL: case SPECIES_BARBOACH: case SPECIES_BALTOY:
        case SPECIES_BUNEARY: case SPECIES_MURKROW: case SPECIES_DUCKLETT: case SPECIES_CUBCHOO:
        case SPECIES_ELGYEM: case SPECIES_INKAY: case SPECIES_CLAUNCHER: case SPECIES_PUMPKABOO:
        case SPECIES_CRABRAWLER: case SPECIES_ROCKRUFF: case SPECIES_FOMANTIS:
        case SPECIES_APPLIN: case SPECIES_MIME_JR: case SPECIES_WIGLETT:
        case SPECIES_CAPSAKID: case SPECIES_RELLOR: case SPECIES_BRAMBLIN: case SPECIES_HAPPINY:
        case SPECIES_DRATINI: case SPECIES_LARVITAR: case SPECIES_BAGON: case SPECIES_GIBLE:
        case SPECIES_DEINO: case SPECIES_GOOMY: case SPECIES_JANGMO_O: case SPECIES_DREEPY: case SPECIES_FRIGIBAX: case SPECIES_RIOLU:
        case SPECIES_CHARMANDER: case SPECIES_SQUIRTLE: case SPECIES_CHIKORITA: case SPECIES_CYNDAQUIL: case SPECIES_TOTODILE:
        case SPECIES_TREECKO: case SPECIES_PIPLUP: case SPECIES_CHIMCHAR:case SPECIES_SNIVY: case SPECIES_TEPIG: case SPECIES_OSHAWOTT: case SPECIES_FENNEKIN: case SPECIES_CHESPIN:
        case SPECIES_ROWLET: case SPECIES_LITTEN: case SPECIES_POPPLIO: case SPECIES_SOBBLE: case SPECIES_FUECOCO: case SPECIES_QUAXLY:
        case SPECIES_ABRA: case SPECIES_GASTLY: case SPECIES_SOLOSIS:
        case SPECIES_MEDITITE: case SPECIES_SHUPPET: case SPECIES_DUSKULL: case SPECIES_GEODUDE: case SPECIES_GEODUDE_ALOLA: case SPECIES_ARON:
        case SPECIES_ELEKID: case SPECIES_MAGBY: case SPECIES_SMOOCHUM: case SPECIES_BONSLY: case SPECIES_BUDEW:
        case SPECIES_NACLI: case SPECIES_TINKATINK: case SPECIES_ROGGENROLA: case SPECIES_MACHOP: case SPECIES_TIMBURR:
        case SPECIES_FIDOUGH: case SPECIES_CHINCHOU: case SPECIES_BLITZLE: case SPECIES_MEOWTH: case SPECIES_MEOWTH_ALOLA:
        case SPECIES_SIZZLIPEDE: case SPECIES_SHROODLE: case SPECIES_SANDILE: case SPECIES_TENTACOOL: case SPECIES_TOEDSCOOL: case SPECIES_MAGNEMITE:
        case SPECIES_VOLTORB: case SPECIES_TEDDIURSA: case SPECIES_CORPHISH: case SPECIES_CRANIDOS: case SPECIES_SHELLOS_EAST: case SPECIES_SHELLOS_WEST:
        case SPECIES_ZORUA: case SPECIES_ZORUA_HISUI: case SPECIES_MASCHIFF: case SPECIES_GREAVARD: case SPECIES_VENONAT: case SPECIES_DODUO: case SPECIES_PINECO: case SPECIES_HORSEA:
        case SPECIES_SKIDDO: case SPECIES_PANCHAM: case SPECIES_HATENNA: case SPECIES_IMPIDIMP:
        case SPECIES_SALANDIT: case SPECIES_SEEL: case SPECIES_STUNKY: case SPECIES_YAMASK: case SPECIES_YAMASK_GALAR:
        case SPECIES_DEERLING: case SPECIES_CUFANT: case SPECIES_FLITTLE: case SPECIES_SLUGMA: case SPECIES_GLAMEOW: case SPECIES_CHARCADET:
        case SPECIES_SINISTEA_PHONY: case SPECIES_SINISTEA_ANTIQUE: case SPECIES_POLTCHAGEIST_ARTISAN: case SPECIES_POLTCHAGEIST_COUNTERFEIT:
        case SPECIES_VULPIX_ALOLA: case SPECIES_EEVEE: case SPECIES_PANSEAR: case SPECIES_SHELLDER: case SPECIES_PANPOUR:
        case SPECIES_PANSAGE: case SPECIES_TADBULB: case SPECIES_JIGGLYPUFF: case SPECIES_MUNNA: case SPECIES_PETILIL: case SPECIES_HELIOPTILE:  case SPECIES_SNORUNT:
        case SPECIES_KARRABLAST: case SPECIES_CLOBBOPUS:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE04_GET)){
                return 1;
            }else if (HasTierBadge(badgeCount, FLAG_BADGE03_GET)){
                return 2;
            }else{
                return 3;
            }
        }

    //Terminal 1 Point after 3 badges; starting 3 points
        case SPECIES_PIDGEY: case SPECIES_HOOTHOOT: case SPECIES_TAILLOW: case SPECIES_STARLY:
        case SPECIES_PIDOVE: case SPECIES_FLETCHLING: case SPECIES_PIKIPEK: case SPECIES_ROOKIDEE: case SPECIES_WATTREL:
        case SPECIES_LOTAD: case SPECIES_SEEDOT:
        case SPECIES_SENTRET: case SPECIES_BIDOOF: case SPECIES_LILLIPUP: case SPECIES_PATRAT: case SPECIES_YUNGOOS:
        case SPECIES_MAREEP: case SPECIES_SHINX:  case SPECIES_WYNAUT: case SPECIES_NIDORAN_M: case SPECIES_NIDORAN_F:
        case SPECIES_MARILL: case SPECIES_SURSKIT: case SPECIES_POLIWAG: case SPECIES_WINGULL:
        case SPECIES_POOCHYENA: case SPECIES_NICKIT: case SPECIES_HOPPIP: case SPECIES_ODDISH: case SPECIES_BELLSPROUT:
        case SPECIES_ROLYCOLY: case SPECIES_PAWMI: case SPECIES_EKANS: case SPECIES_GULPIN:
        case SPECIES_SANDSHREW: case SPECIES_SANDSHREW_ALOLA: case SPECIES_FLABEBE:
        case SPECIES_RATTATA: case SPECIES_RATTATA_ALOLA: case SPECIES_ZIGZAGOON: case SPECIES_ZIGZAGOON_GALAR:
        case SPECIES_SKWOVET: case SPECIES_WOOLOO: case SPECIES_WHISMUR: case SPECIES_LECHONK:
        case SPECIES_NYMBLE: case SPECIES_NINCADA: case SPECIES_SPEAROW: case SPECIES_NATU:
        case SPECIES_WOOPER: case SPECIES_WOOPER_PALDEA: case SPECIES_REMORAID:
        case SPECIES_MAKUHITA: case SPECIES_SNUBBULL:
        case SPECIES_SHROOMISH: case SPECIES_PARAS: case SPECIES_MORELULL: case SPECIES_CHERUBI:
        case SPECIES_PHANPY: case SPECIES_ESPURR: case SPECIES_CUTIEFLY: case SPECIES_YAMPER: case SPECIES_TANDEMAUS:
        case SPECIES_SMOLIV: case SPECIES_DIGLETT: case SPECIES_DIGLETT_ALOLA:
        case SPECIES_ELECTRIKE: case SPECIES_FINNEON: case SPECIES_SPOINK: case SPECIES_CACNEA: case SPECIES_SPHEAL:
        case SPECIES_GOLDEEN: case SPECIES_SWINUB:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE03_GET)){
                return 1;
            }else if (HasTierBadge(badgeCount, FLAG_BADGE02_GET)){
                return 2;
            }else{
                return 3;
            }
        }
    //Terminal 1 Point after 3 Badges; starting 2 points
        case SPECIES_BELDUM:
        case SPECIES_PSYDUCK:
        case SPECIES_DROWZEE:
        case SPECIES_FEEBAS:
        case SPECIES_RALTS:
        case SPECIES_TOXEL:
        case SPECIES_SLAKOTH:
        case SPECIES_TYROGUE:
        case SPECIES_SKITTY:
        case SPECIES_TYNAMO:
        {
            if (HasTierBadge(badgeCount, FLAG_BADGE03_GET)){
                return 1;
            }else{
                return 2;
            }
        }
    //Terminal 1 Point after 2 Badges; starting 2 points
    case SPECIES_ZUBAT: case SPECIES_WOOBAT: case SPECIES_NOIBAT:
    case SPECIES_TOGEPI: case SPECIES_IGGLYBUFF: case SPECIES_PICHU:
    case SPECIES_AZURILL: case SPECIES_CLEFFA: case SPECIES_SUNKERN:
    case SPECIES_SEWADDLE: case SPECIES_VENIPEDE: case SPECIES_SNOM:
    case SPECIES_CHINGLING:
        {
          if (HasTierBadge(badgeCount, FLAG_BADGE02_GET)){
                return 1;
            }else{
                return 2;
            }
        }

    //Terminal 1 Point after 1 Badge; Starting 2 points
        case SPECIES_METAPOD: case SPECIES_KAKUNA: case SPECIES_LEDYBA: case SPECIES_SPINARAK:
        case SPECIES_SILCOON: case SPECIES_CASCOON: case SPECIES_COMBEE:
        case SPECIES_BURMY: case SPECIES_BURMY_SANDY: case SPECIES_BURMY_TRASH:
        case SPECIES_SPEWPA: case SPECIES_GRUBBIN: case SPECIES_DOTTLER:
        case SPECIES_TAROUNTULA: case SPECIES_BOUNSWEET:
        {
          if (HasTierBadge(badgeCount, FLAG_BADGE01_GET)){
                return 1;
            }else{
                return 2;
            }
        }
    //Terminal 1 Point after 6 badges; Starting 2 Points
    case SPECIES_GLALIE:
    {
        if (HasTierBadge(badgeCount, FLAG_BADGE06_GET)){
            return 1;
        }else{
            return 2;
        }
    }

    //Terminal 1 Point
        case SPECIES_MAGIKARP:
        case SPECIES_CATERPIE: case SPECIES_WEEDLE: case SPECIES_WURMPLE: case SPECIES_KRICKETOT:
        case SPECIES_SCATTERBUG: case SPECIES_BLIPBUG:
            return 1;
        default:
            return defaultPointValue;
    }
}

static u8 GetSpeciesAbilityMaxTierPoints(u16 species)
{
    u8 maxPoints = 0;
    u8 abilityNum;

    for (abilityNum = 0; abilityNum < NUM_ABILITY_SLOTS; abilityNum++)
    {
        u32 ability = GetSpeciesAbility(species, abilityNum);
        u8 points;
        if (ability == ABILITY_NONE)
            continue;
        points = GetSpeciesAbilityTierPoints(species, ability);
        maxPoints = max(maxPoints, points);
    }
    return maxPoints;
}

static u8 GetTerminalSpeciesMaxTierPoints(u16 species)
{
    const struct FormChange *formChanges = GetSpeciesFormChanges(species);
    u8 maxPoints = GetSpeciesAbilityMaxTierPoints(species);
    u32 i;

    for (i = 0; formChanges != NULL && formChanges[i].method != FORM_CHANGE_TERMINATOR; i++)
    {
        switch (formChanges[i].method)
        {
        case FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM:
        case FORM_CHANGE_BATTLE_MEGA_EVOLUTION_MOVE:
        {
            u8 points = GetSpeciesAbilityMaxTierPoints(formChanges[i].targetSpecies);
            maxPoints = max(maxPoints, points);
            break;
        }
        default:
            // Only Mega forms contribute to this terminal-species projection.
            break;
        }
    }
    return maxPoints;
}

// Terminal evolutions and their Mega Evolutions contribute; evolution
// requirements do not limit potential.
static u8 GetTerminalEvolutionMaxTierPoints(u16 species)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(species);
    bool32 hasEvolution = FALSE;
    u8 maxPoints = 0;
    u32 i;

    if (evolutions != NULL)
    {
        for (i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
        {
            u16 target = SanitizeSpeciesId(evolutions[i].targetSpecies);
            u8 points;
            if (target == SPECIES_NONE || (species == SPECIES_NINCADA && target == SPECIES_SHEDINJA))
                continue;
            hasEvolution = TRUE;
            points = GetTerminalEvolutionMaxTierPoints(target);
            maxPoints = max(maxPoints, points);
        }
    }
    if (!hasEvolution)
        maxPoints = GetTerminalSpeciesMaxTierPoints(species);
    return maxPoints;
}

u8 GetMonMaxTierPoints(struct Pokemon *mon)
{
    u16 species;
    u8 currentPoints;
    u8 terminalPoints;

    if (mon == NULL)
        return 3;
    species = SanitizeSpeciesId(GetMonData(mon, MON_DATA_SPECIES));
    if (species == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        return 0;
    currentPoints = GetMonTierPoints(mon);
    terminalPoints = GetTerminalEvolutionMaxTierPoints(species);
    return max(currentPoints, terminalPoints);
}

bool32 IsMonWithinMaxTierPoints(struct Pokemon *mon, u8 threshold)
{
    return mon != NULL
        && GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
        && !GetMonData(mon, MON_DATA_IS_EGG)
        && GetMonMaxTierPoints(mon) <= threshold;
}

// This restriction applies to teaching, not ordinary level-up or relearning.
bool32 DoesMonMeetRestrictedTeachableMoveLevelCheck(struct Pokemon *mon, u16 move)
{
    const struct LevelUpMove *learnset;
    u32 i;
    u32 firstLevel = MAX_LEVEL + 1;

    if (!FlagGet(FLAG_RESTRICTED_MODE)
     || GetMonMaxTierPoints(mon) < RESTRICTED_TEACHING_MIN_MAX_TIER_POINTS)
        return TRUE;

    learnset = GetSpeciesLevelUpLearnset(GetMonData(mon, MON_DATA_SPECIES));
    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move)
            firstLevel = min(firstLevel, learnset[i].level);
    }
    return firstLevel == MAX_LEVEL + 1 || GetMonData(mon, MON_DATA_LEVEL) >= firstLevel;
}

bool32 DoesBoxMonMeetRestrictedTeachableMoveLevelCheck(struct BoxPokemon *boxMon, u16 move)
{
    struct Pokemon mon = {0};
    mon.box = *boxMon;
    // Box data stores experience, not the party-only cached level.
    mon.level = GetLevelFromBoxMonExp(boxMon);
    return DoesMonMeetRestrictedTeachableMoveLevelCheck(&mon, move);
}

bool32 CanMonUseCenterTutorWithCurrentResources(struct Pokemon *mon)
{
    if (GetNumberOfCenterTutorableMoves(mon) == 0)
        return FALSE;

    if (!FlagGet(FLAG_RESOURCE_MODE) || VarGet(VAR_TEMP_9) != MOVE_TUTOR_CENTER || VarGet(VAR_REMAINING_TUTOR) > 0)
        return TRUE;

    return IsMonWithinMaxTierPoints(mon, CENTER_TUTOR_MAX_TIER_POINTS);
}

bool32 CanMonUseMoveRelearnerWithCurrentResources(struct Pokemon *mon)
{
    if (!CanBoxMonRelearnAnyMove(&mon->box))
        return FALSE;

    if (!FlagGet(FLAG_RESOURCE_MODE) || VarGet(VAR_REMAINING_RELEARNER) > 0)
        return TRUE;

    return IsMonWithinMaxTierPoints(mon, MOVE_RELEARNER_MAX_TIER_POINTS);
}

//Get the points of the party other than the mon to replace.
u32 CountPartyTierPoints(){
    u16 i = 0;
    u32 tierPoints = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE
            && !GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG)
            )
        {
            tierPoints += GetMonTierPoints(&gParties[B_TRAINER_PLAYER][i]);
        }
    }
    return tierPoints;
}

u32 GetPartyTierPointExcessWithMon(struct Pokemon *mon)
{
    u32 tierPoints;

    if (!FlagGet(FLAG_TIERED) || mon == NULL)
        return 0;

    tierPoints = CountPartyTierPoints() + GetMonTierPoints(mon);
    return tierPoints > TIER_POINTS_CAP ? tierPoints - TIER_POINTS_CAP : 0;
}

u32 GetCurrentPartyTierPointExcess(void)
{
    u32 tierPoints;

    if (!FlagGet(FLAG_TIERED))
        return 0;

    tierPoints = CountPartyTierPoints();
    return tierPoints > TIER_POINTS_CAP ? tierPoints - TIER_POINTS_CAP : 0;
}
