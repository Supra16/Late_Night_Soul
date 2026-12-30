"""Petalburg car introduction, retired tutorial and non-skipping teleport."""
from pathlib import Path
import json
import struct
import unittest

ROOT=Path(__file__).resolve().parents[2]


def text(path):
    return (ROOT/path).read_text(encoding="utf-8")


class PetalburgIntroTests(unittest.TestCase):
    def test_car_is_appended_and_reuses_the_existing_red_driving_sprite(self):
        room=json.loads(text("data/maps/PetalburgCity/map.json"))
        self.assertEqual(len(room["object_events"]),10)
        car=room["object_events"][9]
        self.assertEqual(car["local_id"],"LOCALID_PETALBURG_TEERTH_CAR")
        self.assertEqual(car["graphics_id"],"OBJ_EVENT_GFX_TEERTH_DRIVING_RED")
        self.assertEqual((car["x"],car["y"]),(13,9))
        self.assertEqual(car["flag"],"0")
        parking=json.loads(text("data/maps/TeerthParking/map.json"))
        self.assertTrue(any(o["graphics_id"]==car["graphics_id"] for o in parking["object_events"]))
        self.assertEqual(room["warp_events"][2]["dest_map"],"MAP_TEERTH_PARKING")

    def test_car_blocks_left_gate_and_right_barrier_blocks_gym_entry(self):
        room=json.loads(text("data/maps/PetalburgCity/map.json"))
        raw=(ROOT/"data/layouts/PetalburgCity/map.bin").read_bytes()
        blocks=struct.unpack(f"<{len(raw)//2}H",raw)
        triggers=[e for e in room["coord_events"] if "TeerthCarApproach" in e["script"]]
        self.assertEqual(len(triggers),13)
        self.assertEqual(len({(e["x"],e["y"]) for e in room["coord_events"]}),17)
        for event in triggers:
            self.assertEqual(blocks[event["y"]*30+event["x"]]&0xC00,0)
            self.assertEqual(event["var"],"VAR_TEMP_1")
        for x in (13,14,16,17):
            for y in (7,8,9):
                self.assertEqual(blocks[y*30+x]&0xC00,0x400)
        interactions=[e for e in room["bg_events"]
                      if e.get("script")=="PetalburgCity_EventScript_TeerthCar"]
        self.assertEqual({(e["x"],e["y"]) for e in interactions},
                         {(x,y) for x in (13,14) for y in (7,8,9)})
        self.assertFalse(any(e["script"]=="PetalburgCity_EventScript_ParkingArch"
                             for e in room["coord_events"]))
        self.assertEqual(blocks[9*30+16]&0x3FF,0x2C0)
        self.assertEqual(blocks[9*30+17]&0x3FF,0x2C1)
        self.assertEqual(blocks[8*30+15]&0xC00,0x400)
        for x in (16,17):
            for y in (10,11,12):
                self.assertEqual(blocks[y*30+x]&0xC00,0)
        self.assertEqual(blocks[10*30+14]&0xC00,0)

    def test_player_walks_up_before_dialogue_and_aborts_safely_if_blocked(self):
        script=text("data/maps/PetalburgCity/scripts.inc")
        approach=script.split("PetalburgCity_EventScript_TeerthCarApproach::",1)[1].split(
            "PetalburgCity_EventScript_CarPathBlocked:",1)[0]
        self.assertIn("lockall",approach)
        self.assertIn("PetalburgIntro_StartApproach",approach)
        self.assertIn("goto_if_eq VAR_RESULT, FALSE",approach)
        self.assertLess(approach.index("waitmovement LOCALID_PLAYER"),
                        approach.index("goto PetalburgCity_EventScript_TeerthCarGreeting"))
        self.assertNotIn("msgbox",approach)
        native=text("src/petalburg_intro.c")
        self.assertIn("MapGridGetCollisionAt",native)
        self.assertIn("other->active",native)
        self.assertIn("ScriptMovement_StartObjectMovementScript",native)

    def test_right_barrier_stays_within_native_tile_budget_without_replacing_used_tiles(self):
        from PIL import Image
        folder=ROOT/"data/tilesets/secondary/petalburg"
        sheet=Image.open(folder/"tiles.png")
        self.assertEqual(sheet.size,(128,256))
        self.assertLessEqual(max(sheet.getdata()),15)
        raw=(folder/"metatiles.bin").read_bytes()
        self.assertEqual(len(raw),194*16)
        previous=struct.unpack("<1536H",raw[:192*16])
        reserved=set(range(832,840))
        self.assertFalse({entry&1023 for entry in previous}&reserved)
        new=struct.unpack("<16H",raw[192*16:])
        overlays=list(new[4:8])+list(new[12:16])
        self.assertEqual({entry&1023 for entry in overlays},reserved)
        self.assertTrue(all(entry>>12==1 for entry in overlays))

    def test_greeting_is_manual_once_and_girlfriend_interrupts_before_busy_reply(self):
        script=text("data/maps/PetalburgCity/scripts.inc")
        greeting=script.split("PetalburgCity_EventScript_TeerthCarGreeting::",1)[1].split(
            "PetalburgCity_EventScript_TeerthCarDone:",1)[0]
        self.assertIn("goto_if_set FLAG_TEERTH_PETALBURG_INTRO_DONE",greeting)
        self.assertLess(greeting.index("PetalburgCity_Text_TeerthHi"),
                        greeting.index("PetalburgCity_Text_GirlfriendInterruption"))
        self.assertLess(greeting.index("PetalburgCity_Text_GirlfriendInterruption"),
                        greeting.index("PetalburgCity_Text_TeerthComeBack"))
        self.assertEqual(greeting.count("MSGBOX_DEFAULT"),3)
        self.assertIn("PetalburgCity_EventScript_TeerthCarBusy",script)
        self.assertIn("Come back later, okay?",script)
        self.assertNotIn("trainerbattle",greeting)

    def test_tutorial_and_norman_introduction_are_not_map_entry_points(self):
        script=text("data/maps/PetalburgCity/scripts.inc")
        frame=script.split("PetalburgCity_OnFrame:",1)[1].split(".2byte 0",1)[0]
        self.assertNotIn("Wally",frame)
        self.assertNotIn("StartWallyTutorialBattle",script)
        self.assertNotIn("SavePlayerParty",script)
        self.assertNotIn("LoadWallyZigzagoon",script)
        gym=text("data/maps/PetalburgCity_Gym/scripts.inc")
        entries=gym.split(".byte 0",1)[0]
        self.assertNotIn("Gym_OnFrame",entries)
        self.assertNotIn("Gym_OnWarp",entries)
        self.assertIn("Gym_RetiredOnFrame",entries)
        self.assertIn("warp MAP_PETALBURG_CITY, 14, 10",gym)
        resume=script.split("PetalburgCity_OnResume:",1)[1].split("\n\tend",1)[0]
        self.assertNotIn("EnsureCar",resume)

    def test_entrance_teleport_is_on_the_route_side_and_does_not_skip_quests(self):
        script=text("data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc")
        self.assertIn("goto_if_eq VAR_RESULT, 3, LateNight_EventScript_TeleportPetalburgEntrance",script)
        destination=script.split("LateNight_EventScript_TeleportPetalburgEntrance:",1)[1].split("\n\tend",1)[0]
        self.assertIn("warp MAP_ROUTE102, 0, 8",destination)
        self.assertNotIn("setflag",destination)
        self.assertNotIn("setvar",destination)
        route=json.loads(text("data/maps/Route102/map.json"))
        connection=next(c for c in route["connections"] if c["map"]=="MAP_PETALBURG_CITY")
        self.assertEqual(connection["direction"],"left")
        self.assertEqual(connection["offset"],-10)
        raw=(ROOT/"data/layouts/Route102/map.bin").read_bytes()
        blocks=struct.unpack(f"<{len(raw)//2}H",raw)
        layouts=json.loads(text("data/layouts/layouts.json"))["layouts"]
        width=next(l["width"] for l in layouts if l["id"]=="LAYOUT_ROUTE102")
        self.assertEqual(blocks[8*width]&0xC00,0)
        menu=text("src/data/script_menu.h").split("sMultichoiceList_LateNightTeleport[] =",1)[1].split("};",1)[0]
        self.assertLess(menu.index("NIHAAL STORY SCENE"),menu.index("PETALBURG ENTRANCE"))
        self.assertLess(menu.index("PETALBURG ENTRANCE"),menu.index("gText_Cancel2"))

    def test_migration_is_scoped_and_does_not_spawn_during_prepare(self):
        native=text("src/petalburg_intro.c")
        prepare=native.split("void PetalburgIntro_PrepareMap(void)",1)[1].split(
            "bool32 PetalburgIntro_RefreshCarTemplate",1)[0]
        self.assertNotIn("TrySpawn",prepare)
        self.assertNotIn("RemoveObjectEvent",prepare)
        self.assertIn("state == 2 || state == 4",prepare)
        self.assertNotIn("FLAG_BADGE",prepare)
        self.assertNotIn("FLAG_TEERTH_DEFEATED",prepare)
        self.assertIn("objectEventTemplates[9] = *template",native)
        self.assertIn("template->localId != LOCALID_PETALBURG_TEERTH_CAR",native)
        self.assertIn("IsPetalburgCity()",native)


if __name__=="__main__":
    unittest.main()
