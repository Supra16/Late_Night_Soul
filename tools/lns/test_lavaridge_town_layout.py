# Late Night Soul: Lavaridge town layout fixes (WAWA placement, hot springs
# route from the Pokemon Center back door, Potion King building intact).
import json
import struct
import unittest
from collections import deque
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
W = 20


def blocks():
    raw = (ROOT / "data/layouts/LavaridgeTown/map.bin").read_bytes()
    return list(struct.unpack(f"<{len(raw)//2}H", raw))


def reach(b, start):
    """Elevation-aware reachability: same-elevation steps onto walkable tiles."""
    seen = {start}
    q = deque([start])
    while q:
        x, y = q.popleft()
        e = (b[y * W + x] >> 12) & 0xF
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (x + dx, y + dy)
            if 0 <= n[0] < W and 0 <= n[1] < 20 and n not in seen \
                    and not (b[n[1] * W + n[0]] & 0xC00) \
                    and ((b[n[1] * W + n[0]] >> 12) & 0xF) == e:
                seen.add(n)
                q.append(n)
    return seen


class LavaridgeLayoutTest(unittest.TestCase):
    def test_wawa_shifted_right_of_springs_rim(self):
        b = blocks()
        # x=7 is the restored hot-springs rim and is solid; the WAWA footprint
        # now sits at x8..12 with its door metatile at (10,6).
        for y in (3, 4, 5, 6):
            self.assertTrue(b[y * W + 7] & 0xC00, f"rim tile (7,{y}) must be solid")
        self.assertEqual(b[6 * W + 10] & 0x3FF, 0x42)  # WAWA door metatile
        # The front-door warp sits on the door tile.
        m = json.loads((ROOT / "data/maps/LavaridgeTown/map.json").read_text())
        doors = [w for w in m["warp_events"]
                 if w["dest_map"] == "MAP_LAVARIDGE_TOWN_POKEMON_CENTER_1F"
                 and w["dest_warp_id"] == "0"]
        self.assertEqual([(d["x"], d["y"]) for d in doors], [(10, 6)])

    def test_hot_springs_reachable_from_back_door_only(self):
        b = blocks()
        # The springs (elevation 3) are entered from the Pokemon Center back
        # door at (9,2): through the north pocket and down into the water.
        back = reach(b, (9, 2))
        self.assertIn((6, 3), back)
        self.assertIn((4, 4), back)   # water
        self.assertIn((5, 4), back)   # grandma 2
        # Town ground (elevation 0) cannot leak into the pocket or the springs,
        # and the fake south entrance at (6,6) is solid again.
        self.assertTrue(b[6 * W + 6] & 0xC00)
        town = reach(b, (10, 7))
        for tile in ((5, 1), (6, 2), (4, 4)):
            self.assertNotIn(tile, town)

    def test_springs_robot_reachable_from_town(self):
        m = json.loads((ROOT / "data/maps/LavaridgeTown/map.json").read_text())
        robots = [o for o in m["object_events"] if o.get("script") == "LavaridgeTown_EventScript_ExpertM"]
        self.assertEqual(len(robots), 1)
        b = blocks()
        town = reach(b, (10, 7))
        self.assertIn((robots[0]["x"], robots[0]["y"]), town)

    def test_potion_king_building_intact(self):
        b = blocks()
        # The full stamped footprint is back: roof row y=2 and side columns are
        # building cells, door metatile at (15,5), road doorstep at (15,6).
        for x, want in ((13, 0x3B9), (14, 0x3BA), (15, 0x3BB), (16, 0x3BC), (17, 0x3BD)):
            self.assertEqual(b[2 * W + x] & 0x3FF, want, f"({x},2) roof")
        self.assertEqual(b[5 * W + 15] & 0x3FF, 0x7F)  # Potion King door
        self.assertEqual(b[6 * W + 15] & 0x3FF, 0x266)  # road doorstep

    def test_potion_king_background_blends_behind_building(self):
        # Edge cells' BOTTOM layers must be the terrain they replaced (mountain
        # behind the roof row and along the right side, tree at bottom-left),
        # so the see-through parts of the building art show the surroundings
        # instead of the generic synth ground. Top layers stay the store art.
        def load(p):
            raw = (ROOT / p).read_bytes()
            return list(struct.unpack(f"<{len(raw)//2}H", raw))
        gen = load("data/tilesets/primary/general/metatiles.bin")
        syn = load("data/tilesets/secondary/lavaridge_synth/metatiles.bin")
        cur = blocks()

        def bot(x, y):
            m = cur[y * W + x] & 0x3FF
            arr, i = (gen, m) if m < 512 else (syn, m - 512)
            return arr[i * 8:i * 8 + 4]

        mountain = bot(12, 2)  # vanilla mountain continuing west of the store
        for x in range(13, 18):
            self.assertEqual(bot(x, 2), mountain, f"roof-row background at ({x},2)")
        for y in (3, 4, 5):
            self.assertNotEqual(bot(17, y), bot(14, y), f"right edge ({17},{y}) shows generic ground")


if __name__ == "__main__":
    unittest.main()
