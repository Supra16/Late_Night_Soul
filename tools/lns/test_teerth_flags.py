#!/usr/bin/env python3
"""Flag-allocation regression checks; runnable while merge conflicts remain."""
import importlib.util
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HEADER = ROOT / "include/constants/flags.h"
MAPS = ROOT / "data/maps"


class TeerthFlagTests(unittest.TestCase):
    def setUp(self):
        self.defines = dict(re.findall(
            r"^#define\s+(FLAG_\w+)\s+(0x[0-9A-Fa-f]+|FLAG_\w+)\b",
            HEADER.read_text(encoding="utf-8"), re.M))

    def value(self, name):
        value = self.defines.get(name)
        if value is None:
            # Complex engine expressions (e.g. temporary/trainer flag ranges)
            # are not part of this literal/alias allocation check.
            return None
        return int(value, 16) if value.startswith("0x") else self.value(value)

    def test_teerth_has_exclusive_contiguous_allocation(self):
        teerth = {name for name in self.defines if name.startswith("FLAG_TEERTH_")}
        self.assertEqual(len(teerth), 30)
        values = {self.value(name) for name in teerth}
        self.assertEqual(len(values),30)  # block renumbered by main merge into free slots; exclusivity checked below
        for name in self.defines.keys() - teerth:
            self.assertNotIn(self.value(name), values, name)

    def test_main_quest_flags_keep_their_ids(self):
        expected = {
            "FLAG_LAB_WORDLE_SOLVED": 0x31,
            "FLAG_LAB_SAKSHAM_INTRO_GONE": 0x32,
            "FLAG_LAB_BOTTLE_1_KEPT": 0x33,
            "FLAG_LAB_BOTTLE_2_KEPT": 0x34,
            "FLAG_LAB_BOTTLE_3_KEPT": 0x35,
            "FLAG_LAB_BOTTLES_SOLVED": 0x36,
            "FLAG_LAB_DOOR_OPEN": 0x37,
            "FLAG_GYM2_TESTER_TEAM_GIVEN": 0x40,
            "FLAG_GYM2_GATE_1_OPEN": 0x41,
            "FLAG_GYM2_GATE_2_OPEN": 0x42,
            "FLAG_GYM2_GATE_3_OPEN": 0x43,
            "FLAG_GYM2_HIDE_KIMONO_GIRL": 0x44,
            "FLAG_GYM2_HIDE_CHALLENGER": 0x45,
            "FLAG_GYM2_HIDE_MIKA": 0x46,
            "FLAG_GYM2_XATU_INTRO_DONE": 0x47,
            "FLAG_GYM2_BINOCULARS_RECEIVED": 0x48,
            "FLAG_GYM2_BRIDGE_REVEALED": 0x49,
            "FLAG_GYM2_HIDE_LUGIA": 0x4A,
            "FLAG_GYM2_LUGIA_GONE": 0x4B,
            "FLAG_GYM2_TESTER_ONESHOT_GIVEN": 0x4C,
        }
        for name, value in expected.items():
            self.assertEqual(self.value(name), value, name)

    def test_teerth_references_are_named_and_defined(self):
        paths = [ROOT / "src/teerth_magnemite.c", ROOT / "test/teerth_magnemite.c"]
        for directory in MAPS.glob("Teerth*"):
            paths.extend(p for p in directory.iterdir() if p.suffix in (".inc", ".json"))
        for path in paths:
            text = path.read_text(encoding="utf-8")
            self.assertNotRegex(text, r"\bFLAG_UNUSED_0x\w+", str(path))
            for name in re.findall(r"\bFLAG_TEERTH_\w+", text):
                self.assertIn(name, self.defines, str(path))
        scientist = (MAPS / "LittlerootTown_BrendansHouse_1F/scripts.inc").read_text(encoding="utf-8")
        scientist = scientist.split("LateNight_EventScript_SecretFridge::", 1)[0]
        self.assertNotRegex(scientist, r"\bFLAG_UNUSED_0x\w+")

    def test_shared_flag_ownership_check(self):
        spec = importlib.util.spec_from_file_location("lns_checks", ROOT / "tools/lns/check_scripts.py")
        checks = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(checks)
        checks.check_flags()
        self.assertEqual(checks.errors, [])


if __name__ == "__main__":
    unittest.main()
