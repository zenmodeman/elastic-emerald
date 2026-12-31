"""Run with python3 -m unittest tools.elastic_emerald_helpers.test_analyze_ohko."""
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from . import analyze_ohko as ohko
from . import interactive_analyze_ohko as interactive


class OutputPathTests(unittest.TestCase):
    def test_output_paths(self):
        """Elastic-tests: Default and named reports use the results directory unless a path is supplied."""
        with tempfile.TemporaryDirectory() as directory:
            results = Path(directory) / "ohko_results"
            with patch.object(ohko, "OUTPUT_DIR", results):
                self.assertEqual(ohko.output_prefix(None, "slaking_ohko"), results / "slaking_ohko")
                self.assertTrue(results.is_dir())
                self.assertEqual(ohko.output_prefix(Path("fox"), "unused"), results / "fox")
                self.assertEqual(ohko.output_prefix("./report", "unused"), Path("report"))
                custom = Path(directory) / "custom" / "report"
                self.assertEqual(ohko.output_prefix(custom, "unused"), custom)
                self.assertFalse(custom.parent.exists())
                with self.assertRaises(ValueError):
                    ohko.output_prefix(Path("report.json"), "unused")


class InteractiveTests(unittest.TestCase):
    def test_choices_retry_and_all(self):
        """Elastic-tests: Invalid selections are retried and all uses the available configuration."""
        choices = {key: ohko.profile_label(key) for key in ohko.PROFILES}
        with patch("builtins.input", side_effect=["not a profile", "all"]):
            self.assertEqual(interactive.choose_many("Profiles", choices), list(ohko.PROFILES))

    def test_body_press_nature_choices(self):
        """Elastic-tests: Body Press offers and accepts both Defense nature shortcuts."""
        ability = next(iter(ohko.ABILITIES - {"NONE"}))
        mons = {"ATTACKER": dict(body="attacker", abilities=[ability], evolves=False)}
        move = dict(name="Body Press", category="PHYSICAL", effect="BODY_PRESS")
        answers = ["", "attacker", "", "", "", "", "+Def, -Def", "", "31",
                   "none", "real", "no", "yes", ""]
        with (patch("builtins.input", side_effect=answers),
              patch("builtins.print") as printed,
              patch.object(ohko, "species_data", return_value=mons),
              patch.object(ohko, "learnset", return_value={"BODY_PRESS"}),
              patch.object(ohko, "records", return_value={}),
              patch.object(ohko, "parse_move", return_value=move),
              patch.object(ohko, "run") as run):
            interactive.main()
        self.assertEqual(run.call_args.args[0].nature_labels, ["Impish", "Lonely"])
        lines = [str(call.args[0]) for call in printed.call_args_list if call.args]
        self.assertTrue(any("Impish (+Def)" in line for line in lines))
        self.assertTrue(any("Lonely (-Def)" in line for line in lines))

    def test_interactive_selections(self):
        """Elastic-tests: Multiple selected options reach the analyzer without adding unselected choices."""
        abilities = sorted(ohko.ABILITIES - {"NONE"})[:3]
        profiles = list(ohko.PROFILES)
        items = [item for step in ohko.ITEM_STEPS for item in step]
        nature = ohko.NATURE_NAMES["Attack"]["positive"]
        moves = {
            "FIRST_MOVE": dict(name="First Move", category="PHYSICAL", effect="HIT"),
            "SECOND_MOVE": dict(name="Second Move", category="SPECIAL", effect="HIT"),
        }
        mons = {
            "ATTACKER": dict(body="attacker", abilities=abilities, evolves=False),
            "TARGET": dict(body="target", abilities=[], evolves=False),
        }
        answers = ["", "attacker", "", "", "First Move, Second Move",
                   f"{abilities[0]}, {abilities[1]}", nature, f"{profiles[0]}, {profiles[-1]}",
                   "0, 31", f"{items[0]}, {items[-1]}", "focused", "no", "target", "no", "report"]
        with (patch("builtins.input", side_effect=answers),
              patch.object(ohko, "species_data", return_value=mons),
              patch.object(ohko, "learnset", return_value=set(moves)),
              patch.object(ohko, "records", return_value={}),
              patch.object(ohko, "parse_move", side_effect=lambda key, body: moves[key]),
              patch.object(ohko, "run") as run):
            interactive.main()
        args = run.call_args.args[0]
        self.assertEqual(args.moves, list(moves))
        self.assertEqual(args.abilities, abilities[:2])
        self.assertEqual(args.nature_labels, [nature])
        self.assertEqual(args.profiles, [profiles[0], profiles[-1]])
        self.assertEqual(args.ivs, [0, 31])
        self.assertEqual(args.items, [items[0], items[-1]])
        self.assertEqual(args.defenders, ["TARGET"])
        self.assertTrue(args.no_pre_status)
        self.assertEqual(args.output, "report")


class ThresholdTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.mons = ohko.species_data()
        cls.moves = ohko.records("moves_info.h", "MOVE")
        cls.press = ohko.parse_move("HARD_PRESS", cls.moves["HARD_PRESS"])

    def test_stat_modes(self):
        """Elastic-tests: Switching base stats preserves all other species properties."""
        vanilla = ohko.species_data("vanilla")
        self.assertEqual(self.mons, ohko.species_data("elastic"))
        self.assertEqual(self.mons.keys(), vanilla.keys())
        self.assertTrue(any(mon[key] != vanilla[name][key]
                            for name, mon in self.mons.items() for key in ohko.BASE_STATS))
        for name, mon in self.mons.items():
            for key in mon.keys() - set(ohko.BASE_STATS) - {"body"}:
                self.assertEqual(mon[key], vanilla[name][key], (name, key))

    def test_equivalent_forms(self):
        """Elastic-tests: Collapse cosmetic forms while retaining matchup differences."""
        names = ["FURFROU_NATURAL", "FURFROU_HEART", "ARCEUS_FIRE", "ARCEUS_WATER",
                 "MIMIKYU_DISGUISED", "MIMIKYU_BUSTED"]
        forms, aliases = ohko.distinct_forms(self.mons, names, False)
        self.assertEqual(set(forms), set(names) - {"FURFROU_HEART"})
        self.assertEqual(aliases, {"FURFROU_NATURAL": ["FURFROU_HEART"]})
        focused, _ = ohko.distinct_forms(self.mons, ["FURFROU_HEART"], True)
        self.assertEqual(list(focused), ["FURFROU_HEART"])

    def test_item_alternatives(self):
        """Elastic-tests: Gems modify power and Expert Belt boosts only super-effective hits."""
        items = ohko.records("items.h", "ITEM")
        gems = [body for body in items.values() if ohko.field(body, "holdEffect") == "HOLD_EFFECT_GEMS"]
        self.assertTrue(gems)
        for body in gems:
            self.assertEqual(ohko.field(body, "holdEffectParam"), "30")
        move = dict(self.press, gem_percent=30)
        gem = ohko.modifiers(move, 110, "", "NONE", "gem", 180, False)
        self.assertEqual((gem["effective_power"], gem["final_mod"]), (143, 4096))
        for factor, expected in [(0.5, 4096), (1, 4096), (2, 4915), (4, 4915)]:
            belt = ohko.modifiers(move, 110, "", "NONE", "belt", 180, False, factor=factor)
            self.assertEqual((belt["effective_power"], belt["final_mod"]), (110, expected))
        for a, b in [("type", "belt"), ("life", "gem")]:
            entries = [(a, "A", (1, "X")), (b, "B", (1, "X"))]
            self.assertEqual(list(ohko.combine_items(entries)), [("A or B", (1, "X"))])
            entries[1] = (b, "B", (1, "Y"))
            self.assertEqual(len(list(ohko.combine_items(entries))), 2)

    def test_mega_stone_labels(self):
        """Elastic-tests: Stone-based Megas show their held item, including X and Y forms."""
        items = ohko.records("items.h", "ITEM")
        for species, stone in ohko.mega_stones().items():
            with self.subTest(species=species):
                name = ohko.baseline_item(species, items)
                self.assertIn(f'"{name}"', ohko.field(items[stone], "name"))
        self.assertEqual(ohko.baseline_item("DELPHOX_MEGA", items), "Delphoxite")
        self.assertEqual(ohko.baseline_item("RAYQUAZA_MEGA", items), "no item")
        self.assertEqual(ohko.baseline_item("DELPHOX", items), "no item")

    def test_knock_off_locked_forms(self):
        """Elastic-tests: Item-dependent forms take ordinary Knock Off damage in both scenarios."""
        with tempfile.TemporaryDirectory() as folder:
            stem = Path(folder) / "knock"
            subprocess.run([sys.executable, ohko.__file__, "Slaking", "--moves", "Knock Off",
                            "--profiles", "evless", "--items", "none", "--ivs", "31",
                            "--natures", "neutral", "--output", stem], check=True, capture_output=True)
            data = json.loads(stem.with_suffix(".json").read_text())
        rows = {r["condition"]: r["required_stat"] for r in data["scenarios"]}
        locked = set()
        boosted = set()
        for case, base, boosted_stat in zip(data["metadata"]["targets"], rows["no target item"],
                                            rows["removable target item"], strict=True):
            name = case["species"]
            if case["item_locked"]:
                locked.add(name)
                self.assertEqual(base, boosted_stat, name)
            elif base is not None and base > 1:
                self.assertLess(boosted_stat, base, name)
                boosted.add(name)
        self.assertTrue({"VENUSAUR_MEGA", "KYOGRE_PRIMAL", "ARCEUS_FIRE", "ZACIAN_CROWNED"} <= locked)
        self.assertTrue({"VENUSAUR", "RAYQUAZA_MEGA", "ARCEUS_NORMAL"} <= boosted)

    def test_stats(self):
        """Elastic-tests: Slaking nature rounding follows IV and EV flooring."""
        for ev, nature, expected in [
            (0, "neutral", [180, 172, 165]), (0, "positive", [198, 189, 181]),
            (252, "neutral", [212, 204, 196]), (252, "positive", [233, 224, 215]),
            (0, "negative", [162, 154, 148]), (252, "negative", [190, 183, 176]),
        ]:
            base = self.mons["SLAKING"]["Attack"]
            self.assertEqual([ohko.stat(base, iv, ev, 50, nature) for iv in (31, 15, 0)], expected)

    def test_encounter_report(self):
        """Elastic-tests: default highlights retain both attacking stats and all nature effects."""
        with tempfile.TemporaryDirectory() as directory:
            stem = Path(directory) / "report"
            subprocess.run([sys.executable, ohko.__file__, "Slaking", "--rungs", "--profiles", "evless",
                            "--ivs", "31", "--items", "none", "--output", stem],
                           check=True, capture_output=True)
            report = stem.with_suffix(".md").read_text()
            data = json.loads(stem.with_suffix(".json").read_text())
            rows = data["scenarios"]
        moves = data["metadata"]["moves"]
        for key, knowledge in (("DOUBLE_EDGE", "Hidden STAB"), ("PLAY_ROUGH", "Unrevealed coverage"),
                               ("GIGA_IMPACT", "STAB excluded from inference")):
            self.assertEqual(moves[key]["ai_knowledge"], knowledge)
        self.assertNotIn("|", report)
        self.assertNotIn("Access", report)
        for section in report.split("\n### ")[1:]:
            intro, *groups = section.split("\n#### ")
            self.assertTrue(groups)
            self.assertNotIn("\n- ", intro)
            headings = [group.splitlines()[0] for group in groups]
            self.assertEqual(len(headings), len(set(headings)))
            for group in groups:
                heading = group.splitlines()[0]
                bullets = [line for line in group.splitlines() if line.startswith("- ")]
                self.assertTrue(bullets)
                expected = ("falls short" if heading == "No full-rung guarantee"
                            else "through rung " + heading.split()[2])
                for bullet in bullets:
                    self.assertIn(expected, bullet)
        for category, stat, expected in [
            ("PHYSICAL", "Attack", {"Modest": 162, "Neutral": 180, "Adamant": 198}),
            ("SPECIAL", "SpAttack", {"Adamant": 103, "Neutral": 115, "Modest": 126}),
        ]:
            actual = {(r["nature"], r["attack"]) for r in rows
                      if r["category"] == category and r["offense"] == stat}
            self.assertEqual(actual, set(expected.items()))
            for nature in expected:
                heading = "Neutral Nature" if nature == "Neutral" else nature
                self.assertIn(f"### {category.title()} attacks · {heading} ·", report)

    def test_interactive_report_subset(self):
        """Elastic-tests: Real and rung reports retain only the selected nature and abilities."""
        abilities = [ability for ability in self.mons["SLAKING"]["abilities"] if ability in ohko.ABILITIES]
        abilities.append("NONE")
        nature = ohko.NATURE_NAMES["Attack"]["positive"]
        with tempfile.TemporaryDirectory() as directory:
            for mode in ("real", "rungs"):
                with self.subTest(mode=mode):
                    stem = Path(directory) / mode
                    command = ["Slaking", "--moves", "Double-Edge", "--ivs", "31",
                               "--profiles", "evless", "--items", "none", "--output", str(stem)]
                    command += ["--rungs"] if mode == "rungs" else ["--defenders", "Slaking"]
                    args = ohko.make_parser().parse_args(command)
                    args.abilities = abilities
                    args.nature_labels = [nature]
                    ohko.run(args)
                    data = json.loads(stem.with_suffix(".json").read_text())
                    self.assertEqual(set(data["metadata"]["abilities"]), set(abilities))
                    self.assertEqual(data["metadata"]["nature_labels"], [nature])
                    self.assertTrue(data["scenarios"])
                    for row in data["scenarios"]:
                        self.assertIn(row["ability"], abilities)
                        results = [row] if mode == "rungs" else row["results"]
                        self.assertTrue(results)
                        self.assertEqual({result["nature"] for result in results}, {nature})

    def test_body_press_nature_labels(self):
        """Elastic-tests: Named Defense labels filter Body Press in real and rung reports."""
        base = self.mons["SLAKING"]["Defense"] + 20
        expected = {"Impish": base * 110 // 100, "Lonely": base * 90 // 100}
        with tempfile.TemporaryDirectory() as directory:
            for mode in ("real", "rungs"):
                with self.subTest(mode=mode):
                    stem = Path(directory) / mode
                    command = ["Slaking", "--moves", "Body Press", "Double-Edge", "--ivs", "31",
                               "--profiles", "evless", "--items", "none", "--ability", "none",
                               "--nature-labels", "impish", "lonely", "--output", str(stem)]
                    command += ["--rungs"] if mode == "rungs" else ["--defenders", "Slaking"]
                    args = ohko.make_parser().parse_args(command)
                    ohko.run(args)
                    data = json.loads(stem.with_suffix(".json").read_text())
                    self.assertTrue(data["scenarios"])
                    actual = {}
                    for row in data["scenarios"]:
                        self.assertEqual(row["move"], "BODY_PRESS")
                        self.assertEqual(row["offense"], "Defense")
                        for result in [row] if mode == "rungs" else row["results"]:
                            actual[result["nature"]] = result["attack"]
                    self.assertEqual(actual, expected)
                    args.natures = ["negative"]
                    self.assertEqual(ohko.nature_effects(args, "Defense"), ["negative"])

    def test_conditional_bullets(self):
        """Elastic-tests: ordinary attacks remain visible alongside distinct costs and prerequisites."""
        with tempfile.TemporaryDirectory() as directory:
            stem = Path(directory) / "variants"
            command = [sys.executable, ohko.__file__, "Slaking", "--profiles", "evless",
                       "--natures", "neutral", "--items", "none", "--moves", "Stomping Tantrum",
                       "Earthquake", "Superpower", "Double-Edge", "Facade", "Flail", "Reversal",
                       "--output", stem]
            subprocess.run(command, check=True, capture_output=True)
            report = stem.with_suffix(".md").read_text()
            self.assertNotIn("|", report)
            self.assertNotIn("Access", report)
            self.assertNotRegex(report, r"</?(?:details|summary)\b")
            self.assertIn("**No item**\n- 0+ IVs:", report)
            self.assertNotIn("31, 15 or 0 IVs", report)
            self.assertNotIn("All modeled abilities", report)
            self.assertNotIn("Ability-dependent", report)
            self.assertIn("Dragonite", report)
            for heading in ("Double-Edge · recoil", "Superpower · lowers Attack and Defense",
                            "Flail · user at 1 HP", "Reversal · user at 1 HP", "Facade · pre-burned",
                            "Facade · pre-poisoned", "Stomping Tantrum · previous move failed"):
                self.assertIn("#### " + heading, report)
            data = json.loads(stem.with_suffix(".json").read_text())
            self.assertEqual({r["iv"] for r in data["scenarios"][0]["results"]}, set(range(32)))
            ordinary = {row["move"] for row in data["scenarios"] if row["standard"]}
            self.assertEqual(ordinary, {"EARTHQUAKE", "STOMPING_TANTRUM", "FACADE"})
            for key in ordinary:
                self.assertIn("##### Slaking " + data["metadata"]["moves"][key]["name"] + " (", report)
            subprocess.run(command + ["--no-pre-status"], check=True, capture_output=True)
            healthy = json.loads(stem.with_suffix(".json").read_text())["scenarios"]
            self.assertEqual(healthy, [row for row in data["scenarios"] if not row["condition"].startswith("pre-")])
            self.assertNotIn("Facade · pre-", stem.with_suffix(".md").read_text())

    def test_iv_labels(self):
        """Elastic-tests: plus labels cover only matching results through 31 IVs."""
        tested = [31, 15, 0]
        self.assertEqual(ohko.iv_label(tested, tested), "0+ IVs")
        self.assertEqual(ohko.iv_label([15, 31], tested), "15+ IVs")
        self.assertEqual(ohko.iv_label([31], tested), "31 IVs")
        self.assertEqual(ohko.iv_label([0, 15], tested), "0 or 15 IVs")
        self.assertEqual(ohko.iv_label([0, 31], tested), "0 or 31 IVs")
        self.assertEqual(ohko.iv_label([31, 22], [22, 9, 31]), "22+ IVs")

    def test_exact_iv_partitions(self):
        """Elastic-tests: Level 50 rounding gives exact minimum IVs and bounded incremental gains."""
        tested = list(range(32))
        results = [dict(iv=i, attack=ohko.stat(160, i, 0, 50)) for i in tested]
        options = {"none": ("no item", [180]), "type": ("Booster", [172]), "life": ("Life Orb", [165])}
        gains = ohko.item_gains([("Target", [(0, "None")])], options, results)
        self.assertEqual(list(gains), [("No item", ["- 30+ IVs: Target"]),
                                      ("Booster", ["- 14+ IVs: Target"]),
                                      ("Life Orb", ["- 0+ IVs: Target"])])
        self.assertEqual(ohko.iv_label([0, 1, 4, 5, 6], tested), "0–1 or 4–6 IVs")

    def test_shared_item_targets(self):
        """Elastic-tests: Split common and exclusive KOs at each IV and ability."""
        forms = [("Alpha", [(0, "One"), (1, "Two")]), ("Beta", [(2, "Three")])]
        results = [dict(iv=iv, attack=attack, all_abilities=1, some_abilities_only=1)
                   for iv, attack in [(31, 180), (15, 172)]]
        paired = {"type": ("Booster", [172, None, 172]),
                  "belt": ("Expert Belt", [180, 172, 172])}
        gains = dict(ohko.item_gains(forms, paired, results))
        self.assertEqual(gains, {"Booster/Expert Belt": [
            "- 15+ IVs: Beta",
            "- 15+ IVs (Expert Belt only): Alpha (Two)",
            "- 31 IVs (Booster 15+): Alpha (One)",
        ]})

    def test_paired_minima(self):
        """Elastic-tests: Give shared minima once with line, individual and trailing exceptions."""
        targets = ["Emolga", "Raticate", "Swoobat", "Houndoom", "Barraskewda", "Dedenne",
                   "Ribombee", "Spinda", "Swellow", "Zoroark", "Sunflora", "Already covered"]
        forms = [(n, [(i, "None")]) for i, n in enumerate(targets)]
        results = [dict(iv=i, attack=i + 100) for i in range(32)]
        options = {"none": ("no item", [None] * 11 + [100]),
                   "life": ("Life Orb", [100,100,108,108,118,116,118,118,118,118,132,112]),
                   "gem": ("Normal Gem", [102,102,108,104,118,118,112,112,112,112,128,110])}
        gains = dict(ohko.item_gains(forms, options, results))
        self.assertEqual(gains["Life Orb/Normal Gem"], [
            "- 2+ IVs (Life Orb 0+): Emolga, Raticate",
            "- 8+ IVs: Swoobat, Houndoom (Normal Gem 4+)",
            "- 18+ IVs: Barraskewda, Dedenne (Life Orb 16+), Ribombee, Spinda, Swellow, Zoroark (last 4 Normal Gem 12+)",
            "- 28+ IVs (Normal Gem only): Sunflora",
        ])

    def test_incremental_items(self):
        """Elastic-tests: Skip redundant items and retain IV and ability gains across all earlier steps."""
        forms = [("Alpha", [(0, "One"), (1, "Two")]), ("Beta", [(2, "Three")])]
        results = [dict(iv=iv, attack=attack) for iv, attack in [(31, 180), (15, 172), (0, 165)]]
        options = {"choice": ("Choice Band", [165, 165, 165]),
                   "gem": ("Gem", [172, 180, 180]),
                   "life": ("Life Orb", [172, 172, 180]),
                   "type": ("Booster", [180, None, 180]),
                   "none": ("no item", [180, None, 165])}
        self.assertEqual(list(ohko.item_gains(forms, options, results)), [
            ("No item", ["- 0+ IVs: Beta", "- 31 IVs: Alpha (One)"]),
            ("Life Orb/Gem", ["- 15+ IVs: Alpha (One)", "- 31 IVs (Life Orb 15+): Alpha (Two)"]),
            ("Choice Band", ["- 0+ IVs: Alpha"]),
        ])

    def test_incremental_rungs(self):
        """Elastic-tests: Keep improved ceilings per IV and suppress tied or weaker later items."""
        base = ("move", "none", "no item")
        boost = ("move", "type", "Booster")
        orb = ("move", "life", "Life Orb")
        rows = {0: {base: [31], boost: [15]}, 1: {boost: [31], orb: [31]},
                None: {base: [15], orb: [15]}}
        self.assertEqual(ohko.incremental_rungs(rows),
                         {0: {base: [31], boost: [15]}, 1: {boost: [31]}, None: {base: [15]}})

    def test_incremental_focused(self):
        """Elastic-tests: A focused report gives the baseline and first guarantee for each target."""
        def option(name, damage):
            hit = dict(accurate=True, minimum=damage, maximum=damage, hp=100,
                       success=damage >= 100, required_stat=100)
            return name, [(dict(iv=31, actual=[hit]), [])]

        rows = {"none": option("no item", 80), "type": option("Booster", 95),
                "life": option("Life Orb", 102), "choice": option("Choice Band", 120)}
        lines = list(ohko.focused_bullets("Attack", rows, [dict(species="TARGET", ability="NONE")]))
        self.assertEqual(len(lines), 2)
        self.assertIn("no item", lines[0])
        self.assertIn("Life Orb", lines[1])

    def test_item_minimums(self):
        """Elastic-tests: Group gains by minimum IV even when earlier items catch up."""
        groups = {(False, (30, 29)): ["Gamma"], (True, (28,)): ["Beta (One)"],
                  (False, (31, 30, 29, 28)): ["Alpha"]}
        self.assertEqual(list(ohko.target_bullets(groups, range(32))),
                         ["- 28+ IVs: Alpha, Beta (One)", "- 29+ IVs: Gamma"])

    def test_ability_labels(self):
        """Elastic-tests: Only differing results need ability names within one IV group."""
        groups = {(False, (31,)): ["Beta"], (True, (31,)): ["Alpha (One or Two)"]}
        self.assertEqual(list(ohko.target_bullets(groups)),
                         ["- 31 IVs: Alpha (One or Two), Beta"])
        cases = [dict(species="ALPHA", ability="NONE", unmodeled=["ONE", "TWO"]),
                 dict(species="ALPHA", ability="THREE")]
        hit = dict(accurate=True, minimum=100, maximum=120, hp=100, success=True, required_stat=100)
        rows = {"none": ("no item", [(dict(iv=31, actual=[hit, hit.copy()]), [])])}
        lines = list(ohko.focused_bullets("Attack", rows, cases))
        self.assertEqual(len(lines), 1)
        self.assertIn("KOs Alpha (100–120 damage", lines[0])
        hit.update(minimum=90, success=False)
        lines = list(ohko.focused_bullets("Attack", rows, cases))
        self.assertIn("Alpha (One or Two)", lines[0])
        self.assertIn("Alpha (Three)", lines[1])

    def test_ability_headings(self):
        """Elastic-tests: Group matching modifiers and hide unaffected attacking stats."""
        args = SimpleNamespace(items=["none"], min_speed=0, no_pre_status=False, rungs=False)
        items = {"IRON_BALL": ".flingPower = 130,"}
        abilities = ["LEVITATE", "STATIC", "HUGE_POWER", "PURE_POWER"]
        attacker = dict(types=["NORMAL"], abilities=abilities)
        moves = {name: dict(ohko.parse_move(name, self.moves[name]), two_turn=False, recharge=False)
                 for name in ("TACKLE", "SWIFT")}
        meta = dict(abilities=abilities, moves=moves)
        headings = ohko.ability_headings(args, meta, attacker, items, [])
        self.assertEqual(headings, {("Attack", "LEVITATE"): "Levitate / Static",
                                    ("Attack", "HUGE_POWER"): "Huge Power / Pure Power",
                                    ("SpAttack", "LEVITATE"): ""})
        meta["abilities"] = ["STATIC"]
        self.assertEqual(ohko.ability_headings(args, meta, attacker, items, [])[("Attack", "STATIC")],
                         "Static")

    def test_base_increase_window(self):
        """Elastic-tests: Alternate moves, blocked branches and IV filters preserve real minima."""
        forms = [("Target", [(0, "First"), (1, "Second")]), ("Blocked", [(2, "Other")])]
        options = [("A", [132, 132, None]), ("B", [None, 131, None])]
        def gains(ivs):
            return list(ohko.gain_entries(forms, options, range(100, 132), range(102, 134), ivs))

        reduction, new = gains([30])
        self.assertEqual((reduction["kind"], reduction["before_iv"], reduction["after_iv"],
                          reduction["targets"]), ("reduction", 31, 29, ["Target (Second)"]))
        self.assertEqual((new["kind"], new["before_iv"], new["after_iv"], new["targets"]),
                         ("new", None, 30, ["Target (First)"]))
        self.assertEqual([entry["kind"] for entry in gains([31])], ["new"])
        self.assertEqual(gains([28]), [])

    def test_named_ko_groups(self):
        """Elastic-tests: list KOs by exact IV and ability, including partial-to-full transitions."""
        cases = [
            dict(species="FIRST", ability="NONE", unmodeled=["A", "B"]),
            dict(species="FIRST", ability="C"),
            dict(species="SECOND", ability="D"),
            dict(species="SECOND", ability="E"),
            dict(species="THIRD", ability="F"),
            dict(species="BLOCKED", ability="G"),
        ]
        results = [dict(iv=iv, attack=attack) for iv, attack in [(31, 180), (15, 172), (0, 165)]]
        groups = ohko.ko_lists(ohko.target_groups(cases), [172, 180, None, 165, 165, None], results)
        self.assertEqual(groups, {
            (False, (31,)): ["First"],
            (True, (15,)): ["First (A or B)"],
            (True, (31, 15, 0)): ["Second (E)"],
            (False, (31, 15, 0)): ["Third"],
        })
        self.assertEqual(list(ohko.target_bullets({})), [])

    def test_accuracy_policy(self):
        """Elastic-tests: ability rounding, guaranteed hits and lens thresholds."""
        items = ohko.records("items.h", "ITEM")
        cases = [dict(speed=s, ability="NONE", weather="clear") for s in (93, 94, 95)]

        def plan(accuracy, item, ability="NONE", targets=cases):
            move = dict(self.press, accuracy=accuracy)
            return ohko.accuracy_plan(move, ability, item, items, targets, 94)

        self.assertIsNone(plan(0, "none", "HUSTLE"))
        self.assertIsNone(plan(100, "life"))
        self.assertIsNone(plan(50, "none", "NO_GUARD"))
        self.assertEqual(plan(90, "choice"), set())
        self.assertIsNone(plan(90, "wide"))
        self.assertEqual(plan(89, "wide"), set())
        self.assertEqual(plan(79, "zoom"), set())
        self.assertEqual(plan(80, "zoom"), {2})
        self.assertEqual(plan(80, "zoom", targets=[]), set())
        self.assertIsNone(plan(77, "type", "COMPOUND_EYES"))
        self.assertEqual(plan(76, "none", "COMPOUND_EYES"), set())
        self.assertEqual(plan(100, "none", "HUSTLE"), set())
        self.assertEqual(plan(100, "zoom", "HUSTLE"), {2})
        self.assertIsNone(plan(70, "wide", "COMPOUND_EYES"))
        self.assertEqual(plan(90, "none", "VICTORY_STAR"), set())
        blizzard = ohko.parse_move("BLIZZARD", self.moves["BLIZZARD"])
        icy = [dict(weather=w, ability="SNOW_WARNING") for w in ("hail", "snow", "clear")]
        self.assertEqual(ohko.accuracy_plan(blizzard, "NONE", "none", items, icy, 94), {0, 1})

    def test_zoom_speed_and_auto_hits(self):
        """Elastic-tests: real lens matchups exclude ties and preserve defender-specific accuracy."""
        with tempfile.TemporaryDirectory() as directory:
            stem = Path(directory) / "lenses"
            subprocess.run([sys.executable, ohko.__file__, "Slaking", "--profiles", "evless",
                            "--natures", "neutral", "--ivs", "31", "--moves", "Mega Kick", "Play Rough",
                            "Aerial Ace", "--defenders", "Kingler", "Seismitoad", "Snorlax",
                            "Abomasnow", "Machamp", "--output", stem], check=True, capture_output=True)
            data = json.loads(stem.with_suffix(".json").read_text())
        self.assertEqual(data["metadata"]["minimum_speed"], 94)
        rows = {(r["move"], r["item"]): r for r in data["scenarios"]}
        self.assertNotIn(("MEGA_KICK", "Expert Belt"), rows)
        self.assertIn(("AERIAL_ACE", "Expert Belt"), rows)
        self.assertNotIn(("MEGA_KICK", "Wide Lens"), rows)
        self.assertIsNone(rows["PLAY_ROUGH", "Wide Lens"]["accurate_targets"])
        self.assertIsNone(rows["AERIAL_ACE", "Life Orb"]["accurate_targets"])
        self.assertNotIn(("AERIAL_ACE", "Zoom Lens"), rows)
        for (move, item), row in rows.items():
            for case, hit, needed in zip(data["metadata"]["targets"], row["results"][0]["actual"],
                                         row["required_stat"], strict=True):
                if item == "Zoom Lens":
                    eligible = case["species"] == "KINGLER"
                elif move == "AERIAL_ACE" or item == "Wide Lens":
                    eligible = True
                else:
                    eligible = case["ability"] == "NO_GUARD"
                self.assertEqual(hit["accurate"], eligible, (move, item, case))
                if item == "Expert Belt":
                    active = case["species"] == "MACHAMP" or (move == "AERIAL_ACE" and case["species"] == "ABOMASNOW")
                    self.assertEqual(hit.get("applicable", True), active)
                    self.assertEqual(needed is not None, active and eligible)
                if not eligible:
                    self.assertIsNone(needed)
                    self.assertFalse(hit["success"])
                    self.assertNotIn("minimum", hit)

    def test_weather_and_abilities(self):
        """Elastic-tests: target weather affects the correct defensive stat and never stacks abilities."""
        with tempfile.TemporaryDirectory() as directory:
            stem = Path(directory) / "actual"
            subprocess.run([sys.executable, ohko.__file__, "Slaking", "--profiles", "evless",
                            "--natures", "neutral", "--ivs", "31", "--items", "none",
                            "--moves", "Fire Punch", "Ice Beam", "Earthquake", "Flamethrower", "Double-Edge",
                            "--defenders", "Abomasnow", "Tyranitar", "Bewear", "Gigalith", "Dragonite",
                            "Persian Alola", "Mr Mime", "Hippowdon", "Gengar", "--output", stem],
                           check=True, capture_output=True)
            data = json.loads(stem.with_suffix(".json").read_text())
        targets = data["metadata"]["targets"]
        stats = {(c["species"], c["ability"]): c["stats"]["evless"] for c in targets}
        for species, ability, stat in (("ABOMASNOW", "SNOW_WARNING", "Defense"),
                                       ("TYRANITAR", "SAND_STREAM", "SpDefense")):
            other = next(value for (mon, a), value in stats.items() if mon == species and a != ability)
            for key, value in other.items():
                self.assertEqual(stats[species, ability][key], value * 3 // 2 if key == stat else value)
        self.assertEqual(stats["HIPPOWDON", "SAND_STREAM"], stats["HIPPOWDON", "NONE"])
        self.assertEqual(stats["PERSIAN_ALOLA", "FUR_COAT"]["Defense"],
                         2 * stats["PERSIAN_ALOLA", "NONE"]["Defense"])
        hits = {}
        for row in data["scenarios"]:
            result = row["results"][0]
            for case, hit, needed in zip(targets, result["actual"], row["required_stat"], strict=True):
                hits[row["move"], case["species"], case["ability"]] = hit
                self.assertEqual(hit["success"], needed is not None and result["attack"] >= needed)
        self.assertEqual(hits["FIRE_PUNCH", "ABOMASNOW", "SNOW_WARNING"]["minimum"], 144)
        self.assertEqual(hits["FIRE_PUNCH", "ABOMASNOW", "SOUNDPROOF"]["minimum"], 216)
        self.assertEqual(hits["EARTHQUAKE", "DRAGONITE", "NONE"]["maximum"], 0)
        self.assertEqual(hits["DOUBLE_EDGE", "GENGAR", "NONE"]["maximum"], 0)
        self.assertEqual(hits["ICE_BEAM", "DRAGONITE", "MULTISCALE"]["effectiveness"], 4)
        self.assertIsNone(hits["EARTHQUAKE", "GIGALITH", "STURDY"]["required_stat"])
        for move, relation in [("FIRE_PUNCH", self.assertEqual), ("FLAMETHROWER", self.assertGreater),
                               ("DOUBLE_EDGE", self.assertLess)]:
            relation(hits[move, "BEWEAR", "FLUFFY"]["minimum"], hits[move, "BEWEAR", "NONE"]["minimum"])

    def test_threshold_inversion(self):
        """Elastic-tests: minimum stats clear full HP exactly at the computed integer boundary."""
        for factor in (0.25, 0.5, 1, 2, 4):
            for modifier in (2048, 3072, 4096, 5324, 8192):
                needed = ohko.required_stat(157, 113, 50, factor, 97, 6144, 6144, modifier)
                for attack in (needed - 1, needed):
                    low, _ = ohko.damage(50, 113, factor, 97, attack * 3 // 2, 6144, modifier)
                    self.assertEqual(low >= 157, attack == needed)

    def test_damage(self):
        """Elastic-tests: Hard Press, item stages, STAB and effectiveness use integer damage."""
        self.assertEqual(self.press["power"], 110)
        self.assertEqual(self.press["effect"], "POWER_BASED_ON_TARGET_HP")
        for item, expected in [("none", (150, 178)), ("type", (180, 212)),
                               ("life", (195, 231)), ("choice", (224, 264))]:
            mods = ohko.modifiers(self.press, 110, "", "NONE", item, 180, False)
            self.assertEqual(ohko.damage(50, 100, 2, **mods), expected)
        self.assertEqual(ohko.damage(50, 100, 1, 110, 180, 6144, 4096), (112, 133))
        self.assertEqual(ohko.damage(50, 100, 0, **mods), (0, 0))

    def test_extended_ladder(self):
        """Elastic-tests: new benchmarks exist in fully evolved data and preserve old guarantees."""
        real = {(mon["HP"], mon[stat]) for name, mon in self.mons.items()
                if not mon["evolves"] and not name.endswith(("_GMAX", "_ETERNAMAX"))
                for stat in ("Defense", "SpDefense")}
        self.assertEqual(list(ohko.BULK_RUNGS), sorted(ohko.BULK_RUNGS))
        for rung, pairs in ohko.BULK_RUNGS.items():
            if -1 <= rung <= 5:
                continue
            self.assertTrue(pairs)
            for hp, defense in pairs:
                self.assertIn((hp, defense), real)
                if rung < -1:
                    # Any attack clearing the historical first rung must clear this pair too.
                    self.assertTrue(any(hp <= h and defense <= d for h, d in ohko.BULK_RUNGS[-1]))

    def test_boundary(self):
        """Elastic-tests: equality KOs, one HP short fails, and every rung retains its worst pair."""
        row = dict(level=50, hp_ev=0, def_ev=0, effectiveness=2,
                   modifiers=ohko.modifiers(self.press, 110, "", "NONE", "none", 180, False))
        self.assertTrue(ohko.evaluate((75, 80), row)["success"])
        self.assertFalse(ohko.evaluate((76, 80), row)["success"])
        ceiling, results = ohko.ladder(row)
        failed = False
        for rung, pairs in ohko.BULK_RUNGS.items():
            margins = [ohko.evaluate(pair, row)["margin"] for pair in pairs]
            self.assertEqual(results[rung]["margin"], min(margins))
            failed |= min(margins) < 0
            self.assertEqual(ceiling is not None and rung <= ceiling, not failed)

    def test_conditions(self):
        """Elastic-tests: real dual weakness and weight-dependent attacks."""
        ice = ohko.parse_move("ICE_PUNCH", self.moves["ICE_PUNCH"])
        mono, dual = ohko.coverage(ice, *ohko.load_chart(), {"DRAGONITE": self.mons["DRAGONITE"]})
        self.assertEqual(dual["DRAGON/FLYING"], 4)
        self.assertEqual(mono["DRAGON"], 2)
        for weight, expected in ((100, 120), (101, 100)):
            self.assertEqual(ohko.weight_power("HEAT_CRASH", {"weight": 500}, {"weight": weight}, "NONE"),
                             expected)
        knock = ohko.parse_move("KNOCK_OFF", self.moves["KNOCK_OFF"])
        boosted = ohko.modifiers(knock, 65, "removable target item", "NONE", "type", 180, False)
        self.assertEqual(boosted["effective_power"], 117)
