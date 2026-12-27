const {execFileSync} = require('node:child_process');
const fs = require('node:fs');
const path = require('node:path');
const {Generations, toID} = require('@smogon/calc');

const root = path.resolve(__dirname, '../..');
const gen = Generations.get(9);
const title = id => id.toLowerCase().replace(/_/g, ' ').replace(/\b\w/g, c => c.toUpperCase());
const unique = values => [...new Set(values)];

function preprocess(input) {
  const dir = fs.mkdtempSync(path.join(require('node:os').tmpdir(), 'elastic-calc-'));
  const file = path.join(dir, 'tables.h');
  try {
    fs.writeFileSync(file, input);
    return execFileSync('cpp', ['-P', '-Iinclude', file], {
      cwd: root, encoding: 'utf8', maxBuffer: 32 * 1024 * 1024,
    });
  } finally {
    fs.unlinkSync(file);
    fs.rmdirSync(dir);
  }
}

function source() {
  const dir = 'src/data/pokemon/species_info';
  const families = fs.readdirSync(path.join(root, dir)).filter(f => /^gen_.*_families\.h$/.test(f));
  // Keep enum names intact for matching. Only include configuration macros.
  const moves = fs.readFileSync(path.join(root, 'src/data/moves_info.h'), 'utf8')
    .replace(/^#include.*$/gm, '');
  const pokemon = fs.readFileSync(path.join(root, 'src/pokemon.c'), 'utf8');
  const learnsets = pokemon.match(/#if P_LVL_UP_LEARNSETS >= GEN_\d+[\s\S]*?#endif/)[0];
  const data = preprocess(`
#define TRUE 1
#define FALSE 0
#include "config/general.h"
#include "config/pokemon.h"
#include "config/battle.h"
${learnsets.replaceAll('#include "data/', '#include "../src/data/')}
${moves}
${families.map(f => `#include "../${dir}/${f}"`).join('\n')}
`);
  // Let cpp decide numeric generation predicates, including compound conditions.
  const ternary = /\(?\d+ (?:>=|==|<=|>|<|!=) [\d +|&=<>!]+\)? \? -?\w+ : -?\w+/g;
  const expressions = unique(data.match(ternary) || []);
  if (!expressions.length) return data;
  const resolved = preprocess(expressions.map(expr => {
    const [condition, yes, no] = expr.split(/ \? | : /);
    return `#if ${condition.replace(/[()]/g, '')}\n${yes}\n#else\n${no}\n#endif`;
  }).join('\n')).trim().split('\n');
  const values = new Map(expressions.map((expr, i) => [expr, resolved[i]]));
  const resolvedData = data.replace(ternary, expr => values.get(expr));
  // Some flags are generation comparisons without a ternary.
  return resolvedData.replace(/= (\d+) (>=|<) (\d+)(?: \+ (\d+))?,/g, (_, a, op, b, c) => {
    const right = Number(b) + Number(c || 0);
    return '= ' + Number(op === '>=' ? a >= right : a < right) + ',';
  });
}

function load() {
  const species = {}, moves = {};
  const aliases = new Map();
  const constants = fs.readFileSync(path.join(root, 'include/constants/species.h'), 'utf8');
  for (const [, base, form] of constants.matchAll(/SPECIES_(\w+) = SPECIES_(\w+),/g)) {
    const match = gen.species.get(toID(base));
    if (match) aliases.set(form, match.name);
  }
  const records = source();
  const learnsets = new Map();
  const bySpecies = new Map();
  for (const [, array, body] of records.matchAll(/struct LevelUpMove (\w+)\[\] = \{([\s\S]*?)\};/g)) {
    learnsets.set(array, [...body.matchAll(/\.move = MOVE_(\w+), \.level = (\d+)/g)]
      .map(([, move, level]) => ({move, level: Number(level)})));
  }
  const blocks = records.split(/\[(MOVE_\w+|SPECIES_\w+)\]\s*=\s*\{/);
  for (let i = 1; i < blocks.length; i += 2) {
    const key = blocks[i], body = blocks[i + 1], id = key.slice(key.indexOf('_') + 1);
    if (id === 'NONE') continue;
    function field(name) {
      const value = body.match(new RegExp('\\.' + name + '\\s*=\\s*([^,]+)'))?.[1].replace(/[()]/g, '').trim();
      if (!value || value.includes('?')) throw Error(`${key}.${name}: ${value}`);
      return value;
    }
    function number(name) {
      const n = Number(field(name));
      if (!Number.isFinite(n)) throw Error(`${key}.${name}: invalid number`);
      return n;
    }
    const slug = toID(id);
    if (key.startsWith('MOVE_')) {
      const category = title(field('category').replace('DAMAGE_CATEGORY_', ''));
      const match = gen.moves.get(slug);
      const name = match?.name || title(id);
      const flags = {};
      for (const [src, dest] of Object.entries({
        makesContact:'makesContact', punchingMove:'isPunch', ballisticMove:'isBullet',
        bitingMove:'isBite', pulseMove:'isPulse', soundMove:'isSound', slicingMove:'isSlicing',
        windMove:'isWind',
      })) {
        flags[dest] = body.includes('.' + src + ' = 1,');
      }
      const target = body.match(/\.target = (TARGET_\w+)/)?.[1];
      if (target === 'TARGET_BOTH') flags.target = 'allAdjacentFoes';
      if (target === 'TARGET_FOES_AND_ALLY') flags.target = 'allAdjacent';
      if (target === 'TARGET_SELECTED') flags.target = 'normal';
      flags.priority = body.includes('.priority =') ? number('priority') : 0;
      flags.willCrit = body.includes('.alwaysCriticalHit = 1,');
      if (body.includes('.strikeCount =')) flags.multihit = number('strikeCount');
      if (body.includes('.multiHit = 1,')) flags.multihit = [2, 5];
      const drain = body.match(/\.argument\.absorbPercentage = (\d+),/);
      if (drain) flags.drain = [Number(drain[1]), 100];
      // MoveIsAffectedBySheerForce evaluates the override separately for each effect.
      const effects = body.match(/\.additionalEffects = ADDITIONAL_EFFECTS\(([\s\S]*?)\}\),/);
      flags.secondaries = !!effects && effects[1].split(/\},\s*\{/).some(effect =>
        /\.chance = [1-9]\d*,/.test(effect) !== effect.includes('.sheerForceOverride = 1,'));
      moves[name] = {flags, basePower: category === 'Status' ? 0 : number('power'), type: title(field('type').replace('TYPE_', '')),
        category};
    } else {
      const name = gen.species.get(slug)?.name || aliases.get(id) || title(id);
      const types = body.match(/\.types = (?:MON_TYPES\(|\{)([^}]+?)[)}],/)?.[1];
      const abilities = body.match(/\.abilities = \{([^}]+)\}/)?.[1];
      if (!types || !abilities || /\?/.test(types + abilities)) throw Error(key);
      const learnset = body.match(/\.levelUpLearnset = (\w+)/)?.[1];
      bySpecies.set(name, learnsets.get(learnset));
      species[name] = {
        types: unique(types.match(/TYPE_\w+/g).map(t => title(t.slice(5)))),
        abilities: unique(abilities.match(/ABILITY_\w+/g).filter(a => a !== 'ABILITY_NONE')
          .map(a => gen.abilities.get(toID(a.slice(8)))?.name || (a === 'ABILITY_BOXERS_GUARD' ? "Boxer's Guard" : title(a.slice(8))))),
        weightkg: body.includes('.weight =') ? number('weight') / 10 : 0,
        baseStats: {hp: number('baseHP'), atk: number('baseAttack'), def: number('baseDefense'),
          spa: number('baseSpAttack'), spd: number('baseSpDefense'), spe: number('baseSpeed')},
      };
    }
  }
  if (!Object.keys(species).length || !Object.keys(moves).length) throw Error('Missing source data');
  const parties = fs.readFileSync(path.join(root, 'src/data/trainers.party'), 'utf8');
  return {species, moves, trainers: require('./trainers')(parties, species, moves, bySpecies)};
}

module.exports = load;
