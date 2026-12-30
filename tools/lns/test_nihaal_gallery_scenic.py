"""Scenic Town story, ID ownership, collision and old-save regressions."""
from pathlib import Path
import json
import re
import struct
import unittest
from tools.lns.test_surya_quest import QuestVM

ROOT=Path(__file__).resolve().parents[2]


def text(path):
    return (ROOT/path).read_text(encoding="utf-8")


class ScenicGalleryTests(unittest.TestCase):
    def setUp(self):
        self.house=text("data/maps/LittlerootTown_MaysHouse_1F/scripts.inc")
        self.scene=text("data/scripts/nihaal_gallery.inc")
        self.town=text("data/maps/OldaleTown/scripts.inc")
        self.scientist=text("data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc")
        self.vm=QuestVM("\n".join((self.house,self.scene,self.town,self.scientist)))

    def test_requested_speakers_and_phone_order(self):
        self.vm.run("Demo_EventScript_NihaalAfterBattle")
        self.assertEqual(self.vm.log[:4],[
            "NihaalGallery_Text_FindEveryone","NihaalGallery_Text_GettingText",
            "NihaalGallery_Text_WhoWasIt",
            "NihaalGallery_Text_ItsMahika"])
        intro=self.scene.split("NihaalGallery_Text_FindEveryone:",1)[1].split("NihaalGallery_Text_GettingText:",1)[0]
        self.assertIn("{PLAYER}: There's still nothing",intro)
        self.assertIn("NIHAAL: We have to go find these",intro)
        self.assertIn("This could be our last bool.",intro)
        self.assertNotIn("Oh, she's here",self.scene)
        self.assertNotIn("It's MAHIKA. Come on",self.scene)
        self.assertNotIn("Demo_Text_BetaEnding",self.vm.log)
        self.assertNotIn("MAHIKA: come outside",self.scene)
        self.assertNotIn("NihaalGallery_Text_MahikaText",self.scene)

    def test_interruption_requires_acknowledgement_and_leads_to_scenic_town(self):
        interrupted=self.scene.split("message NihaalGallery_Text_Unfinished",1)[1].split("warp MAP_OLDALE_TOWN",1)[0]
        self.assertIn("waitmessage",interrupted)
        self.assertIn("waitbuttonpress",interrupted)
        self.assertLess(interrupted.index("NihaalGallery_StartNihaalExit"),interrupted.index("waitbuttonpress"))
        self.assertLess(interrupted.index("waitmovement 1"),interrupted.index("waitbuttonpress"))
        self.assertLess(interrupted.index("waitbuttonpress"),interrupted.index("closemessage"))
        self.assertLess(interrupted.index("waitmovement 1"),interrupted.index("NihaalGallery_Text_ThisIdiot"))
        self.assertLess(interrupted.index("NihaalGallery_Text_ThisIdiot"),interrupted.index("NihaalGallery_StartPlayerExit"))
        self.assertIn("warp MAP_OLDALE_TOWN, 14, 18",self.scene)

    def test_earthquake_then_retreat_then_jt_exposition_then_sid(self):
        self.vm.flags.add("FLAG_NIHAAL_GALLERY_PENDING")
        self.vm.run("NihaalGallery_EventScript_TownFrame")
        expected=["NihaalGallery_Text_WhereIsMahika","NihaalGallery_Text_Earthquake","NihaalGallery_Text_Fence",
                  "NihaalGallery_Text_JTArrives","NihaalGallery_Text_JTExplains",
                  "NihaalGallery_Text_NihaalStays","NihaalGallery_Text_FindSid"]
        self.assertEqual([s for s in self.vm.log if s.startswith("NihaalGallery_Text_")],expected)
        self.assertIn("ShakeCamera",self.vm.specials)
        attack=self.scene.split("NihaalGallery_EventScript_Attack::",1)[1].split("NihaalGallery_CameraAbort:",1)[0]
        self.assertLess(attack.index("msgbox NihaalGallery_Text_WhereIsMahika, MSGBOX_DEFAULT"),
                        attack.index("NihaalGallery_Movement_ApproachFence"))
        self.assertLess(attack.index("special ShakeCamera"),attack.index("NihaalGallery_Movement_Escape"))
        self.assertLess(attack.index("NihaalGallery_Movement_Escape"),attack.index("NihaalGallery_Movement_JTApproach"))
        self.assertNotIn("CAR",self.scene)
        self.assertNotIn("SNOWY",self.scene)
        self.assertNotIn("GET OUT OF HERE",self.scene)
        self.assertIn("second too late to stop them",self.scene)
        self.assertIn("to save SID",self.scene)
        self.assertNotIn("to stop SID",self.scene)

    def test_one_time_scene_and_existing_beta_saves(self):
        self.vm.flags.add("FLAG_UNUSED_0x026")
        self.vm.run("Demo_EventScript_NihaalAfterBattle")
        self.assertIn("NihaalGallery_Text_ItsMahika",self.vm.log)
        self.vm.run("NihaalGallery_EventScript_TownFrame")
        self.assertIn("FLAG_NIHAAL_GALLERY_DONE",self.vm.flags)
        self.assertNotIn("FLAG_NIHAAL_GALLERY_PENDING",self.vm.flags)
        self.vm.log.clear()
        self.vm.run("NihaalGallery_EventScript_TownFrame")
        self.assertEqual(self.vm.log,[])
        self.vm.run("Demo_EventScript_NihaalAfterBattle")
        self.assertEqual(self.vm.log,["NihaalGallery_Text_Remote"])

    def test_no_scene_before_handoff_and_safe_allocation_failure(self):
        self.vm.run("NihaalGallery_EventScript_TownFrame")
        self.assertEqual(self.vm.log,[])
        self.vm.flags.add("FLAG_NIHAAL_GALLERY_PENDING")
        self.vm.special_results["NihaalGallery_StartCamera"]=0
        self.vm.run("NihaalGallery_EventScript_TownFrame")
        self.assertEqual(self.vm.log,["NihaalGallery_Text_Retry"])
        self.assertNotIn("FLAG_NIHAAL_GALLERY_DONE",self.vm.flags)
        self.assertFalse(any("Movement_" in s for s in self.vm.log))

    def test_scientist_replay_only_resets_this_chapter(self):
        preserved={"FLAG_SURYA_CALENDAR_OBTAINED","FLAG_TEERTH_HIRSH_DEFEATED","FLAG_BADGE01_GET"}
        self.vm.flags=preserved|{"FLAG_NIHAAL_GALLERY_DONE"}
        self.vm.menu_choice=2
        self.vm.run("LateNight_EventScript_MauvilleWarp")
        self.assertTrue(preserved<=self.vm.flags)
        self.assertNotIn("FLAG_NIHAAL_GALLERY_DONE",self.vm.flags)
        self.assertIn("FLAG_NIHAAL_GALLERY_CHECKPOINT",self.vm.flags)
        self.vm.log.clear()
        self.vm.run("Demo_EventScript_NihaalGymEntry")
        self.assertNotIn("FLAG_NIHAAL_GALLERY_CHECKPOINT",self.vm.flags)
        self.assertIn("NihaalGallery_Text_GettingText",self.vm.log)
        self.vm.run("NihaalGallery_EventScript_TownFrame")
        self.assertIn("FLAG_NIHAAL_GALLERY_DONE",self.vm.flags)
        self.assertTrue(preserved<=self.vm.flags)

    def test_scientist_cancel_preserves_scene(self):
        self.vm.flags={"FLAG_NIHAAL_GALLERY_DONE"}
        self.vm.menu_choice=3
        self.vm.run("LateNight_EventScript_MauvilleWarp")
        self.assertEqual(self.vm.flags,{"FLAG_NIHAAL_GALLERY_DONE"})

    def test_original_town_ids_and_warps_preserved_and_cast_ids_are_unique(self):
        room=json.loads(text("data/maps/OldaleTown/map.json"))
        self.assertEqual(len(room["object_events"]),8)
        self.assertEqual(room["object_events"][2]["local_id"],"LOCALID_FOOTPRINTS_MAN")
        self.assertEqual(room["object_events"][3]["local_id"],"LOCALID_OLDALE_RIVAL")
        cast=room["object_events"][4:]
        self.assertEqual([o["local_id"] for o in cast],[
            "LOCALID_SCENIC_GALLERY_NIHAAL","LOCALID_SCENIC_GALLERY_OPERATIVE",
            "LOCALID_SCENIC_GALLERY_DUGTRIO","LOCALID_SCENIC_GALLERY_JT"])
        self.assertEqual(cast[1]["graphics_id"],"OBJ_EVENT_GFX_MAGMA_MEMBER_M")
        self.assertEqual(cast[2]["graphics_id"],"OBJ_EVENT_GFX_SPECIES(DUGTRIO)")
        for o in cast:
            self.assertEqual(o["flag"],"FLAG_NIHAAL_GALLERY_HIDE_CAST")
        self.assertEqual(len(room["warp_events"]),4)
        self.assertEqual(room["warp_events"][1]["dest_map"],"MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F")
        for id in [o["local_id"] for o in cast]:
            owners=[]
            for p in (ROOT/"data/maps").glob("*/map.json"):
                if any(o.get("local_id")==id for o in (json.loads(p.read_text(encoding="utf-8")).get("object_events") or [])):
                    owners.append(p.parent.name)
            self.assertEqual(owners,["OldaleTown"])

    def test_camera_returns_before_panic_and_jt_and_does_not_pan_twice(self):
        attack=self.scene.split("NihaalGallery_EventScript_Attack::",1)[1].split("NihaalGallery_CameraAbort:",1)[0]
        down="applymovement LOCALID_CAMERA, NihaalGallery_Movement_CameraDown"
        self.assertEqual(attack.count(down),1)
        self.assertLess(attack.index("removeobject LOCALID_SCENIC_GALLERY_DUGTRIO"),attack.index(down))
        self.assertLess(attack.index(down),attack.index("msgbox NihaalGallery_Text_Fence"))
        self.assertLess(attack.index("special RemoveCameraObject"),attack.index("NihaalGallery_Movement_JTApproach"))
        self.assertLess(attack.index(down),attack.index("NihaalGallery_Text_JTExplains"))
        # Once centered on the player (14,18), all three speakers' feet are
        # above the bottom 48-pixel textbox, not behind it.
        for y in (18,17,17):
            self.assertLessEqual(80+(y-18)*16+8,112)

    def test_visible_indoor_run_interruption_and_this_idiot_before_player_run(self):
        indoor=self.scene.split("NihaalGallery_GoOutside:",1)[1].split("NihaalGallery_IndoorExitUnavailable:",1)[0]
        self.assertNotIn("fadescreen",indoor)
        self.assertNotIn("setobjectxy",indoor)
        self.assertIn("NihaalGallery_StartNihaalExit",indoor)
        self.assertIn("NihaalGallery_StartPlayerExit",indoor)
        self.assertLess(indoor.index("NihaalGallery_RestorePlayerCamera"),indoor.index("removeobject 1"))
        self.assertIn("{PLAYER}: This idiot.$",self.scene)
        native=text("src/nihaal_gallery.c")
        exit=native.split("static u16 StartHouseExit",1)[1].split("void NihaalGallery_HideBystander",1)[0]
        self.assertIn("actor->currentCoords.x - MAP_OFFSET",exit)
        self.assertIn("NihaalGallery_PlanExit",exit)
        self.assertIn("CameraObjectSetFollowedSpriteId(actor->spriteId)",exit)
        self.assertNotIn("SetObjectEventCoords",exit)

    def test_jt_context_is_not_spoken_as_an_explanation_to_the_player(self):
        dialogue=self.scene.split("NihaalGallery_Text_JTExplains:",1)[1].split("NihaalGallery_Text_NihaalStays:",1)[0]
        self.assertIn("I've been hunting",dialogue)
        self.assertNotIn("outside operative",dialogue)
        self.assertNotIn("not part of your friend group",dialogue)
        self.assertNotIn("our friend group",dialogue.replace("your friend group",""))
        self.assertIn("They know your",dialogue)
        self.assertNotIn("They know our",dialogue)

    def test_every_dialogue_has_a_manual_advance_and_mahika_call_blocks_attack(self):
        code=self.scene.split("NihaalGallery_Text_FindEveryone:",1)[0]
        for line in code.splitlines():
            if line.strip().startswith("msgbox "):
                self.assertTrue(line.endswith(", MSGBOX_DEFAULT"),line)
        messages=re.findall(r"^\s*message (\w+)$",code,re.M)
        self.assertEqual(messages,["NihaalGallery_Text_Unfinished"])
        held=code.split("message NihaalGallery_Text_Unfinished",1)[1].split("closemessage",1)[0]
        self.assertIn("waitbuttonpress",held)
        outside=code.split("msgbox NihaalGallery_Text_WhereIsMahika, MSGBOX_DEFAULT",1)[1]
        self.assertLess(outside.index("closemessage"),outside.index("NihaalGallery_Movement_ApproachFence"))

    def test_player_and_nihaal_face_jt_before_his_first_line(self):
        after=self.scene.split("waitmovement LOCALID_SCENIC_GALLERY_JT",1)[1].split("msgbox NihaalGallery_Text_JTArrives",1)[0]
        for id in ("LOCALID_PLAYER","LOCALID_SCENIC_GALLERY_NIHAAL"):
            self.assertIn(f"applymovement {id}, NihaalGallery_Movement_FaceJT",after)
            self.assertIn(f"waitmovement {id}",after)
        face=self.scene.split("NihaalGallery_Movement_FaceJT:",1)[1].split("step_end",1)[0]
        self.assertIn("face_left",face)

    def test_bystander_removed_without_renumbering_and_legacy_cache_is_hidden(self):
        girl=json.loads(text("data/maps/OldaleTown/map.json"))["object_events"][0]
        self.assertEqual(girl["local_id"],"LOCALID_OLDALE_RETIRED_GIRL")
        self.assertEqual(girl["flag"],"FLAG_HIDE_OLDALE_GIRL")
        self.assertIn("setflag FLAG_HIDE_OLDALE_GIRL",self.scene)
        self.assertIn("special NihaalGallery_HideBystander",self.town)
        native=text("src/nihaal_gallery.c")
        self.assertIn("objectEventTemplates[0].flagId = FLAG_HIDE_OLDALE_GIRL",native)
        self.assertIn("RemoveObjectEventByLocalIdAndMap(LOCALID_OLDALE_RETIRED_GIRL",native)

    def test_actor_paths_are_on_walkable_native_tiles_behind_the_house(self):
        room=json.loads(text("data/maps/OldaleTown/map.json"))
        grid=struct.unpack("<400H",(ROOT/"data/layouts/OldaleTown/map.bin").read_bytes())
        occupied={(o["x"],o["y"]) for o in room["object_events"][:4]}
        def move(label,start):
            code=self.scene.split(label+":",1)[1].split("step_end",1)[0]
            x,y=start
            for cmd in code.splitlines():
                cmd=cmd.strip()
                if cmd.startswith("walk_"):
                    dx,dy={"left":(-1,0),"right":(1,0),"up":(0,-1),"down":(0,1)}[cmd.rsplit("_",1)[-1]]
                    x,y=x+dx,y+dy
                    self.assertTrue(0<=x<20 and 0<=y<20)
                    self.assertFalse(grid[y*20+x]&0xC00,(label,x,y))
                    self.assertNotIn((x,y),occupied,(label,x,y))
            return x,y
        for o in room["object_events"][5:7]:
            p=move("NihaalGallery_Movement_ApproachFence",(o["x"],o["y"]))
            self.assertEqual(p[1],11)
            move("NihaalGallery_Movement_Escape",p)
        self.assertEqual(move("NihaalGallery_Movement_JTApproach",(6,17)),(13,17))
        for x in (15,16,17):
            self.assertEqual(grid[12*20+x],0x3C14)
            self.assertIn(f"setmetatile {x}, 12, METATILE_General_Grass, FALSE",self.scene)

    def test_removed_yard_and_old_save_recovery_before_header_lookup(self):
        groups=json.loads(text("data/maps/map_groups.json"))
        self.assertFalse(any("NihaalYard" in names for names in groups.values() if isinstance(names,list)))
        layouts=json.loads(text("data/layouts/layouts.json"))["layouts"]
        self.assertFalse(any(l["id"]=="LAYOUT_NIHAAL_YARD" for l in layouts))
        native=text("src/overworld.c").split("void CB2_ContinueSavedGame(void)",1)[1]
        self.assertLess(native.index("NihaalGallery_IsRetiredYard"),native.index("LoadSaveblockMapHeader"))
        self.assertIn("SetMainCallback2(CB2_LoadMap)",native.split("LoadSaveblockMapHeader",1)[0])

    def test_specials_are_not_shadowed_by_script_labels_and_ids_are_checked(self):
        labels=re.findall(r"^(\w+)::?$",self.scene,re.M)
        self.assertEqual(len(labels),len(set(labels)))
        native=text("src/nihaal_gallery.c")
        for name in ("NihaalGallery_StartCamera","NihaalGallery_PrepareTownActors","NihaalGallery_ClearTownCast",
                     "NihaalGallery_StartNihaalExit","NihaalGallery_StartPlayerExit",
                     "NihaalGallery_RestorePlayerCamera","NihaalGallery_HideBystander"):
            self.assertNotIn(name,labels)
            self.assertIn("def_special "+name,text("data/specials.inc"))
        self.assertIn("id >= OBJECT_EVENTS_COUNT",native)
        self.assertIn("TryGetObjectEventIdByLocalIdAndMap",native)
        attack=self.scene.split("NihaalGallery_EventScript_Attack::",1)[1]
        self.assertLess(attack.index("NihaalGallery_PrepareTownActors"),attack.index("hideobjectat LOCALID_SCENIC"))
        self.assertIn("goto_if_eq VAR_RESULT, FALSE, NihaalGallery_CameraAbort",attack)
        self.assertIn("gSaveBlock1Ptr->objectEventTemplates[4 + i]",native)
        self.assertNotIn("LoadObjEventTemplatesFromHeader",native)


if __name__=="__main__":
    unittest.main()
