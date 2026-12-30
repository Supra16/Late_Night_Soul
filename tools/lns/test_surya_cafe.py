#!/usr/bin/env python3
"""Static checks for the cafe's tiles, collisions and round-trip entrance."""
from collections import deque
from pathlib import Path
import json
import re
import struct
import unittest
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]


def load(path):
    return json.loads((ROOT / path).read_text(encoding="utf-8"))


def words(path):
    raw = (ROOT / path).read_bytes()
    return struct.unpack(f"<{len(raw)//2}H", raw)


class CafeTests(unittest.TestCase):
    def setUp(self):
        self.map = load("data/maps/SuryaCafe/map.json")
        self.grid = words("data/layouts/SuryaCafe/map.bin")

    def test_registered_without_reusing_existing_maps(self):
        groups = load("data/maps/map_groups.json")
        self.assertEqual(groups["gMapGroup_IndoorLittleroot"][10:14], ["SuryaCafe","SuryaMeditation","SuryaTryout","SuryaCalendar"])
        self.assertIn("TeerthParking", groups["gMapGroup_IndoorLittleroot"])
        layouts = load("data/layouts/layouts.json")["layouts"]
        layout = next(l for l in layouts if l["id"] == self.map["layout"])
        self.assertEqual((layout["width"], layout["height"]), (19, 17))
        self.assertEqual(len(self.grid), 323)
        self.assertLess(len(self.grid), 480)

    def test_littleroot_door_round_trip(self):
        town = load("data/maps/LittlerootTown/map.json")
        door = town["warp_events"][0]
        self.assertEqual((door["x"], door["y"]), (14, 8))
        self.assertEqual(door["dest_map"], "MAP_SURYA_CAFE")
        self.assertEqual(door["dest_warp_id"], "0")
        attributes = words("data/tilesets/primary/surya_cafe/metatile_attributes.bin")
        for exit in self.map["warp_events"][:2]:
            self.assertEqual(exit["dest_map"], "MAP_LITTLEROOT_TOWN")
            self.assertEqual(exit["dest_warp_id"], "0")
            block = self.grid[exit["y"]*19+exit["x"]]
            self.assertEqual(block & 0xC00, 0)
            self.assertEqual(attributes[block & 1023] & 255, 0x65)

    def test_staff_area_is_closed_even_without_npcs(self):
        visited = {(10,15)}
        q = deque(visited)
        while q:
            x,y = q.popleft()
            for p in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
                a,b = p
                if 0<=a<19 and 0<=b<17 and p not in visited and not self.grid[b*19+a]&0xC00:
                    visited.add(p)
                    q.append(p)
        for e in self.map["object_events"]:
            x,y = e["x"],e["y"]
            self.assertFalse(self.grid[y*19+x]&0xC00)
            self.assertTrue(any(p in visited for p in ((x-1,y),(x+1,y),(x,y-1),(x,y+1))))
        for y in range(5,9):
            for x in range(12,17):
                self.assertNotIn((x,y), visited)
        self.assertIn((3,10), visited)  # Lounge approach.
        self.assertIn((9,16), visited)
        self.assertIn((10,16), visited)
        for x,y in ((9,12),(10,6),(14,9),(2,4)):
            self.assertTrue(self.grid[y*19+x]&0xC00, (x,y))
        # Two adjacent, accessible trainer positions between guitar and counter.
        self.assertIn((8,5), visited)
        self.assertIn((9,5), visited)

    def test_remaining_dining_set_blocks_its_whole_visible_footprint(self):
        for y in (11,12):
            for x in range(7,13):
                self.assertTrue(self.grid[y*19+x]&0xC00, (x,y))
        # No remnants of the removed upper table or chairs in the aisle.
        for y in (5,6,7):
            for x in (8,9):
                self.assertFalse(self.grid[y*19+x]&0xC00, (x,y))
        self.assertEqual(load("data/layouts/SuryaCafe/asset-info.json")["dining_tables"],1)

    def test_all_counter_sections_and_wall_aligned_fixtures(self):
        info = load("data/layouts/SuryaCafe/asset-info.json")
        self.assertEqual(info["counter_segments"],4)
        self.assertIsNone(info["staff_opening"])
        # Rear fixtures now end at row four, rather than extending to row seven.
        self.assertTrue(self.grid[4*19+2]&0xC00)
        self.assertFalse(self.grid[5*19+2]&0xC00)
        self.assertTrue(self.grid[4*19+5]&0xC00)
        self.assertTrue(self.grid[4*19+6]&0xC00)
        for x in range(10,18):
            self.assertTrue(self.grid[4*19+x]&0xC00)

    def test_surya_is_removed_and_front_corner_is_butt_joined(self):
        self.assertFalse(any(e["script"]=="SuryaCafe_EventScript_Surya"
                             for e in self.map["object_events"]))
        info = load("data/layouts/SuryaCafe/asset-info.json")
        self.assertEqual(info["front_join"], {
            "x":192,"surface_y":117,"lip_y":133,"baseline_y":151,
            "overlap_pixels":0,
        })

    def test_gba_tiles_and_palette_references_fit(self):
        metas = words("data/tilesets/primary/surya_cafe/metatiles.bin")
        self.assertEqual(len(metas)%8, 0)
        for kind in ("primary", "secondary"):
            im = Image.open(ROOT/f"data/tilesets/{kind}/surya_cafe/tiles.png")
            self.assertEqual(im.size, (128,256))
            self.assertEqual(im.mode, "P")
            self.assertLessEqual(im.getextrema()[1], 15)
        for block in self.grid:
            self.assertLess(block&1023, len(metas)//8)
        for ref in metas:
            self.assertLess(ref>>12, 8)
            self.assertLess(ref&1023, 1024)

    def test_outside_border_is_opaque_black(self):
        metas = words("data/tilesets/primary/surya_cafe/metatiles.bin")
        self.assertEqual(metas[:4],(0x7001,)*4)
        self.assertEqual(words("data/layouts/SuryaCafe/border.bin"),(0x3C00,)*4)
        palette = (ROOT/"data/tilesets/primary/surya_cafe/07.pal").read_text().splitlines()
        self.assertEqual(palette[4:19],["0 0 0"]*15)
        im = Image.open(ROOT/"data/tilesets/primary/surya_cafe/tiles.png")
        self.assertEqual(set(im.crop((8,0,16,8)).getdata()),{1})

    def test_object_text_interactions_are_on_reachable_furniture_edges(self):
        occupied = {(e["x"],e["y"]) for e in self.map["object_events"]}
        reachable,q = {(10,15)},deque([(10,15)])
        while q:
            x,y = q.popleft()
            for p in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
                a,b = p
                if (0<=a<19 and 0<=b<17 and p not in reachable and p not in occupied
                    and not self.grid[b*19+a]&0xC00):
                    reachable.add(p)
                    q.append(p)
        expected = {
            "SuryaCafe_EventScript_Guitar":{(6,4),(7,4)},
            # Bind the case's reachable counter edge, not its glass artwork
            # inside the inaccessible staff area.
            "SuryaCafe_EventScript_CookieCase":{(12,9),(13,9),(14,9)},
            "SuryaCafe_EventScript_Laptop":{(x,y) for x in (2,3,4) for y in (8,9)},
        }
        all_events = self.map["bg_events"]
        self.assertEqual(len({(e["x"],e["y"]) for e in all_events}),len(all_events))
        for script,coords in expected.items():
            events = [e for e in all_events if e["script"]==script]
            self.assertEqual({(e["x"],e["y"]) for e in events},coords)
            for e in events:
                x,y = e["x"],e["y"]
                self.assertTrue(self.grid[y*19+x]&0xC00)
                self.assertEqual(e["player_facing_dir"],"BG_EVENT_PLAYER_FACING_ANY")
                self.assertTrue(any(p in reachable for p in ((x-1,y),(x+1,y),(x,y-1),(x,y+1))),(script,x,y))
        self.assertTrue(any(e["script"]=="SuryaSecret_EventScript_Bookshelf" and (e["x"],e["y"])==(2,4)
                            for e in all_events))

    def test_flavor_text_is_repeatable_and_customer_mentions_the_untouched_matcha(self):
        source = (ROOT/"data/maps/SuryaCafe/scripts.inc").read_text(encoding="utf-8")
        for name in ("Guitar","CookieCase","Laptop"):
            body = source.split(f"SuryaCafe_EventScript_{name}::",1)[1].split("\n\n",1)[0]
            self.assertEqual(body.strip(),f"msgbox SuryaCafe_Text_{name}, MSGBOX_SIGN\n\tend")
        def dialogue(name):
            body = source.split(f"SuryaCafe_Text_{name}:",1)[1].split("\n\n",1)[0]
            value = "".join(re.findall(r'\.string "([^"]*)"',body))
            for marker in (r"\n",r"\p",r"\l"):
                value = value.replace(marker," ")
            return value.rstrip("$")
        self.assertIn("There's dust collecting on the wood.",dialogue("Guitar"))
        self.assertIn("Looks like no one's touched this in years.",dialogue("Guitar"))
        self.assertEqual(dialogue("CookieCase"),"These cookies smell performatively good.")
        self.assertIn("DEEP WORK: DAY ONE.",dialogue("Laptop"))
        self.assertIn("Zero words. The Beli tab is still open.",dialogue("Laptop"))
        self.assertIn("took 5 pictures for his Beli",dialogue("Customer"))
        self.assertIn("without taking a sip.",dialogue("Customer"))
        self.assertNotIn("Books, coffee, and",source)
        self.assertTrue(any(e["script"]=="SuryaCafe_EventScript_Customer" for e in self.map["object_events"]))


if __name__ == "__main__":
    unittest.main()
