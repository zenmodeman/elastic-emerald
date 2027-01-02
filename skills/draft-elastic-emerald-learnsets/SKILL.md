---
name: draft-elastic-emerald-learnsets
description: Draft or revise Elastic Emerald level-up learnsets across an evolutionary line, including historical move coverage, evolution timing and incentives to delay evolution. Excludes teachable compatibility and trainer movesets.
---

# Draft level-up learnsets

## Establish the move pool

- For missing species metadata, check the shared loader in `tools/learnset_helpers/type_move_report.py`. It reads both inline `MON_TYPES(...)` and brace-list `*_FAMILY_TYPES` definitions, taking the first family definition for the current `GEN_LATEST` configuration.

- Read the current line in [gen_9.h](../../src/data/pokemon/level_up_learnsets/gen_9.h). Search case-insensitively for `Modified Full Learnset` and compare completed lines with similar evolution methods, roles and power curves. Preserve developer adjustments and treat an edited stage as the anchor.
- Check the species heading in any supplied move analysis. Use the [learnset helpers](../../tools/learnset_helpers/README.md) for missing stages. For example, run `python3 tools/learnset_helpers/mon_move_analysis.py Torchic -o /tmp/torchic.md` from the repository root. Keep the default historical datasets and check current Elastic additions separately.
- If the analysis helper cannot resolve a shared form learnset such as Alcremie, check the family macro in species data and compare the base key’s `LevelMoves` across the historical files in `tools/learnset_helpers/porymoves_files/`. Keep `elastic.json` separate.
- Cover each stage’s combined historical level-up moves, including evolution moves and older names such as Hi Jump Kick. Resolve aliases against `include/constants/moves.h`. Check evolution-relative differences before carrying moves forward. Preserve intentional additions. Egg, teachable and standout lists provide ideas, not automatic inclusions. Historical average levels describe past games and can be skewed by level-zero and level-one entries.
- Mark moves absent from the stage’s entire historical pool with `// New move`. For other additions, use `// Level-up addition (egg move)` or the corresponding highest source only. Rank pre-evolution above egg move, then teachable move. Group TMs and tutors as teachable moves.

For family Egg Move additions, check the first stage’s `.eggMoveLearnset` in species data. The Egg Move relearner follows pre-evolutions to that stage. Add the move before `MOVE_UNAVAILABLE` in `src/data/pokemon/egg_moves.h` with `// Egg move addition`. Audit comments by comparing active moves per array against the merged Expansion baseline, ignoring disabled entries.

Make regenerates `all_learnables.json` when the generator, a PoryMoves JSON file, or the input directory changes. Keep persistent compatibility edits in the inputs. When historical TM access is missing from the generated teachable header, compare the tracked `all_learnables.json` with a temporary `make_learnables.py` output before adding Elastic overrides. Preserve unrelated differences and regenerate the teachable header after syncing the affected moves.

When refreshing `za.json`, preserve separate form records. Some upstream datasets put regional or alternate moves under a base key. Verify both gained and lost moves by form, including Meowstic’s sexes and Hoopa’s forms. Compare the generated teachable arrays as well as the combined JSON because unused generic keys can conceal lost compatibility.

## Plan the progression

- Mark a level-zero entry with `// New evo move` when no bundled vanilla dataset records that move at level zero for the same species or form. Resolve move aliases, exclude `elastic.json`, and retain source notes alongside the marker. A regular level-up appearance or another stage's evolution move does not count.
- Check evolution conditions and abilities in the species data. Start with the final evolution unless another stage is already settled. Place reliable attacks, coverage, utility and finishers with the actual move effects and abilities in mind. For example, Speed Boost makes Detect more valuable on Blaziken. Consider late or postgame placement for especially strong setup.
- By default, give every evolved stage a level-zero Evo move, including middle stages and each branch. Prefer a move none of its pre-evolutions learn by level-up or on evolution.
- Count a level-zero evolution move as a move gained at the expected evolution level. Blaziken’s Fire Punch at evolution fills the gap between levels 33 and 40. Keep earlier evolution moves available for relearning where appropriate. Check level-one entries for unintended early access.
- Compare adjacent stages separately. Keep shared moves aligned until the expected evolution, then generally let the earlier stage learn them a little sooner. Vary the lead by move. It can widen later, disappear or reverse for balance or flavor. For branching or non-level evolutions, establish plausible evolution opportunities before choosing timing.

## Space the moves

- Check the tech tutor pools in [center_tutor_moves.h](../../src/data/pokemon/center_tutor_moves.h) against the active badge checks in [GetNPCTutorMoveList](../../src/pokemon.c). Pair a tech tutor move with another lesson to free a slot, or give it a separate level to fill a gap. Consider early access on selected species when it supports their role. For example, Hypno learns Synchronoise at 35 before the five-badge unlock. Check earlier stages and the Center tutor separately for alternate access.
- Aim to finish fully evolved learnsets around levels 55–70, excluding postgame setup moves. Early-game final evolutions can finish closer to 50. For a typical first stage with a substantial movepool, aim for the high 30s. Extend it when move density, evolution timing or power thresholds warrant it. Keep naturally sparse sets such as Caterpie short.

- Choose a rhythm for each Pokémon. Use 3 levels as the usual minimum between distinct learn levels. Reserve 2-level gaps for rare exceptions. Some learnsets work well with steady 3-level gaps, others with mostly 4 or a mix of 3 and 4. Sparser sets can use gaps of 5 or 6.
- When space is tight, group moves at one level, as with Quick Attack and Flame Charge. Usually widen at least one neighboring gap slightly to account for the pair. The Machop line illustrates same-level choices.
- Pre-evolutions often use shorter gaps after the expected evolution level. Check where the evolution adds moves first. An extra move can put later shared moves behind the pre-evolution’s schedule even when both stages use the same gaps. Compare the Froakie line.

## Check the cost of delaying evolution

Check move access at every checkpoint even when evolution is irrelevant. Read the live caps from [src/caps.c](../../src/caps.c). The opening sequence is Lass Tiana (8), the Petalburg Woods grunt (11), Collector Darren (13), Roxanne (15), Brawly (19) and the Route 110 rival (23). The remaining gym caps are 26, 33, 36, 42, 50 and 58, followed by League entry at 70. Compare reliable attacks, same-type damage, coverage and utility before and after each change. A lesson one level past a cap misses that fight. Keep deliberate exclusions and check actual availability before assuming a species can enter a fight.

Read the current cap sequence in [src/caps.c](../../src/caps.c). For each important move that crosses a cap, compare evolving immediately with waiting. Determine which stage learns the move, how many evolutions remain and which form can actually enter the fight. A move learned on the cap level can precede one normal level-up evolution. A second such evolution needs another level.

Offer fewer reasons to delay in the first split after evolution. A small shift across a cap can matter more than a larger shift within one split. Review the combined payoff of all moves gained by waiting. Allow more deliberate rewards later. If a move rewards waiting too strongly, consider changing its order relative to other moves to preserve the spacing. For example, Combusken learns Sky Uppercut before Blaze Kick while Blaziken learns both together. Use the Torchic line as a worked example and recheck levels against current source.

- Combusken learns Bounce at 38 versus Blaziken at 40. Both reach it by Winona. Combusken gets Blaze Kick at 47 versus Blaziken at 44, keeping it beyond Winona’s cap of 42 even with a delay.
- Torchic can learn Flamethrower at 42 and evolve into Combusken for Winona. Waiting costs the player Blaziken for that fight.
- Combusken can learn Reversal at 50 and evolve into Blaziken for Tate and Liza. Blaziken normally learns it at 55.

## Verify the draft

When delaying a move to a specific split, check both stages for earlier lessons and verify Center tutor access separately. For example, Toxic Spikes can be a postgame level-up move while remaining teachable earlier outside Restricted Mode.

For moves intended to be known on acquisition, check every relevant wild level in `src/data/wild_encounters.json` and the scripted gift level. Follow `GiveBoxMonInitialMoveset` in `src/pokemon.c`. It skips level zero and currently known moves, then drops the oldest move when a fifth is added. Order within a level matters.

Check per-stage historical coverage, valid move constants, ascending levels allowing ties, spacing between distinct learn levels, evolution and relearner entries, and adjacent-stage timing. Review the diff for unrelated edits. Explain consequential cap crossings and intentional exceptions. Preserve existing completion markers and leave new drafts unmarked pending review unless asked to mark them complete.

## Reviewing programmatic drafts

`// Programmatic Learnset Attempt` marks a playtesting draft. Preserve its additions when refining a line. Reserve `Modified Full Learnset` for completed reviews. Distinguish repeated lessons such as Sketch and level-one copies of evolution moves from accidental duplicates.

Use terminal Tier Points, offensive stats, Speed and abilities to judge timing. Favor standout egg and teachable moves from the same-type cohort more often on weaker lines. Check high-end STAB finishers against the eighth badge cap across **all** earlier stages. Off-stat or non-STAB evolution attacks can arrive sooner. Babies can use two-level gaps. Preserve the timing of moves required by `IF_KNOWS_MOVE` when retiming nearby lessons.

Count every entry, including repeats, against `MAX_LEVEL_UP_MOVES` in `include/constants/pokemon.h` (48). Check the union of distinct moves with earlier stages against `MAX_RELEARNER_MOVES` in `include/constants/move_relearner.h` (60) when pre-evolution relearning is enabled.
