# Custom Battle AI Logic Summary

## Documentation status

- **Commit # pending (multi-hit and Sand Veil)** — Default maximum-roll attack estimates use a typical hit count for variable multi-hit moves; risky estimates retain five-hit maxima. Safe singles Sand Veil users sometimes favor Sandstorm over ordinary attacks.

- **Commit # a7fbf6bb41 (targeted switching)** — See [stalled damage and status moves](#stalled-damage-and-status-moves).

- **Commit # ab64058784 (Happy Hour)** — In trainer battles ordinary Happy Hour earns +3 before activation, below either +4 KO bonus. It skips the generic status preference. Bad-move scoring penalizes repeats and a coordinated partner’s duplicate by 10. Z-Happy Hour retains its separate setup value. Either side activates the shared multiplier once. Only the move doubles whiteout losses, capped at the current balance.

- **Commit # ab64058784 (single-use healing)** — Offensive drops compare survival on both paths with one healing item activation. Switch-in estimates allow fixed healing at exactly half HP.

- **Commit # 5a33c972e7 (infatuation and confusion)** — Singles setup scoring can credit one missed attack when the foe is already infatuated or confused.

- **Commit # 5a33c972e7 (recurring recovery)** — Setup and offensive-drop scoring compare Leftovers and Shell Bell healing on the direct and setup paths.

- **Commit # 5a33c972e7 (stalled switching)** — Useful status moves and setups that break the damage wall cancel insufficient-damage switches.

- **Commit # c16ea6f08b (Fake Tears and Cute Charm)** — Setup accounts for single-use healing. First Fake Tears can earn credit for partial progress. Ayumu’s two movesets favor Attract and useful enhanced drops.

- **Commit # 02f52f339a (Thief and Covet)** — Resource Mode wild battles suppress their item-steal bonus without suppressing damage; trainer battles retain the ordinary steal scoring.

- **Commit # 02f52f339a (flavor Berries)** — Switch-in survival estimates use flavor Berries' 40% healing, including modeled Gluttony and Ripen.

- **Commit # pending (Electro Ball, Punishment and Assurance)** — Shared damage calculations again interpolate Electro Ball's effective Speed ratio and make Punishment ignore Defense stages unless Big Pecks protects them. Shared accuracy calculation floors Assurance at 100 when its damage-doubling condition is met. AI estimates use the same paths.

- **Commit a24bcda607 (revealed counterplay)** — See [Responding to player moves](#responding-to-player-moves) for opportunity history and screen removal.

- **Commit # pending (Tiana)** — Defensive Rage now supports Absorb and counts completed battle turns.

- **Commit # pending (Psych Guard)** — Give one viability bonus when averaging would weaken a known physical or special attack through its corresponding stat. A mixed attacker qualifies only once. A blocking Substitute prevents the bonus.
- **Commit # a34f83b76a (Cheer, Sleep Pact and Psych Guard)** — Cheer uses the setter’s party slot in the shared damage modifier. Avoid duplicate Cheer and setup without allies. Score Sleep Pact recovery. A blocked foe can still leave a usable self effect.
- **Commit # a34f83b76a (Yawn switching)** — In singles, smart switching rolls `SHOULD_SWITCH_YAWN_PERCENTAGE` (50%) only when the current opponent is neither asleep nor frozen and has a known personal protection move. Use `GetMovesArray` so standard knowledge requires prior use and move omniscience includes unused moves. After an Eject Button switch, check the incoming Pokémon regardless of who caused drowsiness. Both checks use existing state as described in [Before adding AI state](../SKILL.md#before-adding-ai-state). Existing HP, sleep, matchup and replacement checks still apply. Other switching reasons remain independent.

- **Commit # d126458bd8 (Mat Block)** — Battle order and AI speed comparisons use `GetBattleMovePriority`. Mat Block gains +1 priority when the user currently has the Fighting type, stacking with Prankster.

- **Commit # pending (Cold Snap)** — Avoid blocked or duplicate Chill and curing a known physical attacker's burn. Give one viability bonus for known special offense or a direct freeze follow-up against a freezable target. Check simulated sun and Utility Umbrella when scoring application. Existing Chill halves estimated special damage in all weather.

- **Commit # e48fc1cd9d (Sand Veil)** — Ordinary Sandstorm uses the singles weather score once. Its additional effect grants no second setup bonus to Sand Veil users.

- **Commit # pending (player Tera and Mega)** — See [player gimmick prediction](#player-gimmick-prediction).

- **Commit # pending (Route 104 north)** — See [Route 104 north](#route-104-north).

- **Commit # bc14909298 (Route 104 south)** — See [Route 104 south](#route-104-south).

- **Commit # bca4d6031b (Rivalry Entrainment)** — See [Route 102 singles](#route-102-singles) for ability replacement and KO estimates.

- **Commit # bca4d6031b (Fake Tears)** — See [Setup and progress checks](#setup-and-progress-checks) for the singles first-drop incentives.

- **Commit # bca4d6031b (Mud-Slap)** — [Route 102 singles](#route-102-singles) accounts for both KO timelines and opening lead support.

- **Commit # 0452e5c6cd (Route 102)** — See [Route 102 singles](#route-102-singles) for type changes, status choices and item timing.

- **Commit # eef44390d6 (Tiana)** — See Defensive Rage and Defensive Tera decision below. Rest eligibility now accounts for status replacement. When every valid ability has zero weight, ability prediction uses the existing uniform selection among valid candidates.

- **Commit # 5b3c975c2b (Restricted offensive boosts on hit)** — `IsOffensiveAbilityBoostRestricted` checks the player's visible Attack or Special Attack stage before a hit-triggered raise or Wind Rider activation under Tailwind. Apply the same Attack check to Tailwind scoring for each beneficiary and to switch-in simulation. At +2 or higher, omit the Justified attack penalty and the corresponding partner boost incentives, including Beat Up. Anger Point retains its ordinary critical-hit activation and partner scoring. Preserve the AI's modeled ability and existing immunity checks. Absorption still protects the target. Anger Shell skips the entire activation when either offensive stat meets the threshold.

- **Restricted defense moves (`9d5923946b`)** — `IsDefenseMoveRestricted` uses the effective ability at move selection, including the AI move limitation mask. Later ability changes leave the selected move valid. Only the player's own Battle Armor and Shell Armor users lose Reflect, Light Screen, Acupressure, and guaranteed self-boosts to either defense. Check both primary stat changes and attacking move effects. Chance-based boosts remain legal.

- **Restricted Baton Pass (`5289d4ccaa`, Evasion update `9d5923946b`, Commit # pending)** — Any positive stage in the five main stats blocks Baton Pass. Accuracy is unrestricted and up to two positive Evasion stages are allowed. `CheckMoveLimitations` uses the player's visible stat stages through `IsBatonPassRestricted`, matching selection and execution. Opponents and partner controllers remain exempt. Keep this check separate from `MOVE_LIMITATION_UNUSABLE`, which AI move caching excludes.

- **Committed in `5ea06f1594` (Heart Scale):** Attract and Captivate use the same gender eligibility predicate in runtime and AI scoring. The AI passes the move user's modeled effective hold effect. The target's item has no bearing on gender eligibility.

- **Commit # bda68cab2c (Expansion 1.18.0):** the switch context uses upstream party-slot types alongside Elastic’s fast-KO escape checks. Switch-in clears commitment and contact-ability counters. The reserved heavy-switching flag has its own bit so it cannot enable upstream deep partner thinking. Eelevate is breakable, so runtime and switch-in simulation agree that Mold Breaker bypasses its Ground immunity unless Ability Shield protects it.

- **Commit # pending (Egg Bomb):** the move table provides a +1 critical-hit stage and a 50% target Defense drop. AI damage and move scoring use the existing critical-hit and additional-effect paths, including the modeled Lucky Punch and Serene Grace effects.

- **Committed follow-up (`9077a71ebd`, Restricted Toxic Spikes):** a successful poison application consumes one layer when the switch-in battler has an AI controller. The status uses the original layer count, and consumption precedes berry cures. Removing the final layer keeps the switch-in hazard cursor on the next queued hazard.

- **Committed follow-up (`4e4ea300d7`, Boxer’s Guard):** shared damage calculation boosts Defense by 10% per punching move and 10% for an effective Punching Glove. Once the AI’s modeled effective ability is Boxer’s Guard, damage estimates use the full current moveset and effective Punching Glove bonus. When cache setup masks unknown moves and items, the calculation reads the saved originals for this modifier without recording move or item knowledge.

- **Committed follow-up (`1c5410038d`, AI-001–010):** damage-only inference includes conditional Archaludon Electro Shot and known eligible Mega Stone forms; fast-KO escapes require 80% HP or full Regenerator healing, allow that Regenerator exception after commitment, and validate replacement survival; Sucker Punch uses the existing three-move observed history. Diagnostic ability inference and prospective Mega combat simulation remain deferred.

- **Committed follow-up (`3b01725fcc`):** STAB assumptions exclude self-recharge attacks and two-turn attacks without a modeled charge-skip condition; Elastic knowledge explicitly includes item omniscience.
- **Committed follow-up (`db9df93b11`):** STAB inference supplies damage and KO estimates without recording move knowledge; specific effects such as Brick Break screen removal require revelation or move omniscience.

- **Committed follow-up (`6f319a0f09`):** Hidden Power chooses uniformly among equally scored best types at move execution; AI and Anticipation previews remain deterministic and do not consume the tie-selection RNG.

- **Last documented code commit:** `c753e34660` ("Complete last failing automated tests").
- **Forward-history review complete (2026-09-07):** every applicable AI change after the historical audit's original boundary has been reviewed through `9c4b986496`. The subsequent commitment-reset change in `c753e34660` was reconciled against its committed diff on September 25, 2026; the two later commits through `9c12ae6d16` only add analysis helpers. Cut's Grass-target critical-hit stage is in `ec25d70aa6`; curated fallback Tera assignment is in `eb69f0ece0`; singles matchup-commitment switching is in `53239d220d`; Restricted Mode's Gorilla Tactics/Choice-item interaction is in `f70470b888`; the current Powder knowledge restoration is in `085910e20f`; and removal of the standalone host-driven AI-versus-AI simulator is in `9c4b986496`.
- **Follow-up committed in `c753e34660`:** a player switch now clears established commitment as well as the already-cleared pending commitment for the opponents. The game's existing AI-versus-AI battle mode remains intact.

Use the last documented code commit above as the boundary of reviewed AI behavior. Use `Commit # pending` until the implementation commit ID is verified. Reconcile the note against the commit diff and advance the boundary only through reviewed changes.

## Scope and reading guidance

This document summarizes the main battle-AI work introduced through project commits from January 2024 through September 2026. Merge commits, trainer-team-only edits, mechanical formatting changes, and tests that did not introduce behavior are omitted. Later "restore" commits are treated as continuations of the original feature rather than separate features.

The implementation is a heuristic, rule-based system. It scores moves, predicts damage and state transitions, chooses targets, and evaluates switches. It is not a search tree or learned policy. Much of the custom work tries to make that heuristic system reason under imperfect information without becoming trivially exploitable. It involves a lot of stochastic logic. 

The most important implementation files are:

- `src/battle_ai_main.c`: move scoring, damaging-move comparison, target selection, and decision flow.
- `src/battle_ai_util.c`: knowledge modeling, damage and speed helpers, status logic, simulated state changes, and effect predicates.
- `src/battle_ai_switch.c` and `src/battle_ai_items.c`: voluntary switching, switch-in selection, prediction, and trainer item use.
- `include/battle.h`: per-turn AI state, party history, predictions, and doubles coordination data.
- `include/constants/battle_ai.h` and `include/config/ai.h`: strategy composition and tuning gates.

## 1. Smart-trainer policy and information philosophy

### Prediction-oriented smart trainer

The custom `AI_FLAG_SMART_TRAINER` profile removes unconditional omniscience and PP-stall prevention from the upstream smart profile. It instead combines ordinary viability logic with smart switching, incoming-mon prediction, move prediction, and smart Terastalization.

Regression tests pin both sides of that contract: all prediction and Elastic knowledge flags must remain present, while move/ability/full omniscience, hidden status assumptions, unrevealed party identities, and `AI_FLAG_PP_STALL_PREVENTION` must remain absent.

This establishes the intended design philosophy: strong trainers should infer likely information and react to observed play rather than simply reading every hidden move and ability.

Key commits: `2a278a5a56`, `86a1b336ef`.

### Graduated opponent knowledge

The AI distinguishes among:

- explicitly revealed moves;
- inferred offensive STAB moves;
- selected likely status moves;
- observed or predicted abilities;
- known held-item effects;
- revealed party species and previously used switch-ins.

The `AI_FLAG_ASSUME_STAB` path resolves eligible unrevealed STAB options only for damage estimates, leaving active and party move history untouched. `GetMovesArray` and move-effect checks retain revealed or explicitly authorized knowledge, while `GetDamageMoves` supplies slot-aligned damage candidates. Helpers such as `HasNoMovesKnown`, `HasAllKnownMoves`, `HasNoKnownNonProtectingMoves`, and `GetStatusMoveCount` let individual heuristics state how much evidence they require.

Powder is rejected for lacking a Fire target move only after all four target move slots are known. With an incomplete moveset, the AI preserves Powder as a candidate instead of treating unrevealed slots as proof that no Fire move exists. Omniscient trainers naturally satisfy the complete-knowledge condition; ordinary trainers can satisfy it through revealed move history.

`GetDamageMoves` excludes self-recharge attacks and two-turn attacks unless known effective Power Herb, applicable weather (including modeled Mega Sol), or Tailwind for Razor Wind guarantees skipping the charge. Hidden Power Herb does not qualify; item omniscience or observed item knowledge is required. Sky Drop cannot use Power Herb, and semi-invulnerable moves cannot skip charging through weather. Revealed moves remain known, and move/full omniscience still exposes the complete moveset. When no attacks are known, physical-versus-special expectations can fall back to raw offensive stats with a level-sensitive comparison threshold.

Commit # pending (cache repair): during masked battler setup, damage-only inference reads the saved original move slots, so hidden STAB damage reaches the initial active-matchup cache without entering revealed history.

Commit # pending (AI-001 follow-up): eligible known Mega Stones expand damage-only move eligibility to the union of current and prospective Mega species types. Actual Mega species replace the old species types after evolution. Only the separate prediction pass models prospective Mega stats, ability, Speed and defensive typing. Archaludon Electro Shot is the sole non-STAB exception and retains the ordinary known charge-skip requirements. Neither exception records move/effect knowledge.

Key commits: `59b76d3fcd`, `4bb634c651`, `829ec9c367`, `7ee8501957`.

### Item and ability revelation hooks

Earlier iterations recorded inferable items when their effects became visible, including Life Orb, Float Stone, Eviolite, and Assault Vest. Frisk was expanded to interact with item-manipulating moves. Forewarn stores its announced move in switch-cleared volatile state and halves damage from that move only; because this modifier is in the shared damage path, AI estimates and live damage remain aligned.

The Elastic knowledge profile uses `AI_FLAG_ITEM_OMNISCIENCE` to give the AI complete player held-item knowledge, including benched party members. Trainers without item/full omniscience retain observed item knowledge. This is deliberately more permissive than its move and ability knowledge model and feeds both damage simulation and switching.

Key commits: `ac7f19cbd6`, `ece86112ff`, `3c07dac5ed`, `1f6633f157`, `6cf60d5e69`.

## 2. Move scoring and damage-line comparison

The shared `CalcDefenseStat` path gives Ice types 1.5× Defense in both hail and snow when damage uses Defense, including Psyshock. AI damage estimates inherit the same weather check as battle damage.

The shared base power calculation applies a 1.15× multiplier to punching moves when the modeled attacker has an effective Punching Glove. The separate Boxer’s Guard bonus remains 10 percentage points of Defense for the glove. Shell Bell heals 1/6 of accumulated damage at runtime. The switching heuristic in `src/battle_ai_switch.c` still omits its conditional healing.

### Effect viability before best-damage preference

The scoring order was reworked so move-effect viability is established before the best-damaging-move bonus is awarded. A move that is invalid, strategically poor, or scored below the default should not become desirable merely because it has the largest raw damage number.

This is the foundation for comparing damaging utility moves against pure attacks without erasing their effect-specific scoring.

Key commits: `7a57d6931d`, `d15ae7979e`.

### KO turns plus meaningful damage gaps

Damaging moves are primarily compared by turns to KO, then by reliability and effect quality. A custom damage-gap rule also distinguishes attacks with the same nominal KO count when one deals materially more damage. OHKOs are excluded from that secondary gap comparison so redundant overkill does not distort selection.

Key commits: `7829b03a9c`, `69e70069a6`.

### Binding-move comparison

The current upstream damage comparison does not assume speculative future binding turns. Effect-specific viability can still account for immediate tactical value, including:

- initial move damage;
- Binding Band and Grip Claw behavior;
- Magic Guard immunity;
- the possibility that an escapable target switches out;
- whether binding improves the reachable KO line rather than merely adding hypothetical residual damage.

Regression coverage now explicitly preserves this non-speculative merged behavior: a weaker binding move is not promoted above the stronger direct attack solely by assuming future trapped turns.

Key commits: `cf246c99c5`, `64d81988c7`, `41dd243ec6`, `bd83b55fb4`.

### Consumable resist-berry simulation

Resist berries are modeled across turns. The first hit uses berry-reduced damage; later hits are recomputed with the berry temporarily removed, after which AI state is restored. Moves with equal nominal KO timing can then be compared by their two-turn damage line rather than assuming the berry applies forever.

Key commit: `6cf60d5e69`.

### Guaranteed additional-effect valuation

Guaranteed stat drops and other secondary effects are scored only when they are useful and the target is expected to survive. The system accounts for Sheer Force suppressing applicable effects and uses stat-specific predicates rather than awarding a uniform utility bonus.

Key commits: `93531a3cea`, `6e5f7576f7`.

### Befuddle status modeling

Befuddle is a 70-power special Bug-type spread move with a guaranteed additional effect that independently attempts to paralyze, poison, or put each foe to sleep. It uses the existing per-target random-status handling shared with Dire Claw, so status immunities, Protect, and Sleep Clause remain aligned with ordinary damaging-move execution.

Key commit: `02b670576c`.

### Chilling Water Ice-type power boost

Chilling Water receives an additional 1.5x power modifier when its user is currently Ice-type. The check uses the battler's active battle types, including temporary type changes and Terastallization. Because the modifier lives in the shared damage calculation, live battle damage and AI damage estimates use the same rule.

Key commit: `67fd498d45`.

### Merry activation and calculation parity

Merry activates once its user completes Present, Heal Pulse, or Bestow. The resulting volatile state multiplies power, accuracy, and Speed by 1.5. Power is applied in the shared damage context and Speed and accuracy use the same helpers consumed by AI evaluation, so the AI's damage estimates, move reliability, and turn-order model stay aligned with live execution.

Key commit: `78fdff7719`.

### Perplex Dance

Perplex Dance is Spinda's priority signature status move. The AI values its two-stage Attack and Sp. Atk drops through the shared stat-change scorer, penalizes the move's self-confusion drawback when applicable, and therefore recognizes Own Tempo as removing that drawback. In doubles, partners avoid redundantly selecting it into the same target, and the move is rejected when both affected stats are already minimized.

Key commit: `04e8acf271`.

## 3. Imperfect-information switching and counterplay

### Stalled damage and status moves

Under `AI_FLAG_SMART_SWITCHING`, weak damage alone no longer prompts a switch. Use the strongest usable median hit. A KO takes precedence. Roll once for the strongest applicable reason.

- In either battle format, a damaging move with a guaranteed matching self-drop permits a reset at −2 (50%) or −3 and below (100%). The move may be out of PP. Repeated Superpower qualifies. The best current attack must depend on the lowered stat.
- In singles, effective Shell Armor or Battle Armor permits switching at −2/−3/−4 or lower in the relevant offense (50/75/100%). Defensive boosts alone do nothing. An effective ability bypass or usable armor removal cancels the armor reason.
- In singles, `gAiDefensiveWalls` covers Blissey and Chansey against hits targeting Special Defense and Mega Slowbro against hits targeting Defense with effective, unbypassed Shell Armor. Below ⅛, ⅕, ¼ and ⅓ of maximum HP, respectively, the first matching chance is 75/50/25/0% without known recovery and 100/100/75/50% with known usable recovery. Heal Block suppresses recovery credit. Two median hits finishing the foe prevent both singles-only reasons.

Singles replacements must survive entry and incoming attacks and improve damage. Armor and species switches also require at least ¼ of maximum HP (⅓ with known wall recovery), capped at half remaining HP. Try the preferred candidate first, then eligible alternatives. Smart free switches favor winning one-third hits after KO and two-hit options. After scoring, a positively scored usable status move, neutral Toxic or Leech Seed, neutral recovery denial against known recovery, or neutral setup reaching the required damage cancels the singles switch. Keep independent escape checks separate.

### Matchup commitment for fast-KO switching

In singles, an active Pokemon using `AI_FLAG_SMART_SWITCHING` may switch from a fast KO while it remains uncommitted to the matchup. The shared safeguards still require the player to be faster, a KO in the current or predicted gimmick state using revealed moves plus Hidden STAB inference, a suitable switch-in, and at least 80% HP for ordinary Pokemon. Effective Regenerator instead requires enough missing HP to receive the runtime's full healing amount (`GetNonDynamaxMaxHP / 3`) and may bypass commitment. Slow KOs do not trigger this path, and the final switch remains a single 50% roll. The independent Regenerator-benefit reason defers lethal matchups to this gate. Commit # 1c5410038d for these threshold and Regenerator refinements.

An opposing Pokemon becomes committed after it successfully resolves a move during a turn in which the player's active Pokemon never switches. Damaging, status, and self-targeting moves all qualify. Failure to act and no-effect results such as misses, immunity, failure, or Protect do not qualify. Commitment is finalized at the end of the turn so a player pivot that occurs after the opposing move still prevents commitment to the old matchup. Any player switch clears both pending and established commitment for the opposing battlers, while an opposing Pokemon switching out also resets its own state.

Commit # 1c5410038d (replacement safety): both the selected replacement and fallback candidates must survive hazards and an incoming attack, plus another attack if they cannot act first. Candidate simulation restores battlers, AI caches, saved knowledge state, protection flags, and dynamic move state. Entry hazards are counted once in this additional check.

Commit # pending. A faster lethal threat gets only the fast-KO escape check before optional matchup switches. Commitment, a failed roll or an unsafe replacement precludes another roll for absorption, a charge turn, stalled damage or losing the one-on-one. Zero-damage attacks are skipped when finding the fewest hits to KO. Perish Song, ineffective Encore or choice locks, and the other independent switch reasons retain their own rules. Weather setters no longer receive a separate preservation path, and the heavy-switching and defensive-drop entry checks are suppressed.

Focused regression coverage verifies the initial uncommitted switch, successful attacks and self-targeting moves, Protect-blocked moves, player pivots, the HP thresholds, faster-threat requirement, and ordinary survival checks.

Key commits: `53239d220d`, `9c4b986496`, `c753e34660`.

### Scrapped generalized fast-KO experiments

Earlier versions attempted broad fast-KO preservation based on revealed versus inferred damage, literal-lead recognition, quad-effective Hidden STAB windows, and a clean-state simulation that removed player-created type, ability, grounding, immunity-bypass, defensive-stage, and Speed-stage changes. That approach was removed because its complexity produced little payoff and could over-penalize ordinary offensive Pokemon and player tech moves. The current commitment rule restores only the narrow actual-state fast-KO core; the concise older history is retained here for context.

The original bad-odds and fast-KO progression is represented by commits `7829b03a9c`, `ff6f0ac1bb`, `a676dccb29`, `fda788dcf4`, and `efda8256b3`. Clean-state and literal-lead work was introduced in `6f1d67a6f4`, refined in `8d856e4bcf`, and given its final quad-effective Hidden STAB window in `4547aff533` before being scrapped by `5440fb44b4`.

Dig/free-turn switching and broad type-matchup switching were also removed or disabled after testing because they produced poor or exploitable behavior.

### Absorption and immunity switches

Commit # pending. A predicted or previously used attack can prompt one absorber roll for an ability that gains a boost or heals missing HP. Plain immunities including Levitate and type resistances do not prompt this switch. A charge turn does not give the same absorber another roll or reward a resistant or immune replacement. Independent reasons to leave can still rank replacements by resistance. Player switch prediction remains separate.

Key commits: `b497956f2b`, `2a278a5a56`, `7ee8501957`, `9335949404`.

### Damage progress and offensive drops

Commit # pending. Singles smart switching checks usable attacks against the player's current HP even without stat drops. The minimum median damage is one sixth of remaining HP, raised to one third of maximum HP for known self-recovery or one quarter for Life Dew. Add modeled recurring healing and cap at current HP. Ordinary cached damage can meet the threshold immediately. Otherwise a read-only critical preview respects modeled Battle Armor, Shell Armor and ability bypass while ignoring Lucky Chant. Fixed damage stays fixed. Recovery evidence comes from move knowledge.

With a suitable replacement, insufficient progress permits a 50% switch via `SHOULD_SWITCH_STALLED_PERCENTAGE`. Important utility moves and temporary semi-invulnerability suppress this check. A damaging move with a guaranteed self-drop of at least two Attack or Special Attack stages separately allows resetting the matching stat at −2 (50%) or below (100%), including in doubles. This exception depends on moveset access, regardless of the source of the drop.

### Repeated-switch immunity prediction

The current immunity-abuse countermeasure is singles-only and overlays the normal scoring pass:

1. Score moves normally and identify the highest-scored damaging move.
2. Track voluntary player hard switches and pivot moves during the current AI battler's field stint.
3. After five such switches, consider revealed, living, benched player Pokemon that could absorb, block, or type-immune the selected attack. Revealed party switch-in counts provide a fallback when a test or alternate switch path does not update the dedicated stint counter.
4. Rank candidates first by prior switch-in count, then by immunity quality: healing absorber, ability blocker, then type immunity.
5. Apply the configured prediction RNG gate and rescore against the predicted switch-in.

Forced switches are excluded from the counter. The stint counter resets when the AI changes battlers. This design targets repeated immunity cycling without granting universal team omniscience.

Key commits: `2a278a5a56`, `9335949404`.

### Switch and item decision diagnostics

Category-based debug output can independently trace switch decisions, reasons, candidate evaluation, type matchups, damage, hazards, statuses, abilities, player prediction, and trainer items.

Player-facing debug features are controlled by a saved runtime Option-menu setting in both debug and non-debug builds. Debug battles apply their menu-selected AI flags only while that setting is enabled; ordinary battles retain the normal AI-flag setup path. Compiler debug logging remains a build-time facility.

When runtime debug mode is disabled, the in-battle Select menu is read-only and omits AI flags, AI knowledge, AI party state, miscellaneous mutation controls, and instant victory. Both modes share an `AI Dmg` page separate from debug-only `AI Pts/Dmg`. It compares the minimum normal and maximum possible critical damage for each natural ability against no ability across all moves. If none change either endpoint, one unlabeled column suffices. A single relevant ability gets a named column and any remaining options share a dash. Two or more relevant abilities retain all occupied slots in species order. It snapshots and restores battler and calculation state for every hypothetical ability and deliberately avoids displaying AI scores or using the AI's inferred player ability as the sole result.

`AI Pts/Dmg` shows the damage estimate used for attack scoring. With the default maximum-roll policy, ordinary 2–5-hit moves assume three maximum-damage hits, or 4.5 with Loaded Dice. Skill Link and fixed hit counts retain their actual count. Risky AI still uses the full five-hit maximum; conservative AI uses the minimum. The separate damage-range pages retain the actual minimum and maximum hit counts.

If the player's ability has been publicly overwritten during battle, such as by Skill Swap, Trace, Worry Seed, Mummy, or Wandering Spirit, the `AI Dmg` page instead shows one column using that actual current ability. If the ability is actively suppressed by Gastro Acid or another battler's Neutralizing Gas, the page shows a single `No Ability` column and calculates damage without a defender ability. This suppression check respects Ability Shield and abilities that cannot be suppressed, and deliberately ignores Mold Breaker so ordinary ability bypass does not change the column header. An unchanged natural ability continues to consider all species slots so the display does not reveal the AI's prediction.

The read-only property pages use player-facing values rather than editor fields: PP is shown as current/maximum, stats use named numeric values, hazards show layers or presence, and statuses show `Active`/`Inactive`. Editor-only bulk actions such as the Moves and Stat Stages `All` entries are omitted. Their detail pages temporarily replace the complete main-list pane with a full-width, normal-font overlay, keeping labels on the left and right-aligning values within the visible screen bounds. Randomly determined remaining durations such as Sleep and Confusion are deliberately reduced to presence only. Public deterministic counters, including Toxic progression and fixed-duration effects such as Encore and Heal Block, remain visible.

Both full-debug and read-only menus provide a `Player Dmg` page. It calculates minimum and maximum rolls for the active player's moves against every living opposing battler using actual current battler abilities rather than AI-inferred ability state. Doubles show both opposing targets and allow L/R to change the active player attacker. The calculation snapshots and restores battler and shared damage-calculation state.

In the read-only `AI Dmg` page, the opposing attacker defaults to the opposing battler selected before opening the page, including battler 3. In doubles, L/R switches between living opposing attackers without changing the selected player defender.

The all-moves-bad switching check treats move scores below 98 as bad, leaving only moves close to the neutral baseline outside that switch trigger.

Key commits: `7ee8501957`, `dea75e5c6d`, `dc794373b3`, `3ee4fe2a78`, `272b903eeb`, `995fbe355c`.

## 4. Doubles coordination

### Damage-optimized target allocation

Each AI battler computes whether it can KO either opponent and stores a preferred KO target for the turn. Partners coordinate using KO timing, their relative speeds, and which target each partner can uniquely remove. This prevents both AI battlers from wasting attacks on the same target when they could secure two KOs or make better combined progress.

If neither immediate KO allocation applies, a battler can decline damage scoring on the current target when the other opponent is at least two hits easier to remove.

Key commits: `8d8f319d02`, `a27a48156d`, `7dfb075b05`, `934f83278c`.

### Partner-aware effect de-duplication

The AI reads its partner's chosen move and target so it can avoid duplicating:

- the same major move effect;
- the same guaranteed additional effect on the same target;
- redundant speed drops;
- Follow Me, Helping Hand, screens, and related support actions;
- support aimed at an ally that is switching or cannot benefit.

AI-controlled partner decisions are read from stored decisions rather than transient nested-calculation state.

Key commits: `c098ddca1c`, `321ef0e57c`.

### Speed-control simulation

Speed boosts and drops are judged by whether they actually flip a relevant speed relationship. In doubles, self-speed boosts focus on the faster opponent, while targeted drops consider whether that move is better aimed at the other foe and whether the partner has already covered the drop.

The logic also checks whether the opponent has a fast KO line and uses probabilistic scoring where speed control is helpful but not decisive. Rock Tomb received a dedicated doubles pass using these principles. The restored partner check temporarily applies the partner's guaranteed Speed drop to both the target's stage and the AI's cached Speed value, tests whether that already establishes the desired ordering, and restores both values before continuing. A focused doubles regression test ensures a second Rock Tomb is not rewarded over Rock Slide once the partner has already covered the useful Speed drop.

Key commits: `c098ddca1c`, `321ef0e57c`.

### Coaching and temporary state simulation

Coaching is evaluated by temporarily applying its Attack and Defense boosts to the ally, recomputing damage and survival, then reversing exactly the changes that were applied. The simulation respects stage limits, Contrary, Simple, ability-based stat-drop guards, Mold Breaker-like bypasses, and related edge cases.

The AI avoids Coaching when the partner will be removed before benefiting, and distinguishes fast and slow opponent KO lines when judging whether the defensive boost matters.

Key commits: `4a52d27b94`, `0d40937518`, `a0437698e7`, `0abf70faf9`.

## 5. Status, setup, and sustain heuristics

### Responding to player moves

Opponent viability scoring applies `ApplyKnownCounterplay` before final selection, after singles gimmick rescoring. Only moves available through `GetMovesArray` qualify. Powder, Magic Coat, Snatch, Quick Guard, Wide Guard, Upper Hand, Sucker Punch and damage reflection share a two-opportunity window per active move slot. The normal move history still governs the AI's own Sucker Punch.

The attack string records the first announced choice, including an unsuccessful attempt. At turn end an announced reply refreshes its window. Otherwise an eligible opposing action ages it once, even if both opposing battlers act. Personal protection pauses decay. A missed action without an announcement (including sleep) cannot age a window. Eligibility comes from usable matching moves during scoring, so voluntary coverage counts. Switching clears active history and restored known slots start at intermediate caution.

A fresh reply excludes exposed moves only with an unexposed damaging alternative or positively scored status option. Reflection requires an estimated return of at least a quarter of current HP and no modeled immediate KO. Intermediate caution always favors equal or better safe KO timing. One shared roll per target assessment favors avoidance 75%, 50% or 25% for one, two or more additional attacks respectively. Exposed status moves use 50%. Powder at or below quarter HP retains full caution during this window. Normal scoring resumes after two eligible alternatives.

`ShouldSetScreen` evaluates known usable breakers independently of recency. Replacing one best attack must preserve estimated KO timing and deal at least 75% of best damage (50% if faster, since the player can wait for setup), or KO outright. Status removal deters setup when there is no modeled damaging alternative. Damage-only inference may inform the opportunity cost but cannot establish removal knowledge.

### Sucker Punch observed-use policy

Commit # pending (AI-007 follow-up): the existing three-entry last-moves-used ring governs status mind games. Offset zero is the latest move, not a previous elapsed turn. No history-based penalty applies before a recent Sucker Punch attempt. The latest attempt permits one 50% penalty roll immediately; an attempt two or three recorded moves back permits the roll only if the target has a status move within the corresponding history window or has no recorded move since switching in. Known complete status-only sets remain penalized. The inherited penalty for an opponent expected to act first is removed per the developer's inline decision. Hidden slots are not proof that a target cannot attack. Switching clears the occupant's recent history and rehydrates revealed moves from its persistent party record; no new per-turn history is introduced.

### Last-chance priority

Commit # 19cda216cf. `AI_TryToFaint` gives a damaging non-KO priority move a last-chance bonus when a faster or Speed-tied foe threatens a KO. The first attempt has no repeat roll. The ordinary singles bonus starts at +3 to beat an ordinary +2 alternative, then falls to +2. Doubles retain +2. Actual KO scoring takes precedence.

Commit # pending. Only the first eligible singles attempt can roll for +6 to outrank a slow KO. Another usable move must qualify for slow KO scoring against the same target using cached damage and the predicted opposing move. Successful repeat rolls grant only +2 from this logic.

After the selected attack reaches PP deduction, `usedLastChance` persists until that battler switches out. Opponent switches and intervening moves do not refresh it. Each subsequent eligible turn shares one `REPEAT_LAST_CHANCE_CHANCE` roll (50%) across that battler's priority moves, targets and scoring passes. Failure removes only the last-chance incentive. Move predictions and simulated partner choices cannot spend the first use.

### Stat-lowering decisions

Committed in `f2db93e4e6`. After the shared stage, residual damage, ability and immediate KO checks, each usable attack from `GetDamageMoves` is simulated at the current and lowered stage. Eligible Hidden STAB contributes damage without revealing moves. With no usable modeled attack and incomplete knowledge, only the higher raw offensive stat earns +1.

Status moves and guaranteed offensive drops on damaging moves gain +1 when the strongest median damage against the user falls. If the user acts first by effective Speed order and the drop prevents a projected one- or two-hit KO, the chance of +2 is 80% for status moves (`STAT_CHANGE_BONUS_CHANCE`) and 95% for damaging moves (`DAMAGING_STAT_CHANGE_BONUS_CHANCE`). Speed ties do not qualify and move priority is excluded. Attack and Special Attack share one bonus and one roll per target. Status moves do not add this bonus to other positive stat-drop scores. Damaging moves can independently earn the best-damage point. Ability valuation retains +2 for a modeled reduction. Parting Shot uses separate pivot logic.

Committed in `f2db93e4e6`. Defense and Special Defense drops compare the best median damage before and after a temporary drop, including the initial unboosted hit for damaging moves. Cached incoming damage (including Hidden STAB) and effective Speed estimate available actions. Pure setup needs a reachable KO if incoming damage is known. The drop should make up its damage cost within two follow-ups unless a trapped target or known recovery justifies a longer line that saves a turn. Party counts require party knowledge. Usable self-healing status moves come from ordinary move knowledge. Crossing half of maximum HP per hit against recovery, shortening a sustained matchup, or turning a losing KO race into a win can earn the second point. Ordinary benefits give +1. All four damage-related stats share one roll at the rates above. A slower active doubles partner can justify +1 when the user cannot exploit the drop. No bench damage simulation or switch prediction is involved.

Key commits: `8e63c039d1`, `93531a3cea`, `6e5f7576f7`.

### Paralysis as tactical speed control

Paralysis scoring considers more than whether the target can be paralyzed. It values:

- flipping speed order;
- enabling flinch strategies;
- status-dependent power bonuses;
- synergy with existing infatuation;
- Prankster emergency use against a faster lethal opponent;
- Quick Feet and other cases where paralysis may help the target.

The incentive scales probabilistically with the number and strength of useful conditions.

Key commit: `50a6b64898`.

### Screens and anti-repetition memory

Reflect and Light Screen infer the opponent's likely attacking split from revealed attacks or raw stats. They account for screen-breaking moves and reduce repeated use when the opponent has demonstrated repeated screen removal. Move-history helpers provide consecutive-use and turns-ago queries for these decisions.

The raw-stat fallback is used only while the opponent's complete moveset is not known and no damaging move has been revealed or inferred. Once the AI knows an attack category, that evidence takes precedence over the fallback.

Key commits: `9b1bdd30a6`, `ab155b1388`.

### Recovery and Rest

Generic recovery uses survival, turn order, incoming damage and a low-HP roll in `RecoveryEnablesWinning1v1`. `AI_CanRest` temporarily clears replaceable status for sleep eligibility and restores the original status, ability battler and sleep clause flag. Ordinary Rest scoring still rewards sleep mitigation.

### Defensive Rage

In singles, Rage, Amnesia and Synthesis with either Absorb or Rest have dedicated effect scoring. Tiana always carries Absorb. Mono Ghost replaces Rage with Leech Seed and uses ordinary scoring.

Through battle turn 10, usable Rage takes precedence over nonlethal Absorb even against resists. Rage immunity or unavailability releases that restriction. A faster drain can also save Tangela against lethal physical damage when Synthesis is unavailable and Rage cannot KO. From turn 11, stronger Absorb damage removes the Rage bonus and normal damage and drain scores decide between attacks.

Against weak pressure with reserves, the first Amnesia is strongly preferred. A second speculative boost gets a bonus 65% of the time with a contact advantage and 35% otherwise. Defense drops and Heal Block stop speculative setup. Immediate special pressure is evaluated separately using turn order and the remaining Special Defense stages.

Physical damage inferred by `GetDamageMoves` defaults to contact for Rocky Helmet. Only recorded attacks supply move-specific contact exceptions. Modeled Long Reach, Magic Guard and Protective Pads remove the Helmet advantage. Unpunished physical damage of at least a quarter of max HP removes the extra setup margin. Established Rage can outrank optional healing. Safe Synthesis can tie the usual finishing hit with reserves. Rest favors status removal or depleted Synthesis when three projected hits after healing are survivable.

Trainer-item healing uses similar logic: heal when the item changes survival or meaningfully outpaces expected damage, rather than at a fixed HP threshold alone.

Key commits: `6e5f7576f7`, `08b7585ba5`, `7ee8501957`.

### Setup and progress checks

Damage setup projects one use of a fixed, percentage or flavor healing item at the first surviving threshold crossing. Use the enabled hold effect, modeled berry blockers, Gluttony, Ripen, Heal Block, Honey’s threshold and missing HP. The baseline assumes repeated incoming hits.

In singles, after at least two projected actions, pure damage setup that falls one action short of a faster KO can earn +1. A first Fake Tears can also earn credit if one more action makes its damage exceed direct attacks, or qualify for the usual stronger roll if it already improves progress and the extra action enables a win. Compare both paths with the extra action. Roll once for the foe’s current infatuation (50%) and visible confusion (configured 33% or 50%, without reading the hidden remaining duration), combining independent chances and rounding to the nearest percent. No self-hit damage or repeated missed turns are assumed.

For Attack and Special Attack drops, compare hits to KO with and without the drop, applying single-use healing separately on each path. Use predicted priority and take one unchanged hit first when moving second. A stronger bonus applies when the drop extends survival against a one- or two-hit KO, or unlocks otherwise skipped healing that buys another hit. Berry Juice is medicine. It restores up to 20 HP at or below half HP and ignores berry-specific restrictions and multipliers.

For Leftovers and Shell Bell, compare acting immediately with the setup sequence in Speed order. Leftovers heals after surviving the turn. Shell Bell uses the item divisor and damage capped at the target’s remaining HP, with no healing for a pure status turn. Respect Heal Block and maximum HP. Count through the projected finish plus one spare action. Attack and Special Attack drops use the same timing for the faster user’s two-hit survival check, including any damage on the drop itself.

In singles, Fake Tears checks whether the target's Special Defense is still at or above neutral. Count the setup action in the projected KO time. When the finish is unreachable and direct attacks need more than two hits, compare total median damage within the available actions. A strict gain earns +1, with a 50% chance of +2 for at least 50% more damage. Saving a turn earns +1 with the shared status chance of +2 when the finish uses every available action. With an action to spare or zero incoming damage, `RollStatChangeBonus` converts `GOOD_EFFECT` to a guaranteed +2. If both sides need at least three hits and setup ties the direct finish, a 50% chance of +1 applies only when existing scoring gives no incentive. These first-drop rules can bypass the two-hit damage repayment check. Known recovery and bulky targets retain their existing incentives on tied finishes. Repeat drops below neutral and doubles use ordinary defensive drop scoring.

Committed in `f2db93e4e6`. Attack and Special Attack self-boosts use the same paired median damage previews as defensive drops. The AI compares attacking immediately with spending an action boosting, counting any initial hit before the boost. It uses the setup-specific incoming damage roll, effective Speed order, known priority and Speed-drop threats, and applicable HP costs to estimate follow-up opportunities. Hidden STAB supplies damage only. An opposing switch leaves the boost intact, so no trapping check or two-follow-up repayment limit applies.

Matching the direct KO time earns +1. Shortening it or exceeding half of the target's maximum HP per hit against known recovery can earn +2 at the shared 80% status or 95% damaging rate. A failed roll gives +1. A pure boost needs a reachable KO when incoming damage is modeled. Attack and Special Attack share one incentive, with stages adjusted once for Simple or Contrary and capped at the stage limits. Other stats retain their own scoring. Trainer items and ally-targeted boosts retain separate heuristics.

Setup is discouraged when residual damage will KO the user, the opponent can immediately erase or exploit boosts, or the AI already has a clean KO. First-turn forced setup received a stronger explicit score, while ordinary setup remains conditional on expected survival and payoff.

Defense Curl specifically recognizes Rollout synergy and checks whether the user survives long enough to exploit it.

Key commits: `08e1147141`, `f3fb33af5a`, `efda8256b3`.

## 6. Bespoke effect integrations

The following move and custom-mechanic families received explicit AI treatment. These are important examples of how new effects currently enter the heuristic architecture.

- **Knock Off and item manipulation:** avoids generic item-removal bonuses overpowering damage logic; Trick, Switcheroo, Bestow, Sticky Barb, Ring Target, Sticky Hold, substitute, and item-transfer legality receive contextual checks. Resource Mode treats Trick/Switcheroo as unusable when a wild consumable would move to the player. Thief and Covet retain damage but cannot steal any item in wild battles under Resource Mode; their AI item-steal bonus follows the same restriction. Commits: `8e63c039d1`, `93531a3cea`, `920ea368f5`, `cd5f2fdc9b`, `0799104ebb`; Commit # pending.
- **Parting Shot and pivoting:** reuses Attack and Special Attack reduction value, switch availability, target state, and pivot safety. Commits: `8e63c039d1`, `8911bb3be4`.
- **Pain Split:** estimates post-hit HP when moving second and scores the resulting split rather than using static HP thresholds. Commit: `6e5f7576f7`.
- **Soak, Camouflage and Mist** — See [Route 102 singles](#route-102-singles). Earlier designs appear in `920ea368f5` and `6e5f7576f7`.
- **Leech Seed:** values long-term progress only when immediate KO lines do not make it unnecessary and integrates seed pressure with recovery decisions. Commits: `50a6b64898`, `a9de966b7a`.
- **Water Sport and Mud Sport:** checks only opposing targets for known damaging Fire/Electric offense and rewards the protection only when the user does not resist that type. The older generic any-move heuristic was a merge regression; the current port uses current move-knowledge and type APIs. Commits: `9b7f7206c0`, `9fe2bc8d56`, `8911bb3be4`, `9febfb4eb7`.
- **Damp healing and pivot synergy:** Water Sport gains extra value when a Damp user has a damaging pivot, a usable reserve, and survives after the one-third heal; once Water Sport is active, Damp adds an extra incentive to hit-and-switch effects. Commits: `8911bb3be4`, `9febfb4eb7`.
- **Swallow and Stockpile:** uses the custom healing formula, HP bands, Stockpile count, and Gluttony synergy rather than upstream fixed assumptions. Commits: `c3e648e71c`, `8bd215017a`.
- **Echoed Voice:** recognizes its escalating custom effect and gives limited incentive when immediate offensive pressure is low and Torment does not block the sequence. Commits: `83efbbf34e`, `cd5f2fdc9b`.
- **Defense Curl and Rollout:** explicitly values the combo if the user can survive its setup turn. Commit: `f3fb33af5a`.
- **Refresh and team cleansing:** uses `ShouldCureStatus` so Refresh, Jungle Healing, and similar moves are valued only for statuses worth curing; custom Refresh can cure all relevant statuses. Commits: `6fc7851af8`, `6cf60d5e69`.
- **Follow Me and Helping Hand:** avoids use without a viable partner, against redundant partner support, when the ally is switching or using a status move, and when Good as Gold blocks the benefit. Commit: `6cf60d5e69`.
- **Tailwind, Magnet Rise, and speed support:** fixes target/type checks and evaluates whether speed changes cross actual thresholds for the user or ally. Commits: `c098ddca1c`, `6cf60d5e69`.
- **Drain Douse:** custom draining behavior was integrated into move-end absorption processing, and AI/test maintenance preserves its classification with other drain effects. Commits: `432b00e197`, `f3744907b1`, `be3390bd51`.
- **Metal Rush:** runtime chooses its Speed boost or Defense drop from effective weight. The Defense rider now follows ordinary stat-loss prevention, consistent with the AI's generic `CanLowerStat` policy; the custom weight-selected rider is not otherwise given bespoke AI utility scoring.
- **Custom defensive, offensive, and status abilities:** AI calculations were adapted for Covered/Fur Layer, Illuminate accuracy behavior, Frisk item interactions, Forewarn's warned move, Damp healing, and other project-specific ability effects. Mystic multiplies Psychic move power by 1.5 in the shared damage pipeline, while Dominate follows Download's switch-in comparison and raises Attack or Special Attack accordingly. Astral Charge raises Special Attack by one stage after its bearer takes an effective damaging Psychic- or Fairy-type hit; status moves and ineffective hits do not trigger it. The shared burn modifier also treats Hyper Cutter and Flare Boost like Guts for physical attacks, so live damage and AI estimates omit burn's halving penalty for those abilities. Commits: `751228c71d`, `51107271f3`, `ece86112ff`, `1f6633f157`, `8911bb3be4`, `06ed994876`, `007c0519bb`, `9fcc4a7c21`, `9129bf865f`, `9febfb4eb7`.
- **Solar Core and Big Pecks parity:** the shared damage calculation again applies Solar Core's doubled special Attack in effective sun and preserves Big Pecks' physical defensive stages and Reflect/Aurora Veil protection against critical hits and Chip Away, so runtime and AI damage estimates use the same restored custom rules. Restoration commit: `9febfb4eb7`.

## 7. Terastalization logic

### Player gimmick prediction

In singles, item or full omniscience supplies the player's Tera type. Mega prediction needs a known matching Mega Stone. Both the preview and hidden STAB inference use `CanMegaEvolve`, which excludes player Mega forms that lack the selected Monotype. Opponents and partner trainers are exempt. Both use the available gimmick without reading the selected action. The current cache excludes unactivated player Tera and Mega. A preview models active typing, form stats, effective ability, weather and Speed. Hidden STAB includes the active or projected Tera type and Normal attacks that the Mega ability converts to STAB. Existing recharge and charge restrictions still apply. Inferred moves remain damage-only.

After ordinary viability scoring, a predicted switch takes precedence. Otherwise the AI compares each tied best attack against itself and rolls once at the highest applicable chance. A new immunity from neutral or better gets 85%, a new resistance gets 60%, and a worse KO turn count alone gets 35%. Success reruns scoring in the projected state.

Smart switching checks for a projected faster KO only when current damage cannot KO. A 50% prediction roll precedes the ordinary commitment, HP, safety and escape rules. Rank replacements and check fallback survival inside that same preview. Preserve the selected party slot through cleanup. The chances live in `include/config/ai.h` and focused cases in `test/battle/ai/player_gimmicks.c`.

The fast-KO preview checks projected turn order before rebuilding damage caches and restores its snapshot immediately if the player is not faster. After a successful prediction roll, commitment and HP eligibility gate replacement ranking without changing suppression of other switch reasons. Attack comparison stops when it reaches the maximum configured prediction chance. Skipped simulations avoid their damage-roll RNG draws, so a fixed seed may produce different subsequent outcomes.

### Switch-prediction scope

**Committed in `58c29f391e`:** General player-switch simulation is suppressed: prediction setup does not run the player through `ShouldSwitch` / `GetMostSuitableMonToSwitchInto`, and predicted move scoring cannot create a player-switch prediction. Move prediction remains enabled. Incoming-mon prediction is retained for the custom singles immunity-abuse path, gated by five observed player switches overall or during the current AI Pokémon’s stint, and limited to previously seen, living bench candidates immune to the considered attack. The existing switch-prediction probability still gates that path.

### Trainer Tera eligibility

**Committed in `58c29f391e`:** Trainer Pokémon require an explicit Tera type in `src/data/trainers.party` to Terastallize. Smart Tera controls decisions for eligible Pokémon; it cannot grant eligibility from a generated or curated default. Trainer generation stores `TYPE_MYSTERY` when the party entry omits a type.

### Defensive Tera decision

`DecideTerastal` and `ShouldTeraFromCalcs` use the same inferred damage slots as the initial cache. An assumed STAB attack remains in the post-Tera damage estimate without becoming a revealed move. Only living party members with a type other than `TYPE_NONE` or `TYPE_MYSTERY` count toward conservation. The last candidate can use Tera for a smaller defensive gain when no modeled move gets stronger against it.

Key commits: `7fdbe2f144`, `bd8658f64c`, `10f438d2f0`, `7829b03a9c`.

## 8. Architecture observations for examination

### Strengths

- The system has a rich imperfect-information model instead of a single omniscience toggle.
- Many decisions are expressed in reusable predicates for survival, stat value, move knowledge, and speed order.
- Temporary simulation enables tactical evaluation of Coaching, Tera, resist berries, and binding sequences.
- Doubles logic explicitly coordinates partner targets and support effects.
- RNG is often used intentionally to prevent a correct heuristic from becoming deterministic and exploitable.

### Structural pressure points
- Several simulations temporarily mutate global battle or AI state and must restore it exactly. Nested calculations can invalidate assumptions about transient globals.
- Singles and doubles concerns are interleaved in large scoring functions.
- Knowledge policy is not completely uniform: held items are currently fully known while moves, abilities, and party information remain graduated.
- Many heuristics combine hard rejection, additive scoring, and probability gates, making global behavior difficult to reason about compositionally.

### Restricted Mode Gorilla Tactics and Choice items

Choice Band and Choice Scarf return no effective held-item effect while Gorilla Tactics is active on a player-owned Pokémon in Restricted Mode. Opponents and AI-controlled partners retain their Choice-item effects. The shared damage and Speed helpers also apply this rule using their supplied ability, so AI simulations use their modeled ability rather than discovering a hidden one. The normal AI held-effect cache applies the same filter after its existing negation checks; the suppression-unaware handicap retains its existing early return. Gorilla Tactics keeps its own Attack boost and move lock. Choice Specs and unrestricted battles retain their normal effects. Suppressing or replacing Gorilla Tactics restores normal item behavior, subject to other item-negation rules. The held item itself remains present.

Key commit: `f70470b888`.

### Adaptive Hidden Power ties

**Committed in `6f319a0f09`:** `GetHiddenPowerTypeInternal` retains all types tied at the highest computed score, discarding earlier candidates when a higher score appears. Move execution uses `SetHiddenPowerType(..., TRUE)` and a single `RandomUniform(RNG_HIDDEN_POWER_TYPE, 0, count - 1)` draw when more than one best type exists. AI damage/effectiveness queries use `SetHiddenPowerType(..., FALSE)`; `GetHiddenPowerType` used by Anticipation is also deterministic. These queries retain a representative best type and do not consume or preselect the runtime roll. Revelation policy, scoring modifiers, and announcement timing are unchanged. Explicit candidate-index overrides pin existing examples; the tied-type regressions exercise all best choices and equal selection probability.

### Route 102 singles

These rules follow moves, abilities and items across trainers. `ScoreTypeChange` compares the best usable attacks in each direction before and after changing all three type slots. It keeps damage-only inference separate from known effects. A current two-hit finish, increased incoming damage or no opportunity to follow up removes the incentive. Preventing a lethal hit, surviving two hits or improving both offense and defense qualifies for the shared probabilistic second point.

- Camouflage uses the runtime terrain or environment type. Its incoming damage preview for the new typing ignores one-use resist berries so a known or inferred attack is evaluated at its repeat damage. The original typing, outgoing damage and Soak retain normal item handling. Hidden coverage and potential replacements do not introduce new threats. Grass with Flower Veil can earn one point against known stat drops. Soak retains its existing super-effective coverage path and considers defensive use when that coverage is absent. Sacrificing damage requires a survival benefit. Mist considers known opposing drops in longer fights.
- The intact Pounce, Poison Powder, Stun Spore and Supersonic set compares poison against a three-hit finish and paralysis against one Pounce. Supersonic gets at most a tie with ordinary best damage under lethal pressure or in a long fight against a paralyzed foe. Generic legality and cure checks still apply.
- Rivalry Entrainment retains the generic ability valuation and usual same-gender penalty. For legal transfers with nonnegative ability value and no immediate finish, a strictly faster user compares median attacks in both directions before and after replacing the modeled ability. Count the setup turn, estimated residual damage and any loss of turn order. Turning a projected loss into a win earns at least +3. A reachable finish that saves a turn without increasing incoming damage earns at least +2. These floors do not stack with the generic value. Otherwise an opposite-gender target with neutral transfer score in a safe longer fight earns +1 with a 50% chance of +2. Use damage-only inference only for attacks. Restore both the battle and AI ability fields after each preview and the cached Speed after checking follow-up order.
- Mud-Slap and Sand Attack skip accuracy bonuses against No Guard and for repeated drops with a two-hit finish. Against a faster lethal attacker, Sand Attack gets no incentive and Mud-Slap gets at most one point for its effect. This keeps the trapped-target bonus from overriding first-use last-chance priority.
- Singles Mud-Slap compares direct hits with one Mud-Slap followed by the best cached attack. When the KO turn is unchanged and accuracy has not already fallen, an opening lead with a living reserve earns at least +2, enough to beat ordinary best damage. Other users keep the usual accuracy bonus. Stronger trapping bonuses and the faster lethal threat exception remain intact. When it costs a turn, a comfortable 2HKO gets no incentive. A losing race retains normal incentives. In other two- or three-hit races and longer races where the delay risks a win, the first drop can only tie ordinary best damage, with a 25/50/75% bonus roll for 2/3/4+ hits. Add 25 percentage points for slot zero with a living reserve before any teammate has been sent out. Longer safe fights retain normal incentives. Repeated costly drops require at least four hits and cannot sacrifice a projected win. These are score chances, separate from move selection.
- Lansat users consider Focus Energy in longer safe fights and avoid duplicating the same critical-hit boost when an incoming hit should trigger the berry.

Focused scenarios live in `test/battle/ai/route_102.c`.

### Route 104 south

- Foe stat scoring includes Cute Charm’s extra stage for enticing moves before Simple or Contrary. Use modeled Oblivious and the runtime check for opposite genders or Heart Scale. In singles, legal Attract from Cute Charm earns no bonus with a two-hit finish. Otherwise it earns +1 with a 50% chance of another point against paralysis or confusion.

With Cute Charm and Attract, either Charm / Fake Tears / Water Pulse or Baby-Doll Eyes / Confide / Tackle activates the singles preference. Eligible Attract gets the second point against paralysis, confusion or a known best attack with no known contact tie. Otherwise it rolls 75%. Outside two-hit finishes, a useful +1 enticing drop enhanced by Cute Charm rolls 75% for +2 in place of the ordinary partial-progress roll. Stronger tactical bonuses keep their usual rules.
- Sound moves earn +1 with effective Throat Spray unless Special Attack is capped or Contrary would reverse the boost. This applies in both formats. Metal Sound still needs a useful damage improvement for separate Special Defense drop credit. Round into Ghost provides none.
- In singles, Sand Veil users get +1 for ordinary Sandstorm setup, falling to zero with a two-hit finish, an incoming KO, or modeled No Guard or Illuminate. When the best modeled incoming attack needs at least three hits even at the setup-defense roll, a 75% roll raises the bonus to +2 instead. Higher weather scores for other synergies remain intact.

The rules follow the mechanics across trainers. See `test/battle/ai/route_104.c` for score checks.

### Route 104 north

- Singles Stockpile, Swallow, Skull Bash and Double Team use one score for the complete set when Skull Bash requires charging. Check move presence separately from usability. Substituting Chilling Water, instant activation, doubles or Dynamax restores ordinary scoring. Retain failure and best-damage checks. Skip the immediate KO and separate Defense bonus for charging.
- Compare modeled incoming damage, residual damage, Leftovers and turn order through release. A marginal second hit gets a Defense preview. Favor an available safe finish, otherwise establish Stockpile and complementary protection. Known Sweet Scent and modeled evasion bypass discourage Double Team. A second evasion stage can compete with charging. Swallow values urgent recovery, partial spending and boosts that survive consumption. Rebuild after the last pile is spent.
- A lead Dottler with a living Stockpile and Swallow Seel in reserve values the first useful Struggle Bug drop and a legal Supersonic before a predicted lethal hit. Ordinary Reflect and switch checks remain in force.
- In singles a remaining trainer HP item gives a weak Tearful Look drop a 50% chance of a second point. Ordinary Aqua Ring gets +1 with time to survive three hits and no two-hit finish. Sweet Scent earns +1 with a 50% chance of another point against a target where a partner's usable move has calculated accuracy below 100%.

See [the first-pass review](../../../analysis/route-104-north-ai.md) and `test/battle/ai/route_104.c`.
