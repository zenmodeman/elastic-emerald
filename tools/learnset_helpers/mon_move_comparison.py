#!/usr/bin/env python3
"""Compare two Pokémon's historical learnsets across bundled PoryMoves datasets.

Examples:
    python3 tools/learnset_helpers/mon_move_comparison.py Machamp Conkeldurr -o machamp_vs_conkeldurr.md
    python3 tools/learnset_helpers/mon_move_comparison.py Machamp Conkeldurr --include-elastic
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

if __package__:
    from .mon_move_analysis import (
        DEFAULT_DATA_DIR,
        add_include_elastic_argument,
        display_name,
        load_learnsets,
        normalize_name,
        resolve_species,
    )
else:
    from mon_move_analysis import (
        DEFAULT_DATA_DIR,
        add_include_elastic_argument,
        display_name,
        load_learnsets,
        normalize_name,
        resolve_species,
    )


# Ordered from highest to lowest.
MOVE_METHODS = (
    ("Level-up", ("LevelMoves", "PreEvoMoves")),
    ("Egg", ("EggMoves",)),
    ("TM / Tutor", ("TMMoves", "TutorMoves")),
)
CLASS_LABELS = tuple(label for label, _ in MOVE_METHODS)
DEFAULT_OUTPUT = Path("move_comparison_output_instance.md")


def move_ranks(species: str, games: dict[str, dict]) -> dict[str, int]:
    """Assign each move its highest recorded class across all games."""
    records = [
        record
        for game in games.values()
        for name, record in game.items()
        if normalize_name(name) == species
    ]
    ranks = {}
    for rank, (_, methods) in enumerate(MOVE_METHODS):
        for record in records:
            for method in methods:
                for entry in record.get(method, []):
                    move = entry["Move"] if isinstance(entry, dict) else entry
                    if move != "MOVE_UNAVAILABLE":
                        ranks.setdefault(move, rank)
    return ranks


def move_label(move: str) -> str:
    return display_name(move, "MOVE_")


def render_report(first: str, second: str, games: dict[str, dict]) -> str:
    first_name, second_name = display_name(first), display_name(second)
    first_ranks, second_ranks = move_ranks(first, games), move_ranks(second, games)
    shared = sorted(first_ranks.keys() & second_ranks.keys(), key=move_label)
    lines = [
        f"# Learnset comparison · {first_name} and {second_name}",
        "",
        "Each move factors its highest class (Level-up, Egg Move, TM/Tutor) across all vanilla games. \n"
        "Level-up includes pre-evolution only level-up moves.",
    ]

    def add_section(
        title: str, entries: list[str], *, heading: str = "##", bullets: bool = False
    ) -> None:
        lines.extend(("", f"{heading} {title} ({len(entries)})", ""))
        if not entries:
            lines.append("None.")
        elif bullets:
            lines.extend(f"- {entry}" for entry in entries)
        else:
            lines.append(", ".join(entries))

    for rank, label in enumerate(CLASS_LABELS):
        add_section(
            f"Shared {label} moves",
            [move_label(move) for move in shared if first_ranks[move] == second_ranks[move] == rank],
        )

    for name, own, other in (
        (first_name, first_ranks, second_ranks),
        (second_name, second_ranks, first_ranks),
    ):
        add_section(
            f"Higher class for {name}",
            [
                f"{move_label(move)} ({CLASS_LABELS[own[move]]} vs. {CLASS_LABELS[other[move]]})"
                for move in shared
                if own[move] < other[move]
            ],
            bullets=True,
        )

    for name, own, other in (
        (first_name, first_ranks, second_ranks),
        (second_name, second_ranks, first_ranks),
    ):
        exclusive = sorted(own.keys() - other.keys(), key=move_label)
        lines.extend(("", f"## Exclusive to {name} ({len(exclusive)})"))
        for rank, label in enumerate(CLASS_LABELS):
            add_section(
                label,
                [move_label(move) for move in exclusive if own[move] == rank],
                heading="###",
            )

    return "\n".join(lines) + "\n"


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    add_include_elastic_argument(parser)
    parser.add_argument("first", help="First Pokémon name")
    parser.add_argument("second", help="Second Pokémon name")
    parser.add_argument("--data-dir", type=Path, default=DEFAULT_DATA_DIR)
    parser.add_argument("-o", "--output", type=Path, default=DEFAULT_OUTPUT, help="Markdown output path")
    args = parser.parse_args()
    if args.output.suffix.lower() != ".md":
        parser.error("output path must end in .md")

    try:
        games, _ = load_learnsets(args.data_dir, include_elastic=args.include_elastic)
        first = normalize_name(resolve_species(args.first, games))
        second = normalize_name(resolve_species(args.second, games))
        report = render_report(first, second, games)
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(report, encoding="utf-8")
    except (OSError, LookupError, ValueError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1

    print(f"Success: move comparison written to {args.output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
