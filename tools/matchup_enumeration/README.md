# Hitmonchan versus Silvally-Ground

This standalone C++17 solver enumerates a hypothetical level-100 singles duel from full HP with 31 IVs. Jolly Silvally-Ground always uses Ground Multi-Attack (120 power). Hitmonchan has Boxer's Guard, Drain Punch, Ice Punch, Mach Punch and either Fake Out or a fourth punch counted only for Defense. Choice sets cannot select Fake Out. There are no switches, field effects, Tera, PP limits or trainer decisions.

## Running a study

From the repository root, when compilation is requested, use the host compiler. The tool has no ROM dependencies.

```sh
g++ -O3 -std=c++17 tools/matchup_enumeration/elastic_battle_simulator.cpp -o /tmp/elastic-duel
/tmp/elastic-duel --help
/tmp/elastic-duel --profile historical --item glove --fake-out yes --ev 148 120 240 0 --objective robust
/tmp/elastic-duel --profile project --item glove --fake-out yes --ev 148 120 240 0 --objective robust
/tmp/elastic-duel --evless --item all --nature adamant --objective win --top 0
/tmp/elastic-duel --item glove --evless --fake-out yes --state 100 80 0 0 0 -1
python3 tools/matchup_enumeration/check_duel.py /tmp/elastic-duel
```

EVs are HP, Attack, Defense and Speed in multiples of four. The default foe has 116/140/0/252. Only `--evless` clears both sides. Omitting player EVs runs a heuristic grid and local search. `--exhaustive` searches legal effective spreads for the selected nature and moveset options, retaining the cheapest Speed in each order class and pruning by a stress upper bound after finding a guarantee. It can be very slow. Defaults are neutral, glove, automatic moveset and win. Run each nature separately.

- `win` minimizes loss probability. `robust` maximizes minimum surviving HP. Both break ties using the other metric, then expected HP. Set comparisons use HP fractions.
- `stress` forces maximum incoming criticals, minimum outgoing noncriticals and no freeze. Its result describes that scenario alone.
- The star marks the action selected before this turn's rolls. Future decisions use exact HP on both sides. Sequence letters record selected moves even on a turn where Hitmonchan faints before acting. With positive `--top`, the solver checks total mass and loss against the policy before returning successfully.
- `--state` takes player HP, foe HP, item state, foe frozen, first turn and Choice lock. Flags use 0/1. Use -1 for unlocked, 0/1/2 for Drain/Ice/Mach. Item state is zero unless a berry or Gem activated (1), or Metronome has a previous move (five times the move index plus streak capped at five, Fake Out index 3). The caller supplies a reachable state.

## Presets and source review

The project preset includes the balance changes following `1096cf8d40`. The historical preset preserves the original study’s rounding assumptions. Recheck these sources before using the project preset for balance work.

| Input | project (default) | historical | Source |
| --- | --- | --- | --- |
| Hitmonchan base HP | 60 | 60 | `src/data/pokemon/species_info/gen_1_families.h`, `CalculateMonStatsCont` in `src/pokemon.c` |
| Boxer's Guard | Q4.12 modifier | decimal tenths | `src/battle_util.c` |
| Punching Glove power | 4710/4096 (1.15×) | 1.15× | `src/battle_util.c`, `include/fpmath.h` |
| Shell Bell | 1/6 | 1/6 | `TryShellBell` in `src/battle_hold_effects.c`, `src/data/items.h` |
| Big Root | floor after 1.4× | nearest with halves down | `src/battle_set_effect.c`, `GetDrainedBigRootHp` in `src/battle_util.c` |

Both profiles assume independent uniform 85–100 damage rolls, 1/24 criticals, 10% freeze and 20% thaw. Enumeration uses double precision. Damage rounding, move legality, item timing and other effects have only partial source coverage. Validate breakpoints and observable steering before claiming a safe in-game line. See the [matchup skill](../../skills/elastic-matchup-analysis/SKILL.md) for verification and reporting.
