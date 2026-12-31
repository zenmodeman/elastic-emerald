---
name: modify-elastic-emerald-npcs
description: Add, change, diagnose, review, suggest, or document Elastic Emerald overworld NPCs, ordinary trainers, optional encounters, and route bosses. Use for NPC team design suggestions based on their dialogue, map object placement, NPC or trainer scripts, Poryscript conversion, trainer-party or trainer-slot changes, route-boss prerequisites and rewards, Restricted/Resource/progression gates, runtime trainer-level scaling, pre-battle healing, item-gift storage behavior, and related trainer documentation.
---

Read `AGENTS.md` for repository conventions. Maintain this skill’s technical guidance when changes affect it.


# Modify Elastic Emerald NPCs

## Core workflow

1. Read the repository `AGENTS.md`, inspect `git status`, and preserve unrelated changes.
2. Trace the complete feature: map object, script entry point, trainer ID and party, prerequisite flags, reward state, mode gates, rematches, runtime helpers, and documentation.
3. Prefer existing infrastructure and unused slots over expanding fixed tables or save structures.
4. Edit source files, regenerate derived files, and use static checks only unless the user explicitly requests a build.

## Map objects and local IDs

- Add or move overworld objects in the map's `map.json`; do not hand-edit generated `events.inc`.
- Choose coordinates by inspecting nearby objects, elevations, collision/layout data, and map connections. Confirm that the new object does not block progression or overlap another event.
- Regenerate the map output with `tools/mapjson/mapjson map emerald <map.json> data/layouts/layouts.json <map-directory>` when needed. Generated map includes may be ignored by Git but still need regeneration for local verification.
- Use a map-specific local-id name when persistent object manipulation requires one. Avoid generic global local-id symbols that can collide. Omit a named local ID when the script does not need to address the object.
- Use `TRAINER_TYPE_NONE` for a route boss that must run prerequisite, mode, consent, or reward logic before starting its battle.
- Gate coordinate triggers on the progression state that owns the intended milestone. Keep reward flags separate from map state used by unrelated path blockers.

## Poryscript source ownership

- If new NPC logic is added to a map that has `scripts.pory`, edit the `.pory` source and regenerate `scripts.inc`.
- If the map has only `scripts.inc`, create `scripts.pory` rather than growing new hand-written assembly logic. Keep unaffected legacy assembly in a `raw` block or a clearly named raw include, and implement the new NPC logic in native Poryscript.
- Ensure only one definition exists for every migrated script and text label. Remove obsolete legacy logic instead of hiding it behind assembler `.if 0`: the character preprocessor reads string contents before the assembler evaluates conditionals, so malformed escapes or unsupported characters inside a disabled block can still fail the build.
- In function-style Poryscript, write argument-bearing commands as calls, such as `setflag(FLAG_NAME)`, `giveItem(ITEM_NAME)`, and `trainerbattle_no_intro(TRAINER_ID, DefeatText)`.
- Compile both the checked-in output and a `/tmp` output with:

  `tools/poryscript/poryscript -i <scripts.pory> -o <output> -fc tools/poryscript/font_config.json -cc tools/poryscript/command_config.json`

  Compare the generated files to confirm source/output consistency.
- For full conversions, compare generated instructions and strings by label against the original. Native `mapscripts` tables get generated local names and may move. Check external references before replacing old table labels. If a script ends in an unconditional jump to the immediately following global entry, placing `EntryName(global):` inside the same script preserves both entry points without an implicit trailing `return`.

## Trainers and route bosses

The [damage calculator](../../tools/calc/README.md) reads trainer presets from `trainers.party` at startup. Fully omitted movesets follow the configured level-up table. Verify runtime ability rolls, level scaling, evolutions and mode substitutions separately.

- Before adding a trainer ID, inspect `include/constants/opponents.h`, rematch tables, Match Call data, and `src/data/trainers.party`. Reuse an explicitly unneeded trainer slot when the fixed trainer count should not grow.
- When repurposing a rematch slot, update the old trainer's rematch table so it no longer resolves to the reused ID. Give the reused constant a descriptive name when practical, while preserving its numeric value.
- Define parties in `src/data/trainers.party` and regenerate `src/data/trainers.h` using the current Makefile's targeted trainerproc generation rule. Treat `trainers.h` as generated.
- For route bosses, add the trainer to `IsRouteBossTrainer` when the intended treatment includes the full pre-battle heal.
- Gate the battle using the actual defeat flags for every required trainer, including trainers in connected interiors. Shared double-trainer IDs should be checked once.
- Check the boss's defeated flag before time-limited or Restricted-mode gates so an already-defeated boss remains conversational.
- Use `FLAG_RESTRICTED_MODE` together with the requested progression flag to close a bounded reward encounter. Do not apply that cutoff outside Restricted Mode unless explicitly requested.
- Ask for battle consent after prerequisites pass. Keep decline, not-ready, restricted, defeated, and reward outcomes explicit and terminating.

## Trainer-party suggestions

- Read the trainer's intro, defeat, and post-battle dialogue before suggesting Pokémon. Treat characterization, occupation, location, visual jokes, and stated interests as meaningful selection factors rather than relying only on trainer class.
- Refresh `tools/elastic_emerald_helpers/trainer_set_analysis.md` with `python3 tools/elastic_emerald_helpers/analyze_trainer_types.py` when its source documentation may have changed.
- Prefer diversity in this order: an unused species; a used species with an unused ability for that species; a repeated species-and-ability combination only when theme, progression, battle design, or team cohesion justifies it.
- Use the analysis's species-and-ability counts when comparing otherwise suitable candidates. Do not reject a strong dialogue-driven choice merely because it repeats; explain why the repeat earns its place.
- Favor lesser-covered types when they fit the NPC and encounter. Audit the combined type profile of trainers in the same location so nominal species diversity does not produce repetitive battles or excessive local representation of one type.
- Allow a reasonable density of types inherent to the setting or trainer classes, such as Water on a beach. Reduce avoidable saturation through secondary typings and non-obligatory party slots rather than stripping away the location's identity.
- Inspect status-move usage and unused status moves for additional variety. Prefer candidates that can legally and appropriately use uncovered or less-covered status moves at the intended level, without forcing a poor thematic choice or an oppressive early-game set.
- Account for the trainer's battle format, expected level, nearby parties, rematches, player progression, and team size. Present the thematic and mechanical reason for each suggested Pokémon and call out deliberate repeats.
- Use `python3 tools/elastic_emerald_helpers/analyze_baxcalibur_matchups.py` to reproduce the named level-50 Mega Baxcalibur matchup cases. Recheck move effects, item and ability timing, and switch bait when adapting a case to a trainer battle.
- Run `python3 tools/elastic_emerald_helpers/analyze_baxcalibur_special_matchups.py` for the special-attacker two-hit cases and Assault Vest comparison. Evaluate every first-hit roll when an opposing Sitrus Berry can change the KO threshold.
- The [BST-capped matchup pool](../../analysis/baxcalibur-two-hit-move-pool.md) records screened moves, bait examples, and the calculator for those trainer sets.
- Use `python3 tools/elastic_emerald_helpers/analyze_baxcalibur_protect.py` for the three-crit special-attacker cases. The damage model assumes Baxcalibur has Protect. Check the generated teachable list and current move sources before treating the line as playable.

## Level scaling

- Do not duplicate trainer parties solely for progression-based level changes.
- Centralize runtime scaling in `GetTrainerLevelModifier(trainerNum)` and apply its result when each trainer Pokémon is created. Cap the resulting level at `MAX_LEVEL`.
- Include all applicable base and rematch IDs. Confirm whether the route boss itself belongs to the scaling group.
- Make cumulative progression explicit. Independent achieved flags should contribute independently when later milestones add to earlier bonuses.
- Record the exact trigger and cumulative modifier in this skill or its supporting references. Directly edit authored prose in `docs/gameplay/trainers.md` only when explicitly instructed; source-driven generated sections may be synchronized as part of relevant trainer changes.

Schoolkid Jimmy gains two levels after the Petalburg Woods grunt (cap 13) and two more after Darren (cap 15). The bonus stays at +4 after Roxanne. Use the defeat flags so disabling level caps does not grant the bonus early.

## Conditional trainer move swaps

- `PP Ups: 0/0/3/0` in `trainers.party` maximizes PP for the third move. Keep the values aligned when reordering moves. A replacement inherits the slot’s bonus. Check both the packed bonus and starting PP on the generated party, including unchanged recovery moves.
- The trainer control tests use separate parties in `test/battle/trainer_control.party`. Keep the tested PP bonuses in sync with the intended slots, including moves retained after a swap.
- For teams with [moveset-specific scoring](../modify-elastic-emerald-ai-logic/SKILL.md#moveset-specific-scoring), check which matchups break the required combination and review the fallback scoring.
- Configure opponent-only swaps in `ApplyConditionalTrainerMoves` in `src/battle_setup.c`. Match trainer ID, species and original move, then require either the configured Monotype or an optional player party type. Darren’s Seel uses Chilling Water in Mono Steel or when any non-Egg party member has Ghost as either species type, including fainted members. Tiana checks only Mono Ghost. Swaps fill the original slot with the replacement at full PP using that slot's PP bonuses.
- List affected base moves by trainer and species in `CONDITIONAL_MOVES` in `sync_trainer_docs.py`. The generator adds a literal asterisk. The developer authors matchup details in the fight's manual notes.

## Rewards and flags

For trainer prize calculations, count five times the user's level for each successful Pay Day from either side. Happy Hour doubles the prize and coins once. On a whiteout, add Pay Day coins to the normal penalty before applying Happy Hour and the wallet cap. Amulet Coin only multiplies winnings. Make It Rain and G-Max Gold Rush share the coin handler but do not contribute to whiteout losses.

- Each ordinary trainer ID reserves one defeat-flag bit in SaveBlock1. Emerald reserves 1,120 IDs through `MAX_TRAINERS_COUNT_EMERALD`. Increasing the reserve shifts system and daily flag IDs and the synthetic partner ID base. Version the save layout when changing it.

- Do not allocate a permanent flag solely to remember a route-boss reward when the trainer-defeated flag already makes the battle and reward one-shot.
- Give a one-shot reward immediately after the successful trainer battle. Use an extra reward flag only when the design explicitly requires later retry, independent collection, or a reward state that cannot be derived from existing progression.
- Scripted `additem`/`giveItem` uses the project-wide Bag-then-PC fallback through `AddBagItemOrPC`. Important items and Battle Pyramid inventory must not be diverted into normal PC item storage.
- Cover every Bag pocket in both switches in `data/scripts/obtain_item.inc`. An unmatched case can end the calling script after delivery and skip a one-time gift flag.
- Preserve `VAR_RESULT`: success means either Bag or PC accepted the full quantity; failure means neither applicable destination could accept it.
- For one-time sales, check funds before `giveitem` and charge and set the purchase flag only on success. The early Mint collectors charge ¥1,000 per Mint at the ¥500 Mart price. Keep their batch totals and prompts at twice the regular unit price in `src/data/items.h` times the quantity.
- Keep standard obtain-item messaging accurate when fallback sends the item to the PC. If both destinations are full and no retry state exists, explain the failure in the NPC script.
- Prefer generic unused persistent flags for new one-time events. Follow the [allocation and save compatibility guidance](../maintain-elastic-emerald-documentation/SKILL.md#persistent-script-state) before reusing an ID.

## Documentation and verification

- Document reusable NPC scripting patterns and shared technical contracts here. Ordinary instance-level changes, such as a single trainer’s TM reward, do not warrant a named skill section or a feature-reference addition; a brief change-history entry is sufficient when recording them. See [documentation scope guidance](../maintain-elastic-emerald-documentation/SKILL.md#topic-guidance).

- Keep prerequisites, mode cutoff, reward, level scaling, reused-slot caveats, and route-boss healing in this skill or its supporting references. Directly add or update authored prose in the corresponding `docs/gameplay/trainers.md` section only when explicitly requested. Synchronize designated generated party blocks for relevant source changes.
- For relevant trainer changes, run `python3 tools/elastic_emerald_helpers/sync_trainer_docs.py`, followed by `--check`, to refresh existing `trainer-party` blocks. Adding new documented sections or markers requires an explicit documentation request; preserve manual prose.
- Use targeted source generation where needed; do not invoke broad build targets or ROM/test builds unless requested.
- Use `rg` to audit trainer IDs, flags, script labels, rematch references, and stale reward logic.
- Run `git diff --check` and inspect the complete relevant diff. Distinguish pre-existing whitespace warnings from new ones.
- If the work changes battle-AI behavior rather than only trainer content, also load `skills/modify-elastic-emerald-ai-logic/SKILL.md` and follow its documentation requirements.

## Current implementation and maintenance notes


## Trainer identity and route bosses

A route boss with prerequisites, consent, or rewards uses `TRAINER_TYPE_NONE` so its script controls entry into battle. `IsRouteBossTrainer` supplies the full pre-battle heal. Prerequisites include the actual defeat flags for the relevant trainers.

In Restricted Mode,  Route Bosses often cannot be battled after a certain progression point.

## Party design

`trainerproc` leaves an unspecified Pokemon gender at zero. The shared trainer generator retains the previous defaults: personality low byte `0x88` for a male trainer in singles, `0x78` for a female trainer in singles, and `0x80` for other battle types. Explicit Pokemon genders override these values; partners retain random unspecified genders. Keep this contract when updating the generator API. Nature adjustment keeps that low byte and avoids unsigned personality wraparound by shifting by a full nature cycle.

When trying to figure out the right Pokemon to use for a trainer, their existing intro, defeat, and post-battle dialogue is helpful. The NPC's location and trainer class also is a big factor.


 The diversity report is refreshed with:
```sh
python3 tools/elastic_emerald_helpers/analyze_trainer_types.py
```

Use this report to identify underrepresented types that fit the trainers. For otherwise suitable candidates, prefer an unused species, then an unused ability on a used species, then a repeated species/ability pairing when it fits the theme or battle design.


## Scaling and rewards

Runtime level scaling lives in `GetTrainerLevelModifier(trainerNum)` and is applied when trainer Pokémon are created, capped at `MAX_LEVEL`. This avoids duplicate parties solely for level changes. Base/rematch IDs and route-boss membership determine the affected group; independent progression flags can  cumulative bonuses. Record those triggers and contributed totals in this skill or its supporting references; `docs/gameplay/trainers.md` remains developer-owned.


## Documentation and review

Trainer notes should cover prerequisites, mode cutoffs, rewards, scaling, reused slots, and healing. For relevant authorized source changes, synchronize existing generated parties inside `trainer-party` markers with:

```sh
python3 tools/elastic_emerald_helpers/sync_trainer_docs.py
python3 tools/elastic_emerald_helpers/sync_trainer_docs.py --check
```


## TM/HM reward maintenance

### TM quantities and mode-dependent display

- For common item balls, set the Resource Mode quantity in `movement_range_x`. `GetItemBallAmountFromTemplate` awards one TM outside Resource Mode.
- Give the intended Resource Mode TM quantity in every mode. A request such as “six in Resource Mode” means `giveItem(ITEM_TM_LUCKY_CHANT, 6)` unconditionally, unless the user explicitly requests different stored quantities.
- Do not branch on `FLAG_RESOURCE_MODE` just to change a TM reward's quantity. Outside Resource Mode, TMs are reusable, their Bag quantities are hidden, and the shared obtain-item display presents a single TM. Resource Mode displays the actual quantity.
- The developer keeps dialogue involving variable items or TMs often independent of the quantity, because the quantity varies based on mode, and the amount displayed already varies based on mode options.
- The shared implementation is in `src/item.c`: `GetItemImportance` determines mode-dependent TM importance, and `GetItemDisplayQuantity` / `NormalizeObtainedItemQuantityForDisplay` normalize obtain-item display. These rules apply to TMs; do not infer the same quantity policy for other consumable rewards or HMs.


The active machine set has 80 TMs and no HMs. TM78 Cut, TM79 Flash, and TM80 Rock Smash retain their former item IDs (682, 686, 687) and receipt flags. Their NPCs award 8, 10, and 6 copies respectively, with two extra copies when `VAR_MONOTYPE != TYPE_NONE`. Retired machine rewards, shops, and item balls use `ITEM_TM_TERA_BLAST` as a temporary placeholder. Edit `include/constants/tms_hms.h` and matching `src/data/items.h` entries together. Preserve every retained TM's existing number and item ID. Fill retired TM slots with additions before appending the remaining additions; never compact the retained entries. Compatibility remains owned by `all_learnables.json`. Placeholder rewards do not establish final placements or final NPC dialogue.

## Secondary attacking IV service

The Tech House expert uses exact-species lists in `src/data/weak_split_max.h`. `GetWeakSplitMaxStat` rejects invalid party slots and Eggs, sets `VAR_TEMP_1` to `STAT_ATK` or `STAT_SPATK`, and buffers the stat name in `gStringVar2`. Eligibility is independent of current IVs; after confirmation, `TrainMaxIV` raises only that IV and recalculates stats, or returns false for the already-maximized text. Keep the lists disjoint; Attack takes precedence if they overlap. Evolutions and alternate forms need explicit entries.

Follow the configuration-driven testing guidance in [AGENTS.md](../../AGENTS.md). `test/weak_split_max.c` includes the eligibility configuration directly: parameterize eligible-species checks from both arrays and derive unlisted fixtures from their complement. Assert stat selection, labels, Egg and invalid-slot rejection, chosen party member, stat recalculation, and preservation of other IVs independently of list membership. Routine eligibility edits should not require copying species or counts into tests.

When adding party compatibility labels in `RenderPartyMenuBox`, declare `DisplayPartyPokemonDescriptionData` in the forward-declaration block because its definition follows the renderer.

Register asynchronous party-selection specials with `waitstate=1` in `data/specials.inc`, matching `ChoosePartyMon`. The `special` assembly macro emits the pause automatically; the shared party-menu return callback resumes the script after selection or cancellation. Omitting this flag lets dialogue and eligibility checks execute during menu opening.

## Tech and Pokémon Center tutor menus

Center arrays ending in `TutorRestricted` are withheld in Restricted Mode, including the eight-badge League array. Keep badge mappings in `tools/elastic_emerald_helpers/source_data.py` aligned with the runtime gates. Keep follower-only lessons in `compatibilityOnly` in `special_movesets.json` so the generator can check compatibility without listing them in the generic tutor relearner. The moves spreadsheet uses the first eligible level and preserves independent level-up lessons.

Both tutors use `src/move_center_tutor.c`. After `LoadMoveRelearnerMovesList` installs the default template, assign the tutor cursor callback before `ListMenuInit` runs it. Share description rendering through `DrawMoveMenuDescriptions`. Each menu owns its category icon and contest hearts, including on return from move replacement.

Initialize `STR_VAR_3` with a terminated move label before expanding `gText_TeachWhichMoveToPkmn`. Expand and print through `gStringVar4`. An untouched string variable contains zero bytes, while the text engine expects `EOS` (0xFF). Expanding into an adjacent buffer can overwrite memory while reading back the prompt.

## Berry patches on existing saves

Set pregenerated berries in `src/data/berry_trees.h`. Keep tree IDs stable across releases. New games use these defaults. Map entry and Continue refresh only ripe trees with `stopGrowth` still set and a changed berry or out-of-range yield. Use `ItemIdToBerryType` because item order differs from berry ID order.

For every new patch or conversion of empty soil, decide explicitly how older saves should receive it. An unused save slot looks like harvested soil. The refresh skips both to avoid replenishing harvested resources. If older saves need the new trees, arrange a patch-specific one-time trigger that those players can still reach. Check existing triggers such as Plenny in Dewford Town when changing defaults.

## Hoenn Union Room and specialist tutors

The middle desk in each Hoenn Center uses `UnionRoom_Entrance`. Keep the Pokédex gate there. The dynamic warp stores the return position and origin map. In `data/maps/UnionRoom/scripts.pory`, configure both visitor graphics in `UnionRoom_SetVisitors` and route their interactions by the same origin in `VAR_TEMP_0`. Unconfigured origins hide both visitors with `FLAG_TEMP_1`. Keep the other six wireless local IDs hidden with `FLAG_TEMP_2` while the avatar code references them. Check visitor graphics against the Emerald entries in `src/data/object_events/object_event_graphics_info_pointers.h`. The shared enum includes FRLG-only sprites. Emerald uses `OBJ_EVENT_GFX_MAN_3` for male Cooltrainers. `data/text/cable_club.inc` has shared first-visit dialogue.

For party trades, reject `VAR_0x8004 >= PARTY_SIZE` after `ChoosePartyMon`. Its cancel value is `PARTY_SLOT_CANCEL`. Keep the selected slot in `VAR_0x8004` and the trade ID in `VAR_0x8005` through creation and animation.

After validating the offered Pokémon, call `EventScript_DoInGameTrade` before setting completion flags. The shared script ends the interaction on refusal. The `ingame_trade` macro also supports `PC_MON_CHOSEN`. Compare the actual offered species and the incoming species including future evolutions for Monotype. For party trades, preflight PC space, Mail and remaining usable party members when the replacement exceeds the Tier Points cap. Box the received slot after the scene so its nickname and party index remain valid throughout the animation.

Finn accepts a Hoenn Zigzagoon or Linoone with an Effort Ribbon. Use `ChosenMonHasEffortRibbon` after validating the party slot and species. The ribbon can come from Slateport or reaching the Triumph cap, and stays after claiming the IV reward.

The Oldale Follow Me tutor uses a dedicated party action so the compatibility labels and teaching decision share the species and Triumph check. Only scores from 20 through `MAX_TRIUMPH_COUNT` qualify. The claimed-reward sentinel is outside that range. Teaching spends no points and leaves normal teachable lists unchanged. Below 20, selecting a Sentret or Furret returns `FOLLOW_ME_TUTOR_UNQUALIFIED` with its party slot in `VAR_0x8004`. Branch on that result before `Script_BufferChosenMonTriumph` replaces it with the point total.

Pokémon followers are enabled globally. The offline Union Room uses normal indoor follower rules. Keep space for the first live party Pokémon during scripted movement. Use `FLAG_TEMP_HIDE_FOLLOWER` only on maps that need to suppress it. Indoor sprites larger than 32×32 are already excluded by `UpdateFollowingPokemon`.

Route the runtime party follower by `OBJ_EVENT_ID_FOLLOWER` to `EventScript_Follower` before looking up map templates or Trainer Hill opponents. Static overworld Pokémon keep their own map scripts.

### Effort Ribbon and Draco Meteor

Keep the Triumph ceremony before the Tier Mode deposit check. The pending scene, pending Draco Meteor offer and permanent unlock occupy the three former spare bits beside move 4 in Pokémon substructure 1. Keep the follower roll independent of gift availability and dispatch gifts first. Set species thresholds in `sDracoMeteorLevelOverrides` in `src/event_object_movement.c`. Zero allows offers starting at level 50. Nonzero overrides require a level strictly above the configured value. Eligibility requires current Dragon typing, teachable compatibility and the normal Restricted Mode teaching check. Keep the personal unlock in both level-up relearner queries.
