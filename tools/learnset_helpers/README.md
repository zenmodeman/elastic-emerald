# Learnset helpers

Historical analyses skip the ROM hack's custom `elastic.json` dataset by
default. Pass `--include-elastic` to include it. The option also applies to
`make_standout_flourishes.py` when generating its learnset analysis.

## Teachable compatibility

`make_learnables.py` reads every PoryMoves JSON file and generates the combined
learnables for all species. For a targeted compatibility change, generate to a
temporary file and preserve unrelated differences when updating the tracked
`src/data/pokemon/all_learnables.json`. Every input must be valid JSON.

```sh
python3 tools/learnset_helpers/make_learnables.py tools/learnset_helpers/porymoves_files /tmp/all_learnables.json
make src/data/pokemon/teachable_learnsets.h
```

After updating the tracked learnables, regenerate the ignored teachable header.

## Unconvention first-stage level-1 moves

`first_stage_level_one_moves.py` scans the selected PoryMoves datasets for level-1 moves on Pokémon that can evolve and have no pre-evolution. It uses the move’s usual learn level elsewhere as an explainable proxy for move calibre. Level-0 evolution moves are excluded, and the thresholds can be adjusted from the command line.

```sh
python3 tools/learnset_helpers/first_stage_level_one_moves.py
python3 tools/learnset_helpers/first_stage_level_one_moves.py -o reports/early_moves.md
```


## Single-Pokémon move analysis

`mon_move_analysis.py` reads the selected `porymoves_files/*.json` game datasets and
combines the level-up learnsets for one Pokémon. If a move appears in multiple
datasets, the script reports the arithmetic mean plus the minimum and maximum
observed levels. Level 0 evolution-move records count toward those ranges. It also reports
standout level-up, egg, and total-learnset moves relative to fully evolved
Pokémon of each of the Pokémon's types and its exact dual type, when applicable.
Immediately after the combined level-up table, it reports deduplicated move
deltas against all pre-evolutions and evolutions for those same three move
classes. A move shared by multiple relatives is listed once with every relative
that contributes the difference.

The report also lists every evolution move for every Pokémon in the connected
evolutionary line. A move counts as an evolution move when any bundled game
records it at level 0; the report shows all such games and deduplicates repeated
records.

Run it from anywhere; its default data path is relative to the script:

```sh
python3 tools/learnset_helpers/mon_move_analysis.py Bulbasaur
python3 tools/learnset_helpers/mon_move_analysis.py "Mr. Mime" -o reports/mr_mime.md
python3 tools/learnset_helpers/mon_move_analysis.py Rotom_Wash
```

Markdown output is sorted by average level and then move name. If `--output` is
omitted, the report is written to `move_analysis_output_instance.md`. Report
contents are not printed to standard output; the command prints only a concise
success message identifying the destination file. Failures produce a concise
error instead.
For a Pokémon that can still evolve, its entire connected evolution line is
excluded from the fully evolved comparison cohorts.

## Two-Pokémon learnset comparison

`mon_move_comparison.py` compares two Pokémon across the bundled PoryMoves
datasets. Each move uses its highest recorded class for each Pokémon, in order
of Level-up, Egg, then TM / Tutor. Level-up includes level-0 evolution moves
and moves learned through pre-evolution.
The Markdown report lists shared moves for each class, moves each Pokémon
learns in a higher class, and moves exclusive to each Pokémon's total
learnset.

```sh
python3 tools/learnset_helpers/mon_move_comparison.py Machamp Conkeldurr
python3 tools/learnset_helpers/mon_move_comparison.py Machamp Conkeldurr --include-elastic -o reports/machamp_vs_conkeldurr.md
```

The default output is `move_comparison_output_instance.md` in the current
working directory. Use `--data-dir` to compare a different directory of
PoryMoves JSON files.

## Type move reports

`type_move_report.py` generates a Markdown report for every fully evolved Pokémon
of a requested type. It lists standout level-up and egg moves learned by fewer
than one-sixth of the comparison group, plus total-learnset moves learned by
fewer than one-quarter. Each result includes its learner count and prevalence.
Dual-typed Pokémon also receive the same three comparisons against their exact
dual-type peers when at least one such peer exists.

```sh
python3 tools/learnset_helpers/type_move_report.py Fire
python3 tools/learnset_helpers/type_move_report.py TYPE_WATER -o docs/water_move_report.md
```

The report unions and deduplicates moves across the selected game datasets. The
total learnset includes level-up, pre-evolution, egg, TM/HM, and tutor moves.
Each Pokémon section includes that complete unique historical move list before
its standout comparisons.

## Off-type teachable move counts

`off_type_teachable_move_counts.py` ranks every move, including Normal and
status moves, by the number of fully evolved Pokémon that do not share its type
and learn it by TM or tutor, but never by level-up or as an egg move in any
selected PoryMoves dataset. Learnsets are unioned across those datasets. The only move-level output filter omits moves with no qualifying
teachable learners. The report also shows the number of fully evolved off-type
Pokémon learning each displayed move by level-up and the difference between
its teachable and level-up counts. Moves are sorted by that difference in
descending order. The primary section excludes moves named in
`tmExclusionHelper`, while a secondary section contains only those excluded
moves so that moves already ruled out as TMs do not distort the priority list.
The primary section includes a one-based rank column.

```sh
python3 tools/learnset_helpers/off_type_teachable_move_counts.py
python3 tools/learnset_helpers/off_type_teachable_move_counts.py -o reports/custom_name.md
```

The Markdown table is written to
`tools/learnset_helpers/off_type_moves.md` by default. Use `--output` to select
a different destination.
