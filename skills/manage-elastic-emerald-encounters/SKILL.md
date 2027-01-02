---
name: manage-elastic-emerald-encounters
description: Audit Elastic Emerald encounter availability and maintain the source-backed EncountersUnreleased spreadsheet population. Use for progression encounter audits, adding newly reachable routes or methods, validating wild encounter source interpretation, changing encounter row mappings, or updating the unreleased encounter worksheet while preserving the released Encounters record.
---

Read `AGENTS.md` for repository conventions. Maintain this skill’s technical guidance when changes affect it.


# Manage Elastic Emerald Encounters

Maintain one source interpretation across the encounter audit and spreadsheet helper. Treat player progression as curated policy and encounter contents as source-derived data.

## Inspect the sources

Read these files before changing behavior:

- `tools/elastic_emerald_helpers/audit_encounters.py`
- `tools/elastic_emerald_helpers/update_encounters_spreadsheet.py`
- `src/data/wild_encounters.json`
- `src/wild_encounter.c` when land-slot boundaries or runtime lookup behavior matter
- `tools/elastic_emerald_helpers/README.md`

Inspect relevant map or species files only when the requested change requires them. If the work changes map/NPC content rather than documentation helpers alone, also load `skills/modify-elastic-emerald-npcs/SKILL.md`.

## Preserve the encounter model

- Keep reachable locations explicit in `AVAILABLE_LOCATIONS`; source data cannot determine progression.
- Keep currently usable methods explicit in `AVAILABLE_METHODS`. Do not include Surf, Rock Smash, or Super Rod until the user says they are obtainable at the audited point.
- Add a route to both the audit policy and spreadsheet row mappings when it belongs in both outputs.
- Use the first matching encounter header for a map, matching runtime lookup behavior.
- Read encounter rates and fishing slot groups from `wild_encounters.json` rather than duplicating them.
- Keep `ChooseFishingMon` and `ChooseWildMonIndex_Fishing` aligned with each rod’s own slot group. Monotype eligibility includes evolutions. Keep the selected slot through reeling and resolve Suction Cups rewards before displaying the no-match message or applying the doubled bite chance.
- Read `MAX_REGULAR_LAND_SLOTS` from `src/wild_encounter.c`; normal land encounters use only those slots.
- Treat later land slots as Monotype candidates. Preserve evolution-based type eligibility used by the spreadsheet renderer.
- Combine alternate floors of one logical location without double-counting availability.

## Maintain spreadsheet mappings

Use the normalized `(Encounter Location, Encounter Type)` pair from Columns A and B as the row identity. Add aliases to `LOCATION_MAPS` only when the displayed wording genuinely has multiple accepted forms, and add each intentionally automated pair to `AUTOMATED_ROWS`.

Update only Column C on existing rows in `EncountersUnreleased`. Preserve existing Columns A, B, and D and never update the released `Encounters` worksheet. Preserve the existing Non-Monotype and Monotype layout and colored `Mono-*` labels.

Map encounter types as follows:

- Grass, Cave, Sand, or a deliberate blank type: land encounters with Monotype output.
- Tree: shaking encounters without Monotype output.
- Fishing: Old Rod and Good Rod only at the current progression point.
- Old Rod: Old Rod only.

Do not create Surfing or Super Rod rows merely because their data exists in source.

## Add a reachable location

1. Confirm the exact map constant and whether multiple maps form one logical area.
2. Add the curated audit `Location`, including method exclusions where necessary.
3. Add the spreadsheet location text mapping and only the row types that already exist or were requested.
4. Check for duplicate map headers and confirm first-match behavior remains correct.
5. Run the static verification below.

Use `_scripted_rows` for gifts and NPC trades. Check map scripts for eligibility, random pools and Monotype exceptions, and `src/data/trade.h` for the exchange. Missing configured trade rows append in A–C. Verify live differences with `--check`. The shared `python -m tools.elastic_emerald_helpers.refresh_unreleased` command checks all three Unreleased tabs and requires `--apply` to write.

## Verify statically

Run from the repository root:

```bash
python -m tools.elastic_emerald_helpers.audit_encounters --by-location
python tools/elastic_emerald_helpers/audit_encounters.py --by-location
python -m tools.elastic_emerald_helpers.update_encounters_spreadsheet --dry-run
python -m py_compile tools/elastic_emerald_helpers/audit_encounters.py tools/elastic_emerald_helpers/update_encounters_spreadsheet.py
```

Compare the direct and module audit outputs when import behavior changes. Inspect the proposed encounter text for the affected rows. Do not run a project build unless the user explicitly requests it.

When implementing encounter changes that affect spreadsheet content, update the live `EncountersUnreleased` worksheet as part of the same task unless the user asks to skip it. Never write to the release worksheet `Encounters`. Keep suggestion and audit tasks read-only.

Run `python -m tools.elastic_emerald_helpers.update_encounters_spreadsheet --check` before writing. It reports only a count. Compare each pending live Column C description with the proposed text and the source changes, using Columns A and B to identify the row. Exclude Additional Details (Column D) and other manually maintained fields from mismatch checks and writes.

Treat unrelated or unexplained differences as possible manual edits, including differences within an otherwise affected cell. Show the user the location, method, live text and proposed replacement, and ask before overwriting those edits. Leave those cells untouched pending approval and apply independently verified changes separately.

The updater without flags writes all pending differences. Use it only when every pending change is in scope or explicitly approved. Otherwise limit the write and row fitting to the reviewed subset. Repeat `--check` and verify any remaining differences are the ones preserved. Report the worksheet, number of descriptions updated and any remaining differences.

Fit changed descriptions after the value batch with `spreadsheet_layout.fit_rows`. Preserve the row height needed by authored notes.

## Current implementation and maintenance notes

Keep progression policy separate from source-derived encounter contents. The encounter audit and spreadsheet helper share an interpretation of the source, but the source alone cannot establish which locations or methods a player can reach at a particular point.

Sweet Scent passes its 50% double-battle chance directly to the immediate ordinary land or water encounter; it never persists into a later encounter. Roamers and Battle Frontier special encounters retain their separate single-battle paths.

## Source map

| File | Role |
| --- | --- |
| `tools/elastic_emerald_helpers/audit_encounters.py` | Availability policy and audit output |
| `tools/elastic_emerald_helpers/update_encounters_spreadsheet.py` | Row mappings and rendered encounter text |
| `src/data/wild_encounters.json` | Species, rates, fishing groups, and map headers |
| `src/wild_encounter.c` | Runtime lookup and `MAX_REGULAR_LAND_SLOTS` |
| `tools/elastic_emerald_helpers/README.md` | Helper usage |

Map/NPC changes have additional context in the [NPC notes](../modify-elastic-emerald-npcs/SKILL.md).

## Availability model

`AVAILABLE_LOCATIONS` and `AVAILABLE_METHODS` represent the progression point under review. Surf, Rock Smash, and Super Rod data can exist before those methods are available. A newly reachable route can therefore require changes to both the audit policy and the spreadsheet mappings.

The runtime uses the first matching encounter header for a map. Rates and fishing slot groups come from the JSON, while the normal land-slot boundary comes from `MAX_REGULAR_LAND_SLOTS`. Later land slots are Monotype candidates, with evolution-based type eligibility in the renderer. Alternate floors can form one logical location without counting that availability more than once.

Use `python -m tools.elastic_emerald_helpers.audit_encounters --split-slots` for the non-Monotype totals in the [split notes](../../docs/gameplay/split-partition.md). This report counts raw slots by their first accessible split, including repeated species and separate cave floors. The Good Rod adds its slot group at Dewford, including when the player returns to earlier waters.

Rustboro City’s trees unlock after Roxanne with FLAG_BADGE01_GET. Keep the Gym 2 assignment specific to shaking in split_encounter_pools. The Lv. 16 sighting is dialogue only. Steven’s Room and Route 109 belong to Gym 3. Ryuji blocks the room entrance until after Brawly, and delivering Steven’s letter unlocks Briney’s trip to Slateport. The other audited Granite Cave floors belong to Gym 2.

Use `python -m tools.elastic_emerald_helpers.audit_encounters --nuzlocke` for the cumulative Monotype maximums in the split notes. Match each encounter area to at most one distinct evolutionary family across the available pools. Combine floors and methods under the same area, and treat regional forms as the same family for dupes. Check each gift map’s region_map_section in map.json before grouping it with outdoor encounters. Birch’s Lab (MAPSEC_BIRCH_LAB) and the Trainer School (MAPSEC_TRAINER_SCHOOL) each have their own allowance. The starter leaves Littleroot Town’s trees available and the egg leaves Rustboro City’s trees available. The Dewford gift shares Dewford Town’s allowance. Use GIFT_FIRST_SPLIT for gift availability independently of wild pools. Each cutoff is optimized independently, so reaching the second cutoff’s maximum may depend on saving an area for a later method. Update `MONOTYPE_AREA_GIFTS` when either gift’s type mapping changes.

Report each cutoff as `(active, total)`. For the active maximum, match Pokémon that have the selected type at acquisition or can gain it within the split under Restricted Mode with level caps enabled. Read the pre-badge caps from `src/caps.c` and apply Restricted minimums and Monotype or region requirements along the evolution chain. For the total maximum, also allow dormant Pokémon whose evolutions gain the type. Run the matching separately because the best choices can differ.

Record the first confirmed accessible split for general methods in `EVOLUTION_METHOD_FIRST_SPLIT` and for used, held, or carried items in `EVOLUTION_ITEM_FIRST_SPLIT`. Record known exclusions in `EVOLUTION_ITEM_BLOCKED_THROUGH`. Evolution stones are blocked through Gym 2, with their later unlocks still to be audited. Keep unverified methods and items dormant. Use `--evolution-at SOURCE:TARGET:SPLIT` for a confirmed species-specific requirement. Level caps, Monotype and region gates, and documented item exclusions still apply.

When replacing Monotype padding, reuse the established [padding targets](../../docs/gameplay/split-partition.md#padding-targets). A species can be used as padding only if it is a designated target for every Monotype where it qualifies, including evolution-based eligibility. Keep starters out of padding pools. If an area already has a target for the affected Monotype, leave the removed slot unused instead of adding another target or another copy. Check guaranteed wild pools, affected Monotype slot weights, and the Nuzlocke maximums.

## Spreadsheet rows

The normalized `(Encounter Location, Encounter Type)` pair in Columns A and B identifies a row. `LOCATION_MAPS` handles accepted location names and aliases; `AUTOMATED_ROWS` identifies the pairs included in automation.

Update only Column C on existing rows in `EncountersUnreleased`. Columns A, B, and D retain their authored content, and the released `Encounters` tab remains a historical record. The rendered text keeps the Non-Monotype/Monotype layout and colored `Mono-*` labels.

| Encounter type | Interpretation at the documented progression point |
| --- | --- |
| Grass, Cave, Sand, or deliberate blank | Land encounters, including Monotype output |
| Tree | Shaking encounters, without Monotype output |
| Fishing | Old Rod and Good Rod |
| Old Rod | Old Rod only |

Add locations using their exact map constants, grouping maps where they form one area and recording method exclusions where needed. Existing source data does not by itself establish a new Surfing or Super Rod row.

## Verification commands

These commands run from the repository root. The two audit forms help compare direct-script and module import behavior; the dry run exposes the proposed row text.

```sh
python -m tools.elastic_emerald_helpers.audit_encounters --by-location
python tools/elastic_emerald_helpers/audit_encounters.py --by-location
python -m tools.elastic_emerald_helpers.update_encounters_spreadsheet --dry-run
python -m py_compile tools/elastic_emerald_helpers/audit_encounters.py tools/elastic_emerald_helpers/update_encounters_spreadsheet.py
```

Focus review on map grouping, duplicate headers, first-match behavior, and the affected rows. Live spreadsheet updates are a separate step after reviewing the dry run.

## Unown form IV guarantees

Randomly generated Unown receive three distinct guaranteed 31 IVs based on their displayed letter. Base-species Unown derive the letter from personality; explicit form species use that form. A–F guarantee HP, Attack, Defense, Sp. Atk, Sp. Def, and Speed respectively, then choose two distinct other stats at random. Question mark chooses any three distinct stats. Exclamation mark chooses one stat from each pair: Attack/Sp. Atk, Defense/Sp. Def, and HP/Speed.

G–Z enumerate triples lexicographically in display order (HP, Attack, Defense, Sp. Atk, Sp. Def, Speed):

| Form | Guaranteed IVs |
| --- | --- |
| G | HP, Attack, Defense |
| H | HP, Attack, Sp. Atk |
| I | HP, Attack, Sp. Def |
| J | HP, Attack, Speed |
| K | HP, Defense, Sp. Atk |
| L | HP, Defense, Sp. Def |
| M | HP, Defense, Speed |
| N | HP, Sp. Atk, Sp. Def |
| O | HP, Sp. Atk, Speed |
| P | HP, Sp. Def, Speed |
| Q | Attack, Defense, Sp. Atk |
| R | Attack, Defense, Sp. Def |
| S | Attack, Defense, Speed |
| T | Attack, Sp. Atk, Sp. Def |
| U | Attack, Sp. Atk, Speed |
| V | Attack, Sp. Def, Speed |
| W | Defense, Sp. Atk, Sp. Def |
| X | Defense, Sp. Atk, Speed |
| Y | Defense, Sp. Def, Speed |
| Z | Sp. Atk, Sp. Def, Speed |

`GetUnownPerfectIVMask` maps display order to the engine’s storage order, where Speed precedes the special stats. Both `SetBoxMonIVs` and template `ResolveIVs` apply the form mask instead of generic species/gift perfect-IV selection, so gift generation does not add a second random triple. Unselected IVs retain their ordinary rolls and may also naturally reach 31. Explicit fixed IVs and authored template values are preserved. Existing Pokémon are not modified retroactively.

The `Elastic-tests: Unown` tests in `test/pokemon.c` cover all twenty fixed combinations, all random-choice possibilities with deterministic seeds, all 28 forms through legacy/wild-template/gift-template creation, and explicit IV overrides.

Run `make check -j4 TESTS="Elastic-tests: Unown"` for the form guarantees and `make check -j4 TESTS="test/pokemon.c"` for the surrounding creation regressions. The Pokémon tests use Elastic’s random/curated Tera defaults rather than upstream primary/secondary-type assumptions. Hidden Power regressions can be selected with `make check -j4 TESTS="*Hidden Power"`; generation overrides in battle tests require `CONFIG_B_*` identifiers in `WITH_CONFIG`.
