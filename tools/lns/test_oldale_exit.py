#!/usr/bin/env python3
"""Check that Oldale's retired footprints event cannot block Route 102."""
from collections import deque
from pathlib import Path
import json
import struct
import unittest

ROOT = Path(__file__).resolve().parents[2]


class OldaleExitTests(unittest.TestCase):
    def setUp(self):
        self.room = json.loads((ROOT/"data/maps/OldaleTown/map.json").read_text(encoding="utf-8"))
        self.script = (ROOT/"data/maps/OldaleTown/scripts.inc").read_text(encoding="utf-8")

    def test_footprints_man_is_hidden_without_renumbering_the_other_objects(self):
        events = self.room["object_events"]
        self.assertEqual([e["script"] for e in events[:4]],[
            "OldaleTown_EventScript_Girl","OldaleTown_EventScript_MartEmployee",
            "OldaleTown_EventScript_FootprintsMan","OldaleTown_EventScript_Rival"])
        self.assertEqual(events[2]["local_id"],"LOCALID_FOOTPRINTS_MAN")
        self.assertEqual(events[2]["flag"],"FLAG_HIDE_OLDALE_FOOTPRINTS_MAN")
        self.assertEqual(events[3]["local_id"],"LOCALID_OLDALE_RIVAL")
        self.assertEqual(len(self.room["warp_events"]),4)
        self.assertEqual(self.room["warp_events"][1]["dest_map"],"MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F")

    def test_no_western_pushback_or_unrelated_adventure_skip(self):
        self.assertFalse(any(e["script"]=="OldaleTown_EventScript_BlockedPath" for e in self.room["coord_events"]))
        block = self.script.split("OldaleTown_EventScript_BlockedPath::",1)[1].split("OldaleTown_EventScript_NotBlockingPath::",1)[0]
        self.assertNotIn("applymovement",block)
        self.assertNotIn("msgbox",block)
        setup = self.script.split("OldaleTown_OnTransition:",1)[1].split("OldaleTown_EventScript_MoveMartEmployee::",1)[0]
        self.assertIn("call OldaleTown_EventScript_OpenWestExit",setup)
        self.assertNotIn("call_if_unset FLAG_ADVENTURE_STARTED",setup)
        self.assertNotIn("setflag FLAG_ADVENTURE_STARTED",self.script)
        self.assertEqual(len(self.room["coord_events"]),3)
        self.assertTrue(all(e["var"]=="VAR_OLDALE_RIVAL_STATE" for e in self.room["coord_events"]))

    def test_west_exit_has_a_walkable_route_from_the_southern_entrance(self):
        layouts = json.loads((ROOT/"data/layouts/layouts.json").read_text(encoding="utf-8"))["layouts"]
        layout = next(l for l in layouts if l["id"]==self.room["layout"])
        w,h = layout["width"],layout["height"]
        raw = (ROOT/layout["blockdata_filepath"]).read_bytes()
        blocks = struct.unpack(f"<{len(raw)//2}H",raw)
        occupied = {(e["x"],e["y"]) for e in self.room["object_events"]
                    if e.get("local_id")!="LOCALID_FOOTPRINTS_MAN"}
        floor = {(x,y) for y in range(h) for x in range(w)
                 if not blocks[y*w+x]&0xC00 and (x,y) not in occupied}
        start = (10,h-1)
        self.assertIn(start,floor)
        seen,queue = {start},deque([start])
        while queue:
            x,y = queue.popleft()
            for p in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
                if p in floor and p not in seen:
                    seen.add(p)
                    queue.append(p)
        self.assertIn((0,10),seen)
        self.assertTrue(any(c["direction"]=="left" and c["map"]=="MAP_ROUTE102"
                            for c in self.room["connections"]))

    def test_old_save_cleanup_waits_for_rebuilt_sprites_and_updates_only_the_retired_npc(self):
        self.assertIn("MAP_SCRIPT_ON_RETURN_TO_FIELD, OldaleTown_OnReturnToField",self.script)
        resume = self.script.split("OldaleTown_OnResume:",1)[1].split("\n\tend",1)[0]
        self.assertNotIn("special",resume)
        cleanup = self.script.split("OldaleTown_OnReturnToField:",1)[1].split("\n\tend",1)[0]
        self.assertIn("special OldaleTown_ClearRoadblock",cleanup)
        native = (ROOT/"src/field_specials.c").read_text(encoding="utf-8")
        body = native.split("void OldaleTown_ClearRoadblock(void)",1)[1].split("void Special_ShowDiploma",1)[0]
        self.assertIn("MAP_NUM(MAP_OLDALE_TOWN)",body)
        self.assertIn("objectEventTemplates[i].localId == LOCALID_FOOTPRINTS_MAN",body)
        self.assertIn("objectEventTemplates[i].flagId = FLAG_HIDE_OLDALE_FOOTPRINTS_MAN",body)
        self.assertIn("RemoveObjectEventByLocalIdAndMap(LOCALID_FOOTPRINTS_MAN",body)
        self.assertNotIn("LoadObjEventTemplatesFromHeader",body)
        self.assertNotIn("FLAG_ADVENTURE_STARTED",body)


if __name__=="__main__":
    unittest.main()
