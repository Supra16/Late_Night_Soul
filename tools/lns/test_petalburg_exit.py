"""Regression checks for the retired Petalburg gym-tour roadblock."""
import json
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]


class PetalburgExitTests(unittest.TestCase):
    def test_only_gym_tour_triggers_are_removed(self):
        room = json.loads((ROOT/"data/maps/PetalburgCity/map.json").read_text(encoding="utf-8"))
        objects = room["object_events"]
        self.assertEqual(len(objects),10)
        self.assertEqual(objects[7]["local_id"],"LOCALID_GYM_BOY")
        self.assertEqual(objects[7]["flag"],"FLAG_HIDE_PETALBURG_GYM_BOY")
        self.assertEqual(objects[8]["local_id"],"LOCALID_PETALBURG_SCOTT")
        self.assertEqual(len(room["coord_events"]),17)
        self.assertEqual(sum(e["script"]=="PetalburgCity_EventScript_ParkingArch"
                             for e in room["coord_events"]),0)
        self.assertEqual(sum(e["script"].startswith("PetalburgCity_EventScript_Scott")
                             for e in room["coord_events"]),0)  # Scott scene retired by main; ShowGymToPlayer triggers replace it
        self.assertEqual(sum("ShowGymToPlayer" in e["script"] for e in room["coord_events"]),4)  # main re-added vanilla gym-tour triggers; coexist with Scott/car triggers
        self.assertEqual(room["warp_events"][2]["dest_map"],"MAP_TEERTH_PARKING")
        self.assertTrue(any(c["map"]=="MAP_ROUTE104" and c["direction"]=="left"
                            for c in room["connections"]))

    def test_entry_and_saved_game_cleanup_preserve_story_state(self):
        script = (ROOT/"data/maps/PetalburgCity/scripts.inc").read_text(encoding="utf-8")
        entry = script.split("PetalburgCity_OnTransition:",1)[1].split("\n\tend",1)[0]
        self.assertIn("setflag FLAG_HIDE_PETALBURG_GYM_BOY",entry)
        self.assertNotIn("MoveGymBoyToWestEntrance",entry)
        self.assertIn("MAP_SCRIPT_ON_RESUME, PetalburgCity_OnResume",script)
        self.assertIn("MAP_SCRIPT_ON_RETURN_TO_FIELD, PetalburgCity_OnReturnToField",script)
        resume = script.split("PetalburgCity_OnResume:",1)[1].split("\n\tend",1)[0]
        self.assertNotIn("EnsureCar",resume)
        self.assertIn("PetalburgIntro_PrepareMap",resume)
        native = (ROOT/"src/field_specials.c").read_text(encoding="utf-8")
        cleanup = native.split("void PetalburgCity_ClearRoadblock(void)",1)[1].split("void Special_ShowDiploma",1)[0]
        self.assertIn("MAP_NUM(MAP_PETALBURG_CITY)",cleanup)
        self.assertIn("objectEventTemplates[i].localId == LOCALID_GYM_BOY",cleanup)
        self.assertIn("RemoveObjectEventByLocalIdAndMap(LOCALID_GYM_BOY",cleanup)
        self.assertNotIn("VarSet",cleanup)
        self.assertNotIn("FLAG_BADGE",cleanup)


if __name__=="__main__":
    unittest.main()
