#!/usr/bin/env python3
"""Interactively select a subset of the OHKO analyzer's existing scenarios."""
import sys
from pathlib import Path

if __package__:
    from . import analyze_ohko as ohko
else:
    import analyze_ohko as ohko


def choose_many(title, choices, all_values=None, aliases=None):
    """Choose canonical keys by their displayed name or key."""
    print(f"\n{title}:")
    for key, name in choices.items():
        suffix = f" [{key}]" if ohko.normalize(key) != ohko.normalize(name) else ""
        print(f"  {name}{suffix}")
    selected_all = list(choices) if all_values is None else list(all_values)
    while True:
        answer = input("Enter comma-separated choices, or all [all]: ").strip()
        if not answer or answer.lower() == "all":
            return selected_all
        parts = [part.strip() for part in answer.split(",")]
        selected = []
        for part in parts:
            alias = (aliases or {}).get(part.lower())
            matches = ([alias] if alias in choices else
                       [key for key, name in choices.items()
                        if part and ohko.normalize(part) in (ohko.normalize(key), ohko.normalize(name))])
            if len(matches) != 1:
                print(f"Unknown or ambiguous choice: {part!r}")
                break
            if matches[0] not in selected:
                selected.append(matches[0])
        else:
            return selected


def choose_one(title, choices, default):
    while True:
        answer = input(f"{title} ({'/'.join(choices)}) [{default}]: ").strip().lower()
        if not answer:
            return default
        if answer in choices:
            return answer
        print("Choose one of: " + ", ".join(choices))


def choose_number(title, minimum, maximum, default):
    while True:
        answer = input(f"{title} ({minimum}-{maximum}) [{default}]: ").strip()
        if not answer:
            return default
        if answer.isdigit() and minimum <= int(answer) <= maximum:
            return int(answer)
        print(f"Enter a whole number from {minimum} to {maximum}.")


def choose_species(mons):
    while True:
        answer = input("Attacking species or form: ").strip()
        try:
            return ohko.resolve(answer, mons)
        except ValueError as error:
            print(error)


def choose_defenders(mons):
    while True:
        answer = input("Defender species/forms, comma-separated (or all): ").strip()
        if not answer or answer.lower() == "all":
            return None
        try:
            return list(dict.fromkeys(ohko.resolve(name.strip(), mons) for name in answer.split(",")))
        except ValueError as error:
            print(error)


def main():
    print("OHKO subset report: list choices with commas; 'all' selects every available option.")
    stats = choose_one("Base stats", ("elastic", "vanilla"), "elastic")
    mons = ohko.species_data(stats)
    species = choose_species(mons)
    args = ohko.make_parser().parse_args([species])
    args.stats = stats
    args.level = choose_number("Battle level", 1, 100, args.level)
    args.cutoff = choose_number("Level-up move cutoff", 0, 100, args.cutoff)

    attacker = mons[species]
    available = ohko.learnset(attacker["body"], args.cutoff)
    source = ohko.records("moves_info.h", "MOVE")
    supported, excluded = {}, {}
    for key in sorted(available):
        move = ohko.parse_move(key, source.get(key, ""))
        if isinstance(move, str):
            excluded[key] = move
        else:
            supported[key] = move
    if excluded:
        print("\nMoves not modeled by the analyzer:")
        for key, reason in excluded.items():
            print(f"  {ohko.label(key)}: {reason}")
    if not supported:
        raise ValueError("This species has no supported attacks at the selected cutoff.")
    args.moves = choose_many("Supported moves", {key: move["name"] for key, move in supported.items()})

    abilities = attacker["abilities"]
    unsupported = sorted(set(abilities) - ohko.ABILITIES)
    if unsupported:
        print("\nAbilities not modeled by the analyzer: " + ", ".join(map(ohko.label, unsupported)))
    supported_abilities = [ability for ability in abilities if ability in ohko.ABILITIES]
    choices = {ability: ohko.label(ability) for ability in supported_abilities}
    choices["NONE"] = "No ability modifier"
    args.abilities = choose_many("Attacking abilities", choices, supported_abilities or ["NONE"])

    offenses = {"Defense" if supported[key]["effect"] == "BODY_PRESS" else
                "Attack" if supported[key]["category"] == "PHYSICAL" else "SpAttack"
                for key in args.moves}
    labels = {"Neutral"}
    for offense in offenses:
        labels.update(ohko.NATURE_NAMES[offense].values())
    print("\nNature choices filter the analyzer's displayed labels, not complete Pokémon natures.")
    choices = {label: label for label in sorted(labels)}
    aliases = {}
    if "Defense" in offenses:
        for effect, modifier in (("positive", "+Def"), ("negative", "-Def")):
            label = ohko.NATURE_NAMES["Defense"][effect]
            choices[label] = f"{label} ({modifier})"
            aliases[modifier.lower()] = label
    args.nature_labels = choose_many("Nature labels", choices, aliases=aliases)

    profiles = {key: f"{ohko.profile_label(key)} ({ev} attacking / {hp} HP / {defense} defensive EVs)"
                for key, (ev, hp, defense) in ohko.PROFILES.items()}
    args.profiles = choose_many("EV profiles", profiles)
    args.ivs = [int(iv) for iv in choose_many("Attacking IVs", {str(iv): str(iv) for iv in range(32)})]
    item_names = {"none": "No item", "type": "Type booster", "belt": "Expert Belt",
                  "life": "Life Orb", "gem": "Gem", "choice": "Choice item",
                  "iron": "Iron Ball", "wide": "Wide Lens", "zoom": "Zoom Lens"}
    args.items = choose_many("Items", {key: item_names[key] for step in ohko.ITEM_STEPS for key in step})

    mode = choose_one("Target scope", ("real", "focused", "rungs"), "real")
    args.rungs = mode == "rungs"
    args.pre_evos = choose_one("Include unevolved targets", ("yes", "no"), "no") == "yes"
    if mode == "focused":
        targets = {key: mon for key, mon in mons.items()
                   if (args.pre_evos or not mon["evolves"]) and not key.endswith(("_GMAX", "_ETERNAMAX"))}
        args.defenders = choose_defenders(targets)
    elif args.rungs:
        args.neutral = choose_one("Include neutral non-STAB coverage", ("yes", "no"), "no") == "yes"
        args.real_two = choose_one("Include actual 2x opponents", ("yes", "no"), "no") == "yes"
    args.no_pre_status = choose_one("Include pre-battle status variants", ("yes", "no"), "yes") == "no"
    while True:
        output = input("Output stem (blank for the default results folder): ").strip()
        if not output or not Path(output).suffix:
            args.output = output or None
            break
        print("Output must be a path stem without an extension.")
    ohko.run(args)


if __name__ == "__main__":
    try:
        main()
    except (EOFError, KeyboardInterrupt):
        print("\nCancelled.", file=sys.stderr)
        sys.exit(1)
    except ValueError as error:
        print(f"Error: {error}", file=sys.stderr)
        sys.exit(2)
