#!/usr/bin/env python3
"""Solve the actual FOLLOW/WAIT study and validate its hidden entrance."""
from collections import deque
from itertools import permutations
from pathlib import Path
import json
import re
import struct
import unittest

ROOT = Path(__file__).resolve().parents[2]
DIRS = ((0,1),(0,-1),(-1,0),(1,0))


def text(path):
    return (ROOT/path).read_text(encoding="utf-8")


def load(path):
    return json.loads(text(path))


def words(path):
    raw = (ROOT/path).read_bytes()
    return struct.unpack(f"<{len(raw)//2}H",raw)


class CalendarTests(unittest.TestCase):
    def setUp(self):
        self.info = load("data/layouts/SuryaCalendar/puzzle.json")
        self.grid = words("data/layouts/SuryaCalendar/map.bin")
        self.w,self.h = self.info["width"],self.info["height"]
        self.free = {(x,y) for y in range(self.h) for x in range(self.w) if not self.grid[y*self.w+x]&0xC00}
        self.gates = self.info["gates"]

    def floor(self,mask,bridge=False):
        floor = self.free | {tuple(g["tile"]) for i,g in enumerate(self.gates) if mask&(1<<i)}
        if mask&2:
            floor.add(tuple(self.info["finale_entry"]))
        if bridge:
            floor.add(tuple(self.info["bridge"]))
        return floor

    def region(self,start,mask,bridge=False,obstacles=()):
        seen,q = {start},deque([start])
        floor = self.floor(mask,bridge)-set(obstacles)
        while q:
            x,y = q.popleft()
            for dx,dy in DIRS:
                p = x+dx,y+dy
                if p in floor and p not in seen:
                    seen.add(p)
                    q.append(p)
        return seen

    def test_three_stages_really_gate_the_calendar(self):
        self.assertNotIn((20,4),self.region((4,14),0))
        self.assertNotIn((20,4),self.region((4,14),1))
        self.assertIn((20,4),self.region((4,14),1,bridge=True))
        self.assertIn((25,13),self.region((4,14),3))
        self.assertNotIn((28,3),self.region((4,14),3))
        self.assertIn((28,3),self.region((4,14),7))
        self.assertIn((4,15),self.region((28,3),7))
        source = text("src/surya_calendar.c")+text("data/scripts/surya_calendar.inc")
        self.assertNotIn("FlagClear(FLAG_SURYA_CALENDAR_GATE",source)
        self.assertNotIn("clearflag FLAG_SURYA_CALENDAR_GATE",source)

    def partner_solution(self,start,mask,goal,bounds=None,crate=None):
        """Tile-synchronized breadcrumb following and adjacent FOLLOW/WAIT."""
        floor = self.floor(mask)-{(2,13)}
        if bounds:
            floor = {p for p in floor if bounds(p)}
        if crate:
            floor.discard(crate)
        queue,seen = deque([(start,"")]),{start}
        while queue:
            (p,n,f),path = queue.popleft()
            if goal(p,n,f):
                return (p,n,f),path
            candidates = []
            for label,(dx,dy) in zip("DULR",DIRS):
                dest = p[0]+dx,p[1]+dy
                if dest in floor and (dest!=n or f):
                    # He steps onto the tile just vacated by the player, never
                    # toward their new position. Reversals swap the two actors.
                    companion = p if f else n
                    candidates.append(((dest,companion,f),path+label))
            if abs(p[0]-n[0])+abs(p[1]-n[1])==1:
                f2 = not f
                candidates.append(((p,n,f2),path+("F" if f2 else "W")))
            for state,newpath in candidates:
                if state not in seen:
                    seen.add(state)
                    queue.append((state,newpath))
        self.fail("No FOLLOW/WAIT solution")

    def test_stage_one_teaches_follow_and_wait(self):
        a,b = map(tuple,self.gates[0]["plates"])
        state,path = self.partner_solution(
            ((4,14),(4,12),False),0,
            lambda p,n,f:not f and (p,n) in ((a,b),(b,a)))
        self.assertIn("F",path)
        self.assertIn("W",path)

    def test_stage_two_can_park_partner_cross_alone_and_reunite(self):
        state,path = self.partner_solution(
            ((9,9),(9,10),False),1,
            lambda p,n,f: not f and n==tuple(self.info["bridge_plate"]) and p==(12,11))
        self.assertIn("F",path)
        self.assertIn("W",path)
        # Without a waiting partner, the lever is inaccessible.
        self.assertNotIn((20,4),self.region(state[0],1,obstacles=[state[1]]))
        self.assertIn((20,4),self.region(state[0],1,bridge=True,obstacles=[state[1]]))
        # The lever's permanent shortcut allows the player to retrieve Nihaal,
        # even after the temporary bridge retracts.
        self.assertIn((12,11),self.region((20,4),3,obstacles=[state[1]]))
        state,path = self.partner_solution(
            ((12,11),state[1],False),3,
            lambda p,n,f: p==(25,13) and n[0]>=24 and f)
        self.assertIn("F",path)

    def test_stage_three_crate_detour_and_three_way_finish(self):
        crate = tuple(self.info["crate_start"])
        plates = list(map(tuple,self.info["final_plates"]))
        self.assertEqual(set(plates),{(26,6),(30,9),(26,13)})
        for crate_plate,nihaal_plate,player_plate in permutations(plates):
            with self.subTest(crate=crate_plate,nihaal=nihaal_plate,player=player_plate):
                state,path = self.partner_solution(
                    ((25,13),(25,14),False),3,
                    lambda p,n,f:not f and n==nihaal_plate,
                    bounds=lambda p:p[0]>=24,crate=crate)
                self.assertIn("F",path)
                self.assertIn("W",path)
                floor = {p for p in self.floor(3) if p[0]>=24}- {state[1]}
                start = state[0],crate
                queue = deque([(start,"")])
                seen = {start}
                solution = None
                while queue:
                    (p,c),path = queue.popleft()
                    if c==crate_plate and p==player_plate:
                        solution = path
                        break
                    for label,(dx,dy) in zip("DULR",DIRS):
                        dest = p[0]+dx,p[1]+dy
                        if dest not in floor:
                            continue
                        c2,step = c,label.lower()
                        if dest==c:
                            c2 = c[0]+dx,c[1]+dy
                            if c2 not in floor or not (24<=c2[0]<=31 and 5<=c2[1]<=14):
                                continue
                            step = label # Uppercase denotes an A-button push.
                        nxt = dest,c2
                        if nxt not in seen:
                            seen.add(nxt)
                            queue.append((nxt,path+step))
                self.assertIsNotNone(solution)
                pushes = "".join(c for c in solution if c.isupper())
                self.assertGreaterEqual(len(pushes),1)
                if crate_plate==(26,6):
                    self.assertGreaterEqual(len(pushes),9)
                    self.assertGreaterEqual(sum(a!=b for a,b in zip(pushes,pushes[1:])),3)

    def test_resets_and_checkpoints_are_accessible_without_erasing_progress(self):
        info = self.info
        # A reset panel is reachable on each bank and in the crate chamber.
        for start,panel,mask in (((4,14),(2,14),0),((11,11),(9,14),1),
                                 ((20,4),(9,14),3),((25,13),(30,14),3)):
            reachable = self.region(start,mask)
            self.assertTrue(any((panel[0]+dx,panel[1]+dy) in reachable for dx,dy in DIRS))
        self.assertNotIn(tuple(info["crate_start"]),((25,13),(25,14)))
        source = text("data/scripts/surya_calendar.inc")
        self.assertIn("special SuryaSecret_PrepareReset",source)
        self.assertIn("warp MAP_SURYA_CALENDAR, 25, 13",source)
        self.assertIn("warp MAP_SURYA_CALENDAR, 4, 14",source)
        self.assertIn("special SuryaSecret_SaveCrate",source)
        native = text("src/surya_calendar.c")
        self.assertIn("OnBridge(player) || OnBridge(npc)",native)
        self.assertIn("FlagGet(FLAG_SURYA_CALENDAR_OBTAINED)",native)
        self.assertIn("gSaveBlock1Ptr->objectEventTemplates[2] = gMapHeader.events->objectEvents[2]",native)
        self.assertIn("SuryaSecret_RecoverOldSave",source)
        objects = text("src/event_object_movement.c")
        self.assertIn("IsSuryaStudyPuzzleObject(template->localId)",objects)
        self.assertIn("IsSuryaStudyPuzzleObject(objectEvent->localId)",objects)
        room = load("data/maps/SuryaCalendar/map.json")
        self.assertEqual([o["local_id"] for o in room["object_events"]][:2],
                         ["LOCALID_SURYA_SECRET_NIHAAL","LOCALID_SURYA_SECRET_STEPH"])

    def test_bookshelf_reveal_opens_real_door_and_returns_to_cafe(self):
        cafe = load("data/maps/SuryaCafe/map.json")
        room = load("data/maps/SuryaCalendar/map.json")
        door = cafe["warp_events"][4]
        self.assertEqual((door["x"],door["y"]),(2,4))
        self.assertEqual(door["dest_map"],room["id"])
        self.assertEqual(room["warp_events"][0]["dest_map"],"MAP_SURYA_CAFE")
        self.assertEqual(room["warp_events"][0]["dest_warp_id"],"4")
        constants = [int(n) for n in re.findall(r", (\d+)",text("data/layouts/SuryaCafe/bookshelf-door.inc"))]
        self.assertEqual(len(constants),8)
        attrs = words("data/tilesets/primary/surya_cafe/metatile_attributes.bin")
        self.assertEqual(attrs[constants[-1]],0x64)
        self.assertTrue(words("data/layouts/SuryaCafe/map.bin")[4*19+2]&0xC00)
        script = text("data/scripts/surya_calendar.inc")
        self.assertIn("setmetatile 2, 4, SURYA_BOOKSHELF_OPEN_7, 0",script)
        self.assertIn("call_if_set FLAG_SURYA_BOOKSHELF_OPEN",script)
        self.assertIn("fadescreen FADE_TO_BLACK",script)
        self.assertIn("Woah, a secret room opened!",script)

    def test_partner_is_room_local_and_does_not_change_saveblock_or_global_followers(self):
        source = text("src/surya_calendar.c")
        self.assertIn("if (!InStudy())",source)
        self.assertIn("sFollowing = FALSE",source)
        self.assertIn("if (!sFollowing)",source)
        self.assertIn("GetCollisionAtCoords",source)
        self.assertIn("MapGridGetCollisionAt",source)
        self.assertNotIn("gSaveBlock3Ptr",source)
        self.assertIn("FNPC_ENABLE_NPC_FOLLOWERS",text("include/config/follower_npc.h"))
        self.assertNotIn("gSaveBlock3Ptr",source)  # merged main enables followers globally; Surya partner stays room-local
        menu = text("src/data/script_menu.h")
        self.assertIn('COMPOUND_STRING("FOLLOW")',menu)
        self.assertIn('COMPOUND_STRING("WAIT")',menu)

    def test_script_labels_never_shadow_native_special_functions(self):
        specials = set(re.findall(r"^\s*def_special\s+(\w+)",text("data/specials.inc"),re.M))
        labels = set(re.findall(r"^(\w+):",text("data/scripts/surya_calendar.inc"),re.M))
        self.assertFalse(labels & specials, f"Script labels shadow native functions: {labels & specials}")
        script = text("data/scripts/surya_calendar.inc")
        for command in ("Follow","Wait"):
            self.assertIn(f"SuryaSecret_{command}Command:\n\tspecial SuryaSecret_{command}",script)

    def test_resume_defers_sprite_setup_until_the_live_field_frame(self):
        script = text("data/scripts/surya_calendar.inc")
        resume = script.split("SuryaSecret_OnResume:",1)[1].split("\n\tend",1)[0]
        self.assertIn("setvar VAR_TEMP_0, 0",resume)
        self.assertNotIn("specialvar",resume)
        self.assertNotIn("special SuryaSecret_Start",resume)
        start = script.split("SuryaSecret_StartPartner:",1)[1].split("\n\tend",1)[0]
        self.assertIn("setvar VAR_TEMP_0, 1",start)
        self.assertIn("specialvar VAR_RESULT, SuryaSecret_Start",start)
        self.assertIn("MAP_SCRIPT_ON_RETURN_TO_FIELD, SuryaSecret_OnResume",
                      text("data/maps/SuryaCalendar/scripts.inc"))
        native = text("src/surya_calendar.c")
        setup = native.split("u16 SuryaSecret_Start(void)",1)[1].split("void SuryaSecret_Follow",1)[0]
        self.assertLess(setup.index("gMain.callback2 != CB2_Overworld"),setup.index("TrySpawnObjectEvent"))
        self.assertIn("!gSprites[player->spriteId].inUse",setup)

    def test_follower_records_turns_while_running_and_only_yields_in_follow_mode(self):
        native = text("src/surya_calendar.c")
        task = native.split("static void Task_StudyPartner(u8 taskId)\n{",1)[1]
        self.assertLess(task.index("SuryaSecret_TrailRecord"),task.index("ObjectEventIsHeldMovementActive"))
        self.assertIn("SuryaSecret_TrailTarget",task)
        self.assertNotIn("sTargetX = player->currentCoords.x",task)
        self.assertNotIn("sTargetY = player->currentCoords.y",task)
        self.assertIn("if (!sFollowing && gPlayerAvatar.tileTransitionState",task)
        self.assertIn("ObjectEventSetHeldMovement(npc, GetWalkNormalMovementAction(dir))",task)
        self.assertNotIn("GetWalkFastMovementAction",task)
        self.assertNotIn("GetWalkFasterMovementAction",task)
        self.assertNotIn("TryMoveObjectEventToMapCoords",task)
        self.assertNotIn("ObjectEventForceSetHeldMovement",task)
        collision = native.split("bool32 SuryaSecret_FollowerCollisionExempt",1)[1].split("u16 SuryaSecret_GateNotice",1)[0]
        self.assertIn("if (!sFollowing || !InStudy()",collision)
        self.assertIn("moving->isPlayer",collision)
        self.assertIn("other->isPlayer",collision)
        self.assertIn("return x != other->currentCoords.x || y != other->currentCoords.y",collision)
        self.assertIn("!SuryaSecret_FollowerCollisionExempt(objectEvent, curObject, x, y)",
                      text("src/event_object_movement.c"))

    def test_art_refresh_keeps_every_original_puzzle_collision_cell(self):
        floor = {(x,y) for y in range(2,15) for x in range(1,32)}
        blocked = {(x,y) for x in (8,23) for y in range(1,16)}
        blocked |= {(x,4) for x in range(24,32)}
        blocked |= {(x,2) for x in (1,2,3,4,5)}
        blocked |= {(3,5),(4,5),(25,10),(26,9),(28,9),(28,10),(28,11)}
        blocked |= {(x,8) for x in range(9,23)}
        blocked |= {(28,2),(3,3),(2,14),(9,14),(30,14),(20,3)}
        self.assertEqual(self.free,(floor-blocked)|{(4,15)})

    def test_study_reuses_supplied_art_with_safe_palettes_and_distinct_controls(self):
        from PIL import Image
        info = self.info
        self.assertIn("cafe_assets",info["art_source"])
        self.assertLessEqual(info["tile_count"],1024)
        self.assertLessEqual(info["metatile_count"],512)
        self.assertLessEqual(info["palette_banks"],13)
        refs = words("data/tilesets/primary/surya_calendar/metatiles.bin")
        palettes = []
        for bank in range(info["palette_banks"]):
            lines = text(f"data/tilesets/primary/surya_calendar/{bank:02}.pal").splitlines()
            palettes.append([tuple(map(int,line.split())) for line in lines[3:19]])
        sheet = Image.new("P",(128,512))
        for kind,y in (("primary",0),("secondary",256)):
            with Image.open(ROOT/f"data/tilesets/{kind}/surya_calendar/tiles.png") as image:
                sheet.paste(image,(0,y))
        def pixel(meta,x,y):
            ref = refs[meta*8+(y//8)*2+x//8]
            tile = ref&0x3FF
            index = sheet.getpixel(((tile%16)*8+x%8,(tile//16)*8+y%8))
            return palettes[ref>>12][index]
        def at(x,y,dx,dy):
            return pixel(self.grid[y*self.w+x]&0x3FF,dx,dy)
        for x in range(16):
            for y in range(16):
                self.assertEqual(pixel(0,x,y),(0,0,0))
        red,blue,gold = at(4,11,9,5),at(11,11,9,5),at(30,9,9,5)
        self.assertGreater(red[0]-red[2],50)
        self.assertGreater(blue[2]-blue[0],40)
        self.assertGreater(gold[0]-gold[2],70)
        controls = [(4,11),(11,11),(30,9),(2,14),(20,3),(28,2),(3,3)]
        self.assertEqual(len({self.grid[y*self.w+x]&0x3FF for x,y in controls}),len(controls))
        for x,y in self.info["final_plates"]:
            for dy in range(3,11):
                for dx in range(3,13):
                    self.assertEqual(at(x,y,dx,dy),at(30,9,dx,dy))
        # Open crossings look like bridges; the eastern door opens onto floor.
        self.assertNotEqual(info["gates"][1]["open_metatile"],info["entry_open_metatile"])
        self.assertNotEqual(info["gates"][1]["open_metatile"],info["gates"][0]["open_metatile"])
        room = load("data/maps/SuryaCalendar/map.json")
        hints = {(e["x"],e["y"]) for e in room["bg_events"] if "PlateInfo" in e["script"]}
        self.assertEqual(hints,{(4,11),(6,9),(11,11),(26,6),(30,9),(26,13)})

    def test_revealed_bookshelf_is_a_dark_passage_without_a_mat(self):
        constants = [int(n) for n in re.findall(r", (\d+)",text("data/layouts/SuryaCafe/bookshelf-door.inc"))]
        metas = words("data/tilesets/primary/surya_cafe/metatiles.bin")
        from PIL import Image
        with Image.open(ROOT/"data/tilesets/primary/surya_cafe/tiles.png") as image:
            # The centre of the walkable doorway must remain uniformly dark,
            # rather than acquiring the old yellow welcome mat.
            palette = []
            for bank in range(8):
                lines = text(f"data/tilesets/primary/surya_cafe/{bank:02}.pal").splitlines()
                palette.append([tuple(map(int,line.split())) for line in lines[3:19]])
            with Image.open(ROOT/"data/tilesets/secondary/surya_cafe/tiles.png") as secondary:
                sheet = Image.new("P",(128,512))
                sheet.paste(image,(0,0))
                sheet.paste(secondary,(0,256))
            colors = []
            for y in range(2,14):
                for x in range(2,12):
                    ref = metas[constants[-1]*8+(y//8)*2+x//8]
                    tile = ref & 0x3FF
                    color = sheet.getpixel(((tile%16)*8+x%8,(tile//16)*8+y%8))
                    colors.append(palette[ref>>12][color])
            self.assertEqual(len(set(colors)),1)
            self.assertLess(max(colors[0]),80)

    def test_calendar_and_steph_rewards_are_gated_and_retryable(self):
        script = text("data/scripts/surya_calendar.inc")
        self.assertIn("goto_if_unset FLAG_SURYA_CALENDAR_GATE_3, SuryaSecret_CalendarLocked",script)
        self.assertIn("giveitem ITEM_SURYA_SHARED_CALENDAR",script)
        self.assertIn("goto_if_eq VAR_RESULT, FALSE, SuryaSecret_BagFull",script)
        self.assertIn("goto_if_unset FLAG_SURYA_CALENDAR_OBTAINED, SuryaSecret_NeedEvidence",script)
        self.assertIn("Strategic solitude.",script)
        self.assertIn("about my husband, SURYA.",script)
        self.assertIn("to believe he's cheating on me.",script)
        self.assertIn("I want to prove those rumors wrong.",script)
        self.assertIn("rumors SURYA's been spreading.",script)
        self.assertIn("I snuck in here to find evidence",script)
        room = load("data/maps/SuryaCalendar/map.json")
        steph = next(o for o in room["object_events"] if o["local_id"]=="LOCALID_SURYA_SECRET_STEPH")
        self.assertEqual(steph["graphics_id"],"OBJ_EVENT_GFX_BEAUTY")
        self.assertEqual(steph["flag"],"FLAG_SURYA_STEPH_RECRUITED")
        self.assertIn("ITEM_SURYA_SHARED_CALENDAR = 883",text("include/constants/items.h"))


if __name__=="__main__":
    unittest.main()
