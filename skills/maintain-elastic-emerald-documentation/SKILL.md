---
name: maintain-elastic-emerald-documentation
description: Maintain Elastic Emerald feature references, change history, AI documentation status, and repository skill organization. Use for cross-topic documentation maintenance or reorganizing agent guidance; use the topic skills for system-specific workflows.
---

# Maintain Elastic Emerald Documentation

Read `AGENTS.md` and use its topic routing. The developer owns `docs/`. Preserve authored gameplay and design prose against direct LLM edits unless explicitly instructed. Designated source-driven documentation tools may refresh their generated sections as part of relevant authorized source changes; preserve manual prose and the tool’s defined scope. Narrow, factual updates to existing technical documentation directly affected by requested code changes are appropriate; updating `docs/tutorials/ai_flags.md` with changed flag behavior is one example. New agent summaries and history belong in `skills/`; task-specific working analyses belong in `analysis/`.

## Documentation ownership

- Maintain [the feature reference](references/feature-reference.md) as concise descriptions of current functional features and player-visible rules. Update existing descriptions only when functional behavior changes. Do not add standalone bugfixes, repair narratives, commit histories, or test inventories.
- Maintain [change history](references/change-history.md) as brief outcomes of additions, changes, and repairs. Use verified implementation commit IDs or `Commit # pending` when the ID has yet to be verified. When maintaining history, reconcile existing pending labels against local Git history: inspect the implementation diff rather than relying only on commit subjects, use the commit that actually contains the change, and retain `Commit # pending` where the implementation commit ID is still unknown. A commit-attribution review does not advance a full gameplay-audit baseline.
- Treat [gameplay documentation](../../docs/gameplay/README.md) as developer-owned design context. Report discrepancies without editing it unless instructed. Maintain [the AI summary](../modify-elastic-emerald-ai-logic/references/behavior-summary.md) as agent reference material with accurate documentation status.
- Keep working audit reports such as the [Tier Points discrepancy analysis](../../analysis/tier-points-discrepancy-analysis.md) in `analysis/` and link them from the matching skill. Keep reusable procedures and established technical contracts in skill references. Preserve authored gameplay documents and inherited upstream manuals in `docs/`. When relocating references, preserve pending changes, rebase relative links, update skill routing and consumers, and remove moved entries from the mdBook index.
- For bugfixes, update history and the relevant topic skill or supporting reference. Restoring expected behavior does not warrant a new feature entry. Keep actionable merge-breakage lessons in the [upgrade reference](../merge-upgrade-helper/references/upstream-upgrades.md). Do not create verbose feature archives.

## Topic guidance

Keep documentation proportional to the change. Skills and their technical references should capture reusable procedures, broad patterns, and shared contracts. Minor instance-level content changes, such as adding a TM reward to one trainer, do not require named sections in a topic skill or additions to the feature reference. Record those outcomes briefly in change history when useful. A general lesson discovered during the same task, such as shared TM quantity display behavior, belongs in the relevant topic skill without retaining a separate description of the individual NPC.

Use the topic skills routed by `AGENTS.md`. Fold new task procedures and technical contracts into the relevant skill or its supporting references. Write skill instructions as direct guidance and references as neutral factual descriptions. Avoid first-person narration or wording that implies the agent authored the developer’s design. Preserve attribution when it identifies actual design ownership. Link shared material rather than maintaining duplicate copies. Read only the references needed for the task.

Preserve current guidance on matchup commitment, adaptive Hidden Power, Unown IV guarantees, and Expansion 1.17.1 integration when reorganizing files. Historical skill text is not authority for superseded behavior.

The [source-backed documentation helpers](../../tools/elastic_emerald_helpers/README.md) and [learnset tools](../../tools/learnset_helpers/README.md) retain their usage documentation alongside the tools. The historical two-species comparison ranks pre-evolution moves as Level-up. Keep historical learnset analyses on the shared PoryMoves loader so they exclude `elastic.json` by default and support `--include-elastic` consistently.

For learnset testing, Debug → Party → Reset Level-Up Moves applies `GiveMonInitialMoveset` to each non-Egg party member. The debug action clears PP bonuses separately because the helper only replaces moves and their current PP.

Debug → Party → Edit Pokemon → Set Triumph Points edits only `MON_DATA_TRIUMPH` for the selected non-Egg. The range ends at `MAX_TRIUMPH_COUNT`. Confirming a value replaces `TRIUMPH_REWARD_CLAIMED` if present and leaves ribbons and previously awarded rewards unchanged.

Curated and personality-based Tera assignment is implemented by `GetCustomTeraType` and `GetTeraTypeFromPersonality` in `src/elastic_emerald_curated_tera.c`; Pokémon creation and unset stored Tera types call the shared assignment logic.

## TM/HM catalog and save layout

Append assignments to `FOREACH_TM` in `include/constants/tms_hms.h` to preserve existing TM numbers. The numbered IDs in `include/constants/items.h` cover 170 TMs, with TM101 onward in a separate range after the original items. An unused numbered ID becomes a move-specific alias when its move is listed. Update item metadata in `src/data/items.h` and teachable compatibility when assigning a move. The extended entries start with shared placeholder metadata.

Each TM/HM pocket slot in `struct Bag` costs four bytes of SaveBlock1. Check the flash limit in `src/save.c` and the bag menu's stack count including Cancel when changing capacity. A layout change requires a new main save sector signature unless there is an explicit migration. Use `MAIN_SAVE_SECTOR_SIGNATURE` in `src/save.c` to version the current layout.

Medicine and Mega Stones use ordinary encrypted item slots in `struct Bag`. Both use the shared PC item storage, which deposits eligible items by ID and withdraws them into their assigned bag pocket. Set the pocket in `src/data/items.h` when adding medicine or a Mega Stone. Medicine includes the recovery and training consumables listed in the [bag pocket reference](references/feature-reference.md#bag-pockets). Review the item menu display order and the catch tutorial's Medicine-to-Poké Balls transition when changing pocket order.

## Persistent script state

For new Emerald flags and vars, first look for generic unused persistent slots in `include/constants/flags.h` and `include/constants/vars.h`. Check references, numeric ranges and reset behavior. Preserve location placeholders and slots with dedicated purposes. The additional ranges at `CUSTOM_FLAGS_START` and `CUSTOM_VARS_START` reserve 256 bits and 64 halfwords respectively. Use free offsets there when existing slots are unsuitable. Preserve saved IDs or migrate existing state, including flag IDs in saved object templates. Keep legacy offsets reserved while compatible saves can still use them.

## Verification

Check changed links, source references, skill metadata, and diffs. Use static verification; ROM and test builds require an explicit request. The project test prefix is `Elastic-tests: `. State what remains unverified.

For threshold-dependent behavior, compare inputs that cross the threshold and assert the resulting effects. Cases that remain in the same band cannot establish modifier ordering.
