"""Read move data directly from the current Elastic Emerald source tree."""

from __future__ import annotations

import re
from pathlib import Path

from tools.learnset_helpers.type_move_report import DEFAULT_SPECIES_DIR, load_species_info

from .spreadsheet_config import species_map_arr, teachable_categories, tm_map

REPO_ROOT = Path(__file__).resolve().parents[2]
POKEMON_DATA = REPO_ROOT / "src" / "data" / "pokemon"


def _read(relative_path: str) -> str:
    return (POKEMON_DATA / relative_path).read_text(encoding="utf-8")


def extract_move_array(content: str, array_name: str | None, *, required: bool = True) -> list[str]:
    if array_name is None:
        return []
    pattern = rf"(?:static\s+)?const\s+u16\s+{re.escape(array_name)}\[\]\s*=\s*\{{(.*?)\}};"
    match = re.search(pattern, content, re.DOTALL)
    if match is None:
        if not required:
            return []
        raise ValueError(f"move array not found: {array_name}")
    constants = re.findall(r"\bMOVE_[A-Z0-9_]+\b", match.group(1))
    return [_display_move(move) for move in constants if move != "MOVE_UNAVAILABLE"]


def extract_level_up_moves(content: str, array_name: str | None) -> list[dict[str, object]]:
    if array_name is None:
        return []
    pattern = rf"static\s+const\s+struct\s+LevelUpMove\s+{re.escape(array_name)}\[\]\s*=\s*\{{(.*?)\}};"
    match = re.search(pattern, content, re.DOTALL)
    if match is None:
        raise ValueError(f"level-up array not found: {array_name}")
    moves = re.findall(r"LEVEL_UP_MOVE\(\s*(\d+)\s*,\s*(MOVE_[A-Z0-9_]+)\s*\)", match.group(1))
    return [{"level": int(level), "move": _display_move(move)} for level, move in moves]


def _display_move(move: str) -> str:
    return move.removeprefix("MOVE_").replace("_", " ").title()


def _draco_meteor_levels() -> dict[str, int]:
    """First eligible level, keyed by the spreadsheet's compact species names."""
    source = (REPO_ROOT / "src/event_object_movement.c").read_text(encoding="utf-8")
    default = int(re.search(r"#define DEFAULT_DRACO_METEOR_THRESHOLD\s+(\d+)", source)[1])
    table = source.split("sDracoMeteorLevelOverrides[NUM_SPECIES]", 1)[1].split("};", 1)[0]
    overrides = dict(re.findall(r"^\s*\[SPECIES_(\w+)\]\s*=\s*(\d+)", table, re.MULTILINE))
    first_levels = {name: int(value) + 1 for name, value in overrides.items() if int(value)}
    levels = {
        name.replace("_", ""): first_levels.get(name, default)
        for name, info in load_species_info(DEFAULT_SPECIES_DIR).items()
        if "DRAGON" in info.types
    }
    constants = (REPO_ROOT / "include/constants/species.h").read_text(encoding="utf-8")
    for alias, form in re.findall(r"SPECIES_(\w+)\s*=\s*SPECIES_(\w+)", constants):
        key = form.replace("_", "")
        if key in levels:
            levels[alias.replace("_", "")] = levels[key]
    return levels


def _array_index(path: str) -> dict[str, str]:
    # Scan the large headers once rather than rescanning for each species.
    index = {}
    for match in re.finditer(r"(?:static\s+)?const\s+(?:u16|struct LevelUpMove)\s+(\w+)\[\]\s*=\s*\{.*?\};", _read(path), re.S):
        index.setdefault(match[1], match[0])
    return index


def load_species_data() -> list[dict[str, object]]:
    draco_levels = _draco_meteor_levels()
    level_up = _array_index("level_up_learnsets/gen_9.h")
    egg_moves = _array_index("egg_moves.h")
    teachable = _array_index("teachable_learnsets.h")
    return [
        {
            "species_id": species["species_id"],
            "draco_level": draco_levels.get(species["species_id"].upper()),
            "species_number": species["species_number"],
            "egg_move_reference": extract_move_array(egg_moves.get(species["egg_move_reference"], ""), species["egg_move_reference"], required=False),
            "teachable_reference": extract_move_array(teachable.get(species["teachable_reference"], ""), species["teachable_reference"]),
            "levelup_reference": extract_level_up_moves(level_up.get(species["levelup_reference"], ""), species["levelup_reference"]),
        }
        for species in species_map_arr
    ]


def _tech_tutor_unlocks() -> list[tuple[str, int, str]]:
    """Only advertise arrays actually added by the in-game Tech Tutor."""
    source = (REPO_ROOT / "src/pokemon.c").read_text()
    body = source.split("static u16 GetNPCTutorMoveList(", 1)[1].split("\n}", 1)[0]
    calls = re.findall(
        r"(?:if\s*\(FlagGet\(FLAG_BADGE(\d+)_GET\)\)\s*)?"
        r"moveCount\s*\+=\s*AddTutorMoves\(species, moves, (gTechTutor\w+),",
        body,
    )
    if not calls or len(calls) != body.count("AddTutorMoves("):
        raise ValueError("Review Tech Tutor unlocks in GetNPCTutorMoveList")
    result = []
    for badge, symbol in calls:
        if not badge and symbol != "gTechTutorAlways":
            raise ValueError(f"Missing badge condition for {symbol}")
        result.append((teachable_categories.tech_tutor_str, int(badge or 0), symbol))
    return result


def load_teachable_mappings() -> list[dict[str, object]]:
    tutor_content = _read("center_tutor_moves.h")
    definitions = [
        *_tech_tutor_unlocks(),
        (teachable_categories.tutor_str, 0, "gPreGym1Tutor"),
        (teachable_categories.restricted_tutor_str, 0, "gPreGym1TutorRestricted"),
        (teachable_categories.tutor_str, 1, "gPreGym2Tutor"),
        (teachable_categories.restricted_tutor_str, 1, "gPreGym2TutorRestricted"),
        (teachable_categories.tutor_str, 2, "gPreGym3Tutor"),
        (teachable_categories.restricted_tutor_str, 2, "gPreGym3TutorRestricted"),
        (teachable_categories.tutor_str, 3, "gPreGym4Tutor"),
        (teachable_categories.restricted_tutor_str, 3, "gPreGym4TutorRestricted"),
        (teachable_categories.tutor_str, 4, "gPreGym5Tutor"),
        (teachable_categories.restricted_tutor_str, 4, "gPreGym5TutorRestricted"),
        (teachable_categories.tutor_str, 5, "gPreGym6Tutor"),
        (teachable_categories.restricted_tutor_str, 5, "gPreGym6TutorRestricted"),
        (teachable_categories.tutor_str, 6, "gPreGym7Tutor"),
        (teachable_categories.restricted_tutor_str, 6, "gPreGym7TutorRestricted"),
        (teachable_categories.tutor_str, 7, "gPreGym8Tutor"),
        (teachable_categories.restricted_tutor_str, 7, "gPreGym8TutorRestricted"),
        (teachable_categories.tutor_str, 8, "gEliteFourTutor"),
        (teachable_categories.restricted_tutor_str, 8, "gEliteFourTutorRestricted"),
        (teachable_categories.tutor_str, 9, "gLegacyTutor"),
    ]
    mappings = [
        {
            "type": category,
            "num_badges": badges,
            "data": extract_move_array(tutor_content, symbol),
        }
        for category, badges, symbol in definitions
    ]
    catalog = (REPO_ROOT / "include/constants/tms_hms.h").read_text()
    active = {_display_move(move) for move in re.findall(r"^\s*F\((\w+)\)", catalog, re.M)}
    if not active:
        raise ValueError("TM catalog not found")
    mappings.extend(
        {
            "type": teachable_categories.tms_str,
            "num_badges": entry["num_badges"],
            "data": [move for move in entry["tms"] if move in active],
        }
        for entry in tm_map
    )
    return mappings
