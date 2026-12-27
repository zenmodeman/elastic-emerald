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
  const data = preprocess(`
#define TRUE 1
#define FALSE 0
#include "config/general.h"
#include "config/pokemon.h"
#include "config/battle.h"
${moves}
${families.map(f => `#include "../${dir}/${f}"`).join('\n')}
`);
  // Let cpp decide numeric generation predicates, including compound conditions.
  const ternary = /\(?\d+ (?:>=|==|<=|>|<|!=) [\d +|&=<>!]+\)? \? \w+ : \w+/g;
  const expressions = unique(data.match(ternary) || []);
  if (!expressions.length) return data;
  const resolved = preprocess(expressions.map(expr => {
    const [condition, yes, no] = expr.split(/ \? | : /);
    return `#if ${condition.replace(/[()]/g, '')}\n${yes}\n#else\n${no}\n#endif`;
  }).join('\n')).trim().split('\n');
  const values = new Map(expressions.map((expr, i) => [expr, resolved[i]]));
  return data.replace(ternary, expr => values.get(expr));
}

function load() {
  const species = {}, moves = {};
  const blocks = source().split(/\[(MOVE_\w+|SPECIES_\w+)\]\s*=\s*\{/);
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
      moves[name] = {basePower: category === 'Status' ? 0 : number('power'), type: title(field('type').replace('TYPE_', '')),
        category, known: !!match};
    } else {
      const name = gen.species.get(slug)?.name || title(id);
      const types = body.match(/\.types = (?:MON_TYPES\(|\{)([^}]+?)[)}],/)?.[1];
      const abilities = body.match(/\.abilities = \{([^}]+)\}/)?.[1];
      if (!types || !abilities || /\?/.test(types + abilities)) throw Error(key);
      species[name] = {
        types: unique(types.match(/TYPE_\w+/g).map(t => title(t.slice(5)))),
        abilities: unique(abilities.match(/ABILITY_\w+/g).filter(a => a !== 'ABILITY_NONE')
          .map(a => gen.abilities.get(toID(a.slice(8)))?.name || title(a.slice(8)))),
        weightkg: body.includes('.weight =') ? number('weight') / 10 : 0,
        baseStats: {hp: number('baseHP'), atk: number('baseAttack'), def: number('baseDefense'),
          spa: number('baseSpAttack'), spd: number('baseSpDefense'), spe: number('baseSpeed')},
      };
    }
  }
  if (!Object.keys(species).length || !Object.keys(moves).length) throw Error('Missing source data');
  return {species, moves};
}

module.exports = load;
