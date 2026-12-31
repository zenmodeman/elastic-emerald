#!/usr/bin/env python3
"""Find guaranteed minimum-roll OHKOs in singles at level 50 by default.

Examples from the repository root

  # Check all supported moves against fully evolved forms.
  python3 tools/elastic_emerald_helpers/analyze_ohko.py Slaking

  # Show damage ranges for one matchup at 31 attacking IVs.
  python3 tools/elastic_emerald_helpers/analyze_ohko.py Slaking --moves "Ice Punch" --defenders Dragonite --ivs 31 --items none

  # Compare Mega Delphox at base 159 and 160 Sp. Atk with Delphoxite.
  python3 tools/elastic_emerald_helpers/analyze_ohko.py DelphoxMega --stats vanilla --items none --base-increase SpAttack 1 --output fox

Reading a base stat comparison

  --stats selects the starting stats for both sides. Elastic is the default.
  --base-increase changes only the attacker. Use a positive whole number
  with Attack, SpAttack or Defense (Body Press). Requires real targets and
  cannot be combined with --rungs. Use --items none for stone-based Megas.
  Reports display the required Mega Stone for that item choice.

  For each item, compare the best selected moves using the boosted stat.
  New OHKOs were impossible even at 31 IVs. Reductions show the old and
  new minimum IVs. Use --moves to isolate one move. The --ivs filter
  selects gains while minimum requirements always use the full IV range.

  --output fox writes fox.md and fox.json in the ohko_results directory.
  Supply a path with a directory to write elsewhere.
"""
import argparse
import json
import os
import re
import subprocess
import sys
from bisect import bisect_left, bisect_right
from collections import defaultdict
from functools import cache
from itertools import product
from math import prod
from pathlib import Path

if __package__:
    from .analyze_stab_walls import ROOT, load_chart, preprocess, species_entries
else:
    from analyze_stab_walls import ROOT, load_chart, preprocess, species_entries

DATA = ROOT / "src/data"
OUTPUT_DIR = Path(__file__).resolve().parent / "ohko_results"
NATURE_PERCENT = {"positive": 110, "neutral": 100, "negative": 90}
NATURE_NAMES = {
    "Attack": {"positive": "Adamant", "negative": "Modest"},
    "SpAttack": {"positive": "Modest", "negative": "Adamant"},
    "Defense": {"positive": "Impish", "negative": "Lonely"},
}
NATURE_LABELS = sorted({"Neutral"} | {name for names in NATURE_NAMES.values() for name in names.values()})
PROFILES = {
    "evless": (0, 0, 0), "competitive": (252, 4, 0), "moderate": (252, 128, 0),
    "hp": (252, 252, 0), "full": (252, 252, 252),
}
# The original -1 through +5 calibration includes synthetic pairs. Extensions
# use real fully evolved stats. No eligible pair was found for -9 or +11.
BULK_RUNGS = {
   -11: [(50,20),(55,20)],
   -10: [(55,25)],
    -8: [(59,31),(100,20)],
    -7: [(65,35),(55,35)],
    -6: [(55,45),(60,40),(70,40),(48,48),(50,45),(71,37)],
    -5: [(65,45),(55,50),(60,50),(50,55),(80,40),(58,48),(53,53)],
    -4: [(60,55),(70,50),(35,70),(58,58),(63,55),(62,52)],
    -3: [(65,60),(75,55),(85,50),(55,65),(95,46),(82,51),(70,58)],
    -2: [(80,60),(70,65),(100,50),(55,75),(67,67),(109,47),(79,60)],
    -1: [(75,70),(60,80),(90,60),(50,90),(100,60),(125,50),(150,40),(70,70),(80,70),(70,75),(95,60)],
     0: [(75,80),(90,70),(60,90),(100,65),(50,100),(125,55),(150,45),(150,44),(70,80),(110,60),(80,75),(85,70)],
     1: [(90,80),(75,90),(100,75),(60,105),(125,65),(50,110),(150,55),(130,60),(40,120),(170,45),(150,54),(60,100),(70,90),(110,70),(85,80)],
     2: [(90,90),(75,100),(100,85),(125,70),(60,115),(150,60),(50,125),(144,60),(135,65),(45,130),(60,110),(100,80),(120,70),(80,95),(105,80)],
     3: [(90,100),(100,95),(75,115),(125,80),(60,130),(150,70),(50,140),(160,65),(154,68),(200,50),(59,131),(55,135),(55,130),(80,110),(100,90),(120,80),(75,110),(80,105),(105,90)],
     4: [(100,105),(90,115),(75,130),(125,90),(150,80),(60,145),(50,160),(223,53),(50,150),(58,145),(60,140),(50,152),(60,138),(70,130),(80,120),(90,110),(65,140),(95,110),(105,100)],
     5: [(100,120),(90,130),(75,145),(125,105),(150,90),(60,160),(50,175),(165,80),(20,230),(100,115),(110,110),(130,100),(75,140),(85,130),(90,125),(125,100)],
     6: [(100,130),(120,120),(150,100),(80,150),(90,150),(100,135),(100,140),(110,120),(115,130),(106,130),(78,154),(137,107),(92,140)],
     7: [(100,150),(150,115),(160,110),(70,180),(100,160),(150,120),(106,154),(75,175),(88,160),(61,211),(154,108),(216,85)],
     8: [(75,200),(80,200),(155,125),(95,180),(95,184),(135,143),(216,95),(216,91)],
     9: [(70,230),(75,230)],
    10: [(216,121)],
    12: [(255,135)],
}
# Only opt in effects whose first unassisted hit is modeled.
EFFECTS = set("""
HIT RECOIL EARTHQUAKE STEAL_ITEM BODY_PRESS PSYSHOCK POWER_BASED_ON_TARGET_HP
FLAIL RETURN FRUSTRATION FLING HEAT_CRASH LOW_KICK FACADE KNOCK_OFF STOMPING_TANTRUM
LASH_OUT RETALIATE PURSUIT ROUND SMACK_DOWN SECRET_POWER SOLAR_BEAM SUCKER_PUNCH
FOCUS_PUNCH SEMI_INVULNERABLE HIGH_JUMP_KICK EXPLOSION U_TURN RAPID_SPIN
""".split())
ABILITIES = set("""
NONE TRUANT COMPOUND_EYES VICTORY_STAR NO_GUARD HUSTLE ADAPTABILITY HUGE_POWER PURE_POWER TECHNICIAN IRON_FIST TOUGH_CLAWS
HEAVY_METAL LIGHT_METAL GUTS OVERGROW TORRENT BLAZE SWARM STATIC LEVITATE
INTIMIDATE STURDY PRESSURE INNER_FOCUS IMMUNITY THICK_FAT WATER_ABSORB
""".split())


def profile_label(profile):
    return "No bulk Investment" if profile == "competitive" else profile.title()


def nature_effects(args, offense):
    labels = getattr(args, "nature_labels", None)
    return [effect for effect in args.natures
            if labels is None or NATURE_NAMES[offense].get(effect, "Neutral") in labels]


def label(key):
    return key.replace("_", " ").title()


def normalize(value):
    return re.sub("[^A-Z0-9]", "", value.upper().replace("É", "E"))


def resolve(value, options):
    for key in options:
        if normalize(value) == normalize(key):
            return key
    raise ValueError(f"Unknown or unavailable selection: {value}")


def field(body, key, default=""):
    match = re.search(r"\." + key + r"\s*=\s*([^,]+)", body)
    return match[1].strip() if match else default


def resolve_conditions(source):
    # Ask cpp to evaluate generation predicates with C semantics.
    source = re.sub(r"\(\(([0-9][0-9 +<>=!&|*-]*)\)\s*\?", r"(\1 ?", source)
    pattern = re.compile(r"\(?([0-9][0-9 +<>=!&|*-]*)\?\s*(\w+)\s*:\s*(\w+)\)?")
    conditions = sorted({m[1] for m in pattern.finditer(source)})
    flags = preprocess("\n".join(f"#if {c}\n1\n#else\n0\n#endif" for c in conditions))
    selected = dict(zip(conditions, flags.split(), strict=True))
    return pattern.sub(lambda m: m[2] if selected[m[1]] == "1" else m[3], source)


STANDARD = {"healthy", "full HP target", "ordinary hit", "no target item"}


BASE_STATS = ("HP", "Attack", "Defense", "SpAttack", "SpDefense", "Speed")


@cache
def form_changes():
    return preprocess(f'#include "{DATA}/pokemon/form_change_tables.h"')


@cache
def mega_stones():
    return dict(re.findall(
        r"\{\s*FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM,\s*SPECIES_(\w+),\s*ITEM_(\w+)",
        form_changes()))


def baseline_item(species, items):
    stone = mega_stones().get(species)
    if not stone:
        return "no item"
    return re.search(r'\.name\s*=\s*\w+\("([^"]+)"', items[stone])[1]


@cache
def item_locked_forms():
    """Only destination forms requiring an item are locked, not their base forms."""
    source = form_changes()
    locked = set(re.findall(
        r"\{FORM_CHANGE_(?:ITEM_HOLD|BEGIN_BATTLE|BATTLE_MEGA_EVOLUTION_ITEM|"
        r"BATTLE_PRIMAL_REVERSION|BATTLE_ULTRA_BURST),\s*SPECIES_(\w+),\s*ITEM_(?!NONE\b)\w+",
        source))
    return locked | {name + "_TERA" for name in locked if name.startswith("OGERPON_")}


def species_data(stats_mode="elastic"):
    entries = dict(species_entries(elastic_stats=stats_mode == "elastic"))
    bodies = resolve_conditions("\n@@\n".join(entries.values())).split("\n@@\n")
    mons = {}
    for name, body in zip(entries, bodies, strict=True):
        types = re.search(r"\.types\s*=\s*(?:MON_TYPES\(|\{)([^)}]+)", body)[1]
        stats = {s: int(field(body, "base" + s)) for s in BASE_STATS}
        slots = re.search(r"\.abilities\s*=\s*\{([^}]+)", body)[1]
        abilities = sorted(set(re.findall(r"ABILITY_(\w+)", slots)) - {"NONE"})
        mons[name[8:]] = dict(stats, abilities=abilities, types=sorted(set(re.findall(r"TYPE_(\w+)", types))),
                              weight=int(field(body, "weight", "0")),
                              evolves=bool(field(body, "evolutions")), body=body)
    return mons


def learnset(body, cutoff):
    moves = set()
    for key, path in (("levelUpLearnset", "level_up_learnsets/gen_9.h"),
                      ("teachableLearnset", "teachable_learnsets.h"), ("eggMoveLearnset", "egg_moves.h")):
        symbol = field(body, key)
        if not symbol:
            continue
        header = DATA / "pokemon" / path
        if not header.exists():
            raise ValueError(f"Missing {header}. Generate the teachable header as described in the helper README.")
        source = re.sub(r"//[^\n]*|/\*.*?\*/", "", header.read_text(), flags=re.S)
        match = re.search(r"\b" + re.escape(symbol) + r"\[\]\s*=\s*\{(.*?)\};", source, re.S)
        if not match:
            raise ValueError(f"Cannot find {symbol} in {path}")
        if key == "levelUpLearnset":
            for lv, move in re.findall(r"LEVEL_UP_MOVE\((\d+),\s*MOVE_(\w+)", match[1]):
                if int(lv) <= cutoff:
                    moves.add(move)
        else:
            for move in re.findall(r"\bMOVE_(\w+)", match[1]):
                if move in ("UNAVAILABLE", "NONE"):
                    continue
                moves.add(move)
    return moves


def records(path, prefix):
    source = resolve_conditions(preprocess(f'#include "config/item.h"\n#include "{DATA / path}"'))
    parts = re.split(r"\[" + prefix + r"_(\w+)\]\s*=\s*\{", source)
    return dict(zip(parts[1::2], parts[2::2]))


def drawback(body, effect):
    """Identify costs paid after a hit without changing the hit's damage."""
    if effect == "RECOIL" or "MOVE_EFFECT_RECOIL_HP_" in body:
        return "recoil"
    if effect == "EXPLOSION":
        return "user faints"
    if "MOVE_EFFECT_THRASH" in body or "MOVE_EFFECT_UPROAR" in body:
        return "locked into the move"
    for extra in re.findall(r"\{([^{}]*MOVE_EFFECT_STAT_MINUS[^{}]*)\}", body):
        if field(extra, "self") == "1":
            stats = [name for key, name in (("attack", "Attack"), ("defense", "Defense"),
                     ("spAtk", "Sp. Atk"), ("spDef", "Sp. Def"), ("speed", "Speed"))
                     if field(extra, key)]
            return "lowers " + (" and ".join(stats) or "the user's stats")
    return None


def parse_move(key, body):
    effect = field(body, "effect").removeprefix("EFFECT_")
    category = field(body, "category").removeprefix("DAMAGE_CATEGORY_")
    power = field(body, "power")
    typ = field(body, "type").removeprefix("TYPE_")
    if category == "STATUS":
        return "status"
    if field(body, "alwaysCriticalHit") == "1":
        return "always critical"
    if field(body, "multiHit") == "1" or field(body, "strikeCount") not in ("", "1"):
        return "multi-hit"
    accuracy = field(body, "accuracy")
    if not accuracy.isdigit():
        return "unsupported accuracy"
    if (effect not in EFFECTS or not power.isdigit() or not re.fullmatch("[A-Z]+", typ)
            or category not in ("SPECIAL", "PHYSICAL")):
        return f"unsupported effect or fields ({effect})"
    name = re.search(r'\.name\s*=\s*COMPOUND_STRING\("([^"]+)"', body)
    return dict(move=key, name=name[1] if name else label(key), effect=effect, category=category,
                type=typ, power=int(power), drawback=drawback(body, effect),
                accuracy=int(accuracy), hail_hit=field(body, "alwaysHitsInHailSnow") not in ("", "0"),
                contact=field(body, "makesContact") == "1",
                sound=field(body, "soundMove") == "1", wind=field(body, "windMove") == "1",
                ballistic=field(body, "ballisticMove") == "1", punch=field(body, "punchingMove") == "1")


def unseen_move(move, attacker, body, effects):
    """GetDamageMoves for an unrevealed player attack without gimmicks or a charge skip."""
    two_turn = field(effects[move["effect"]], "twoTurnEffect") == "1"
    recharge = "MOVE_EFFECT_RECHARGE" in body
    if move["type"] not in attacker["types"]:
        knowledge = "Unrevealed coverage"
    elif two_turn or recharge or not move["power"]:
        knowledge = "STAB excluded from inference"
    else:
        knowledge = "Hidden STAB"
    return knowledge, two_turn, recharge


def variants(move, iron_ball):
    effect, bp = move["effect"], move["power"]
    if effect == "HEAT_CRASH":
        return [(p, "weight ratio") for p in range(40, 121, 20)]
    if effect == "LOW_KICK":
        return [(p, "target weight") for p in range(20, 121, 20)]
    if effect == "FLAIL":
        return [(bp, "user at 1 HP")]
    if effect == "FLING":
        return [(iron_ball, "throw Iron Ball")]
    if effect in ("RETURN", "FRUSTRATION"):
        return [(102, "255 friendship" if effect == "RETURN" else "0 friendship")]
    if effect == "FACADE":
        return [(bp, "healthy"), (bp * 2, "pre-poisoned"), (bp * 2, "pre-burned")]
    if effect == "KNOCK_OFF":
        return [(bp, "no target item"), (bp, "removable target item")]
    if effect == "SUCKER_PUNCH":
        return [(bp, "target preparing a damaging move")]
    if effect == "FOCUS_PUNCH":
        return [(bp, "focus retained")]
    if effect == "STOMPING_TANTRUM":
        return [(bp, "ordinary hit"), (bp * 2, "previous move failed")]
    if move["two_turn"]:
        return [(bp, "second turn")]
    if move["recharge"]:
        return [(bp, "requires recharge")]
    return [(bp, move["drawback"] or "full HP target")]


def adjust_weight(weight, ability):
    if ability == "HEAVY_METAL":
        return max(weight * 2, 2000)
    if ability == "LIGHT_METAL":
        return max(1, min(weight // 2, 400))
    return max(1, weight)


def weight_power(effect, attacker, defender, ability):
    weight = max(1, defender["weight"])
    if effect == "LOW_KICK":
        return 20 + 20 * sum(weight >= limit for limit in (100, 250, 500, 1000, 2000))
    user = adjust_weight(attacker["weight"], ability)
    return (40, 40, 60, 80, 100, 120)[min(5, user // weight)]


def stat(base, iv, ev, level, nature="neutral", hp=False):
    value = (2 * base + iv + ev // 4) * level // 100
    return value + level + 10 if hp else (value + 5) * NATURE_PERCENT[nature] // 100


def apply(value, modifier):
    """Engine UQ4.12 multiplication by an integer, ties rounded down."""
    return (value * modifier + 2047) // 4096


def modifiers(move, bp, condition, ability, item, attack, stab, defender="NONE", factor=1):
    physical = move["category"] == "PHYSICAL"
    power_mod = 6144 if condition == "removable target item" else 4096
    if item == "gem":
        boost = 4096 + (4096 * move["gem_percent"] + 50) // 100
        power_mod = (power_mod * boost + 2048) // 4096
    # Technician checks raw BP before the Facade and Stomping Tantrum modifiers.
    raw = move["power"] if move["effect"] in ("FACADE", "STOMPING_TANTRUM") else bp
    if ability == "TECHNICIAN" and raw <= 60:
        power_mod = power_mod * 3 // 2
    if ability == "IRON_FIST" and move["punch"]:
        power_mod = (power_mod * 4915 + 2048) // 4096
    if ability == "TOUGH_CLAWS" and move["contact"]:
        power_mod = (power_mod * 5325 + 2048) // 4096
    if move["effect"] == "SOLAR_BEAM" and defender in ("SAND_STREAM", "SNOW_WARNING"):
        power_mod = (power_mod + 1) // 2
    if move["type"] == "FIRE":
        if defender in ("HEATPROOF", "WATER_BUBBLE"):
            power_mod = (power_mod + 1) // 2
        elif defender == "DRY_SKIN":
            power_mod = (power_mod * 5120 + 2048) // 4096
    if item == "type":
        power_mod = (power_mod * 4915 + 2048) // 4096
    atk_mod = 4096
    if physical and ability in ("HUGE_POWER", "PURE_POWER"):
        atk_mod = 8192
    if physical and ability == "HUSTLE":
        atk_mod = 6144
    if physical and ability == "GUTS" and condition.startswith("pre-"):
        atk_mod = 6144
    if ((defender == "THICK_FAT" and move["type"] in ("ICE", "FIRE"))
            or (defender == "PURIFYING_SALT" and move["type"] == "GHOST")):
        atk_mod = apply(atk_mod, 2048)
    if item == "choice":
        atk_mod = apply(atk_mod, 6144)
    return dict(effective_power=apply(bp, power_mod), effective_attack=apply(attack, atk_mod),
                stab_mod=(8192 if ability == "ADAPTABILITY" else 6144) if stab else 4096,
                final_mod=5324 if item == "life" else 4915 if item == "belt" and factor >= 2 else 4096)


def damage(level, defense, effectiveness, effective_power, effective_attack, stab_mod, final_mod):
    base = (2 * level // 5 + 2) * effective_power * effective_attack // defense // 50 + 2
    def roll(percent):
        value = apply(base * percent // 100, stab_mod)
        value = apply(value, int(effectiveness * 4096))
        return max(1, apply(value, final_mod)) if effectiveness else 0
    return roll(85), roll(100)


@cache
def target(pair, level, hp_ev, def_ev):
    return stat(pair[0], 31, hp_ev, level, hp=True), stat(pair[1], 31, def_ev, level)


def evaluate(pair, row, shedinja=False):
    hp, defense = target(pair, row["level"], row["hp_ev"], row["def_ev"])
    if shedinja:
        hp = 1
    low, high = damage(row["level"], defense, row["effectiveness"], **row["modifiers"])
    return dict(pair=pair, hp=hp, defense=defense, minimum=low, maximum=high,
                margin=low - hp, success=low >= hp)


def ladder(row):
    rungs = {}
    ceiling = None
    continuous = True
    for rung, pairs in BULK_RUNGS.items():
        worst = min((evaluate(pair, row) for pair in pairs), key=lambda r: r["margin"])
        rungs[rung] = worst
        continuous &= worst["success"]
        if continuous:
            ceiling = rung
    return ceiling, rungs


def coverage(move, types, chart, defenders):
    factors = chart["TYPE_" + move["type"]]
    mono = {t[5:]: factors[t] for t in types}
    dual = {"/".join(m["types"]): prod(mono[t] for t in m["types"])
            for m in defenders.values() if len(m["types"]) == 2}
    return mono, dict(sorted(dual.items()))


# Lens cutoffs are the requested Nuzlocke policy. Apply the actual item
# percentage after the attacker's ability, with GetTotalAccuracy's truncation.
LENSES = {"wide": ("WIDE_LENS", 90), "zoom": ("ZOOM_LENS", 80)}


def attacker_accuracy(move, ability):
    accuracy = move["accuracy"]
    if accuracy == 0 or ability == "NO_GUARD":
        return 100
    if ability == "COMPOUND_EYES":
        return accuracy * 130 // 100
    if ability == "VICTORY_STAR":
        return accuracy * 110 // 100
    if ability == "HUSTLE" and move["category"] == "PHYSICAL":
        return accuracy * 80 // 100
    return accuracy


def accuracy_plan(move, ability, item, items, cases, min_speed):
    """Return the qualifying target indices, or None for universal accuracy."""
    accuracy = attacker_accuracy(move, ability)
    if item in LENSES:
        key, cutoff = LENSES[item]
        if accuracy >= 100 or accuracy < cutoff:
            return set()
        boost = int(field(items[key], "holdEffectParam"))
        if accuracy * (100 + boost) // 100 < 100:
            return set()
        if item == "wide":
            return None
        # Equal priority, no switches. Synthetic rungs have no Speed.
        return {i for i, case in enumerate(cases) if min_speed < case["speed"]}
    if accuracy >= 100:
        return None
    # CanMoveSkipAccuracyCalc also depends on the defender's ability and weather.
    return {i for i, case in enumerate(cases) if case["ability"] == "NO_GUARD"
            or (move["hail_hit"] and case["weather"] in ("hail", "snow"))}


def attack_setup(args, attacker, move, ability, items, cases=()):
    physical = move["category"] == "PHYSICAL"
    offense = "Attack" if physical else "SpAttack"
    if move["effect"] == "BODY_PRESS":
        offense = "Defense"
    defense = "Defense" if physical or move["effect"] == "PSYSHOCK" else "SpDefense"
    stab = move["type"] in attacker["types"]
    choices = dict(none=getattr(args, "baseline_item", "no item"), belt="Expert Belt", life="Life Orb", choice="Choice Band" if physical else "Choice Specs")
    for key, body in items.items():
        if field(body, "holdEffect") == "HOLD_EFFECT_TYPE_POWER" and field(body, "secondaryId") == "TYPE_" + move["type"]:
            choices["type"] = re.search(r'\.name\s*=\s*\w+\("([^"]+)"', body)[1]
    if "gem" in move:
        choices["gem"] = move["gem"]
    choices.update(wide="Wide Lens", zoom="Zoom Lens")
    loadouts = {i: choices[i] for i in args.items if i in choices}
    if move["effect"] == "FLING":
        loadouts = {"iron": "Iron Ball"} if "iron" in args.items else {}
    plans = {}
    for item, name in loadouts.items():
        eligible = accuracy_plan(move, ability, item, items, cases, args.min_speed)
        if eligible is None or eligible:
            plans[item] = name, eligible
    return offense, defense, stab, plans


def attack_variants(args, attacker, move, items):
    for bp, condition in variants(move, int(field(items["IRON_BALL"], "flingPower"))):
        if args.no_pre_status and condition.startswith("pre-"):
            continue
        if move["effect"] == "FLAIL":
            # With 31 HP IVs and no HP EVs, 1 HP can fall outside the top band at low levels.
            hp = stat(attacker["HP"], 31, 0, args.level, hp=True)
            fraction = max(1, 48 // hp)
            bp = next(p for limit, p in ((1, 200), (4, 150), (9, 100), (16, 80), (32, 40), (48, 20))
                      if fraction <= limit)
        yield bp, condition


def scenarios(args, attacker, move, ability, items, defenders, mono, dual):
    offense, defense, stab, loadouts = attack_setup(args, attacker, move, ability, items)
    for bp, condition in attack_variants(args, attacker, move, items):
        for factor in (1, 2, 4):
            names = [label(t) for t, f in mono.items() if f == factor]
            pairs = [label(t) for t, f in dual.items() if f == factor]
            if not names and not pairs:
                continue
            actual = {}
            if factor == 4 or args.defenders or (args.real_two and factor == 2):
                for name, mon in defenders.items():
                    if args.defenders and name not in args.defenders:
                        continue
                    if prod(mono[t] for t in mon["types"]) != factor:
                        continue
                    if move["effect"] in ("HEAT_CRASH", "LOW_KICK"):
                        if bp != weight_power(move["effect"], attacker, mon, ability):
                            continue
                    actual[name] = mon
            if factor == 1 and not (stab or args.neutral or actual or (args.moves and 2 not in mono.values())):
                continue
            for profile, nature, iv, item in product(args.profiles, nature_effects(args, offense), args.ivs, loadouts):
                if item == "belt" and factor < 2:
                    continue
                ev, hp_ev, def_ev = PROFILES[profile]
                attack = stat(attacker[offense], iv, ev, args.level, nature)
                standard = condition in STANDARD
                row = dict(move=move["move"], ability=ability, bp=bp, condition=condition,
                           standard=standard, ai_knowledge=move["ai_knowledge"],
                           stab=stab, effectiveness=factor, item=loadouts[item][0], item_kind=item, level=args.level,
                           profile=profile, category=move["category"], nature_effect=nature,
                           nature=NATURE_NAMES[offense].get(nature, "Neutral"),
                           offense=offense, iv=iv, ev=ev, attack=attack, target_stat=defense,
                           hp_ev=hp_ev, def_ev=def_ev,
                           modifiers=modifiers(move, bp, condition, ability, item, attack, stab, factor=factor))
                row["ceiling"], row["rungs"] = ladder(row)
                unboosted = row
                if condition == "removable target item":
                    unboosted = dict(row, modifiers=modifiers(move, bp, "", ability, item, attack, stab, factor=factor))
                row["actual"] = {
                    name: dict(evaluate((mon["HP"], mon[defense]),
                                        unboosted if name in item_locked_forms() else row, name == "SHEDINJA"),
                               types=mon["types"], weight=mon["weight"])
                    for name, mon in actual.items()
                }
                yield row


def join_words(parts):
    if len(parts) < 3:
        return " and ".join(parts)
    return ", ".join(parts[:-1]) + ", and " + parts[-1]


def iv_label(ivs, tested=()):
    """Use + only when the same outcome holds through the highest tested IV of 31."""
    ivs = sorted(set(ivs))
    if len(ivs) > 1 and ivs[-1] == 31 and all(iv in ivs for iv in tested if iv >= ivs[0]):
        return f"{ivs[0]}+ IVs"
    if len(ivs) == 1:
        return f"{ivs[0]} IV" if ivs[0] == 1 else f"{ivs[0]} IVs"
    spans = []
    start = end = ivs[0]
    for iv in ivs[1:]:
        if iv != end + 1:
            spans.append(str(start) if start == end else f"{start}–{end}")
            start = iv
        end = iv
    spans.append(str(start) if start == end else f"{start}–{end}")
    return " or ".join(spans) + " IVs"


def move_label(name, bp, condition):
    power = f"{bp} BP" if isinstance(bp, int) else "weight-based"
    note = "" if condition in ("full HP target", "weight ratio", "target weight", "throw Iron Ball") else f", {condition}"
    return f"**{name}** ({power}{note})"


def combine_items(entries):
    """Merge paired alternatives only when the displayed outcomes agree."""
    groups = {}
    for kind, name, outcome in entries:
        pair = {"belt": "type", "gem": "life"}.get(kind, kind)
        groups.setdefault((pair, outcome), []).append(name)
    for (_, outcome), names in groups.items():
        yield " or ".join(names), outcome


def incremental_rungs(groups):
    """Keep an item's ceiling only when it improves on every earlier step."""
    best = {}
    kept = defaultdict(dict)
    rank = {kind: i for i, step in enumerate(ITEM_STEPS) for kind in step}
    for ceiling in sorted(groups, key=lambda x: (x is not None, x), reverse=True):
        for key, ivs in groups[ceiling].items():
            for iv in ivs:
                target = key[:-2], iv
                best[target] = min(best.get(target, len(ITEM_STEPS)), rank[key[-2]])
        for key, ivs in groups[ceiling].items():
            gains = [iv for iv in ivs if rank[key[-2]] <= best[key[:-2], iv]]
            if gains:
                kept[ceiling][key] = gains
    return kept


def rung_bullets(rows, ceiling, tested):
    outcome = (f"clears through rung {ceiling:+d}" if ceiling is not None else
               f"falls short of rung {min(BULK_RUNGS):+d}")
    previous = None
    by_move = defaultdict(list)
    for key, ivs in rows.items():
        by_move[key[:-2]].append((*key[-2:], tuple(ivs)))
    for (conditional, knowledge, name, condition, bp, factor), entries in sorted(by_move.items()):
        if previous != (conditional, knowledge):
            title = "Conditional attacks and drawbacks" if conditional else "Standard attacks"
            yield f"\n**{title} · {knowledge}**\n"
            previous = conditional, knowledge
        by_iv = defaultdict(list)
        for iv in tested:
            for item, _ in combine_items((kind, name, True) for kind, name, ivs in entries if iv in ivs):
                by_iv[item].append(iv)
        for item, ivs in by_iv.items():
            yield (f"- {move_label(name, bp, condition)} {outcome} at {factor}× "
               f"with {item} and {iv_label(ivs, tested)}.")


# Full-HP singles. Omitted abilities share one unmodified branch per form.
ABSORB = {
    "GROUND": {"LEVITATE", "EELEVATE", "EARTH_EATER"},
    "ELECTRIC": {"VOLT_ABSORB", "MOTOR_DRIVE", "LIGHTNING_ROD"},
    "WATER": {"WATER_ABSORB", "STORM_DRAIN", "DRY_SKIN"},
    "FIRE": {"FLASH_FIRE", "WELL_BAKED_BODY"},
    "GRASS": {"SAP_SIPPER"},
}
DEFENSIVE = set.union(*ABSORB.values()) | set("""
FUR_COAT FILTER SOLID_ROCK PRISM_ARMOR FLUFFY ICE_SCALES MULTISCALE SHADOW_SHIELD
THICK_FAT PURIFYING_SALT HEATPROOF WATER_BUBBLE AURA_GUARD SAND_STREAM SNOW_WARNING
NO_GUARD WONDER_GUARD STURDY DISGUISE ICE_FACE SOUNDPROOF BULLETPROOF WIND_RIDER PUNK_ROCK
LIGHT_METAL HEAVY_METAL TERA_SHELL
""".split())


def distinct_forms(defenders, requested, weighted):
    """Keep the first eligible form of each species with the same battle properties."""
    groups = defaultdict(list)
    for name, mon in defenders.items():
        if requested and name not in requested:
            continue
        key = (field(mon["body"], "natDexNum") or name, tuple(mon[s] for s in BASE_STATS),
               tuple(mon["types"]), tuple(mon["abilities"]), mon["weight"] if weighted else None,
               name.endswith("_DISGUISED"), name == "EISCUE_ICE", name in item_locked_forms())
        groups[key].append(name)
    return ({names[0]: defenders[names[0]] for names in groups.values()},
            {names[0]: names[1:] for names in groups.values() if len(names) > 1})


def defender_cases(defenders, args):
    cases = []
    for name, mon in defenders.items():
        if args.defenders and name not in args.defenders:
            continue
        abilities = set(mon["abilities"])
        active = sorted(abilities & DEFENSIVE)
        if not active or abilities - DEFENSIVE:
            active.insert(0, "NONE")
        for ability in active:
            weather = {"SAND_STREAM": "sand", "SNOW_WARNING": args.icy_weather}.get(ability, "clear")
            case = dict(species=name, ability=ability, weather=weather, types=mon["types"],
                        item_locked=name in item_locked_forms(),
                        speed=stat(mon["Speed"], 31, 0, args.level),
                        weight=adjust_weight(mon["weight"], ability), stats={})
            if ability == "NONE":
                case["unmodeled"] = sorted(abilities - DEFENSIVE)
            for profile in args.profiles:
                _, hp_ev, def_ev = PROFILES[profile]
                stats = {"HP": 1 if name == "SHEDINJA" else stat(mon["HP"], 31, hp_ev, args.level, hp=True)}
                for key in ("Defense", "SpDefense"):
                    defense = stat(mon[key], 31, def_ev, args.level)
                    if key == "Defense" and ability == "FUR_COAT":
                        defense *= 2
                    if ((key == "Defense" and weather in ("hail", "snow") and "ICE" in mon["types"])
                            or (key == "SpDefense" and weather == "sand" and "ROCK" in mon["types"])):
                        defense = apply(defense, 6144)
                    stats[key] = defense
                case["stats"][profile] = stats
            cases.append(case)
    return cases


def defender_effect(move, case):
    """Return actual type multiplier and the defender's final damage modifier."""
    ability = case["ability"]
    typ = move["type"]
    factor = prod(move["mono"][t] for t in case["types"])
    if (ability in ABSORB.get(typ, ())
            or (ability == "WONDER_GUARD" and factor <= 1)
            or (ability == "DISGUISE" and case["species"].endswith("_DISGUISED"))
            or (ability == "ICE_FACE" and case["species"] == "EISCUE_ICE" and move["category"] == "PHYSICAL")
            or (ability == "SOUNDPROOF" and move["sound"])
            or (ability == "BULLETPROOF" and move["ballistic"])
            or (ability == "WIND_RIDER" and move["wind"])):
        return 0, 4096
    if ability == "TERA_SHELL" and factor:
        factor = 0.5
    if ability in ("FILTER", "SOLID_ROCK", "PRISM_ARMOR") and factor >= 2:
        return factor, 3072
    if (ability in ("MULTISCALE", "SHADOW_SHIELD")
            or (ability == "ICE_SCALES" and move["category"] == "SPECIAL")
            or (ability == "AURA_GUARD" and move["contact"])
            or (ability == "PUNK_ROCK" and move["sound"])):
        return factor, 2048
    if ability == "FLUFFY":
        if typ == "FIRE" and not move["contact"]:
            return factor, 8192
        if typ != "FIRE" and move["contact"]:
            return factor, 2048
    return factor, 4096


def invert_round(value, modifier):
    """Smallest integer x with apply(x, modifier) >= value."""
    return (value * 4096 - 2047 + modifier - 1) // modifier


def required_stat(hp, defense, level, factor, power, attack_mod, stab_mod, final_mod):
    """Invert the minimum roll, undoing each integer rounding step separately."""
    if not factor:
        return None
    if hp == 1:
        return 1
    value = invert_round(hp, final_mod)
    value = invert_round(value, int(factor * 4096))
    value = invert_round(value, stab_mod)
    base = (value * 100 + 84) // 85
    divisor = (2 * level // 5 + 2) * power
    effective = ((base - 2) * 50 * defense + divisor - 1) // divisor
    return max(1, invert_round(effective, attack_mod))


def real_matchups(args, attacker, move, ability, items, cases):
    offense, defense, stab, loadouts = attack_setup(args, attacker, move, ability, items, cases)
    natures = nature_effects(args, offense)
    if not natures:
        return
    if "belt" in loadouts:
        _, accurate = loadouts["belt"]
        if not any(factor >= 2 and (accurate is None or i in accurate)
                   for i, factor in enumerate(move["target_effectiveness"])):
            del loadouts["belt"]
    weighted = move["effect"] in ("HEAT_CRASH", "LOW_KICK")
    powers = move["target_bp"][ability] if weighted else None
    variants_for_move = attack_variants(args, attacker, move, items)
    if weighted:
        # The generic ladder has several hypothetical weight bands. Real targets use just their own.
        variants_for_move = [next(variants_for_move)]
    for bp, condition in variants_for_move:
        for profile, item in product(args.profiles, loadouts):
            ev = PROFILES[profile][0]
            item_name, eligible = loadouts[item]
            thresholds, details = [], []
            by_species = defaultdict(list)
            # Reuse modifiers across all defenders sharing the same mechanics.
            mods = {}
            for index, case in enumerate(cases):
                power = powers[index] if weighted else bp
                target_ability = case["ability"]
                factor = move["target_effectiveness"][index]
                locked = condition == "removable target item" and case["item_locked"]
                key = power, target_ability, factor >= 2, locked
                if key not in mods:
                    # Applying a fixed-point multiplier to 4096 returns the multiplier itself.
                    mods[key] = modifiers(move, power, "" if locked else condition, ability, item,
                                          4096, stab, target_ability, factor)
                mod = mods[key]
                reduction = move["target_final_mod"][index]
                final = apply(mod["final_mod"], reduction)
                stats = case["stats"][profile]
                hp, bulk = stats["HP"], stats[defense]
                accurate = eligible is None or index in eligible
                applicable = item != "belt" or factor >= 2
                needed = None if not applicable or not accurate or target_ability == "STURDY" else required_stat(
                    hp, bulk, args.level, factor, mod["effective_power"], mod["effective_attack"],
                    mod["stab_mod"], final)
                thresholds.append(needed)
                by_species[case["species"]].append(needed)
                if args.defenders:
                    details.append((factor, power, bulk, hp, mod, final, accurate))
            # Count each form once. A blocked branch precludes an all-ability KO.
            all_cases, any_case = [], []
            for name, values in by_species.items():
                finite = [n for n in values if n is not None]
                if finite:
                    any_case.append(min(finite))
                if len(finite) == len(values):
                    all_cases.append((max(finite), name))
            all_cases.sort()
            any_case.sort()
            results = []
            for nature, iv in product(natures, args.ivs):
                attack = stat(attacker[offense], iv, ev, args.level, nature)
                count = bisect_right(all_cases, attack, key=lambda entry: entry[0])
                result = dict(nature=NATURE_NAMES[offense].get(nature, "Neutral"), nature_effect=nature,
                              iv=iv, attack=attack, all_abilities=count,
                              some_abilities_only=bisect_right(any_case, attack) - count,
                              last_ko=all_cases[count-1] if count else None,
                              next_ko=all_cases[count] if count < len(all_cases) else None)
                if args.defenders:
                    result["actual"] = []
                    for case, needed, detail in zip(cases, thresholds, details):
                        factor, power, bulk, hp, mod, final, accurate = detail
                        if item == "belt" and factor < 2:
                            result["actual"].append(dict(species=case["species"], ability=case["ability"],
                                                         accurate=accurate, applicable=False, effectiveness=factor,
                                                         success=False, required_stat=None))
                            continue
                        if not accurate:
                            result["actual"].append(dict(species=case["species"], ability=case["ability"],
                                                         accurate=False, success=False, required_stat=None))
                            continue
                        lo, hi = damage(args.level, bulk, factor, mod["effective_power"],
                                        apply(attack, mod["effective_attack"]), mod["stab_mod"], final)
                        if case["ability"] == "STURDY":
                            lo, hi = min(lo, hp - 1), min(hi, hp - 1)
                        result["actual"].append(dict(species=case["species"], ability=case["ability"],
                                                     accurate=True, effectiveness=factor, bp=power, hp=hp, defense=bulk,
                                                     minimum=lo, maximum=hi, success=lo >= hp,
                                                     required_stat=needed))
                results.append(result)
            yield dict(move=move["move"], ability=ability, profile=profile, item=item_name, item_kind=item,
                       accurate_targets=None if eligible is None else sorted(eligible),
                       category=move["category"], offense=offense, target_stat=defense, ev=ev,
                       bp="weight" if weighted else bp, condition=condition, stab=stab,
                       ai_knowledge=move["ai_knowledge"], standard=condition in STANDARD,
                       required_stat=thresholds, results=results)


def ability_headings(args, meta, attacker, items, targets):
    """Keep one Markdown heading per distinct set of modeled offensive effects."""
    cases = () if args.rungs else targets
    selected = meta["abilities"]
    candidates = set(attacker["abilities"]) & ABILITIES | set(selected) | {"NONE"}
    effects = defaultdict(lambda: defaultdict(list))
    for move, ability in product(meta["moves"].values(), sorted(candidates)):
        offense, _, stab, plans = attack_setup(args, attacker, move, ability, items, cases)
        signature = effects[offense][ability]
        if not plans:
            continue
        variants = list(attack_variants(args, attacker, move, items))
        if move["effect"] in ("HEAT_CRASH", "LOW_KICK"):
            powers = tuple(weight_power(move["effect"], attacker, target, ability) for target in targets)
            signature.append(powers)
            if not args.rungs:
                variants = [(bp, variants[0][1]) for bp in sorted(set(powers))]
        # A fixed-point unit exposes the attack multiplier without stat rounding.
        mods = [modifiers(move, bp, condition, ability, item, 4096, stab)
                for (bp, condition), item in product(variants, plans)]
        signature.append((move["move"], plans, mods))

    headings = {}
    for offense, signatures in effects.items():
        changed = any(value != signatures["NONE"] for value in signatures.values())
        remaining = list(selected)
        while remaining:
            first = remaining[0]
            same = [a for a in remaining if signatures[a] == signatures[first]]
            remaining = [a for a in remaining if a not in same]
            if first == "NONE":
                title = "No ability modifier"
            else:
                title = " / ".join(map(label, same)) if changed else ""
            headings[offense, first] = title
    return headings


def attack_heading(category, nature, ev, offense, ability):
    stat_name = "Sp. Atk" if offense == "SpAttack" else offense
    display = "Neutral Nature" if nature == "Neutral" else nature
    suffix = f" · {ability}" if ability else ""
    return f"\n### {category.title()} attacks · {display} · {ev} {stat_name} EVs{suffix}\n"


def gain_entries(forms, options, baseline, boosted, tested):
    """Compare the best reachable thresholds for one item across all 32 IVs."""
    groups = defaultdict(list)
    for name, branches in forms:
        by_result = defaultdict(list)
        for index, ability in branches:
            possible = [(thresholds[index], title) for title, thresholds in options
                        if thresholds[index] is not None]
            if not possible:
                continue
            needed = min(value for value, _ in possible)
            old = bisect_left(baseline, needed)
            new = bisect_left(boosted, needed)
            ivs = tuple(iv for iv in tested if new <= iv < old)
            if not ivs:
                continue
            moves = tuple(title for value, title in possible if value <= boosted[new])
            by_result[old, new, ivs, moves].append(ability)
        for key, abilities in by_result.items():
            suffix = "" if len(abilities) == len(branches) else f" ({' or '.join(abilities)})"
            groups[key].append(name + suffix)
    for (old, new, ivs, moves), names in sorted(groups.items(), key=lambda pair: pair[0][1]):
        yield dict(kind="new" if old == 32 else "reduction", before_iv=None if old == 32 else old,
                   after_iv=new, ivs=ivs, moves=moves, targets=names)


def gain_report(args, prefix, meta, report, attacker, items, cases):
    offense, amount = args.base_increase
    before = attacker[offense]
    after = before + int(amount)
    forms = target_groups(cases)
    meta.pop("threshold_unit")
    meta.update(increase=dict(stat=offense, before=before, after=after), tested_ivs=args.ivs)
    report.append(f"Base {offense} {before} → {after} across {len(forms)} forms. "
                  f"Each item uses the best selected attack using {offense}, including conditional moves. "
                  "Listed moves work at the new minimum. Parentheses on targets identify ability branches. "
                  "Unmodeled abilities use baseline defenses. "
                  f"Source revision `{meta['revision']}` using local files.\n")
    options = defaultdict(list)
    for move, ability in product(meta["moves"].values(), meta["abilities"]):
        for row in real_matchups(args, attacker, move, ability, items, cases):
            if row["offense"] == offense:
                title = move_label(move["name"], row["bp"], row["condition"])
                options[row["profile"], ability, row["item"]].append((title, row["required_stat"]))

    gains = []
    tested = sorted(set(args.ivs))
    for (profile, ability, item), attacks in options.items():
        ev = PROFILES[profile][0]
        for effect in nature_effects(args, offense):
            nature = NATURE_NAMES[offense].get(effect, "Neutral")
            baseline = [stat(before, iv, ev, args.level, effect) for iv in range(32)]
            boosted = [stat(after, iv, ev, args.level, effect) for iv in range(32)]
            entries = list(gain_entries(forms, attacks, baseline, boosted, tested))
            if entries:
                gains.append(dict(profile=profile, ability=ability, item=item, nature=nature, gains=entries))

    headings = ability_headings(args, meta, attacker, items, cases)
    for kind, heading, note in (
            ("new", "Completely new OHKOs", "The original build fell short even at 31 IVs. Each bullet gives the new minimum."),
            ("reduction", "IV requirement reductions", "The original build could already guarantee the KO. Minimum IVs are shown before → after.")):
        report.append(f"\n## {heading}\n\n{note}\n")
        found = False
        for profile in args.profiles:
            ev, hp, defense = PROFILES[profile]
            rows = [(row, entry) for row in gains
                    if row["profile"] == profile and (offense, row["ability"]) in headings
                    for entry in row["gains"] if entry["kind"] == kind]
            if not rows:
                continue
            found = True
            report.append(f"\n### {profile_label(profile)} · {ev} {offense} EVs vs {hp} HP / {defense} defensive EVs\n")
            previous = None
            for row, entry in rows:
                setup = (row["nature"], row["ability"], row["item"])
                if setup != previous:
                    title = " · ".join(filter(None, (row["nature"], headings[offense, row["ability"]], row["item"])))
                    report.append(f"\n#### {title}\n")
                    previous = setup
                minimum = iv_label([entry["after_iv"]])
                if kind == "reduction":
                    minimum = f"{entry['before_iv']} → {minimum}"
                moves = " or ".join(entry["moves"])
                report.append(f"- {minimum} · {moves} — {', '.join(entry['targets'])}")
        if not found:
            report.append("No qualifying gains at the selected IVs.")
    prefix.with_suffix(".json").write_text(json.dumps(dict(metadata=meta, scenarios=gains)) + "\n")
    prefix.with_suffix(".md").write_text("\n".join(report) + "\n")
    print(f"Wrote {len(gains)} improved scenarios to {prefix}.json and {prefix}.md")


def real_report(args, prefix, meta, report, attacker, defenders, items):
    cases = defender_cases(defenders, args)
    total = len({case["species"] for case in cases})
    for move in meta["moves"].values():
        move["target_effectiveness"], move["target_final_mod"] = zip(
            *(defender_effect(move, case) for case in cases))
        if move["effect"] in ("LOW_KICK", "HEAT_CRASH"):
            move["target_bp"] = {ability: [weight_power(move["effect"], attacker, case, ability)
                                           for case in cases] for ability in meta["abilities"]}
    meta.update(targets=cases, modeled_defenses=sorted(DEFENSIVE), profiles=PROFILES,
                level=args.level, threshold_unit="Minimum pre-modifier attacking stat, indexed by metadata.targets. Null means blocked, inapplicable or not certain to hit.")
    if getattr(args, "base_increase", None):
        return gain_report(args, prefix, meta, report, attacker, items, cases)
    sections = defaultdict(list)
    count = 0
    with prefix.with_suffix(".json").open("w") as out:
        out.write('{"metadata": ')
        json.dump(meta, out, separators=(",", ":"))
        out.write(', "scenarios": [\n')
        for move, ability in product(meta["moves"].values(), meta["abilities"]):
            for row in real_matchups(args, attacker, move, ability, items, cases):
                if count:
                    out.write(",\n")
                out.write(json.dumps(row, separators=(",", ":")))
                count += 1
                defender_only = row["accurate_targets"] is not None and row["item_kind"] != "zoom"
                if defender_only and not args.defenders and not any(
                        r["all_abilities"] or r["some_abilities_only"] for r in row["results"]):
                    continue
                for result in row["results"]:
                    section = (row["profile"], row["category"], row["offense"], result["nature"], ability)
                    group = (not row["standard"], row["ai_knowledge"], move["name"], row["condition"],
                             row["bp"], row["item_kind"], row["item"])
                    sections[section].append((group, result, row["required_stat"]))
        out.write("\n]}\n")
    if not count:
        report.append("No applicable guaranteed hits for these targets and items.\n")
    elif not sections:
        report.append("No minimum-roll KO is available against targets that guarantee a hit.\n")
    elif not args.defenders:
        report.append(f"Across {total:,} forms, each move lists minimum IVs for new KOs or lower requirements. "
                      f"Order is {args.baseline_item}, type booster or Expert Belt, Life Orb or Gem, Choice, Iron Ball, Wide Lens, then Zoom Lens. "
                      "A paired heading gives the shared minimum. Parentheses show a lower minimum or the only qualifying item. Each item is used alone. No Guard or Snow Warning can guarantee hits without a lens. JSON includes all results.\n")
    elif count:
        report.append("Each target shows its first damage range and later items that newly guarantee a KO. "
                      "JSON includes every range.\n")
    headings = ability_headings(args, meta, attacker, items, cases)
    for profile in args.profiles:
        ev, hp_ev, def_ev = PROFILES[profile]
        report.append(f"\n## {profile_label(profile)} targets · {hp_ev} HP and {def_ev} defensive EVs\n")
        for (prof, category, offense, nature, ability), lines in sorted(sections.items()):
            if prof != profile or (offense, ability) not in headings:
                continue
            title = headings[offense, ability]
            report.append(attack_heading(category, nature, ev, offense, title))
            spread = "EVless" if profile == "evless" else f"{ev} {offense} EVs vs {hp_ev} HP / {def_ev} defensive EVs"
            nature_name = "neutral nature" if nature == "Neutral" else nature
            context = f"{spread}, {nature_name}, {args.stats} stats, Lv. {args.level}"
            if title:
                context += f", {title}"
            report.extend(real_bullets(lines, cases, label(meta["species"]), context))
    prefix.with_suffix(".md").write_text(re.sub(r"\n{3,}", "\n\n", "\n".join(report)) + "\n")
    print(f"Wrote {count} loadouts across {total} forms ({len(cases)} ability cases) to {prefix}.json and {prefix}.md")


def target_groups(cases):
    """Index each form once, including all slots represented by a baseline case."""
    forms = defaultdict(list)
    for index, case in enumerate(cases):
        abilities = case.get("unmodeled") or [case["ability"]]
        names = " or ".join(label(a) for a in abilities)
        name = label(case["species"])
        if name.endswith(" Mega"):
            name = "M-" + name.removesuffix(" Mega")
        if name.endswith(" Alola"):
            name = name.removesuffix(" Alola") + "-A"
        forms[name].append((index, names))
    return sorted(forms.items())


def ko_lists(forms, thresholds, results, exclude=None):
    """Group form names by the exact IVs and ability branches that get KO’d."""
    groups = defaultdict(list)
    strongest = max(r["attack"] for r in results)
    for name, branches in forms:
        reachable = [(i, ability) for i, ability in branches
                     if thresholds[i] is not None and thresholds[i] <= strongest]
        if not reachable:
            continue
        by_ability = defaultdict(list)
        for result in results:
            attack = result["attack"]
            wins = [ability for i, ability in reachable if thresholds[i] <= attack
                    and (exclude is None or exclude[i] is None or attack < exclude[i])]
            if wins:
                condition = "" if len(wins) == len(branches) else " or ".join(wins)
                by_ability[condition].append(result["iv"])
        for condition, ivs in by_ability.items():
            entry = f"{name} ({condition})" if condition else name
            groups[bool(condition), tuple(ivs)].append(entry)
    return groups


def target_bullets(groups, tested=()):
    """An item still works above the IV where a cheaper option catches up."""
    by_iv = defaultdict(set)
    for (_, ivs), names in groups.items():
        minimum = min(ivs)
        qualifying = tuple(sorted(iv for iv in tested if iv >= minimum))
        by_iv[qualifying or tuple(sorted(ivs))].update(names)
    for ivs, names in sorted(by_iv.items()):
        yield f"- {iv_label(ivs, tested)}: {', '.join(sorted(names))}"


def real_bullets(lines, cases, attacker, context):
    forms = target_groups(cases)
    previous = None
    by_move = defaultdict(lambda: defaultdict(list))
    for group, result, thresholds in lines:
        by_move[group[:-2]][group[-2:]].append((result, thresholds))
    for (conditional, knowledge, name, condition, bp), options in sorted(by_move.items()):
        # Keep each prerequisite or drawback distinct, even when ceilings coincide.
        section = (conditional, knowledge, name if conditional else "", condition if conditional else "")
        if section != previous:
            title = f"{name} · {condition}" if conditional else "Standard attacks"
            yield f"\n#### {title} · {knowledge}\n"
            previous = section
        rows = {kind: (item, values) for (kind, item), values in options.items()}
        first = next(iter(rows.values()))[1][0][0]
        if "actual" in first:
            subject = move_label(name, bp, "full HP target" if conditional else condition)
            yield from focused_bullets(subject, rows, cases)
            continue
        results = [result for result, _ in next(iter(rows.values()))[1]]
        thresholds = {kind: (item, values[0][1]) for kind, (item, values) in rows.items()}
        gains = list(item_gains(forms, thresholds, results))
        power = f"{bp} BP" if isinstance(bp, int) else "weight-based"
        prerequisite = f", {condition}" if condition not in ("ordinary hit", "full HP target") else ""
        yield f"\n##### {attacker} {name} ({power}){prerequisite}, {context} · {knowledge}\n"
        if not gains:
            yield "No guaranteed KOs."
        for item, bullets in gains:
            yield f"\n**{item}**"
            yield from bullets


# Alternatives in a step compete against the same earlier items.
ITEM_STEPS = (("none",), ("type", "belt"), ("life", "gem"), ("choice",),
              ("iron",), ("wide",), ("zoom",))


def best_thresholds(left, right):
    return [b if a is None else a if b is None else min(a, b)
            for a, b in zip(left, right, strict=True)]


def paired_targets(forms, entries, previous, results):
    """Group branches by both item minima before collapsing ability names."""
    (left, a), (right, b) = entries
    ordered = sorted((r["attack"], r["iv"]) for r in results)
    attacks, ivs = zip(*ordered)

    def minimum(needed):
        index = bisect_left(attacks, needed) if needed is not None else len(ivs)
        return ivs[index] if index < len(ivs) else None

    groups = defaultdict(lambda: defaultdict(list))
    for name, branches in forms:
        matching = defaultdict(list)
        for i, ability in branches:
            x, y = minimum(a[i]), minimum(b[i])
            earlier = minimum(previous[i])
            if not any(v is not None and (earlier is None or v < earlier) for v in (x, y)):
                continue
            matching[x, y].append(ability)
        for (x, y), abilities in matching.items():
            target = name
            if len(abilities) < len(branches):
                target += " (" + "/".join(abilities).replace(" or ", "/") + ")"
            if x is None or y is None:
                bound = y if x is None else x
                note = (right if x is None else left) + " only"
            else:
                bound = max(x, y)
                note = "" if x == y else f"{left if x < y else right} {min(x, y)}+"
            groups[bound][note].append(target)
    return groups


def paired_bullets(groups, tested):
    for bound, notes in sorted(groups.items()):
        heading = iv_label([iv for iv in tested if iv >= bound], tested)
        # A single qualification applies to the entire line. Keep exclusive
        # targets separate so they cannot be mistaken for shared KOs.
        if "" not in notes:
            for note, names in sorted(notes.items()):
                yield f"- {heading} ({note}): {', '.join(sorted(names))}"
            continue
        names = sorted(notes[""])
        exceptions = sorted((len(values), note, sorted(values)) for note, values in notes.items()
                            if note and not note.endswith(" only"))
        for index, (count, note, values) in enumerate(exceptions):
            if count > 1 and index == len(exceptions) - 1:
                names.extend(values)
                names[-1] += f" (last {count} {note})"
            else:
                names.extend(f"{value} ({note})" for value in values)
        yield f"- {heading}: {', '.join(names)}"
        for note, values in sorted(notes.items()):
            if note.endswith(" only"):
                yield f"- {heading} ({note}): {', '.join(sorted(values))}"


def item_gains(forms, options, results):
    """List a target when a step lowers its minimum tested IV."""
    previous = [None] * len(next(iter(options.values()))[1])
    tested = [r["iv"] for r in results]
    for step in ITEM_STEPS:
        entries = [options[k] for k in step if k in options]
        if not entries:
            continue
        if len(entries) == 1:
            name, thresholds = entries[0]
            groups = ko_lists(forms, thresholds, results, exclude=previous)
            bullets = list(target_bullets(groups, tested))
            title = "No item" if name == "no item" else name
        else:
            groups = paired_targets(forms, entries, previous, results)
            bullets = list(paired_bullets(groups, tested))
            title = "/".join(name for name, _ in entries)
        if bullets:
            yield title, bullets
        for _, thresholds in entries:
            previous = best_thresholds(previous, thresholds)


def focused_bullets(subject, options, cases):
    forms = target_groups(cases)
    seen, won = set(), set()
    for step in ITEM_STEPS:
        lines = defaultdict(list)
        gained, visible = set(), set()
        for kind in step:
            if kind not in options:
                continue
            item, rows = options[kind]
            for result, _ in rows:
                for name, branches in forms:
                    outcomes = defaultdict(list)
                    for index, ability in branches:
                        hit = result["actual"][index]
                        key = result["iv"], index
                        if not hit["accurate"] or not hit.get("applicable", True) or key in won:
                            continue
                        if hit["success"]:
                            gained.add(key)
                        if key not in seen or hit["success"]:
                            visible.add(key)
                            outcomes[target_bullet(subject, hit)].append(ability)
                    for line, abilities in outcomes.items():
                        target = name
                        if len(abilities) < len(branches):
                            target += f" ({' or '.join(abilities)})"
                        lines[result["iv"], target].append((kind, item, line))
        # Keep exact damage ranges, grouping IVs only when both rolls agree.
        by_roll = defaultdict(list)
        for key, entries in lines.items():
            for item, line in combine_items(entries):
                by_roll[item, key[1], line].append(key[0])
        tested = [r["iv"] for r, _ in next(iter(options.values()))[1]]
        for (item, target, line), ivs in by_roll.items():
            yield line.format(item=item, target=target, ivs=iv_label(ivs, tested))
        seen.update(visible)
        won.update(gained)


def target_bullet(subject, hit):
    target = "{target}"
    if hit["required_stat"] is None:
        return f"- {target} blocks the OHKO from {subject} with {{item}} at {{ivs}}."
    outcome = "KOs" if hit["success"] else "can KO" if hit["maximum"] >= hit["hp"] else "cannot KO"
    return (f"- {subject} with {{item}} at {{ivs}} {outcome} {target} "
            f"({hit['minimum']}–{hit['maximum']} damage vs {hit['hp']} HP).")


def output_prefix(output, default):
    prefix = Path(output or default)
    if prefix.suffix:
        raise ValueError("--output must be a path stem without an extension")
    if output is None or not os.path.dirname(str(output)):
        OUTPUT_DIR.mkdir(parents=True, exist_ok=True)
        prefix = OUTPUT_DIR / prefix
    return prefix


def run(args):
    config = preprocess("""#include "config/item.h"
#if P_LVL_UP_LEARNSETS < GEN_9 || B_KNOCK_OFF_DMG < GEN_6 || B_BURN_FACADE_DMG < GEN_6 || I_TYPE_BOOST_POWER < GEN_4
unsupported
#endif
#if B_BLIZZARD_HAIL < GEN_4 || B_REDIRECT_ABILITY_IMMUNITY < GEN_5 || B_STURDY < GEN_5 || B_SANDSTORM_SPDEF_BOOST < GEN_4 || B_SANDSTORM_SOLAR_BEAM < GEN_3
unsupported
#endif
#if B_SNOW_WARNING >= GEN_9
snow
#endif""")
    args.icy_weather = "snow" if "snow" in config.split() else "hail"
    if "unsupported" in config:
        raise ValueError("Generation settings have changed. Review learnsets and damage modifiers.")
    mons = species_data(args.stats)
    name = resolve(args.species, mons)
    attacker = mons[name]
    args.min_speed = stat(attacker["Speed"], 0, 0, args.level, "negative")
    body = attacker["body"]
    abilities = attacker["abilities"]
    available = learnset(body, args.cutoff)
    selected = sorted({resolve(m, available) for m in args.moves} if args.moves else available)
    selected_abilities = getattr(args, "abilities", None)
    if selected_abilities is not None:
        abilities = list(dict.fromkeys(resolve(a, abilities + ["NONE"]) for a in selected_abilities))
    elif args.ability:
        abilities = [resolve(args.ability, abilities + ["NONE"])]
    skipped = sorted(set(abilities) - ABILITIES)
    if (args.ability or selected_abilities is not None) and skipped:
        raise ValueError(f"Unsupported ability {skipped[0]}. Use --ability none for a benchmark.")
    abilities = sorted(set(abilities) & ABILITIES) or ["NONE"]
    defenders = {k: m for k, m in mons.items() if (args.pre_evos or not m["evolves"])
                 and not k.endswith(("_GMAX", "_ETERNAMAX"))}
    if args.defenders:
        args.defenders = [resolve(d, defenders) for d in args.defenders]
    types, chart = load_chart()
    source = records("moves_info.h", "MOVE")
    items = records("items.h", "ITEM")
    args.baseline_item = baseline_item(name, items)
    effects = records("battle_move_effects.h", "EFFECT")
    gems = {field(body, "secondaryId"): body for body in items.values()
            if field(body, "holdEffect") == "HOLD_EFFECT_GEMS"}
    moves, excluded = {}, {}
    for key in selected:
        move = parse_move(key, source.get(key, ""))
        if isinstance(move, str):
            excluded[key] = move
            continue
        gem = gems.get("TYPE_" + move["type"])
        if gem and move["effect"] not in ("PLEDGE", "OHKO"):
            move.update(gem=label(move["type"]) + " Gem", gem_percent=int(field(gem, "holdEffectParam")))
        mono, dual = coverage(move, types, chart, defenders)
        knowledge, two_turn, recharge = unseen_move(move, attacker, source[key], effects)
        moves[key] = dict(move, mono=mono, dual=dual,
                          ai_knowledge=knowledge, two_turn=two_turn, recharge=recharge)
    if not moves:
        raise ValueError(f"No supported attacks in selection: {excluded}")
    weighted = any(m["effect"] in ("LOW_KICK", "HEAT_CRASH") for m in moves.values())
    defenders, equivalent = distinct_forms(defenders, args.defenders, weighted)
    revision = subprocess.check_output(["git", "rev-parse", "--short", "HEAD"], cwd=ROOT, text=True).strip()
    scope = (f"Each rung covers every listed pair through its ceiling, capped at {max(BULK_RUNGS):+d}. "
             "Rung mode ignores defender abilities and weather. " if args.rungs else
             "Actual forms use their own types, weight and defenses. Each supported defensive ability is "
             "tested separately. Other slots share an unmodified baseline. "
             f"Snow Warning sets {args.icy_weather} and grants Ice types 1.5× Defense. "
             "Sand Stream grants Rock types 1.5× Sp. Def. These boosts apply to the stat hit. "
             "No weather chip contributes to a KO. ")
    accuracy_note = ("Only guaranteed hits count. Wide Lens requires at least 90% accuracy before the item. "
                     + ("Zoom Lens is excluded because rungs have no Speed." if args.rungs else
                        f"Zoom Lens requires at least 80% and a foe faster than {args.min_speed} Speed "
                        "(0 IVs, 0 EVs, Speed-lowering nature vs neutral 31 IVs, 0 EVs). "
                        "This separate Speed check assumes equal priority and a foe that acts without switching."))
    assumptions = (f"Level {args.level} singles, full-HP targets with neutral nature and 31 IVs. "
                   f"No crits, external field effects, stages or damage-reducing items. {scope}"
                   "The user starts healthy unless indicated, with 31 HP IVs and no HP EVs. "
                   "Poison and burn cost HP each turn. Knock Off never gets its item boost against item-locked forms. "
                   f"{accuracy_note} "
                   "Moves and matching items are separate options. Status, recoil, Truant and Choice lock can cost subsequent turns. "
                   "Life Orb recoil at 1 HP can be fatal.\n\n"
                   "With AI_FLAG_ASSUME_STAB and no move omniscience, Hidden STAB can inform damage "
                   "estimates before use without revealing move effects. Unrevealed coverage and "
                   "excluded STAB stay out of that estimate until known. This assumes no Tera, "
                   "prospective Mega, type conversion or charge skip. It does not predict a switch.")
    meta = dict(species=name, stats=args.stats, equivalent_forms=equivalent, minimum_speed=args.min_speed, bulk_rungs=BULK_RUNGS, revision=revision, command=sys.argv, assumptions=assumptions,
                attacker={k: v for k, v in attacker.items() if k != "body"},
                moves=moves, excluded=excluded, skipped_abilities=skipped, abilities=abilities)
    if getattr(args, "nature_labels", None) is not None:
        meta["nature_labels"] = args.nature_labels
    ai_note = "" if args.base_increase else " Hidden STAB can inform AI damage estimates before reveal."
    report = [f"# {label(name)} OHKO thresholds · Level {args.level} · {args.stats.title()} base stats\n",
              f"Minimum noncritical rolls against full-HP targets. {accuracy_note}{ai_note}\n"]
    if args.base_increase:
        report.append(f"Showing improvements at {iv_label(args.ivs)}. Minimum requirements use all 32 IVs.\n")
    elif set(args.ivs) == set(range(32)):
        report.append("All attacking IVs from 0 to 31 are tested. A + includes every higher IV. "
                      "A single IV applies to that value alone.\n")
    elif len(set(args.ivs)) > 1 and 31 in args.ivs:
        values = join_words([str(iv) for iv in sorted(set(args.ivs))])
        report.append(f"Tested IVs are {values}. A + includes all higher tested IVs.\n")
    if "belt" in args.items:
        report.append("Expert Belt results include only super-effective hits.\n")
    if "KNOCK_OFF" in moves:
        report.append("Knock Off stays unboosted against item-locked forms, including stone-based Megas.\n")
    if "gem" in args.items:
        report.append("Gems are single-use. Life Orb can cost HP.\n")
    if equivalent:
        report.append("Equivalent forms of each species count once.\n")
    if skipped:
        report.append(f"Unsupported abilities omitted: {', '.join(map(label, skipped))}.\n")
    if args.no_pre_status:
        report.append("Pre-battle status is excluded.\n")
    count = 0
    prefix = output_prefix(args.output, name.lower() + "_ohko")
    if not args.rungs:
        meta.pop("bulk_rungs")
        return real_report(args, prefix, meta, report, attacker, defenders, items)
    sections = defaultdict(lambda: defaultdict(lambda: defaultdict(list)))
    with prefix.with_suffix(".json").open("w") as out:
        out.write('{"metadata": ')
        json.dump(meta, out)
        out.write(', "scenarios": [\n')
        for move, ability in product(moves.values(), abilities):
            for row in scenarios(args, attacker, move, ability, items, defenders, move["mono"], move["dual"]):
                if count:
                    out.write(",\n")
                json.dump(row, out, separators=(",", ":"))
                count += 1
                section = (row["profile"], row["category"], row["offense"], row["nature"], ability)
                group = (not row["standard"], row["ai_knowledge"], move["name"], row["condition"],
                         row["bp"], row["effectiveness"], row["item_kind"], row["item"])
                sections[section][row["ceiling"]][group].append(row["iv"])
        out.write("\n]}\n")
    if not count:
        report.append("No guaranteed-hit scenarios for these filters. Check item filters or use --neutral.\n")
    report.append("Only improved ceilings are listed after the first item step. Each ceiling covers every pair through that rung. Defender abilities and weather are excluded.\n")
    headings = ability_headings(args, meta, attacker, items, defenders.values())
    for profile in args.profiles:
        ev, hp, defense = PROFILES[profile]
        report.append(f"\n## {profile_label(profile)} targets · {hp} HP and {defense} defensive EVs\n")
        for (prof, category, offense, nature, ability), groups in sorted(sections.items()):
            if prof != profile or (offense, ability) not in headings:
                continue
            title = headings[offense, ability]
            report.append(attack_heading(category, nature, ev, offense, title))
            groups = incremental_rungs(groups)
            for ceiling in [*reversed(BULK_RUNGS), None]:
                if ceiling not in groups:
                    continue
                heading = "No full-rung guarantee" if ceiling is None else f"Bulk rung {ceiling:+d}"
                report.append(f"\n#### {heading}")
                report.extend(rung_bullets(groups[ceiling], ceiling, args.ivs))
    prefix.with_suffix(".md").write_text(re.sub(r"\n{3,}", "\n\n", "\n".join(report)) + "\n")
    print(f"Wrote {count} scenarios to {prefix.with_suffix('.json')} and {prefix.with_suffix('.md')}")


def make_parser():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("species", help="Attacking species or form, e.g. Slaking or DelphoxMega")
    parser.add_argument("--base-increase", nargs=2, metavar=("STAT", "POINTS"),
                        help="Report only new real-target OHKOs after increasing attacker Attack, SpAttack or Defense")
    parser.add_argument("--stats", choices=("elastic", "vanilla"), default="elastic",
                        help="Base stats for attacker and defenders (default elastic, vanilla uses Expansion)")
    parser.add_argument("--moves", nargs="+", help="Quote multiword names. Defaults to all compatible moves.")
    parser.add_argument("--ability", help="Use none to disable ability modifiers.")
    parser.add_argument("--level", type=int, choices=range(1, 101), metavar="LEVEL", default=50)
    parser.add_argument("--cutoff", type=int, choices=range(101), metavar="LEVEL", default=100, help="Maximum level for level-up moves only")
    parser.add_argument("--ivs", nargs="+", type=int, choices=range(32), metavar="IV", default=list(range(31, -1, -1)),
                        help="Restrict the attacking stat IVs (default: every IV from 0 to 31)")
    parser.add_argument("--natures", nargs="+", choices=NATURE_PERCENT, default=list(NATURE_PERCENT),
                        help="Nature effects on the stat used by each attack (default: all three)")
    parser.add_argument("--nature-labels", nargs="+", type=str.title, choices=NATURE_LABELS,
                        help="Filter report labels, including Impish (+Def) and Lonely (-Def) for Body Press")
    parser.add_argument("--profiles", nargs="+", choices=PROFILES, default=list(PROFILES),
                        help="EV profiles to test (competitive = No bulk Investment, 4 HP and 0 defensive EVs)")
    items = [kind for step in ITEM_STEPS for kind in step]
    parser.add_argument("--items", nargs="+", choices=items, default=items)
    parser.add_argument("--rungs", action="store_true", help="Use the original type-only bulk ladder instead of real thresholds")
    parser.add_argument("--defenders", nargs="+", help="Limit real targets and show exact rolls for each ability case")
    parser.add_argument("--real-two", action="store_true", help="In --rungs mode, also calculate actual 2× opponents")
    parser.add_argument("--no-pre-status", action="store_true", help="Exclude variants requiring status before battle")
    parser.add_argument("--pre-evos", action="store_true", help="Include unevolved targets")
    parser.add_argument("--neutral", action="store_true", help="In --rungs mode, include neutral non-STAB")
    parser.add_argument("--output", help="Output stem; filename-only stems use ohko_results")
    return parser


if __name__ == "__main__":
    parser = make_parser()
    try:
        args = parser.parse_args()
        if args.base_increase:
            key, amount = args.base_increase
            if key not in ("Attack", "SpAttack", "Defense") or int(amount) <= 0 or args.rungs:
                parser.error("--base-increase requires Attack, SpAttack or Defense and positive points in real mode")
            if not args.output:
                args.output = Path(normalize(args.species) + "_gains")
        run(args)
    except ValueError as error:
        parser.error(str(error))
