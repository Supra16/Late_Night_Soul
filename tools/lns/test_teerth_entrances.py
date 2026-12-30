#!/usr/bin/env python3
"""Static regressions for the Petalburg-only city entrance to Teerth's gym."""
import json
import struct
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def text(path):
    return (ROOT / path).read_text(encoding="utf-8")


def blocks(city, width):
    raw = (ROOT / f"data/layouts/{city}/map.bin").read_bytes()
    values = struct.unpack(f"<{len(raw)//2}H", raw)
    return [values[i:i+width] for i in range(0, len(values), width)]


class EntranceTests(unittest.TestCase):
    def test_mauville_restores_original_gym_and_keeps_bike_shop(self):
        events = json.loads(text("data/maps/MauvilleCity/map.json"))
        self.assertEqual(events["warp_events"][0]["dest_map"], "MAP_MAUVILLE_CITY_GYM")
        self.assertFalse(any("ParkingArch" in e["script"] for e in events["coord_events"]))
        city = blocks("MauvilleCity", 40)
        self.assertEqual(city[5][8] & 1023, 0x1CD)
        # Animated doors use the stock blocked door tile; the approach is open.
        self.assertEqual(city[5][8] & 0xC00, 0x400)
        self.assertEqual(city[6][8] & 0xC00, 0)
        self.assertEqual(city[5][35] & 1023, 0x2CB)
        self.assertNotIn("warp MAP_TEERTH_PARKING", text("data/maps/MauvilleCity/scripts.inc"))

    def test_petalburg_entry_lanes_are_closed_for_the_car_story(self):
        events = json.loads(text("data/maps/PetalburgCity/map.json"))
        triggers = [e for e in events["coord_events"] if "ParkingArch" in e["script"]]
        self.assertEqual(triggers,[])
        city = blocks("PetalburgCity", 30)
        for x in (13,14,16,17):
            for y in range(7,10):
                self.assertEqual(city[y][x] & 0xC00,0x400)
        self.assertEqual(city[8][15]&0xC00,0x400)
        script = text("data/maps/PetalburgCity/scripts.inc")
        self.assertIn("setvar VAR_TEMP_0, 0", script)
        gate=script.split("PetalburgCity_EventScript_ParkingArch::",1)[1].split("\n\tend",1)[0]
        self.assertNotIn("warp",gate)
        self.assertIn("ClosedParking",gate)

    def test_return_is_outside_gate_and_legacy_city_exit_is_retired(self):
        script = text("data/maps/TeerthParking/scripts.inc")
        self.assertIn("warp MAP_PETALBURG_CITY, 14, 10", script)
        self.assertNotIn("warp MAP_MAUVILLE_CITY", script)
        self.assertIn("warp MAP_LITTLEROOT_TOWN, 14, 9", script)
        self.assertEqual(blocks("PetalburgCity", 30)[10][14] & 0xC00, 0)

    def test_scientist_offers_petalburg_and_keeps_battle_shortcut(self):
        script = text("data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc")
        scientist = script.split("LateNight_EventScript_SecretFridge::", 1)[0]
        self.assertIn("warp MAP_PETALBURG_CITY, 14, 10", scientist)
        self.assertNotIn("warp MAP_MAUVILLE_CITY", scientist)
        self.assertIn("warp MAP_TEERTH_PARKING, 23, 15", scientist)
        self.assertIn("setflag FLAG_TEERTH_RETURN_TO_PETALBURG", scientist)
        menu = text("src/data/script_menu.h").split("sMultichoiceList_LateNightTeleport[] =", 1)[1].split("};", 1)[0]
        self.assertIn('"PETALBURG CITY"', menu)
        self.assertNotIn('"MAUVILLE CITY"', menu)
        self.assertEqual(blocks("PetalburgCity", 30)[10][14] & 0xC00, 0)


if __name__ == "__main__":
    unittest.main()
