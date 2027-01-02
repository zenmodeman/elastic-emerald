"""Summarize species available by the current early-game progression point."""

from __future__ import annotations

import argparse
import json
import re
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, Iterator

if __package__:
    from .source_data import REPO_ROOT
else:
    # Support direct execution in addition to the preferred package invocation.
    sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
    from tools.elastic_emerald_helpers.source_data import REPO_ROOT


@dataclass(frozen=True)
class Location:
    """One independently counted location, optionally backed by multiple maps."""

    name: str
    maps: tuple[str, ...]
    excluded_methods: frozenset[str] = frozenset()


# MANUAL configuration: need to define what it currently available
#The tuple form such as in Granite Cave clusters different maps of the same map section
AVAILABLE_LOCATIONS = (
    *(Location(re.sub(r"(?<=[A-Za-z])(?=\d)", " ", name.removeprefix("MAP_").replace("_", " ")).title(), (name,)) for name in (
        "MAP_LITTLEROOT_TOWN", "MAP_ROUTE101", "MAP_OLDALE_TOWN", "MAP_OLDALE_RUINS_1F",
        "MAP_ROUTE102", "MAP_ROUTE103", "MAP_ROUTE104", "MAP_PETALBURG_CITY",
        "MAP_PETALBURG_GROVE", "MAP_PETALBURG_WOODS", "MAP_RUSTBORO_CITY",
        "MAP_SAND_FRONT", "MAP_ROUTE116", "MAP_RUSTURF_TUNNEL", "MAP_DEWFORD_TOWN",
        "MAP_ROUTE106", "MAP_ROUTE107", "MAP_DEWFORD_GARDEN", "MAP_ROUTE109",
    )),
    Location("Route 115 fishing area", ("MAP_ROUTE115",), frozenset({"land_mons"})),
    Location("Granite Cave", (
        "MAP_GRANITE_CAVE_1F", "MAP_GRANITE_CAVE_B1F", "MAP_GRANITE_CAVE_B2F",
        "MAP_GRANITE_CAVE_STEVENS_ROOM",
    )),
)

# Methods currently usable at this progression point. Surf, Rock Smash, and the
# Super Rod can be added here when obtained; their source-defined slots need no code changes.
AVAILABLE_METHODS = ("land_mons", "shake_mons", "old_rod", "good_rod")
FISHING_METHODS = frozenset({"old_rod", "good_rod", "super_rod"})
METHOD_LABELS = {
    "land_mons": "walking",
    "shake_mons": "shaking",
    "old_rod": "Old Rod",
    "good_rod": "Good Rod",
}
MINIMUM_ENCOUNTER_UNITS = 1.0
ENCOUNTER_UNIT_CHANCE = 0.25
NONE_SPECIES = "SPECIES_NONE"

# These are first-access groups for the split notes. Keep the progression
# choices separate from the source-derived slot counts.
GYM_2_MAPS = frozenset({
    "MAP_PETALBURG_GROVE", "MAP_DEWFORD_TOWN", "MAP_ROUTE106", "MAP_ROUTE107",
    "MAP_DEWFORD_GARDEN", "MAP_GRANITE_CAVE_1F", "MAP_GRANITE_CAVE_B1F",
    "MAP_GRANITE_CAVE_B2F",
})
GYM_3_MAPS = frozenset({"MAP_GRANITE_CAVE_STEVENS_ROOM", "MAP_ROUTE109"})
CAVE_MAPS = frozenset({
    "MAP_OLDALE_RUINS_1F", "MAP_RUSTURF_TUNNEL", "MAP_GRANITE_CAVE_1F",
    "MAP_GRANITE_CAVE_B1F", "MAP_GRANITE_CAVE_B2F", "MAP_GRANITE_CAVE_STEVENS_ROOM",
})
MONOTYPE_AREA_GIFTS = {
    "Trainer School": {
        "NORMAL": "IGGLYBUFF", "FAIRY": "IGGLYBUFF", "ELECTRIC": "TOXEL", "POISON": "TOXEL",
        "ICE": "SMOOCHUM", "PSYCHIC": "SMOOCHUM", "ROCK": "BONSLY", "FLYING": "GLIGAR",
    },
    "Dewford Town": {
        "FLYING": "DELIBIRD", "ICE": "DELIBIRD", "GRASS": "CHERUBI",
        "ELECTRIC": "PACHIRISU", "NORMAL": "AUDINO",
    },
}
GYM_GIFT_LEVELS = {"Trainer School": 1, "Dewford Town": 15}
GIFT_FIRST_SPLIT = {"Trainer School": 1, "Dewford Town": 2}

# Record confirmed first-access splits as progression is audited. A missing
# entry does not establish availability. Stone access after Gym 2 is uncharted.
EVOLUTION_METHOD_FIRST_SPLIT = {"EVO_LEVEL": 1}
EVOLUTION_ITEM_FIRST_SPLIT: dict[str, int] = {}
EVOLUTION_ITEM_BLOCKED_THROUGH = dict.fromkeys((
    "ITEM_FIRE_STONE", "ITEM_WATER_STONE", "ITEM_THUNDER_STONE", "ITEM_THUNDERSTONE",
    "ITEM_LEAF_STONE", "ITEM_ICE_STONE", "ITEM_SUN_STONE", "ITEM_MOON_STONE",
    "ITEM_SHINY_STONE", "ITEM_DUSK_STONE", "ITEM_DAWN_STONE", "ITEM_OVAL_STONE",
), 2)


@dataclass(frozen=True)
class EncounterSource:
    encounters_by_map: dict[str, dict[str, object]]
    rates_by_field: dict[str, tuple[int, ...]]
    fishing_groups: dict[str, tuple[int, ...]]
    regular_land_slots: int


@dataclass
class LocationAvailability:
    standard: defaultdict[str, float]
    candidates: set[str]


def load_encounter_source() -> EncounterSource:
    data = json.loads((REPO_ROOT / "src/data/wild_encounters.json").read_text(encoding="utf-8"))
    group = next(group for group in data["wild_encounter_groups"] if group.get("for_maps"))
    fields = {field["type"]: field for field in group["fields"]}
    land_source = (REPO_ROOT / "src/wild_encounter.c").read_text(encoding="utf-8")
    land_slots = re.search(r"^#define MAX_REGULAR_LAND_SLOTS\s+(\d+)\s*$", land_source, re.MULTILINE)
    if land_slots is None:
        raise ValueError("MAX_REGULAR_LAND_SLOTS not found in src/wild_encounter.c")
    encounters_by_map: dict[str, dict[str, object]] = {}
    for entry in group["encounters"]:
        # Runtime lookup uses the first matching map header as well.
        encounters_by_map.setdefault(entry["map"], entry)
    return EncounterSource(
        encounters_by_map=encounters_by_map,
        rates_by_field={name: tuple(field["encounter_rates"]) for name, field in fields.items()},
        fishing_groups={name: tuple(slots) for name, slots in fields["fishing_mons"]["groups"].items()},
        regular_land_slots=int(land_slots.group(1)),
    )


def _species(entries: Iterable[dict[str, object]]) -> set[str]:
    return {str(entry["species"]) for entry in entries if entry["species"] != NONE_SPECIES}


def _weighted(entries: list[dict[str, object]], slots: Iterable[int], rates: tuple[int, ...]) -> defaultdict[str, float]:
    selected_slots = tuple(slots)
    total_rate = sum(rates[index] for index in selected_slots)
    result: defaultdict[str, float] = defaultdict(float)
    for index in selected_slots:
        species = str(entries[index]["species"])
        if species != NONE_SPECIES:
            result[species] += rates[index] / total_rate
    return result


def _combine_max(groups: Iterable[dict[str, float]]) -> defaultdict[str, float]:
    result: defaultdict[str, float] = defaultdict(float)
    for values in groups:
        for species, value in values.items():
            result[species] = max(result[species], value)
    return result


def _method_availability(source: EncounterSource, encounter: dict[str, object], method: str) -> LocationAvailability:
    if method in FISHING_METHODS:
        field_name = "fishing_mons"
        slots = source.fishing_groups[method]
        # Monotype fishing considers every slot through the best available rod.
        candidate_slots = range(max(slots) + 1)
    else:
        field_name = method
        entries = encounter.get(field_name, {}).get("mons", [])
        slots = range(source.regular_land_slots) if method == "land_mons" else range(len(entries))
        candidate_slots = range(len(entries))

    field = encounter.get(field_name)
    if not field:
        return LocationAvailability(defaultdict(float), set())
    entries = field["mons"]
    return LocationAvailability(
        standard=_weighted(entries, slots, source.rates_by_field[field_name]),
        candidates=_species(entries[index] for index in candidate_slots),
    )


def _location_availability(source: EncounterSource, location: Location) -> LocationAvailability:
    by_map = []
    candidates: set[str] = set()
    methods = tuple(method for method in AVAILABLE_METHODS if method not in location.excluded_methods)
    for map_name in location.maps:
        encounter = source.encounters_by_map.get(map_name, {})
        map_methods = [_method_availability(source, encounter, method) for method in methods]
        by_map.append(_combine_max(method.standard for method in map_methods))
        candidates.update(*(method.candidates for method in map_methods))
    return LocationAvailability(_combine_max(by_map), candidates)


def _validate_locations(source: EncounterSource) -> None:
    missing = sorted(
        map_name
        for location in AVAILABLE_LOCATIONS
        for map_name in location.maps
        if map_name not in source.encounters_by_map
    )
    if missing:
        raise ValueError(f"configured maps missing from wild encounter data: {', '.join(missing)}")


def _encounter_units(chance: float) -> float:
    return round(chance / ENCOUNTER_UNIT_CHANCE, 2)


def _display_species(species: str) -> str:
    return species.removeprefix("SPECIES_").replace("_", " ").title()


def split_encounter_pools(
    source: EncounterSource, *, monotype: bool = False
) -> Iterator[tuple[int, Location, str, list[dict[str, object]]]]:
    """Yield the first-access split, encounter area, method, and slots."""
    for location in AVAILABLE_LOCATIONS:
        for map_name in location.maps:
            split = 1
            if map_name in GYM_2_MAPS:
                split = 2
            elif map_name in GYM_3_MAPS:
                split = 3
            encounter = source.encounters_by_map[map_name]
            for method in AVAILABLE_METHODS:
                if method in location.excluded_methods:
                    continue
                field = "fishing_mons" if method in FISHING_METHODS else method
                if field not in encounter:
                    continue
                entries = encounter[field]["mons"]
                if method in FISHING_METHODS:
                    rod_split = max(split, 2) if method == "good_rod" else split
                    yield rod_split, location, METHOD_LABELS[method], [
                        entries[index] for index in source.fishing_groups[method]
                    ]
                elif method == "land_mons":
                    label = "cave" if map_name in CAVE_MAPS else "grass/sand"
                    yield split, location, label, entries if monotype else entries[:source.regular_land_slots]
                else:
                    tree_split = 2 if map_name == "MAP_RUSTBORO_CITY" else split
                    yield tree_split, location, "tree", entries


def _print_split_slots(source: EncounterSource) -> None:
    counts = defaultdict(Counter)
    for split, _, label, entries in split_encounter_pools(source):
        counts[split, label].update(
            entry["species"] for entry in entries if entry["species"] != NONE_SPECIES
        )
    for (split, label), species_counts in sorted(counts.items()):
        print(f"Gym {split} {label} ({species_counts.total()} slots):")
        print(", ".join(f"{_display_species(species)} ({count})" for species, count in sorted(species_counts.items())))


def maximum_area_encounters(area_families: dict[str, set[str]]) -> int:
    """Match each area to one distinct family, reassigning earlier choices as needed."""
    area_by_family = {}

    def assign(area: str, seen: set[str]) -> bool:
        for family in sorted(area_families[area]):
            if family in seen:
                continue
            seen.add(family)
            previous = area_by_family.get(family)
            if previous is None or assign(previous, seen):
                area_by_family[family] = area
                return True
        return False

    return sum(assign(area, set()) for area in area_families)


def _family_ids(species_info) -> dict[str, str]:
    neighbors = defaultdict(set)
    first_by_dex = {}
    for species, info in species_info.items():
        related = set(info.evolutions)
        if info.national_dex:
            related.add(first_by_dex.setdefault(info.national_dex, species))
        for other in related:
            neighbors[species].add(other)
            neighbors[other].add(species)

    family_ids = {}
    for species in sorted(species_info):
        pending = [species]
        while pending:
            member = pending.pop()
            if member not in family_ids:
                family_ids[member] = species
                pending.extend(neighbors[member])
    return family_ids


@dataclass(frozen=True)
class EarlyEvolution:
    target: str
    method: str
    parameter: int | str
    conditions: tuple[tuple[str, tuple[str, ...]], ...]


def _early_evolutions(segments: Iterable[tuple[str, str]]) -> dict[str, list[EarlyEvolution]]:
    rules = defaultdict(list)
    header = re.compile(r"\{\s*(EVO_[A-Z0-9_]+)\s*,\s*([^,]+),\s*(SPECIES_[A-Z0-9_]+)\b")
    for species, segment in segments:
        table = re.search(r"\.evolutions\s*=\s*EVOLUTION\((.*?)(?:\n\s*\.[A-Za-z]|\n\s*\})", segment, re.DOTALL)
        if not table:
            continue
        text = table[1]
        entries = list(header.finditer(text))
        for index, entry in enumerate(entries):
            method, parameter, target = entry.groups()
            end = entries[index + 1].start() if index + 1 < len(entries) else len(text)
            conditions = tuple(
                (condition, tuple(part.strip() for part in args.split(",")))
                for condition, args in re.findall(r"\{\s*(IF_\w+)\s*,([^{}]+)\}", text[entry.end():end])
            )
            parameter = parameter.strip()
            rules[species].append(EarlyEvolution(
                target, method, int(parameter) if parameter.isdecimal() else parameter, conditions
            ))

    # Pattern-specific data is emitted through token-pasting macros.
    vivillon = (REPO_ROOT / "src/data/pokemon/species_info/gen_6_families.h").read_text()
    for base, target in (("SCATTERBUG", "SPEWPA"), ("SPEWPA", "VIVILLON")):
        level = int(re.search(rf"EVO_LEVEL, (\d+), SPECIES_{target}_##evolution", vivillon)[1])
        rules[f"SPECIES_{base}"] = [EarlyEvolution(f"SPECIES_{target}", "EVO_LEVEL", level, ())]
    return rules


def _restricted_gym_caps() -> dict[int, int]:
    source = (REPO_ROOT / "src/caps.c").read_text()
    return {split: int(re.search(rf"\{{\s*FLAG_BADGE{split:02d}_GET,\s*(\d+)\s*\}}", source)[1]) for split in (1, 2)}


def _evolution_item_available(item: str, split: int, confirmed: bool) -> bool:
    if split <= EVOLUTION_ITEM_BLOCKED_THROUGH.get(item, 0):
        return False
    first_split = EVOLUTION_ITEM_FIRST_SPLIT.get(item)
    return confirmed or (first_split is not None and first_split <= split)


def _early_evolution_level(
    rule: EarlyEvolution, level: int, cap: int, monotype: str, split: int, confirmed: bool
) -> int | None:
    if rule.method == "EVO_NONE":
        return None
    if rule.method == "EVO_ITEM":
        if not _evolution_item_available(str(rule.parameter), split, confirmed):
            return None
    else:
        first_split = EVOLUTION_METHOD_FIRST_SPLIT.get(rule.method)
        if not confirmed and (first_split is None or first_split > split):
            return None
    if rule.method in {"EVO_LEVEL", "EVO_LEVEL_BATTLE_ONLY"}:
        if not isinstance(rule.parameter, int):
            return None
        level = max(level + 1, rule.parameter)
    for condition, args in rule.conditions:
        if condition == "IF_MIN_RESTRICTED_LEVEL":
            level = max(level, int(args[0]))
        elif condition in {"IF_MONOTYPE_MATCHES_ONE_OF_TWO_TYPES", "IF_MONOTYPE_STRICTLY_MATCHES_ONE_OF_TWO_TYPES"}:
            if monotype not in args:
                return None
        elif condition in {"IF_REGION", "IF_NOT_REGION"}:
            if (args[0] == "REGION_HOENN") != (condition == "IF_REGION"):
                return None
        elif condition in {"IF_HOLD_ITEM", "IF_BAG_ITEM_COUNT"}:
            if not _evolution_item_available(args[0], split, confirmed):
                return None
            if condition == "IF_BAG_ITEM_COUNT" and args[1] != "1" and not confirmed:
                return None
        elif condition not in {"IF_GENDER", "IF_MIN_FRIENDSHIP", "IF_MIN_OVERWORLD_STEPS"} and not confirmed:
            return None
    return level if level <= cap else None


def _print_nuzlocke_maxima(source: EncounterSource, evolution_overrides: dict[tuple[str, str], int]) -> None:
    # Reuse the Monotype type and evolution data used for encounter rows.
    from tools.elastic_emerald_helpers.update_encounters_spreadsheet import (
        TYPE_ORDER, _eligible_types, _load_species_info, _species_segments,
    )

    lab = REPO_ROOT / "data/maps/LittlerootTown_ProfessorBirchsLab/scripts.pory"
    starters = {
        type_name.upper(): species
        for type_name, species in re.findall(
            r"script Starter(\w+)Script\s*\{[^}]*?givemon\((SPECIES_\w+),", lab.read_text()
        )
        if type_name != "General"
    }
    if set(starters) != {type_name.removeprefix("TYPE_") for type_name in TYPE_ORDER}:
        raise ValueError("could not resolve the Birch lab starter for every Monotype")
    split_pools = [
        (split, area.name, entries)
        for split, area, _, entries in split_encounter_pools(source, monotype=True)
        if split <= 2
    ]
    required_species = set().union(*[_species(entries) for _, _, entries in split_pools], starters.values())
    required_species.update(f"SPECIES_{gift}" for gifts in MONOTYPE_AREA_GIFTS.values() for gift in gifts.values())
    species_info = _load_species_info(required_species)
    family_ids = _family_ids(species_info)
    rules = _early_evolutions(_species_segments())
    for species, target in evolution_overrides:
        if not any(rule.target == target for rule in rules[species]):
            raise ValueError(f"no evolution in source from {species} to {target}")
    caps = _restricted_gym_caps()
    memo = {}

    def is_active(species: str, level: int, monotype: str, cutoff: int, seen: frozenset[str] = frozenset()) -> bool:
        if species in seen or species not in species_info:
            return False
        if monotype in species_info[species].types:
            return True
        if monotype not in _eligible_types(species, species_info, memo):
            return False
        for rule in rules[species]:
            confirmed = evolution_overrides.get((species, rule.target), 3) <= cutoff
            evolved_level = _early_evolution_level(rule, level, caps[cutoff], monotype, cutoff, confirmed)
            if evolved_level is not None and is_active(rule.target, evolved_level, monotype, cutoff, seen | {species}):
                return True
        return False

    print("| Monotype | Through Gym 1 | Through Gym 2 |")
    print("| --- | ---: | ---: |")
    for type_name, starter in sorted(starters.items()):
        monotype = f"TYPE_{type_name}"
        maxima = []
        for cutoff in (1, 2):
            areas = defaultdict(dict)
            for split, area, entries in split_pools:
                if split <= cutoff:
                    pool = areas[area]
                    for entry in entries:
                        species = entry["species"]
                        if species != NONE_SPECIES:
                            level = entry["min_level"]
                            pool[species] = min(level, pool.get(species, level))
            areas["Birch Lab"] = {starter: 5}
            for area, gifts in MONOTYPE_AREA_GIFTS.items():
                if GIFT_FIRST_SPLIT[area] <= cutoff and type_name in gifts:
                    areas[area][f"SPECIES_{gifts[type_name]}"] = GYM_GIFT_LEVELS[area]
            active = maximum_area_encounters({
                area: {family_ids[mon] for mon, level in species.items() if is_active(mon, level, monotype, cutoff)}
                for area, species in areas.items()
            })
            total = maximum_area_encounters({
                area: {
                    family_ids[mon] for mon in species
                    if monotype in _eligible_types(mon, species_info, memo)
                }
                for area, species in areas.items()
            })
            maxima.append((active, total))
        print(f"| {type_name.title()} | {maxima[0]} | {maxima[1]} |")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--by-location", action="store_true", help="also list standard encounters for each location")
    parser.add_argument("--split-slots", action="store_true", help="count non-Monotype slots by first-access split and method")
    parser.add_argument("--nuzlocke", action="store_true", help="show the maximum Monotype encounters through each early split")
    parser.add_argument(
        "--evolution-at", action="append", default=[], metavar="SOURCE:TARGET:SPLIT",
        help="confirm a special evolution's earliest Restricted split for --nuzlocke (1 or 2)",
    )
    args = parser.parse_args()
    if args.evolution_at and not args.nuzlocke:
        parser.error("--evolution-at requires --nuzlocke")
    evolution_overrides = {}
    for value in args.evolution_at:
        if not re.fullmatch(r"[A-Z0-9_]+:[A-Z0-9_]+:[12]", value):
            parser.error("--evolution-at expects SOURCE:TARGET:SPLIT with uppercase species constants")
        species, target, split = value.split(":")
        key = (species, target)
        evolution_overrides[key] = min(evolution_overrides.get(key, 3), int(split))

    source = load_encounter_source()
    _validate_locations(source)
    if args.nuzlocke:
        _print_nuzlocke_maxima(source, evolution_overrides)
        return
    if args.split_slots:
        _print_split_slots(source)
        return
    totals: defaultdict[str, float] = defaultdict(float)
    all_candidates: set[str] = set()
    availability_by_location = []
    for location in AVAILABLE_LOCATIONS:
        availability = _location_availability(source, location)
        availability_by_location.append((location, availability))
        all_candidates.update(availability.candidates)
        for species, chance in availability.standard.items():
            totals[species] += chance

    units = {species: _encounter_units(chance) for species, chance in totals.items()}
    below_minimum = dict(sorted(
        ((species, value) for species, value in units.items() if value < MINIMUM_ENCOUNTER_UNITS),
        key=lambda item: item[0],
    ))
    monotype_only = sorted(all_candidates.difference(totals))

    print("Access assumptions:")
    methods = ", ".join(METHOD_LABELS[method] for method in AVAILABLE_METHODS)
    print(f"  {len(AVAILABLE_LOCATIONS)} locations; methods: {methods}")
    print("  Excluded for now: surfing, rock smash, super rod")
    print(f"\nStandard-mode species available: {len(totals)}")
    print(f"Monotype-only species available: {len(monotype_only)}")
    print("\nBelow minimum encounter threshold:")
    print({_display_species(species): value for species, value in below_minimum.items()})
    print("\nMonotype-only encounters:")
    print([_display_species(species) for species in monotype_only])
    print("\nAll standard encounter units:")
    print([(_display_species(species), value) for species, value in sorted(units.items(), key=lambda item: (-item[1], item[0]))])

    if args.by_location:
        print("\nStandard encounters by location:")
        for location, availability in availability_by_location:
            names = sorted(_display_species(species) for species in availability.standard)
            print(f"  {location.name}: {', '.join(names) if names else '(none)'}")


if __name__ == "__main__":
    main()
