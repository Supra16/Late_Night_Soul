#!/usr/bin/env python3
"""Solve and validate the generated soccer puzzles and their room wiring."""
from collections import deque
from pathlib import Path
import json
import re
import struct
import unittest
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
STEPS = {"D":(0,1),"U":(0,-1),"L":(-1,0),"R":(1,0)}


def text(path):
    return (ROOT/path).read_text(encoding="utf-8")


def load(path):
    return json.loads(text(path))


def words(path):
    b = (ROOT/path).read_bytes()
    return struct.unpack(f"<{len(b)//2}H",b)


class TryoutTests(unittest.TestCase):
    def setUp(self):
        self.info = load("data/layouts/SuryaTryout/puzzles.json")
        self.grid = words("data/layouts/SuryaTryout/map.bin")
        self.free = {(x,y) for y in range(16) for x in range(17) if not self.grid[y*17+x]&0xC00}

    def walk_region(self,start,ball):
        seen = {start}
        q = deque(seen)
        while q:
            x,y = q.popleft()
            for dx,dy in STEPS.values():
                p = x+dx,y+dy
                if p in self.free and p!=ball and p not in seen:
                    seen.add(p)
                    q.append(p)
        return seen

    def test_one_ball_can_visit_all_three_goals_in_order_within_frame_budget(self):
        rounds = self.info["rounds"]
        self.assertEqual(len({tuple(r["ball"]) for r in rounds}),1)
        self.assertEqual(len({tuple(r["goal"]) for r in rounds}),3)
        player,ball = tuple(self.info["player_start"]),tuple(rounds[0]["ball"])
        pushes,stage = [],0
        path = self.info["ordered_solution"]
        for letter in path:
            dx,dy = STEPS[letter]
            p = player[0]+dx,player[1]+dy
            self.assertIn(p,self.free)
            if p==ball:
                ball = ball[0]+dx,ball[1]+dy
                self.assertIn(ball,self.free)
                self.assertTrue(4<=ball[0]<=12 and 4<=ball[1]<=10)
                pushes.append(letter)
                if ball==tuple(rounds[stage]["goal"]):
                    stage += 1
            player = p
        self.assertEqual(stage,3)
        self.assertEqual(self.info["time_limit_seconds"],120)
        self.assertLess((len(path)+len(pushes))*16,120*60)

    def test_independent_solver_can_finish_without_relocating_ball_between_goals(self):
        goals = [tuple(r["goal"]) for r in self.info["rounds"]]
        start = tuple(self.info["player_start"]),tuple(self.info["rounds"][0]["ball"]),0
        q,seen = deque([start]),{start}
        solved = False
        while q:
            player,ball,stage = q.popleft()
            if stage==3:
                solved = True
                break
            for dx,dy in STEPS.values():
                p = player[0]+dx,player[1]+dy
                b,k = ball,stage
                if p not in self.free:
                    continue
                if p==b:
                    b = b[0]+dx,b[1]+dy
                    if b not in self.free or not (4<=b[0]<=12 and 4<=b[1]<=10):
                        continue
                    if b==goals[stage]:
                        k += 1
                state = p,b,k
                if state not in seen:
                    seen.add(state)
                    q.append(state)
        self.assertTrue(solved)

    def test_reset_and_exit_remain_reachable_even_when_ball_is_stuck(self):
        for ball in self.free:
            if not (4<=ball[0]<=12 and 4<=ball[1]<=10):
                continue
            reachable = self.walk_region((5,14),ball)
            self.assertIn((8,15),reachable)
            for player in self.free:
                if player!=ball:
                    self.assertIn(player,reachable,(ball,player))

    def test_cafe_door_and_return_do_not_change_existing_warps(self):
        cafe = load("data/maps/SuryaCafe/map.json")
        room = load("data/maps/SuryaTryout/map.json")
        self.assertEqual(cafe["warp_events"][2]["dest_map"],"MAP_SURYA_MEDITATION")
        door = cafe["warp_events"][3]
        self.assertEqual((door["x"],door["y"]),(0,14))
        self.assertEqual(door["dest_map"],room["id"])
        self.assertEqual(room["warp_events"][0]["dest_map"],"MAP_SURYA_CAFE")
        self.assertEqual(room["warp_events"][0]["dest_warp_id"],"3")
        grid = words("data/layouts/SuryaCafe/map.bin")
        attrs = words("data/tilesets/primary/surya_cafe/metatile_attributes.bin")
        self.assertEqual(attrs[grid[14*19]&1023],0x63)
        self.assertFalse(grid[14*19]&0xC00)
        self.assertIn((8,15),self.free)

    def test_native_round_definitions_and_progress_match_generated_puzzles(self):
        header = text("include/surya_tryout_generated.h")
        rows = re.findall(r"\{(\d+), (\d+), (\d+), (\d+)\}",header)
        self.assertEqual([list(map(int,r)) for r in rows],[r["ball"]+r["goal"] for r in self.info["rounds"]])
        source = text("src/surya_tryout.c")
        self.assertIn("GetCollisionAtCoords",source)
        self.assertIn("sGoalIndex++",source)
        self.assertIn("if (round == 2)",source)
        self.assertNotIn("FLAG_SYS_USE_STRENGTH",source)
        script = text("data/maps/SuryaTryout/scripts.inc")
        self.assertIn("Ready to start?",script)
        init = script.split("SuryaTryout_EventScript_FinishLoading:",1)[1].split("SuryaTryout_EventScript_Simi::",1)[0]
        self.assertIn("setvar VAR_TEMP_0, 1",init)
        self.assertIn("specialvar VAR_RESULT, SuryaTryout_FinishLoading",init)
        self.assertIn("player->currentCoords.x == gObjectEvents[id].currentCoords.x",source)

    def test_timeouts_reset_via_normal_player_camera_warp_not_live_teleport(self):
        source = text("src/surya_tryout.c")
        script = text("data/maps/SuryaTryout/scripts.inc")
        self.assertNotIn("TryMoveObjectEventToMapCoords",source)
        self.assertIn("CameraObjectSetFollowedSpriteId(gPlayerAvatar.spriteId)",source)
        self.assertIn("gObjectEvents[i].trackedByCamera = (i == gPlayerAvatar.objectEventId)",source)
        self.assertIn("warp MAP_SURYA_TRYOUT, 8, 10",script)
        self.assertIn("ScriptContext_SetupScript(SuryaTryout_EventScript_Timeout)",source)
        self.assertIn("!ScriptContext_IsEnabled()",source)
        self.assertIn("!ArePlayerFieldControlsLocked()",source)
        after = script.split("SuryaTryout_AfterPush:",1)[1].split("SuryaTryout_EndPush:",1)[0]
        self.assertNotIn("SuryaTryout_Reset",after)
        self.assertNotIn("msgbox",after)

    def test_bench_corners_use_the_same_grass_as_adjacent_turf(self):
        metas = words("data/tilesets/primary/surya_tryout/metatiles.bin")
        with Image.open(ROOT/"data/tilesets/primary/surya_tryout/tiles.png") as sheet:
            def pixel(x,y):
                meta = self.grid[(y//16)*17+x//16]&1023
                tile = metas[meta*8+(y%16//8)*2+x%16//8]&1023
                return sheet.getpixel(((tile%16)*8+x%8,(tile//16)*8+y%8))
            for x,y in ((9,6),(10,6)):
                for dx,dy in ((0,0),(15,0),(0,15),(15,15)):
                    self.assertEqual(pixel(x*16+dx,y*16+dy),pixel(8*16+dx,6*16+dy))

    def test_trial_never_allocates_hud_graphics_and_uses_one_normal_halfway_message(self):
        source = text("src/surya_tryout.c")
        for forbidden in ("AddWindow","CopyWindowToVram","PutWindowTilemap","DrawHud","gStringVar"):
            self.assertNotIn(forbidden,source)
        self.assertIn("#define TRIAL_FRAMES (120 * 60)",source)
        self.assertIn("SuryaTryout_HalfwayDue",source)
        self.assertIn("sHalfwayShown = TRUE",source)
        script = text("data/maps/SuryaTryout/scripts.inc")
        self.assertIn('SuryaTryout_Text_Halfway:\n\t.string "60 seconds left!$"',script)

    def test_room_props_notes_and_recruitment_gate(self):
        room = load("data/maps/SuryaTryout/map.json")
        simi = next(o for o in room["object_events"] if o["local_id"]=="LOCALID_SURYA_TRYOUT_SIMI")
        self.assertEqual(simi["graphics_id"],"OBJ_EVENT_GFX_BEAUTY")
        self.assertEqual(simi["flag"],"FLAG_SURYA_SIMI_RECRUITED")
        for control in room["bg_events"]:
            x,y = control["x"],control["y"]
            self.assertNotIn((x,y),self.free)
            self.assertTrue(any(p in self.free for p in ((x-1,y),(x+1,y),(x,y-1),(x,y+1))))
        script = text("data/maps/SuryaTryout/scripts.inc")
        self.assertIn("Visualize scoring.",script)
        self.assertIn("goto_if_set FLAG_SURYA_TRYOUT_ROUND_3, SuryaTryout_Reward",script)
        self.assertIn("setflag FLAG_SURYA_SIMI_RECRUITED",script)


if __name__=="__main__":
    unittest.main()
