"""Monitor-room art, collision, stable map IDs and non-progressing debug warp."""
from collections import deque
import json
from pathlib import Path
import struct
import unittest

from PIL import Image

ROOT = Path(__file__).resolve().parents[2]


def text(path):
    return (ROOT / path).read_text(encoding="utf-8")


class MonitorRoomTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.room = json.loads(text("data/maps/RustboroCity_Gym/map.json"))
        cls.layout = next(l for l in json.loads(text("data/layouts/layouts.json"))["layouts"]
                          if l["id"] == "LAYOUT_RUSTBORO_CITY_GYM")
        cls.info = json.loads(text("data/layouts/RustboroCity_Gym/monitor-assets.json"))
        raw = (ROOT / cls.layout["blockdata_filepath"]).read_bytes()
        cls.blocks = struct.unpack(f"<{len(raw) // 2}H", raw)

    def test_reuses_gym_identity_and_does_not_append_or_reuse_retired_map_slot(self):
        self.assertEqual(self.room["id"], "MAP_RUSTBORO_CITY_GYM")
        self.assertEqual(self.room["layout"], self.layout["id"])
        self.assertEqual((self.layout["width"], self.layout["height"]), (20, 30))
        self.assertEqual(len(self.blocks), 600)
        self.assertEqual(self.layout["primary_tileset"], "gTileset_MonitorRoomPrimary")
        self.assertEqual(self.layout["secondary_tileset"], "gTileset_MonitorRoomSecondary")

    def test_both_exit_slots_are_centered_and_return_to_original_exterior_door(self):
        self.assertEqual([(w["x"], w["y"]) for w in self.room["warp_events"]], [(9, 29), (10, 29)])
        for warp in self.room["warp_events"]:
            self.assertEqual(warp["dest_map"], "MAP_RUSTBORO_CITY")
            self.assertEqual(warp["dest_warp_id"], "0")
            self.assertEqual(self.blocks[warp["y"] * 20 + warp["x"]] & 0xC00, 0)
        city = json.loads(text("data/maps/RustboroCity/map.json"))
        self.assertEqual(city["warp_events"][0]["dest_map"], "MAP_RUSTBORO_CITY_GYM")
        self.assertEqual((city["warp_events"][0]["x"], city["warp_events"][0]["y"]), (27, 20))

    def test_all_open_floor_connects_to_entrance_even_with_staged_guards(self):
        occupied = {(o["x"], o["y"]) for o in self.room["object_events"]}
        floor = {(x, y) for y in range(30) for x in range(20)
                 if not self.blocks[y * 20 + x] & 0xC00} - occupied
        seen = {(9, 28)}
        queue = deque(seen)
        while queue:
            x, y = queue.popleft()
            for point in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                if point in floor and point not in seen:
                    seen.add(point)
                    queue.append(point)
        self.assertEqual(floor, seen, f"Unreachable floor: {floor - seen}")
        self.assertTrue({(9, 10), (10, 9), (8, 6), (11, 6)} <= seen)
        for item in self.info["placements"]:
            if item["collision"]:
                x1, y1, x2, y2 = item["collision"]
                for y in range(y1, y2):
                    for x in range(x1, x2):
                        self.assertNotIn((x, y), seen, item["name"])

    def test_tiles_and_palette_banks_fit_native_limits(self):
        primary = ROOT / "data/tilesets/primary/monitor_room"
        secondary = ROOT / "data/tilesets/secondary/monitor_room"
        self.assertLessEqual(self.info["tile_count"], 1024)
        self.assertLessEqual(self.info["metatile_count"], 512)
        for folder in (primary, secondary):
            sheet = Image.open(folder / "tiles.png")
            self.assertEqual(sheet.mode, "P")
            self.assertEqual(sheet.size, (128, 256))
            self.assertLessEqual(max(sheet.getdata()), 15)
        raw = (primary / "metatiles.bin").read_bytes()
        attrs = (primary / "metatile_attributes.bin").read_bytes()
        self.assertEqual(len(raw), self.info["metatile_count"] * 16)
        self.assertEqual(len(attrs), self.info["metatile_count"] * 2)
        for i in range(self.info["metatile_count"]):
            refs = struct.unpack_from("<8H", raw, i * 16)
            for ref in refs:
                self.assertLess(ref & 1023, self.info["tile_count"])
                self.assertLess(ref >> 12, self.info["palette_count"])
        for x in (9, 10):
            index = self.blocks[29 * 20 + x] & 1023
            self.assertEqual(struct.unpack_from("<H", attrs, index * 2)[0], 0x65)

    def test_entrance_uses_native_gray_mat_instead_of_door_art(self):
        from build_monitor_room import entrance_mat
        import numpy as np
        mat = np.asarray(entrance_mat())
        self.assertEqual(mat.shape, (16, 32, 4))
        self.assertTrue(np.all(mat[:, :, 0] == mat[:, :, 1]))
        self.assertTrue(np.all(mat[:, :, 1] == mat[:, :, 2]))
        self.assertTrue(np.all(mat[:, :, 3] == 255))
        self.assertGreater(len(np.unique(mat[:, :, 0])), 1)
        self.assertEqual(self.info["entrance_carpet"]["source_metatiles"], [0x34C, 0x34D])
        carpet = next(p for p in self.info["placements"] if p["name"] == "gray entrance carpet")
        self.assertEqual(carpet["bounds"], [144, 464, 176, 480])
        self.assertFalse(any(p["name"] == "exit door" for p in self.info["placements"]))
        # Walk-in tile and both exit columns stay open; no warp changes.
        for y in (28, 29):
            for x in (9, 10):
                self.assertEqual(self.blocks[y * 20 + x] & 0xC00, 0)

    def test_railing_reaches_both_stair_posts_without_a_walkthrough_gap(self):
        stairs = next(p["bounds"] for p in self.info["placements"] if p["name"] == "central stairs")
        rails = [p["bounds"] for p in self.info["placements"] if p["name"] == "deck railing"]
        self.assertEqual(stairs, [128, 160, 192, 192])
        left_columns = {x for x1, y1, x2, y2 in rails if x2 <= stairs[0]
                        for x in range(x1, x2)}
        self.assertEqual(left_columns, set(range(16, stairs[0])))
        self.assertTrue(any(x1 == stairs[2] and y1 == stairs[1] for x1, y1, x2, y2 in rails))
        for y in (10, 11):
            self.assertNotEqual(self.blocks[y * 20 + 7] & 0xC00, 0)
            for x in range(8, 12):
                self.assertEqual(self.blocks[y * 20 + x] & 0xC00, 0)

    def test_reference_cast_replaces_five_slots_without_old_gym_battles(self):
        actors = self.room["object_events"]
        self.assertEqual(len(actors), 5)
        self.assertEqual(actors[0]["graphics_id"], "OBJ_EVENT_GFX_SCIENTIST_F")
        self.assertEqual(actors[0]["movement_type"], "MOVEMENT_TYPE_FACE_UP")
        self.assertEqual(actors[0]["trainer_type"], "TRAINER_TYPE_NONE")
        self.assertEqual(actors[0]["script"], "MonitorRoom_EventScript_ScreenConfrontation")
        self.assertEqual(actors[1]["trainer_type"], "TRAINER_TYPE_NORMAL")
        self.assertEqual(actors[2]["trainer_type"], "TRAINER_TYPE_NORMAL")
        self.assertEqual(actors[3]["graphics_id"], "OBJ_EVENT_GFX_SPECIES(SLAKOTH)")
        self.assertEqual((actors[3]["x"], actors[3]["y"]), (10, 6))
        self.assertEqual(actors[4]["graphics_id"], "OBJ_EVENT_GFX_EXPERT_M")
        self.assertEqual((actors[4]["x"], actors[4]["y"]), (9, 13))
        self.assertEqual(actors[4]["flag"], "FLAG_TEMP_1")
        self.assertEqual(actors[1]["script"], "RustboroCity_Gym_EventScript_Josh")
        self.assertEqual(actors[2]["script"], "RustboroCity_Gym_EventScript_Tommy")
        self.assertEqual(actors[0]["flag"], "FLAG_TEMP_2")
        self.assertEqual(actors[1]["flag"], "0")
        self.assertEqual(actors[2]["flag"], "0")
        self.assertEqual(actors[3]["flag"], "FLAG_TEMP_3")
        self.assertEqual(actors[4]["flag"], "FLAG_TEMP_1")
        self.assertEqual(len(self.room["coord_events"]), 2)
        self.assertEqual(self.room["bg_events"], [])
        script = text("data/maps/RustboroCity_Gym/scripts.inc")
        self.assertNotIn("MAP_SCRIPT_ON_RESUME", script)
        for line in (
            "Nihaal is grounded.",
            "Sid has been paid 60.",
            "Target is heading to Dewford.",
            "This server room can simulate millions",
            "What a disgrace, losing to an",
            "okshamite like you.",
            "Get out before I make you",
            "Oh no, this is bad!",
            "Thank goodness",
            "Meet me at the port",
        ):
            self.assertIn(line, script)
        staging = script.split("MonitorRoom_EventScript_Staging::", 1)[1].split(
            "RustboroCity_Gym_EventScript_Roxanne::", 1)[0]
        self.assertIn("trainerbattle LOCALID_MONITOR_OPERATOR, TRAINER_MARC", staging)
        self.assertNotRegex(staging, r"setflag FLAG_(?!TEMP_)")
        guard = Image.open(ROOT / "graphics/object_events/pics/people/monitor_guard.png")
        operator = Image.open(ROOT / "graphics/object_events/pics/people/monitor_operator.png")
        self.assertEqual(guard.size, (16, 32))
        self.assertEqual(operator.size, (32, 32))
        self.assertEqual(guard.getpalette(), operator.getpalette())
        self.assertEqual(guard.info["transparency"], 0)
        self.assertLessEqual(max(guard.getdata()), 15)
        self.assertLessEqual(max(operator.getdata()), 15)

    def test_scientist_teleport_adds_destination_without_progression_changes(self):
        script = text("data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc")
        self.assertIn("goto_if_eq VAR_RESULT, 4, LateNight_EventScript_TeleportRustboroGym", script)
        warp = script.split("LateNight_EventScript_TeleportRustboroGym:", 1)[1].split("\n\tend", 1)[0]
        self.assertIn("warp MAP_RUSTBORO_CITY, 27, 20", warp)
        self.assertIn("Common_Movement_WalkInPlaceFasterUp", warp)
        for command in ("setflag", "clearflag", "setvar", "settrainerflag", "HealPlayerParty"):
            self.assertNotIn(command, warp)
        menu = text("src/data/script_menu.h").split("sMultichoiceList_LateNightTeleport[] =", 1)[1].split("};", 1)[0]
        self.assertLess(menu.index("PETALBURG ENTRANCE"), menu.index("RUSTBORO GYM"))
        self.assertLess(menu.index("RUSTBORO GYM"), menu.index("LAVARIDGE TOWN"))
        self.assertLess(menu.index("LAVARIDGE TOWN"), menu.index("gText_Cancel2"))
        # The LAVARIDGE option puts the game in the post-SAKSHAM state, then warps.
        self.assertIn("goto_if_eq VAR_RESULT, 5, LateNight_EventScript_TeleportLavaridge", script)
        lavaridge = script.split("LateNight_EventScript_TeleportLavaridge:", 1)[1].split("\n\tend", 1)[0]
        self.assertIn("setvar VAR_LAB_SAKSHAM_DEFEATED, 1", lavaridge)
        self.assertIn("warp MAP_LAVARIDGE_TOWN, 18, 17", lavaridge)
        self.assertNotIn("LavaridgeLocked", script)
        layouts = json.loads(text("data/layouts/layouts.json"))["layouts"]
        width = next(l["width"] for l in layouts if l["id"] == "LAYOUT_RUSTBORO_CITY")
        city = (ROOT / "data/layouts/RustboroCity/map.bin").read_bytes()
        self.assertEqual(struct.unpack_from("<H", city, (20 * width + 27) * 2)[0] & 0xC00, 0)

    def test_save_refresh_is_scoped_to_five_templates_and_live_field(self):
        native = text("src/monitor_room.c")
        templates = native.split("bool32 MonitorRoom_RefreshTemplates(void)", 1)[1].split(
            "u16 MonitorRoom_RefreshStaging(void)", 1)[0]
        self.assertIn("MonitorRoom_IsCurrentMap()", templates)
        self.assertIn("objectEventCount != MONITOR_ROOM_OBJECT_COUNT", templates)
        self.assertIn("i < MONITOR_ROOM_OBJECT_COUNT", templates)
        self.assertNotIn("TrySpawn", templates)
        self.assertNotIn("FlagSet", native)
        self.assertNotIn("VarSet", native)
        self.assertNotIn("RemoveObjectEventByLocalIdAndMap(", native)
        script = text("data/maps/RustboroCity_Gym/scripts.inc")
        arm = script.split("MonitorRoom_ArmRefresh:", 1)[1].split("MonitorRoom_OnFrame:", 1)[0]
        self.assertNotIn("special", arm)
        self.assertIn("warp MAP_RUSTBORO_CITY_GYM, 9, 28", script)
        # Keep the externally referenced legacy Surya rewards linked.
        self.assertIn("RustboroCity_Gym_EventScript_RoxanneDefeated::", script)


if __name__ == "__main__":
    unittest.main()
