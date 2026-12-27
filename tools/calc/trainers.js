const {toID, Generations} = require('@smogon/calc');
const gen = Generations.get(9);
const stats = {HP:'hp', Atk:'at', Def:'df', SpA:'sa', SpD:'sd', Spe:'sp'};

function spread(text = '') {
  return Object.fromEntries([...text.matchAll(/(\d+) (HP|Atk|Def|SpA|SpD|Spe)\b/g)]
    .map(([, n, stat]) => [stats[stat], Number(n)]));
}

// Match GiveBoxMonInitialMoveset only when the entire moveset was omitted.
function initialMoves(learnset, level) {
  const moves = [];
  for (const entry of learnset) {
    if (entry.level > level) break;
    if (!entry.level || moves.includes(entry.move)) continue;
    if (moves.length === 4) moves.shift();
    moves.push(entry.move);
  }
  return moves;
}

module.exports = function trainers(source, species, moves, learnsets) {
  const sets = {};
  const names = entries => new Map(Object.keys(entries).map(name => [toID(name), name]));
  const mons = names(species), attacks = names(moves);
  const blocks = source.replace(/\/\*[\s\S]*?\*\//g, '').split(/^=== TRAINER_(\w+) ===[ \t]*$/m);
  for (let i = 1; i < blocks.length; i += 2) {
    const trainer = blocks[i].replaceAll('_', ' ');
    const party = blocks[i + 1].trim().split(/\n\s*\n/).slice(1);
    for (const [slot, member] of party.entries()) {
      const [header, ...lines] = member.split('\n').map(s => s.trim());
      const selected = lines.filter(line => line.startsWith('- ')).map(line => line.slice(2).trim());

      const [raw, item] = header.split(/\s+@\s+/);
      const id = toID(raw.replace(/ \([MF]\)$/, '').replace(/^.*\((.+)\)$/, '$1'));
      const name = mons.get(id) || gen.species.get(id)?.name;
      if (!name) {
        console.warn('Skipped unknown trainer species', trainer, header);
        continue;
      }
      const values = Object.fromEntries(lines.filter(line => line.includes(': ')).map(s => s.split(': ')));
      const nature = lines.find(line => line.endsWith(' Nature'))?.split(' ')[0];
      if (!selected.length) {
        if (!learnsets.get(name)) throw Error('No level-up table for ' + name);
        selected.push(...initialMoves(learnsets.get(name), Number(values.Level || 100)));
      }
      const set = {
        gender: raw.match(/ [(]([MF])[)]$/)?.[1],
        level: Number(values.Level || 100), nature: nature || values.Nature || 'Hardy',
        ability: gen.abilities.get(toID(values.Ability || ''))?.name || values.Ability || species[name]?.abilities[0],
        item: gen.items.get(toID(item || ''))?.name || item,
        teraType: values['Tera Type'], evs: spread(values.EVs), ivs: spread(values.IVs),
        moves: selected.map(m => attacks.get(toID(m)) || gen.moves.get(toID(m))?.name || m),
      };
      sets[name] ??= {};
      sets[name][`Elastic ${trainer} #${slot + 1}`] = set;
    }
  }
  return sets;
};
