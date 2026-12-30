"""Update the PokemonMovesets worksheet from the repository's current learnsets."""

from __future__ import annotations

import argparse
import os
import re
import sys
import time
from pathlib import Path

if __package__:
    from .source_data import load_species_data, load_teachable_mappings
    from .spreadsheet_config import egg_move_column, species_map_arr, split_info, teachable_categories
else:
    # Support `python update_moves_spreadsheet.py` from this directory in addition
    # to the preferred package invocation from the repository root.
    sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
    from tools.elastic_emerald_helpers.source_data import load_species_data, load_teachable_mappings
    from tools.elastic_emerald_helpers.spreadsheet_config import egg_move_column, species_map_arr, split_info, teachable_categories

from tools.elastic_emerald_helpers.spreadsheet_layout import fit_rows


def _normalize_species_name(name: str) -> str:
    return re.sub(r"[^a-z0-9]", "", name.lower())


def _normalize_species_number(number: str) -> str:
    return str(number).strip().replace(",", "")


def _resolve_sheet_rows(sheet_values: list[list[str]], species: list[dict[str, object]]) -> dict[str, int]:
    """Resolve stable Column A identifiers to current worksheet row numbers."""
    rows_by_number: dict[str, list[tuple[int, str]]] = {}
    for row_number, row in enumerate(sheet_values, 1):
        if not row:
            continue
        number = _normalize_species_number(row[0])
        if number:
            rows_by_number.setdefault(number, []).append((row_number, row[1] if len(row) > 1 else ""))

    resolved: dict[str, int] = {}
    for mon in species:
        species_number = str(mon["species_number"])
        candidates = rows_by_number.get(_normalize_species_number(species_number), [])
        if len(candidates) == 1:
            resolved[mon["species_id"]] = candidates[0][0]
            continue
        name = _normalize_species_name(str(mon["species_id"]))
        name_matches = [row for row, sheet_name in candidates if _normalize_species_name(sheet_name) == name]
        if len(name_matches) == 1:
            resolved[mon["species_id"]] = name_matches[0]
            continue
        details = ", ".join(f"row {row} ({sheet_name})" for row, sheet_name in candidates) or "none"
        raise ValueError(
            f"Could not uniquely resolve {mon['species_id']} (species number {species_number}); candidates: {details}"
        )
    return resolved


def _cell_text(mon: dict[str, object], split: dict[str, object], mappings: list[dict[str, object]]) -> str:
    grouped: dict[int, list[str]] = {}
    for level_info in mon["levelup_reference"]:
        level = level_info["level"]
        if split["min_level"] <= level <= split["max_level"]:
            grouped.setdefault(level, []).append(level_info["move"])
    teachable = set(mon["teachable_reference"])
    draco_level = mon.get("draco_level")
    if draco_level and "Draco Meteor" in teachable and split["min_level"] <= draco_level <= split["max_level"]:
        grouped.setdefault(draco_level, [])
    else:
        draco_level = None
    levels = []
    for level, moves in sorted(grouped.items()):
        if moves:
            label = "Evo Move" if level == 0 else f"Level {level}"
            levels.append(f"{label}: {', '.join(moves)}")
        if level == draco_level:
            levels.append(f"{level} (Effort Ribbon): Draco Meteor")
    sections = ["\n".join(levels)] if levels else []
    for category in teachable_categories.display_order:
        available = set()
        for mapping in mappings:
            if mapping["type"] == category and mapping["num_badges"] == split["num_badges"]:
                available.update(teachable.intersection(mapping["data"]))
        if available:
            sections.append(f"{category}: {', '.join(sorted(available))}")
    return "\n\n".join(sections)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--credentials", type=Path, default=os.environ.get("ELASTIC_EMERALD_GOOGLE_CREDENTIALS", Path(__file__).with_name("SecretKey.json")))
    parser.add_argument("--workbook", default="Pokemon Elastic Emerald Spreadsheet")
    parser.add_argument("--worksheet", default="PokemonMovesetsUnreleased", choices=["PokemonMovesetsUnreleased"])

    parser.add_argument("--start", type=int, default=0)
    parser.add_argument("--end", type=int)
    parser.add_argument("--delay", type=float, default=1.1)
    parser.add_argument("--dry-run", action="store_true")
    parser.add_argument("--check", action="store_true", help="compare live cells without writing and exit 1 on differences")
    parser.add_argument("--resize-only", action="store_true", help="fit mapped species rows without updating values")
    args = parser.parse_args()
    if args.resize_only and (args.check or args.dry_run):
        parser.error("--resize-only writes formatting and cannot be combined with read-only modes")
    if args.check and args.dry_run:
        parser.error("choose either --check or --dry-run")

    species = (species_map_arr if args.resize_only else load_species_data())[args.start : args.end]
    changes = []
    changed_rows = set()
    sheet = None
    sheet_rows: dict[str, int] = {}
    if not args.dry_run:
        import gspread
        if not args.credentials.is_file():
            parser.error(f"credentials file not found: {args.credentials}")
        workbook = gspread.service_account(filename=str(args.credentials)).open(args.workbook)
        sheet = workbook.worksheet(args.worksheet)
        values = sheet.get("A:N", value_render_option="FORMULA")
        sheet_rows = _resolve_sheet_rows(values, species)
        if args.resize_only:
            fit_rows(workbook, sheet, values, (row - 1 for row in sheet_rows.values()), 3, 14)
            return
        if args.start == 0 and args.end is None:
            for split in split_info:
                col = split["column"]
                old = values[0][ord(col) - 65]
                new = re.sub(r"Level cap: \d+", f"Level cap: {split['max_level']}", old)
                if old != new:
                    changes.append({"range": f"{col}1", "values": [[new]]})

    mappings = load_teachable_mappings()
    for mon in species:
        row = sheet_rows.get(mon["species_id"])
        updates = {
            split["column"]: _cell_text(mon, split, mappings)
            for split in split_info
        }
        updates[egg_move_column] = ", ".join(sorted(mon["egg_move_reference"]))
        for column, value in updates.items():
            if args.dry_run:
                print(f"{mon['species_id']} {column}[species #{mon['species_number']}]:\n{value}\n")
            else:
                old_row = values[row - 1]
                index = ord(column) - 65
                old = old_row[index] if index < len(old_row) else ""
                if old != value and not str(old).startswith("="):
                    changed_rows.add(row - 1)
                    changes.append({"range": f"{column}{row}", "values": [[value]]})
    if args.check:
        print(f"{args.worksheet}: {len(changes)} pending cells.")
        raise SystemExit(int(bool(changes)))
    if sheet is not None:
        for offset in range(0, len(changes), 500):
            if offset:
                time.sleep(args.delay)
            sheet.batch_update(changes[offset:offset + 500], value_input_option="RAW")
        if changed_rows:
            fit_rows(workbook, sheet, sheet.get("A:N"), changed_rows, 3, 14)
        print(f"Updated {len(changes)} cells in {args.worksheet}.")


if __name__ == "__main__":
    main()
