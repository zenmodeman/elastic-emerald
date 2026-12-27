---
name: elastic-matchup-analysis
description: Analyze Pokémon battle matchups and balance changes in Elastic Emerald, especially Nuzlocke-safe 1v1s, EV and nature optimization, guaranteed KO and survival lines, held-item comparisons, damage breakpoints, RNG-dependent move steering, and rare failure probabilities. Use when asked to simulate, rank, validate or explain battle sets, compare vanilla versus Elastic mechanics, or assess EV-trained and EVless contexts.
---

# Elastic Emerald Matchup Analysis

Read [AGENTS.md](../../AGENTS.md) first. Keep analysis separate from gameplay changes. Follow the static verification and build rules. Store requested working reports in `analysis/` with the reviewed commit, working changes, commands, assumptions and limitations.

## Choose the method

For single-hit bulk ladders and real 4× weaknesses, use the [OHKO thresholds skill](../elastic-ohko-thresholds/SKILL.md).

The calculator displays the Boxer’s Guard multiplier only when a punching move or active Punching Glove boosts Defense against the selected attack, including Psyshock.

For interactive single-attack estimates see [the in-repo calculator](../../tools/calc/README.md). Restart it after source edits. It overlays local records and selected damage rules on Smogon Gen 9. Check the manual state controls and all four move slots for Boxer’s Guard. The trainer presets use authored levels and Hidden Power treats entered information as known. Check Elastic-specific effects independently before using its output for guarantees.

- For a single breakpoint, enumerate the relevant rolls and turn orders directly. Report the smallest stat change that crosses the boundary and verify its neighbor.
- For a duel, compare fixed plans and adaptive choices according to the question. For a switch-in, include entry hazards, switch effects and incoming actions before the next choice.
- For doubles or a party battle, track active slots, targets, partner actions, forced replacements, switch options, shared resources and field timers. For a route, carry forward losses, HP, PP and consumables between legal recovery points. Separate individual duel results cannot establish whole-team survival.
- Check existing tools for coverage before use. The [Hitmonchan study](references/hitmonchan-vs-silvally.md) and [standalone solver](../../tools/matchup_enumeration/README.md) cover one specific duel. For other scenarios define inputs and legal actions separately from transition and scoring logic. Keep scenario assumptions and regression examples in references.

For actual trainers, use the [NPC skill](../modify-elastic-emerald-npcs/SKILL.md) to resolve party, scaling and substitutions. Use the [AI skill](../modify-elastic-emerald-ai-logic/SKILL.md) for opponent choices and knowledge. Check encounter, item and learnset availability with the matching skills in AGENTS.md when claiming a line is obtainable during a run.

## 1. Establish the question and obtain authoritative mechanics

- Identify the objective: guaranteed victory, maximum worst-case remaining HP, highest real-RNG win probability, best fixed sequence, best adaptive move policy, or a comparison of balance changes. Treat these as distinct questions.
- Read the relevant project source/configuration and any user-supplied overrides before calculating. Check the applicable species stats, moves, ability and held-item implementations, battle configuration, damage calculation, stat rounding and effect timing. Search the repository rather than assuming a particular file path or a vanilla mechanic.
- Prefer the current Elastic source for existing mechanics. Apply explicitly requested proposed changes in a separate scenario, without silently altering the baseline. If source access is unavailable, identify unverified assumptions and use the provided values.
- Check whether the solver covers the requested mechanics and what the player can observe. Report when a policy depends on exact foe HP.
- Record the matchup inputs: level, species/form, base stats, IVs, nature, EVs (both Pokémon), typing, moves, abilities, items, initial HP, status, stat stages, field conditions, switching/pivot assumptions, and permitted actions. Only ask for missing details that materially affect the result and cannot be resolved from the project; otherwise state reasonable assumptions.
- For an EVless matchup, normally set **both Pokémon's EVs to zero**, retain the specified natures, IVs and levels, and say so. For EV-trained comparisons, preserve the opponent's specified EVs while optimizing the player's legal allocation. If asked to optimize both sides or only remove player EVs, explicitly model that variant.

## 2. Model the battle accurately

Calculate integer stats and damage in the same order as the actual engine. Preserve each intermediate rounding operation, fixed-point modifier, critical-hit rule, STAB, effectiveness, immunities, and actual HP cap. Do not substitute a continuous damage approximation for breakpoint-sensitive calculations. Compare representative ranges against the game's damage calculator or engine when accessible; investigate discrepancies before claiming game-accurate outcomes. Record any independent approximation.

Account for these when applicable:

- All legal damage rolls with their actual probabilities; critical-hit rates/multipliers for both sides; accuracy, priority, Speed ties, secondary effects, status immunities, thaw chances, flinches, PP and move availability.
- Recoil, drain recovery, passive healing, contact damage, knockout order and simultaneous fainting. Use actual HP lost rather than nominal overkill damage for effects that depend on damage dealt. Treat player fainting as failure under Nuzlocke rules even if the foe also faints.
- Held-item thresholds and activation order, consumption, Choice locks, stat stages, repeated-move effects, and effects that change move order. Re-evaluate attack strength immediately if a relevant effect occurs before the attack.
- Separate direct 1v1s from pivot-in matchups. In pivot-in analyses, resolve the incoming attack and all relevant effects before the first player choice; do not allow Fake Out on an ineligible turn.
- Do not assume an opponent's move if strategy is not specified. Use the requested fixed opposing policy or define and disclose the modeled opposing policy. If the opponent can select moves adversarially or adaptively, extend the solver to account for this.

### Trace the relevant mechanics

- Follow stat creation in `src/pokemon.c` and species/form data in `src/data/pokemon/species_info/`. Check move flags and effects in `src/data/moves_info.h`, items in `src/data/items.h`, and generation settings in `include/config/`.
- Trace modifiers through `src/battle_util.c`, action order in `src/battle_main.c`, effect timing in `src/battle_move_resolution.c`, `src/battle_set_effect.c`, `src/battle_hold_effects.c` and `src/battle_end_turn.c`. Distinguish base power, effective stats, final damage and recovery. Check related fixtures in `test/battle/`.
- Include all usable moves. Account for passive effects of equipped moves, consumed items and locked actions. For a balance comparison vary only the requested rules, first holding sets fixed to isolate the change, then optimizing each scenario independently when requested.

Pay particular attention to:
- Sitrus Berry: healing resolves when the threshold is reached after the relevant event; maximum incoming damage is not always the worst outcome if a weaker hit delays activation.
- Custap Berry: evaluate at turn-order selection; a hit that reaches the threshold mid-turn cannot retroactively reorder that turn's moves.
- Liechi Berry: apply the Attack stage immediately when eligible before subsequent attacks, including that turn's later attack if the holder is slower and survives.
- Choice Band/Scarf: lock into the selected move, evaluate each feasible lock, and calculate Speed order including nature, Scarf and relevant EV breakpoints. Do not assume Drain Punch is the only admissible lock.

## 3. Distinguish the three analysis objectives

1. **Stress line (max crit / min roll).** Assume every opposing attack is a maximum-roll critical hit and each player attack is a minimum-roll noncritical hit. Do not credit beneficial secondary effects. Use this conventional Nuzlocke stress test to find straightforward safe lines and HP buffers. Label it as a stress test, not a universal guarantee.
2. **Robust guarantee.** For each legal action, consider every possible modeled outcome, including smaller incoming hits, higher outgoing damage, threshold/activation variations, and other relevant RNG. Optimize the minimum final player HP over outcomes. A set is guaranteed only if an admissible policy wins every reachable modeled branch. Use an exact proof or exhaustive enumeration; a single favorable or unfavorable stress trajectory is not sufficient proof of a guarantee.
3. **Real-RNG reliability.** Use the actual distribution of all modeled outcomes. Maximize probability of winning with no knowledge of future RNG. Compare items by failure probability, not expected HP, when the user asks for reliability. Use worst-case HP to compare guaranteed sets, and expected remaining HP only as a disclosed secondary criterion.

For ranking guaranteed sets, maximize worst final HP percentage unless the user requests raw HP or a different metric. Report raw HP alongside percentage when it illuminates a breakpoint.

## 4. Solve the matchup as a finite decision problem

Prefer exact probability enumeration and dynamic programming over sampling for short, tractable one-on-one battles. Do not invent results or claim to have run code unless it was executed.

- Represent a state using all information needed to predict future outcomes: current HP on both sides, status, stages, consumed items, relevant counters, lock, turn/first-turn eligibility, field state, PP and other mechanics as needed. Do not store irrelevant full battle history.
- Select an action **before** resolving the current turn's random effects. If the player acts second, the selected action cannot change after seeing the incoming hit. The next action can depend on all observable effects of the turn. For partially observable information, restrict the policy to what the player can actually observe; do not let the solver exploit hidden RNG or opponent information.
- For each legal move, enumerate move order and supported RNG branches through the actual event sequence. Merge equal damage outcomes and equivalent successor states while retaining total probability mass.
- Compute loss probability directly to avoid catastrophic cancellation near 100% win probability. At a terminal victory return loss=0; at player fainting return loss=1 (even on simultaneous KO). Recursively evaluate each move:

  `Q_loss(s,a) = sum(P(s'|s,a) * L(s'))`

  `L(s) = min_a Q_loss(s,a)`

  For robust optimization use `max_a min_s' V(s')`, with terminal victory value equal to remaining player HP and defeat value zero. Retain the chosen action/policy, minimum HP and expected HP as appropriate.
- Memoize equivalent states and intermediate phases (incoming and outgoing attack phases). Use a compact key and precomputed damage distributions per relevant stat/item configuration. Prune only with a sound bound; e.g. an adversarial stress path can disprove a guarantee or upper-bound worst HP, but cannot prove that a threshold-sensitive item is guaranteed. Never discard nonzero-probability branches in an exact calculation just because they are rare.
- Acyclic recursion works when a monotone quantity (e.g. the foe's HP or finite PP) decreases along every nonterminal path. If changes allow cycles, misses, recovery loops, stalls or switching, use a finite-horizon model, an absorbing-state solution or suitable dynamic programming/MDP method and explain the termination rules. Do not use unbounded recursive search.
- For sequence frequencies, propagate probability mass forward through the chosen policy, merging states conditional on the sequence; report the most common winning move sequences and optionally their probability or loss contribution. Distinguish actions selected from moves actually executed if the player can faint before acting. Explain that the listed common sequence is not a rigid policy.
- If the state space is genuinely too large for enumeration, use a justified approximation or Monte Carlo with a seed, sample size and uncertainty interval. Never infer a guarantee from zero observed failures. For a failure probability on the order of 1 in a million, prioritize exact computation.

## 5. Optimize EVs, natures, movesets and items

For each requested nature / item / moveset / ruleset:

1. Enforce level-appropriate stat calculations, per-stat cap (usually 252 EVs) and total cap (usually 510). Search effective EV breakpoints (at level 100, multiples of four, maximum 508 effective EVs). At other levels, account for stat plateaus. Do not assume all EVs must be spent if an item or threshold makes fewer EVs beneficial.
2. Identify relevant stats and Speed-order breakpoints. Eliminate unnecessary Speed investment beyond an equivalent Speed-order class only if Speed has no other modeled effect. Include Speed ties where legal.
3. Compare legal movesets, abilities, items, locks and entry states independently. For each candidate EV spread, solve the battle rather than assuming a fixed sequence.
4. Use broad grid screening and local stat-point transfers for a practical initial search. Include previous best spreads, relevant damage/defense/Speed thresholds, and alternatives around each promising region. For near-zero loss, evaluate exact probability rather than relying on stress ranking. A failing stress score may be uninformative; retain candidates across multiple regions and use less extreme screening or direct exact checks.
5. Refine until no tested local move improves the objective. If the user requires a global optimum, exhaustively search the relevant legal effective EV allocations using sound pruning. For a guaranteed HP-maximizing result under appropriate monotonic mechanics, scanning all relevant offensive and defensive allocations with maximal remaining HP is sensible; verify that the monotonicity assumption holds. Otherwise include independent HP values.
6. Re-run the full solver on each selected spread and compare its sequence probabilities and effectiveness. Label results as globally optimal only with evidence; otherwise call them the best found by the search. Document the search resolution and scope. Re-optimize vanilla and Elastic item variants independently, rather than carrying over an EV spread silently.

## 6. Verification checklist

- Verify at least one damage range, exact HP/stat values, speed relation and turn order independently. In a crit-based test, confirm the critical modifier and the actual effective Defense are not omitted or double-counted.
- Trace a guaranteed worst-case sequence turn by turn with raw HP, damage and healing, and confirm the result is compatible with the robust guarantee check.
- Verify threshold edge cases with neighboring integer damage/HP outcomes (including a weaker hit that delays Sitrus activation). Test Custap vs Liechi timing when relevant, Choice locks/speed ties, capped recovery, recoil on KO, and first-turn legality.
- Check each distribution sums to one, all transition probabilities are nonnegative, terminal outcomes are mutually exclusive, and forward sequence win/loss mass reconciles with the optimal value. Test an exact guaranteed case and a nonzero rare-failure case. Use sufficient numeric precision (e.g. double precision with direct loss accumulation) and avoid rounding tiny positive loss to zero.
- If a discrepancy appears between a prior result, the calculator, and the new run, investigate it; show the corrected inputs and result. Do not present undocumented numbers from prior analyses as current engine facts.
- For failure rates prominently reported as rarer than 1 in a million, identify representative failure paths if requested; use conditional probabilities or sum the branch mass correctly, including alternate possible paths and steering. A single example path need not account for the entire probability.

## 7. Report in the user's preferred format

Group by the requested comparison axis. Give the set, relevant stats, first action and observable conditions for changing course. For a guarantee, give minimum remaining HP and percentage. For a risky line, give failure odds and the main failure conditions. Rank guaranteed sets by worst HP percentage and remaining sets by win probability unless the user specifies another metric.

If EVless, omit EV allocations from individual entries and state zero EVs on both Pokémon once. For condensed rankings, use `A > B > C` and a clear divider between guaranteed and non-guaranteed; append `(1 in X failure)` to every non-guaranteed item when requested. Convert loss probability p to **1 in (1/p)**, not 1/(win probability); round sensibly and retain precision for close rankings. Never print a finite failure denominator for a proven guarantee.

For a vanilla vs Elastic comparison, group by item instead of inserting results into the overall rankings. Include the requested natures and EV rules, best tested spread and policy for each variant, and either guaranteed worst-case HP or failure odds. If a buff converts a non-guaranteed set to guaranteed, state that transition directly rather than comparing unlike metrics. Optionally show percentage-point HP change or relative failure risk reduction. Preserve the user's spreadsheet formatting preferences when asked to deliver a workbook; use uniform formatting and explicit item-effect headings.

For longer runs, provide progress with verified intermediate results. In the final answer distinguish computed results from assumptions and disclose any incomplete search, modeled rather than engine-validated mechanics, or other limitations that materially affect interpretation.
