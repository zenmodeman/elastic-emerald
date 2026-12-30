// Adapt the pinned browser modules at their own rounding stages. Never edit node_modules.
function replace(source, anchor, replacement) {
  if (source.split(anchor).length !== 2) throw Error('Check calculator integration at ' + anchor);
  return source.replace(anchor, () => replacement);
}

function adapt(file, source) {
  const edit = (anchor, replacement) => { source = replace(source, anchor, replacement); };
  const after = (anchor, code) => edit(anchor, anchor + '\n' + code);
  if (file === 'js/shared_controls.js') {
    edit('var moves = selectMovesFromRandomOptions(setMoves);',
      'var moves = gen === 9 && setName.startsWith("Elastic ") ? setMoves : selectMovesFromRandomOptions(setMoves);');
    // Species overrides survive Pokemon.clone(), including the second side's calculation.
    after('baseStats: baseStats,', `
        elastic: {
          douse: pokeInfo.find('.ee-douse').is(':checked'),
          cheer: pokeInfo.find('.ee-cheer').is(':checked'),
          chill: pokeInfo.find('.ee-chill').is(':checked'),
          entry: pokeInfo.find('.ee-entry').is(':checked'),
          merry: pokeInfo.find('.ee-merry').is(':checked')
        },`);
  }
  if (file === 'calc/mechanics/util.js') {
    edit("source.hasAbility('Download')", "source.hasAbility('Download', 'Dominate')");
    after('var speedMods = [];', `
      if (gen.num === 9 && pokemon.hasAbility('Merry') && pokemon.species.elastic?.merry)
        speedMods.push(6144);`);
  }
  if (file === 'calc/desc.js') {
    edit('    if (move.drain) {', `
    if (gen.num === 9 && (move.drain || attacker.species.elastic?.douse)) {
      const doused = attacker.species.elastic?.douse;
      const drain = amount => Math.max(1, Math.floor(Math.floor(amount) *
        (attacker.hasItem('Big Root') ? 14 : 10) / 10));
      const percent = defender.hasType('Poison') ? 67 : defender.hasType('Water') ? 50 : 33;
      const hits = move.hits > 1 || attacker.hasAbility('Parental Bond')
        ? result_1.multiDamageRange(damage) : [minD, maxD];
      hits.forEach((rolls, i) => {
        let remaining = defender.curHP();
        for (const roll of rolls) {
          const dealt = Math.min(remaining, roll);
          if (!dealt) continue;
          remaining -= dealt;
          let amount = doused ? drain(dealt * percent / 100) : 0;
          if (move.drain) amount += drain((dealt + Number(!doused)) * move.drain[0] / move.drain[1]);
          recovery[i] += defender.hasAbility('Liquid Ooze') ? -amount : amount;
        }
      });
    } else if (move.drain) {`);
    edit('recovery * 5324 / 4096', 'gen.num === 9 ? recovery * 14 / 10 : recovery * 5324 / 4096');
  }
  if (file === 'calc/calc.js') {
    after('function calculate(gen, attacker, defender, move, field) {', `
      if (gen.num === 9 && move.named('Hidden Power') && attacker.name.startsWith('Unown')) {
        // Use entered information and retain all tied types, without rolling a random choice.
        let best, score = -1, types = [];
        for (const type of Object.keys(calc.TYPE_CHART[9])) {
          if (type === '???' || type === 'Stellar') continue;
          const trial = move.clone();
          trial.type = type;
          const result = MECHANICS[9](gen, attacker.clone(), defender.clone(), trial,
            field ? field.clone() : new field_1.Field());
          const value = result.rawDesc.elasticPower || 0;
          if (value > score) {
            types = [];
            best = result;
            score = value;
          }
          if (value === score) types.push(type);
        }
        best.rawDesc.moveName = 'Hidden Power ' + (score ? types.join('/') : 'Normal');
        return best;
      }`);
  }
  if (file !== 'calc/mechanics/gen789.js') return source;
  edit("field.hasWeather('Snow') && defender.hasType('Ice')",
    "(field.hasWeather('Snow') || (gen.num === 9 && field.hasWeather('Hail'))) && defender.hasType('Ice')");
  after("case 'Hard Press':", `
            if (gen.num === 9) {
                basePower = Math.max(1, Math.floor(move.bp * defender.curHP() / defender.maxHP()));
                desc.moveBP = basePower;
                break;
            }`);
  after("case 'Electro Ball':", `
            if (gen.num === 9) {
                const powers = [40, 60, 80, 120, 150];
                const percent = Math.floor(attacker.stats.spe * 100 / Math.max(1, defender.stats.spe));
                const ratio = Math.floor(percent / 100);
                basePower = ratio >= 4 ? 150 : powers[ratio] + Math.floor((powers[ratio + 1] - powers[ratio]) * (percent % 100) / 100);
                desc.moveBP = basePower;
                break;
            }`);

  edit("'Fur Coat', 'Good as Gold'", `"Boxer's Guard", 'Fur Coat', 'Good as Gold'`);
  after('move.type = type;', `
    if (gen.num === 9 && defender.hasAbility('Color Change') && !defender.teraType &&
        !move.named('Struggle') && !['???', 'Stellar'].includes(type) && !defender.hasType(type)) {
      defender.types = [type];
      desc.defenderAbility = defender.ability;
    }`);
  after('var bpMods = [];', `
    if (gen.num === 9) {
      if (move.named('Chilling Water') && attacker.hasType('Ice')) bpMods.push(6144);
      if (attacker.species.elastic?.merry) bpMods.push(6144);
      if (attacker.hasAbility('Mystic') && move.type === 'Psychic') {
        bpMods.push(6144);
        desc.attackerAbility = attacker.ability;
      }
    }`);
  edit("attacker.hasItem('Punching Glove') && move.flags.punch) {\n        bpMods.push(4506);",
    "attacker.hasItem('Punching Glove') && move.flags.punch) {\n        bpMods.push(gen.num === 9 ? 4710 : 4506);");
  after('var atMods = [];', `
    if (gen.num === 9 && attacker.hasAbility('Solar Core') && move.category === 'Special' &&
        field.hasWeather('Sun', 'Harsh Sunshine') && !attacker.hasItem('Utility Umbrella')) {
      atMods.push(8192);
      desc.attackerAbility = attacker.ability;
    }`);
  after('var dfMods = [];', `
    if (gen.num === 9 && hitsPhysical && defender.hasAbility("Boxer's Guard")) {
      const punches = defender.moves.filter(m => gen.moves.get(util_1.toID(m.name || m))?.flags.punch);
      const count = punches.length + Number(defender.hasItem('Punching Glove'));
      if (count > 0) {
        const multiplier = (10 + count) / 10;
        dfMods.push(Math.round(4096 * multiplier));
        desc.defenderAbility = defender.ability + ' (' + multiplier.toFixed(1) + '× Def)';
      }
    }`);
  edit('(isCritical && boosts > 0) ||\n        move.ignoreDefensive',
    `((isCritical && boosts > 0) || move.ignoreDefensive ||
        (gen.num === 9 && move.named('Punishment') && !defender.hasAbility('Big Pecks'))) &&
        !(gen.num === 9 && defender.hasAbility('Big Pecks') && move.category === 'Physical' && boosts > 0)`);
  edit("!attacker.hasAbility('Guts') &&\n        !move.named('Facade')",
    `!attacker.hasAbility('Guts') &&
        !(gen.num === 9 && attacker.hasAbility('Hyper Cutter', 'Flare Boost')) &&
        !move.named('Facade')`);
  after('desc.isBurned = applyBurn;', `
    if (gen.num === 9 && attacker.species.elastic?.chill && move.category === 'Special')
      applyBurn = true;`);
  after('var finalMods = [];', `
    var preserve = false;
    if (gen.num === 9) {
      preserve = move.category === 'Physical' && defender.hasAbility('Big Pecks');
      if (move.named('Snore') && attacker.named('Snorlax')) finalMods.push(6144);
      if (move.named('Bounce') && attacker.named('Spoink', 'Grumpig')) finalMods.push(8192);
      if (attacker.species.elastic?.cheer) finalMods.push(4608);
      if (defender.hasAbility('Anticipation') && defender.species.elastic?.entry && typeEffectiveness >= 2) {
        finalMods.push(typeEffectiveness >= 4 ? 2304 : 3072);
        desc.defenderAbility = defender.ability;
      }
    }`);
  edit("field.defenderSide.isReflect && move.category === 'Physical' &&\n        !isCritical",
    "field.defenderSide.isReflect && move.category === 'Physical' && (!isCritical || preserve)");
  edit('field.defenderSide.isAuroraVeil && !isCritical', 'field.defenderSide.isAuroraVeil && (!isCritical || preserve)');
  after('var finalMod = (0, util_2.chainMods)(finalMods, 41, 131072);', `
    if (gen.num === 9 && move.named('Hidden Power')) {
      let weather = 1;
      if (!defender.hasItem('Utility Umbrella')) {
        if (field.hasWeather('Sun', 'Harsh Sunshine')) weather = move.hasType('Fire') ? 1.5 : move.hasType('Water') ? 0.5 : 1;
        if (field.hasWeather('Rain', 'Heavy Rain')) weather = move.hasType('Water') ? 1.5 : move.hasType('Fire') ? 0.5 : 1;
      }
      desc.elasticPower = basePower * typeEffectiveness * weather * stabMod * finalMod;
    }`);
  edit('    return result;\n}\nexports.calculateSMSSSV', `
    if (gen.num === 9 && move.name.startsWith('Hidden Power')) {
      const percent = attacker.name.startsWith('Unown')
        ? 100 + Math.floor(25 * attacker.rawStats.atk / attacker.rawStats.spa) : 0;
      const boost = d => Array.isArray(d) ? d.map(boost) : Math.floor(d * percent / 100);
      result.damage = boost(result.damage);
    }
    return result;
}
exports.calculateSMSSSV`);
  return source;
}

module.exports = adapt;
