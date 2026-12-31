# Elastic Emerald data helpers

These scripts keep spreadsheet/reference workflows beside the source data they read. Run them from the repository root as modules so imports remain stable:

```sh
python -m tools.elastic_emerald_helpers.audit_encounters
python -m tools.elastic_emerald_helpers.audit_encounters --by-location
python -m tools.elastic_emerald_helpers.update_encounters_spreadsheet --dry-run
python -m tools.elastic_emerald_helpers.update_item_acquisition_spreadsheet --dry-run
python -m tools.elastic_emerald_helpers.update_moves_spreadsheet --dry-run --start 0 --end 2
```

## Encounter availability audit

`audit_encounters.py` summarizes the standard and Monotype-only species obtainable
through the current early-game checkpoint. The audited locations and currently
available traversal methods are declared at the top of the script; encounter slot
groups and probabilities are read from `src/data/wild_encounters.json`, and the
normal-mode land-slot boundary is read from `src/wild_encounter.c`. Surfing, Rock
Smash, and Super Rod encounters are currently excluded. Use `--by-location` to see
which standard-mode species each independently counted area contributes.

`update_encounters_spreadsheet.py` updates Column C of existing source-backed rows in
`EncountersUnreleased`. It resolves rows through the configured Column A location
and Column B encounter-type keys, derives normal and Monotype encounters from the
same source data and runtime type-selection rules, and applies the existing colored
Monotype labels. It reads starter, school and Dewford gifts and the Oldale and Rustboro trades from scripts and trade data. Missing NPC trade rows append in A–C. Unavailable encounter methods and the versioned
`Encounters` worksheet are not modified. Run with `--dry-run` to inspect generated
cell contents without credentials or network access.

`update_item_acquisition_spreadsheet.py` uses Column F of
`ItemAcquisitionUnreleased` as a stable automation-tag column. Generic sheet tags
such as `HiddenItem1`, `GroundItem1`, and `MartInventory` are resolved through a
code-side mapping to map item flags, berry-tree IDs, mart definitions, item arrays,
or held-item commands. Source-symbol renames therefore require changes only in the
script. Row-specific code templates preserve explanatory prose, mode conditions,
positional notes, and combined rewards while substituting the source-backed item
names and quantities. Existing tagged rows update only in C. Place each `ADDITIONAL_ROWS` entry in `PROGRESSION_GROUPS` after an existing location/tag anchor. Keep mapping declaration order stable to preserve tags. The helper inserts missing rows with values in A–C and F and moves whole rows to keep notes and images attached. Use
`--initialize-tags` once after establishing new rows, and review `--dry-run` before
running an update. Complex scripted rewards remain untagged until they receive a
stable source mapping, so their manually maintained prose is preserved.

The spreadsheet updater can also be launched directly from this directory:

```sh
python update_moves_spreadsheet.py --dry-run --start 0 --end 2
```

## Trainer documentation

`docs/` is developer-owned. This designated source-driven generator may refresh its existing generated regions as part of relevant authorized trainer changes without a separate documentation request; preserve manual prose. `--check` is read-only. `sync_trainer_docs.py` updates only explicitly tagged generated regions in `docs/gameplay/trainers.md`; it never imports untagged or work-in-progress trainer parties. Each generated region includes trainer battle items when present, battle type, AI flags beyond the default `Smart Trainer`, the class- or route-boss-based pre-battle healing policy, and the party. Party entries document the resolved Pokémon gender from explicit settings, fixed species genders, or the trainer-/battle-type-based personality default. Intentionally shared teams retain the neutral `Trainer default` label when gender is omitted. Manual notes outside those regions are preserved. Use `--check` for a non-writing stale-content check.

The spreadsheet updater reads current learnsets and tutor lists from `src/data/pokemon`. Stable species numbers, curated TM unlocks filtered against the current TM catalog, and all progression split definitions remain in `spreadsheet_config.py`. At runtime, the updater finds each current row from Columns A and B, so inserting or moving spreadsheet rows does not require configuration changes. Columns D–M cover every split from Gym 1 through post-game; each column receives only the level-up, tutor, and TM/HM moves introduced during that split. The dedicated egg-move column receives the complete egg-move list.

## Refresh the three Unreleased tabs

Run from the repository root with the credentials below. The default compares live cells and exits nonzero on differences or errors. Use the individual dry runs above to review content. The apply command updates each tab and reads it back. A failed run can be repeated because the helpers skip unchanged cells.

```sh
python -m tools.elastic_emerald_helpers.refresh_unreleased
python -m tools.elastic_emerald_helpers.refresh_unreleased --apply
```

The moves helper separates nonempty move categories with a blank line and reads Tech Tutor unlocks from the badge checks in `GetNPCTutorMoveList`. Unused arrays are excluded. It batches changed cells, preserves formulas and refreshes level cap headers on full runs. Unmapped forms remain untouched. Review badge assignments in `tm_map` when rewards change. Catalog membership alone does not establish availability.

### Row heights

The three updaters fit changed data rows after writing values. `spreadsheet_layout.py` estimates wrapping from live column widths, font sizes and explicit line breaks, then writes pixel heights. Keep existing item and encounter rows tall enough for authored images and notes. Moveset rows can shrink to 96 pixels to leave space for sprites.

After changing column widths or fonts, run `python -m tools.elastic_emerald_helpers.update_moves_spreadsheet --resize-only` to refit mapped species without rewriting values. Optional `--start` and `--end` select a species slice. The read-only `--check` compares content only.

## Google credentials

Install `gspread` in your local Python environment to perform updates. Put the service-account JSON at `tools/elastic_emerald_helpers/SecretKey.json`, or set `ELASTIC_EMERALD_GOOGLE_CREDENTIALS`/pass `--credentials` with another path. Credential JSON files in this directory are ignored; never commit a real key.

Share the target spreadsheet with the service account's `client_email` before running without `--dry-run`. Use `--start` and `--end` for small batches and review a dry run first.

## Defensive typing STAB wall rankings

```sh
python3 tools/elastic_emerald_helpers/analyze_stab_walls.py
python3 tools/elastic_emerald_helpers/analyze_stab_walls.py -o /tmp/stab-walls.md
python3 tools/elastic_emerald_helpers/analyze_stab_walls.py --format csv -o /tmp/stab-walls.csv --species-output /tmp/stab-population.csv
```

`analyze_stab_walls.py` reads configured species, evolution fields, form tables,
and the type chart directly from the source. It requires Python 3.10+ and `cpp`
(the C preprocessor); it does not compile or build the game. It can run from any
working directory and has no Python package dependencies.

A Pokemon is walled only if **all** its STAB types deal less than neutral damage.
Its best STAB determines its exclusive category: resisted (½×), quad-resisted
(¼×), or immune (0×). For example, a ½×/0× pairing counts as resisted, while a
¼×/1× pairing is not walled. Each category and their sum have a count and a
percentage of the same full population. Results sort by total percentage,
descending, with alphabetical ties.

Species with evolution entries are excluded. Form tables identify the base form;
Megas and other alternate forms qualify only when their typing differs from that
base. Each National Dex number/typing pair counts once, so cosmetic variants and
multiple forms with the same typing do not inflate the population. Type order
does not matter. The optional population CSV makes the denominator auditable.

The report includes all 171 mono/dual combinations of the 18 conventional types.
Stellar, Mystery, and Typeless are always excluded. Abilities, actual move availability,
items, and temporary battle effects do not affect this type-only analysis.

## OHKO thresholds

Run from the repository root with Python 3.10+ and GNU `cpp`. On a fresh checkout,
generate the teachable header with `make src/data/pokemon/teachable_learnsets.h`.
Refresh that header after changing teachable compatibility.

Use `--stats vanilla` to apply Expansion base stats to the attacker and all real
defenders. The default is `--stats elastic`. Both modes use Elastic moves,
abilities, types, battle rules and the same synthetic bulk rungs. The Markdown
heading and JSON `metadata.stats` identify the selected mode.

```sh
python3 tools/elastic_emerald_helpers/analyze_ohko.py Slaking
python3 tools/elastic_emerald_helpers/analyze_ohko.py Slaking --moves "Hard Press" "Ice Punch" --ivs 31 --profiles evless --items none type --output /tmp/coverage
python3 tools/elastic_emerald_helpers/interactive_analyze_ohko.py
python3 -m unittest tools.elastic_emerald_helpers.test_analyze_ohko
```

The interactive helper displays the selected form's supported moves and abilities,
and prompts for nature labels, EV profiles, IVs, items and target scope. Enter
comma-separated choices or `all` (the default). Unsupported moves and abilities
are shown separately and cannot be selected. Nature choices filter the existing
report labels per attacking stat; they are not complete Pokémon nature builds.
For example, Body Press's neutral Defense is labeled Neutral, not Adamant.
Choose `No ability modifier` explicitly for a no-ability benchmark; `all`
selects the form's modeled abilities. Other analyzer assumptions remain unchanged.

The first command writes `slaking_ohko.md` and `slaking_ohko.json` in
`tools/elastic_emerald_helpers/ohko_results/`, creating it if needed. Filename-only
`--output` stems also use this directory; stems with an explicit directory retain
their specified location. The Markdown lists physical and special attacks separately for each EV profile
and nature effect. By default it compares boosted, neutral and lowered stats.
Use `--natures negative` for a lowered attacking stat in each category. For a
Modest encounter, read negative Attack and positive Sp. Atk. Body Press uses
Defense instead: its positive and negative labels are Impish (+Def) and Lonely
(-Def). Use `--nature-labels Impish Lonely` to select those report labels.
When both nature filters are supplied, a scenario must match both. The
interactive helper shows these labels when Body Press is selected, and also
accepts `+Def` and `-Def` as shortcuts.

The helper checks every attacking IV from 0 through 31 by default. For
example, if no item guarantees a KO at 30+ IVs and a booster lowers the
minimum to 14, the booster lists 14+ IVs. Use `--ivs 31 15 0` for a
sampled comparison. With a filter, + refers only to higher tested IVs.

The default evaluates fully evolved forms across all type matchups. Each
species counts once per distinct combination of base stats, types, abilities
and shield state. Weight also matters when a selected move uses it.
JSON lists collapsed names under `metadata.equivalent_forms`. For each move and condition,
copy the move heading and its item lists as a standalone Markdown block.
Each item lists new KOs and lower minimum IVs for each target and ability. The steps are no item, type booster
or Expert Belt, Life Orb or Gem, Choice item, Iron Ball, Wide Lens and
Zoom Lens. Filtering items skips steps. Paired items share one heading.
`14+ IVs (Life Orb 12+)` means either item works from 14 IVs and Life Orb
also works from 12. A note after a name applies to that target unless it
specifies a trailing group. “Only” means the other item has no qualifying
tested IV. A bare name covers all abilities. Parentheses
list the abilities required for a particular result. A form can reappear at lower IVs or with another
ability.

Focused reports show the first damage range and later guaranteed KO gains.
Rung reports keep improved ceilings.
JSON retains separate thresholds. Gems boost base power once by 30%.
Life Orb and Expert Belt modify final damage, so rounding can differ.
Expert Belt results only include hits that remain super effective after
applying both defender types and modeled abilities.

Recoil, self-inflicted stat drops and conditional attacks are listed separately.
Use `--no-pre-status` to exclude pre-burned and pre-poisoned Facade while
keeping the healthy version.

Sand Stream gives Rock types 1.5× Sp. Def. Snow Warning sets hail, which
gives Ice types the same 1.5× Defense boost as snow. Weather damage is
excluded. Form activation, full turn order and survival are outside the model.

Only attacks certain to hit contribute to KO counts. Accuracy abilities apply
before the held item. The default tries Wide Lens (`--items wide`) from 90%
and Zoom Lens (`--items zoom`) from 80% when an accuracy boost is needed.
A lens occupies the item slot. Zoom Lens requires a strictly faster target
at neutral Speed, 31 IVs and 0 EVs against the user's minimum Speed at 0 IVs,
0 EVs and a Speed-lowering nature. This separate check assumes equal priority
and a target that acted without switching. It does not apply to `--rungs`.
The actual encounter's Speed and nature may differ. Target-specific accuracy
exceptions such as No Guard appear separately.

For individual damage ranges or the historical ladder, run

```sh
python3 tools/elastic_emerald_helpers/analyze_ohko.py Slaking --moves "Fire Punch" "Ice Beam" --defenders Abomasnow Tyranitar --profiles evless --output /tmp/matchups
python3 tools/elastic_emerald_helpers/analyze_ohko.py Slaking --rungs --output /tmp/ladder
```

In the default JSON, scenario `required_stat[i]` is the minimum attacking
stat before item and ability multipliers for `metadata.targets[i]`. A null
entry means blocked or not certain to hit. The `accurate_targets` indices
identify eligible cases, with null indicating universal accuracy. Compare
the threshold with each result's `attack`.
Each move records effectiveness in the same order and weight-based moves
record target power by attacking ability. Named defenders add exact damage
ranges under `results[].actual`. See the [skill](../../skills/elastic-ohko-thresholds/SKILL.md)
for the separate ladder format and assumptions.

Use `--help` for filters. The move pool uses the form's level-up, teachable
and egg arrays. The cutoff affects level-up moves only. Check JSON exclusions
for unsupported effects and abilities. Each AI heading assumes unrevealed moves with `AI_FLAG_ASSUME_STAB`, no move
omniscience and no charge skip. Hidden STAB informs damage estimates without
revealing the move.
