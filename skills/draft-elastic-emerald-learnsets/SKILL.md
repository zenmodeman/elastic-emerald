---
name: draft-elastic-emerald-learnsets
description: Draft or revise Elastic Emerald level-up learnsets across an evolutionary line, including historical move coverage, evolution timing and incentives to delay evolution. Excludes teachable compatibility and trainer movesets.
---

# Draft level-up learnsets

## Establish the move pool

- Read the current line in [gen_9.h](../../src/data/pokemon/level_up_learnsets/gen_9.h). Search case-insensitively for `Modified Full Learnset` and compare completed lines with similar evolution methods, roles and power curves. Preserve developer adjustments and treat an edited stage as the anchor.
- Check the species heading in any supplied move analysis. Use the [learnset helpers](../../tools/learnset_helpers/README.md) for missing stages. For example, run `python3 tools/learnset_helpers/mon_move_analysis.py Torchic -o /tmp/torchic.md` from the repository root. Keep the default historical datasets and check current Elastic additions separately.
- If the analysis helper cannot resolve a shared form learnset such as Alcremie, check the family macro in species data and compare the base key’s `LevelMoves` across the historical files in `tools/learnset_helpers/porymoves_files/`. Keep `elastic.json` separate.
- Cover each stage’s combined historical level-up moves, including evolution moves and older names such as Hi Jump Kick. Resolve aliases against `include/constants/moves.h`. Check evolution-relative differences before carrying moves forward. Preserve intentional additions. Egg, teachable and standout lists provide ideas, not automatic inclusions. Historical average levels describe past games and can be skewed by level-zero and level-one entries.
- Mark moves absent from the stage’s entire historical pool with `// New move`. For other additions, use `// Level-up addition (egg move)` or the corresponding highest source only. Rank pre-evolution above egg move, then teachable move. Group TMs and tutors as teachable moves.

## Plan the progression

- Check evolution conditions and abilities in the species data. Start with the final evolution unless another stage is already settled. Place reliable attacks, coverage, utility and finishers with the actual move effects and abilities in mind. For example, Speed Boost makes Detect more valuable on Blaziken. Consider late or postgame placement for especially strong setup.
- By default, give every evolved stage a level-zero Evo move, including middle stages and each branch. Prefer a move none of its pre-evolutions learn by level-up or on evolution.
- Count a level-zero evolution move as a move gained at the expected evolution level. Blaziken’s Fire Punch at evolution fills the gap between levels 33 and 40. Keep earlier evolution moves available for relearning where appropriate. Check level-one entries for unintended early access.
- Compare adjacent stages separately. Keep shared moves aligned until the expected evolution, then generally let the earlier stage learn them a little sooner. Vary the lead by move. It can widen later, disappear or reverse for balance or flavor. For branching or non-level evolutions, establish plausible evolution opportunities before choosing timing.

## Space the moves

- Choose a rhythm for each Pokémon. Use 3 levels as the usual minimum between distinct learn levels. Reserve 2-level gaps for rare exceptions. Some learnsets work well with steady 3-level gaps, others with mostly 4 or a mix of 3 and 4. Sparser sets can use gaps of 5 or 6.
- When space is tight, group moves at one level, as with Quick Attack and Flame Charge. Usually widen at least one neighboring gap slightly to account for the pair. The Machop line illustrates same-level choices.
- Pre-evolutions often use shorter gaps after the expected evolution level. Check where the evolution adds moves first. An extra move can put later shared moves behind the pre-evolution’s schedule even when both stages use the same gaps. Compare the Froakie line.

## Check the cost of delaying evolution

Read the current cap sequence in [src/caps.c](../../src/caps.c). For each important move that crosses a cap, compare evolving immediately with waiting. Determine which stage learns the move, how many evolutions remain and which form can actually enter the fight. A move learned on the cap level can precede one normal level-up evolution. A second such evolution needs another level.

Offer fewer reasons to delay in the first split after evolution. A small shift across a cap can matter more than a larger shift within one split. Review the combined payoff of all moves gained by waiting. Allow more deliberate rewards later. If a move rewards waiting too strongly, consider changing its order relative to other moves to preserve the spacing. For example, Combusken learns Sky Uppercut before Blaze Kick while Blaziken learns both together. Use the Torchic line as a worked example and recheck levels against current source.

- Combusken learns Bounce at 38 versus Blaziken at 40. Both reach it by Winona. Combusken gets Blaze Kick at 47 versus Blaziken at 44, keeping it beyond Winona’s cap of 42 even with a delay.
- Torchic can learn Flamethrower at 42 and evolve into Combusken for Winona. Waiting costs the player Blaziken for that fight.
- Combusken can learn Reversal at 50 and evolve into Blaziken for Tate and Liza. Blaziken normally learns it at 55.

## Verify the draft

Check per-stage historical coverage, valid move constants, ascending levels allowing ties, spacing between distinct learn levels, evolution and relearner entries, and adjacent-stage timing. Review the diff for unrelated edits. Explain consequential cap crossings and intentional exceptions. Preserve existing completion markers and leave new drafts unmarked pending review unless asked to mark them complete.
