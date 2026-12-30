"""Repeatable home Mega preview trainer and save-safe ID checks."""
from collections import deque
import json
from pathlib import Path
import struct
import unittest

ROOT=Path(__file__).resolve().parents[2]


def text(path):
    return (ROOT/path).read_text(encoding="utf-8")


class ElectivireTesterTests(unittest.TestCase):
    def test_appended_actor_does_not_renumber_existing_people_or_warps(self):
        room=json.loads(text("data/maps/LittlerootTown_BrendansHouse_1F/map.json"))
        self.assertEqual(len(room["object_events"]),9)
        self.assertEqual(room["object_events"][0]["local_id"],"LOCALID_PLAYERS_HOUSE_1F_MOM")
        self.assertEqual(room["object_events"][7]["script"],"Demo_EventScript_Surya")
        actor=room["object_events"][8]
        self.assertEqual(actor["local_id"],"LOCALID_HOME_ELECTIVIRE_TESTER")
        self.assertEqual((actor["x"],actor["y"]),(7,6))
        self.assertEqual(actor["flag"],"0")
        self.assertEqual(actor["trainer_type"],"TRAINER_TYPE_NONE")
        self.assertEqual(len(room["warp_events"]),3)

    def test_tester_has_one_lv100_electivire_and_will_not_attack_the_player(self):
        party=text("src/data/trainers.party").split("=== TRAINER_ELECTIVIRE_TESTER ===",1)[1].split("=== TRAINER_SUPRA_SRI3 ===",1)[0]
        self.assertIn("Electivire @ Electivirite",party)
        self.assertIn("Level: 100",party)
        self.assertIn("AI: Basic Trainer",party)
        self.assertIn("- Celebrate",party)
        self.assertEqual(sum(s.startswith("- ") for s in party.splitlines()),1)
        self.assertNotIn("Groudon",party)
        ids=text("include/constants/opponents.h")
        self.assertRegex(ids,r"#define TRAINER_ELECTIVIRE_TESTER\s+876\b")
        self.assertRegex(ids,r"#define TRAINERS_COUNT_EMERALD\s+887\b")
        self.assertRegex(ids,r"#define MAX_TRAINERS_COUNT_EMERALD\s+887\b")

    def test_repeatable_battle_binds_real_object_and_has_no_progression_rewards(self):
        script=text("data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc")
        section=script.split("ElectivireTester_EventScript_Battle::",1)[1].split("LateNight_EventScript_SecretFridge::",1)[0]
        self.assertIn("CountPartyAliveNonEggMons",section)
        self.assertIn("MSGBOX_YESNO",section)
        self.assertIn("goto_if_eq VAR_RESULT, NO, ElectivireTester_Done",section)
        battle=next(s.strip() for s in section.splitlines() if s.strip().startswith("trainerbattle "))
        self.assertTrue(battle.startswith("trainerbattle LOCALID_HOME_ELECTIVIRE_TESTER, TRAINER_ELECTIVIRE_TESTER,"))
        self.assertTrue(battle.endswith(", TRUE"))
        for unwanted in ("FLAG_BADGE","FLAG_SURYA","FLAG_TEERTH","giveitem","givemon","removeobject"):
            self.assertNotIn(unwanted,section)

    def test_new_actor_can_be_approached_from_the_front_door(self):
        layouts=json.loads(text("data/layouts/layouts.json"))["layouts"]
        layout=next(l for l in layouts if l["id"]=="LAYOUT_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F")
        w,h=layout["width"],layout["height"]
        raw=(ROOT/layout["blockdata_filepath"]).read_bytes()
        grid=struct.unpack(f"<{w*h}H",raw)
        room=json.loads(text("data/maps/LittlerootTown_BrendansHouse_1F/map.json"))
        occupied={(o["x"],o["y"]) for o in room["object_events"]}
        seen={(9,8)}
        queue=deque(seen)
        while queue:
            x,y=queue.popleft()
            for p in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
                if (0<=p[0]<w and 0<=p[1]<h and p not in occupied
                    and not grid[p[1]*w+p[0]]&0xC00 and p not in seen):
                    seen.add(p)
                    queue.append(p)
        self.assertIn((8,6),seen)
        self.assertFalse(grid[6*w+7]&0xC00)

    def test_legacy_template_migration_is_deferred_and_changes_only_appended_slot(self):
        script=text("data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc")
        self.assertIn("MAP_SCRIPT_ON_RESUME, ElectivireTester_OnResume",script)
        resume=script.split("ElectivireTester_OnResume:",1)[1].split("\n\tend",1)[0]
        self.assertNotIn("special",resume)
        frame=script.split("ElectivireTester_FirstFrame:",1)[1].split("\n\tend",1)[0]
        self.assertIn("setvar VAR_TEMP_2, 1",frame)
        self.assertIn("special ElectivireTester_EnsureObject",frame)
        native=text("src/electivire_tester.c")
        self.assertIn("objectEventTemplates[slot] = *template",native)
        self.assertIn("slot = 8;",native)
        self.assertIn("localId = LOCALID_HOME_ELECTIVIRE_TESTER",native)
        self.assertIn("template->localId != localId",native)
        self.assertNotIn("LoadObjEventTemplatesFromHeader",native)
        self.assertNotIn("CpuFill",native)

    def test_bedroom_copy_is_beside_scientists_and_accessible_from_stairs(self):
        room=json.loads(text("data/maps/LittlerootTown_BrendansHouse_2F/map.json"))
        self.assertEqual(len(room["object_events"]),19)
        tester=room["object_events"][18]
        self.assertEqual(tester["local_id"],"LOCALID_BEDROOM_ELECTIVIRE_TESTER")
        self.assertEqual((tester["x"],tester["y"]),(6,3))
        self.assertEqual(tester["script"],"ElectivireTester_EventScript_Bedroom")
        self.assertEqual(tester["flag"],"0")
        # Both scientists stay; the tech trainers are gone from this bedroom.
        self.assertEqual(room["object_events"][15]["script"],"LateNight_EventScript_MauvilleScientist")
        self.assertEqual(room["object_events"][17]["script"],"GymTester_EventScript_Tester")
        scripts=[o["script"] for o in room["object_events"]]
        self.assertNotIn("TechTrainers_EventScript_Male",scripts)
        self.assertNotIn("TechTrainers_EventScript_Female",scripts)
        graphics=[o["graphics_id"] for o in room["object_events"]]
        self.assertEqual(graphics.count("OBJ_EVENT_GFX_SCIENTIST_1"),2)
        self.assertNotIn((7,3),{(o["x"],o["y"]) for o in room["object_events"]})
        layout=next(l for l in json.loads(text("data/layouts/layouts.json"))["layouts"]
                    if l["id"]==room["layout"])
        raw=(ROOT/layout["blockdata_filepath"]).read_bytes()
        grid=struct.unpack(f"<{len(raw)//2}H",raw)
        self.assertFalse(grid[3*layout["width"]+7]&0xC00)
        self.assertFalse(grid[3*layout["width"]+6]&0xC00)

    def test_bedroom_battle_and_migration_bind_the_bedroom_id(self):
        script=text("data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc")
        bedroom=script.split("ElectivireTester_EventScript_Bedroom::",1)[1].split("ElectivireTester_AfterBattle:",1)[0]
        self.assertIn("trainerbattle LOCALID_BEDROOM_ELECTIVIRE_TESTER, TRAINER_ELECTIVIRE_TESTER,",bedroom)
        ground=script.split("ElectivireTester_EventScript_Battle::",1)[1].split("ElectivireTester_EventScript_Bedroom::",1)[0]
        self.assertIn("goto ElectivireTester_AfterBattle",ground)
        upstairs=text("data/maps/LittlerootTown_BrendansHouse_2F/scripts.inc")
        self.assertIn("MAP_SCRIPT_ON_RESUME, ElectivireTester_BedroomResume",upstairs)
        self.assertIn("map_script_2 VAR_TEMP_2, 0, ElectivireTester_BedroomFrame",upstairs)
        self.assertIn("special ElectivireTester_EnsureObject",upstairs)
        native=text("src/electivire_tester.c")
        self.assertIn("slot = 18;",native)
        self.assertIn("localId = LOCALID_BEDROOM_ELECTIVIRE_TESTER",native)


if __name__=="__main__":
    unittest.main()
