const assert = require('node:assert/strict');
const test = require('node:test');
const vm = require('node:vm');
const data = require('./data')();
const assets = require('./server')(data);

// Load exactly the modules and ordering served to the browser.
const browser = vm.createContext({});
vm.runInContext(`
  var calc = exports = {};
  function require() { return exports; }
  function __createBinding(o, m, k) { o[k] = m[k]; }
`, browser);
for (const [, file] of assets.get('/')[1].matchAll(/src="\.\/(calc\/[\w/]+\.js)/g)) {
  vm.runInContext(assets.get('/' + file)[1], browser, {filename: file});
}
const c = browser.calc;
const gen = c.Generations.get(9);

function hit(move, attacker = {}, defender = {}, field = {}, options = {}, generation = 9) {
  const mon = (name, opts) => new c.Pokemon(generation, opts.name || name, opts);
  return c.calculate(generation, mon('Pikachu', attacker), mon('Hitmonchan', defender),
    new c.Move(generation, move, options), new c.Field(field));
}
const max = (...args) => hit(...args).range()[1];
const state = elastic => ({overrides: {elastic}});

test('Elastic-tests: all local move records reach engine lookups and trainer selectors', () => {
  for (const [name, move] of Object.entries(data.moves)) {
    const entry = gen.moves.get(c.toID(name));
    assert.equal(entry.basePower, move.basePower, name);
    assert.equal(entry.category, move.category, name);
    assert.equal(!!entry.flags.punch, move.flags.isPunch, name);
  }
  vm.runInContext(assets.get('/js/data/sets/gen9.js')[1], browser);
  assert.ok(Object.keys(data.trainers).length);
  for (const [name, sets] of Object.entries(data.trainers)) {
    assert.ok(c.SPECIES[9][name], name);
    for (const [key, set] of Object.entries(sets)) {
      assert.equal(browser.SETDEX_SV[name][key].level, set.level);
      assert.ok(set.moves.length <= 4, key);
      for (const move of set.moves) assert.ok(c.MOVES[9][move], key + ' ' + move);
    }
  }
});

test("Elastic-tests: Boxer's Guard counts each punch and glove only for Defense", () => {
  const guard = {ability: "Boxer's Guard"};
  const punches = Object.keys(data.moves).filter(m => data.moves[m].flags.isPunch);
  const other = Object.keys(data.moves).find(m => !data.moves[m].flags.isPunch);
  const base = max('Earthquake', {}, guard);
  assert.equal(max('Earthquake', {}, {...guard, moves:[other]}), base);
  for (const punch of punches) {
    assert.ok(max('Earthquake', {}, {...guard, moves:[punch]}) < base, punch);
  }
  const full = {...guard, moves:punches.slice(0, 4)};
  const glove = {...full, item:'Punching Glove'};
  assert.doesNotMatch(hit('Earthquake', {}, {...guard, moves:[other]}).desc(), /Boxer's Guard/);
  assert.match(hit('Earthquake', {}, {...guard, item:'Punching Glove'}).desc(), /Boxer's Guard \(1\.1× Def\)/);
  assert.match(hit('Earthquake', {}, full).desc(), /Boxer's Guard \(1\.4× Def\)/);
  assert.match(hit('Psyshock', {}, glove).desc(), /Boxer's Guard \(1\.5× Def\)/);
  assert.doesNotMatch(hit('Ice Beam', {}, glove).desc(), /Boxer's Guard/);
  assert.ok(max('Earthquake', {}, glove) < max('Earthquake', {}, full));
  assert.equal(max('Ice Beam', {}, glove), max('Ice Beam', {}, guard));
  assert.ok(max('Psyshock', {}, glove) < max('Psyshock', {}, guard));
});

test('Elastic-tests: Chill, Cheer, Anticipation and burn exceptions', () => {
  const normal = max('Psychic');
  assert.equal(max('Psychic', state({chill:true})), Math.floor(normal / 2));
  assert.equal(max('Tackle', state({chill:true})), max('Tackle'));
  assert.ok(max('Psychic', state({cheer:true})) > normal);
  const entry = {ability:'Anticipation', ...state({entry:true})};
  assert.equal(max('Psychic', {}, {ability:'Anticipation'}), normal);
  assert.ok(max('Psychic', {}, entry) < normal);
  assert.equal(max('Tackle', {}, entry), max('Tackle'));
  assert.equal(max('Tackle', {status:'brn', ability:'Hyper Cutter'}), max('Tackle'));
  assert.ok(max('Tackle', {status:'brn'}) < max('Tackle'));
});

test('Elastic-tests: Unown chooses a type, other users fail and Gen 8 stays unchanged', () => {
  const unown = {name:'Unown'};
  assert.equal(hit('Hidden Power', unown).move.type, 'Psychic');
  assert.equal(max('Hidden Power', unown), max('Hidden Power Psychic', unown));
  assert.equal(max('Hidden Power Ice'), 0);
  assert.ok(max('Hidden Power Ice', {}, {}, {}, {}, 8) > 0);
});

test('Elastic-tests: Drain Douse respects current HP, Poison precedence and Big Root', () => {
  const doused = state({douse:true});
  const target = {name:'Tentacruel', ability:'Clear Body', curHP:10};
  assert.equal(hit('Thunderbolt', doused, target).recovery().recovery[1], 6);
  assert.equal(hit('Thunderbolt', {...doused, item:'Big Root'}, target).recovery().recovery[1], 8);
});

test('Elastic-tests: Big Pecks preserves physical Defense boosts and Reflect on a crit', () => {
  const guard = {ability:'Big Pecks', boosts:{def:2}};
  const normal = {ability:'Static', boosts:{def:2}};
  const crit = {isCrit:true};
  const screen = {defenderSide:{isReflect:true}};
  const hitCrit = (defender, field) => max('Earthquake', {}, defender, field, crit);
  assert.ok(hitCrit(guard) < hitCrit(normal));
  assert.ok(hitCrit(guard, screen) < hitCrit(guard));
  assert.equal(hitCrit(normal, screen), hitCrit(normal));
});

test('Elastic-tests: Electro Ball interpolates effective Speed ratios and caps at 150 power', () => {
  const defender = {name:'Wobbuffet', nature:'Serious', evs:{spe:0}, ivs:{spe:0}};
  const result = hit('Electro Ball', {name:'Wobbuffet', nature:'Serious', evs:{spe:0}, ivs:{spe:0}}, defender);
  assert.equal(result.rawDesc.moveBP, 60);
  const slower = hit('Electro Ball', {name:'Wobbuffet', item:'Iron Ball'}, defender);
  assert.ok(slower.rawDesc.moveBP > 40 && slower.rawDesc.moveBP < 60);
  const faster = hit('Electro Ball', {name:'Deoxys-Speed', item:'Choice Scarf'}, defender);
  assert.equal(faster.rawDesc.moveBP, 150);
});

test('Elastic-tests: Punishment bypasses Defense stages except for Big Pecks', () => {
  const normal = {ability:'Keen Eye'};
  const guard = {ability:'Big Pecks'};
  assert.ok(max('Punishment', {}, {...normal, boosts:{def:2}}) > max('Punishment', {}, normal));
  assert.ok(max('Punishment', {}, {...normal, boosts:{def:2}}) > max('Punishment', {}, {...guard, boosts:{def:2}}));
  assert.equal(max('Punishment', {}, {...normal, boosts:{def:-2}}), max('Punishment', {}, normal));
  assert.ok(max('Punishment', {}, {...guard, boosts:{def:-2}}) > max('Punishment', {}, guard));
});

test('Elastic-tests: Mystic and Solar Core require the right type or weather', () => {
  const mystic = {ability:'Mystic'};
  const solar = {ability:'Solar Core'};
  const sun = {weather:'Sun'};
  assert.ok(max('Psychic', mystic) > max('Psychic'));
  assert.equal(max('Ice Beam', mystic), max('Ice Beam'));
  assert.equal(max('Ice Beam', solar), max('Ice Beam'));
  assert.ok(max('Ice Beam', solar, {}, sun) > max('Ice Beam'));
  assert.equal(max('Ice Beam', {...solar, item:'Utility Umbrella'}, {}, sun), max('Ice Beam'));
});

test('Elastic-tests: trainer defaults skip evolution moves and retain the last four distinct moves', () => {
  const source = '=== TRAINER_SAMPLE ===\nName: Sample\n\nPikachu\nLevel: 5\n\nPikachu\nLevel: 5\n- Tackle';
  const moves = ['SURF','THUNDER_SHOCK','GROWL','TAIL_WHIP','GROWL','CHARM','THUNDERBOLT','THUNDER'];
  const learnset = moves.map((move, i) => ({move, level: [0,1,2,3,4,4,5,6][i]}));
  const result = require('./trainers')(source, data.species, data.moves, new Map([['Pikachu',learnset]]));
  const [automatic, explicit] = Object.values(result.Pikachu);
  assert.deepEqual(automatic.moves, ['Growl','Tail Whip','Charm','Thunderbolt']);
  assert.deepEqual(explicit.moves, ['Tackle']);
});

test('Elastic-tests: Hard Press scales its 110 BP cap by current target HP', () => {
  const full = hit('Hard Press');
  assert.equal(full.rawDesc.moveBP, 110);
  const hp = Math.floor(full.defender.maxHP() / 2);
  assert.equal(hit('Hard Press', {}, {curHP: hp}).rawDesc.moveBP,
    Math.floor(110 * hp / full.defender.maxHP()));
  assert.equal(hit('Hard Press', {}, {curHP: 1}).rawDesc.moveBP, 1);
});

test('Elastic-tests: hail boosts Ice Defense like snow, including against Psyshock', () => {
  const ice = {name: 'Glalie', ability: 'Inner Focus'};
  for (const move of ['Tackle', 'Psyshock']) {
    const hail = max(move, {}, ice, {weather: 'Hail'});
    assert.equal(hail, max(move, {}, ice, {weather: 'Snow'}));
    assert.ok(hail < max(move, {}, ice));
  }
  assert.equal(max('Psychic', {}, ice, {weather: 'Hail'}), max('Psychic', {}, ice));
  assert.equal(max('Tackle', {}, {}, {weather: 'Hail'}), max('Tackle'));
});
