#!/usr/bin/env python3
"""Check meditation-room graphics, collision paths and the cafe round trip."""
from pathlib import Path
from collections import deque
import json
import struct
import unittest
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]


def load(path):
    return json.loads((ROOT/path).read_text(encoding="utf-8"))


def words(path):
    raw = (ROOT/path).read_bytes()
    return struct.unpack(f"<{len(raw)//2}H",raw)


def reachable(grid,start,width=19,height=17):
    seen = {start}
    queue = deque(seen)
    while queue:
        x,y = queue.popleft()
        for p in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
            a,b = p
            if 0<=a<width and 0<=b<height and p not in seen and not grid[b*width+a]&0xC00:
                seen.add(p)
                queue.append(p)
    return seen


class MeditationTests(unittest.TestCase):
    def setUp(self):
        self.map = load("data/maps/SuryaMeditation/map.json")
        self.cafe = load("data/maps/SuryaCafe/map.json")
        self.grid = words("data/layouts/SuryaMeditation/map.bin")
        self.attrs = words("data/tilesets/primary/surya_meditation/metatile_attributes.bin")

    def test_appended_map_and_layout_keep_existing_ids(self):
        groups = load("data/maps/map_groups.json")["gMapGroup_IndoorLittleroot"]
        self.assertEqual(groups[10:14],["SuryaCafe","SuryaMeditation","SuryaTryout","SuryaCalendar"])
        layout = next(l for l in load("data/layouts/layouts.json")["layouts"] if l["id"]=="LAYOUT_SURYA_MEDITATION")
        self.assertEqual(layout["id"],"LAYOUT_SURYA_MEDITATION")
        self.assertEqual((layout["width"],layout["height"]),(17,14))
        self.assertEqual(len(self.grid),238)
        self.assertEqual(len(self.map["object_events"]),4)

    def test_right_hand_cafe_door_reaches_room_and_both_exits_return(self):
        door = self.cafe["warp_events"][2]
        self.assertEqual((door["x"],door["y"]),(18,14))
        self.assertEqual(door["dest_map"],self.map["id"])
        self.assertEqual(door["dest_warp_id"],"0")
        grid = words("data/layouts/SuryaCafe/map.bin")
        attrs = words("data/tilesets/primary/surya_cafe/metatile_attributes.bin")
        block = grid[14*19+18]
        self.assertEqual(block&0xC00,0)
        self.assertEqual(attrs[block&1023],0x62)
        self.assertIn((17,14),reachable(grid,(10,15)))
        self.assertIn((18,14),reachable(grid,(10,15)))
        for e in self.map["warp_events"]:
            self.assertEqual(e["dest_map"],"MAP_SURYA_CAFE")
            self.assertEqual(e["dest_warp_id"],"2")
            block = self.grid[e["y"]*17+e["x"]]
            self.assertFalse(block&0xC00)
            self.assertEqual(self.attrs[block&1023],0x65)
        # The inside arrival position must not itself trigger an exit.
        self.assertEqual(self.attrs[self.grid[12*17+8]&1023],0)

    def test_props_and_cushions_block_while_aisles_remain_connected(self):
        seen = reachable(self.grid,(8,12),17,14)
        for p in ((8,13),(9,13),(8,12),(5,6),(6,7),(8,6),(12,6),(15,11)):
            self.assertIn(p,seen)
        for x,y in ((3,4),(8,5),(14,5),(4,8),(4,10),(8,8),(12,8),(8,10),(12,10),(1,12),(3,12)):
            self.assertTrue(self.grid[y*17+x]&0xC00,(x,y))
            self.assertNotIn((x,y),seen)

    def test_cushions_center_on_platform_and_bowl_is_smaller(self):
        info = load("data/layouts/SuryaMeditation/asset-info.json")
        left,center,right = info["cushion_columns"]
        self.assertEqual(center,info["platform_center_x"])
        self.assertEqual(center-left,right-center)
        self.assertEqual(info["bowl_bounds"],[48,120,64,136])
        for y in info["cushion_rows"]:
            for cx in (left,center,right):
                for x in range((cx-12)//16,(cx+11)//16+1):
                    self.assertTrue(self.grid[(y//16)*17+x]&0xC00)

    def test_mural_fits_above_player_at_platform_and_rear_fixtures_are_flush(self):
        info = load("data/layouts/SuryaMeditation/asset-info.json")
        x,y = info["platform_front"]
        self.assertIn((x,y),reachable(self.grid,(8,12),17,14))
        left,top,right,bottom = info["mural_bounds"]
        # Native 240x160 field viewport, with player near its center.
        camera_top = y*16-80
        camera_left = x*16-112
        self.assertGreaterEqual(top,camera_top)
        self.assertLessEqual(bottom,camera_top+160)
        self.assertGreaterEqual(left,camera_left)
        self.assertLessEqual(right,camera_left+240)
        # Fountain and bamboo no longer project three rows onto the floor.
        for px in (1,2,3,4):
            self.assertTrue(self.grid[4*17+px]&0xC00)
            self.assertFalse(self.grid[5*17+px]&0xC00)

    def test_tile_budget_palette_banks_and_black_outside_border(self):
        metas = words("data/tilesets/primary/surya_meditation/metatiles.bin")
        self.assertLessEqual(len(metas)//8,512)
        self.assertEqual(metas[:4],(0x7001,)*4)
        self.assertEqual(words("data/layouts/SuryaMeditation/border.bin"),(0x3C00,)*4)
        for block in self.grid:
            self.assertLess(block&1023,len(metas)//8)
        for ref in metas:
            self.assertLess(ref>>12,8)
            self.assertLess(ref&1023,1024)
        for kind in ("primary","secondary"):
            im = Image.open(ROOT/f"data/tilesets/{kind}/surya_meditation/tiles.png")
            self.assertEqual(im.mode,"P")
            self.assertEqual(im.size,(128,256))
            self.assertLessEqual(im.getextrema()[1],15)

    def test_fountain_clears_ceiling_and_wall_perimeter_has_no_gaps(self):
        info = load("data/layouts/SuryaMeditation/asset-info.json")
        self.assertTrue(info["continuous_wall_frame"])
        left,top,right,bottom = info["fountain_bounds"]
        self.assertGreater(top,info["ceiling_beam_bottom"])
        self.assertLessEqual(right-left,32)
        self.assertLessEqual(bottom-top,56)
        metas = words("data/tilesets/primary/surya_meditation/metatiles.bin")
        sheets = [Image.open(ROOT/f"data/tilesets/{kind}/surya_meditation/tiles.png")
                  for kind in ("primary","secondary")]
        for sheet in sheets:
            sheet.load()
        palettes = [(ROOT/f"data/tilesets/primary/surya_meditation/{n:02}.pal").read_text().splitlines()[3:]
                    for n in range(8)]
        boundary = [(x,0) for x in range(272)]+[(x,223) for x in range(272)]
        boundary += [(0,y) for y in range(224)]+[(271,y) for y in range(224)]
        for x,y in boundary:
            block = self.grid[(y//16)*17+x//16]&1023
            ref = metas[block*8+(y%16//8)*2+x%16//8]
            tile = ref&1023
            sheet = sheets[tile//512]
            tile %= 512
            index = sheet.getpixel(((tile%16)*8+x%8,(tile//16)*8+y%8))
            self.assertNotEqual(index,0,(x,y))
            self.assertNotEqual(palettes[ref>>12][index],"0 0 0",(x,y))


if __name__=="__main__":
    unittest.main()
