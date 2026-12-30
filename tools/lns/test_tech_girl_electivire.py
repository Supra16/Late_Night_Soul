"""Use the already visible Tech Girl, not a new preview NPC."""
import json
from pathlib import Path
import re
import unittest

ROOT=Path(__file__).resolve().parents[2]


def text(path):
    return (ROOT/path).read_text(encoding="utf-8")


class TechGirlElectivireTests(unittest.TestCase):
    def test_existing_tech_girl_has_exactly_one_electivire_with_mega_stone(self):
        party=text("src/data/trainers.party").split("=== TRAINER_TECH_TRAINER_F ===",1)[1].split("\n=== ",1)[0]
        self.assertIn("Name: TECH GIRL",party)
        self.assertIn("AI: Basic Trainer",party)
        self.assertIn("Electivire @ Electivirite",party)
        self.assertEqual(re.findall(r"^Level: (\d+)$",party,re.M),["100"])
        self.assertNotIn("Ralts",party)
        self.assertNotIn("Rotom",party)
        self.assertEqual(re.findall(r"^- (.+)$",party,re.M),["Celebrate"])

    def test_tech_guy_team_is_unchanged(self):
        party=text("src/data/trainers.party").split("=== TRAINER_TECH_TRAINER_M ===",1)[1].split("\n=== ",1)[0]
        self.assertIn("Magnemite\nLevel: 20",party)
        self.assertIn("Porygon\nLevel: 20",party)
        self.assertNotIn("Electivire",party)

    def test_tech_girl_lives_only_in_mays_bedroom_now(self):
        # Brendan's bedroom lost both tech trainers; May's keeps hers.
        room=json.loads(text("data/maps/LittlerootTown_BrendansHouse_2F/map.json"))
        self.assertNotIn("OBJ_EVENT_GFX_TECH_TRAINER_F", [o["graphics_id"] for o in room["object_events"]])
        self.assertNotIn("OBJ_EVENT_GFX_TECH_TRAINER_M", [o["graphics_id"] for o in room["object_events"]])
        room=json.loads(text("data/maps/LittlerootTown_MaysHouse_2F/map.json"))
        actor=room["object_events"][18]
        self.assertEqual(actor["local_id"],"LOCALID_MAYS_BEDROOM_TECH_GIRL")
        self.assertEqual(actor["graphics_id"],"OBJ_EVENT_GFX_TECH_TRAINER_F")
        self.assertEqual(actor["script"],"TechTrainers_EventScript_Female")
        self.assertEqual((actor["x"],actor["y"]),(1,6))
        self.assertEqual(actor["flag"],"0")

    def test_existing_interaction_binds_the_right_sprite_and_allows_rematches(self):
        script=text("data/maps/LittlerootTown_BrendansHouse_2F/scripts.inc")
        female=script.split("TechTrainers_EventScript_Female::",1)[1].split("TechTrainers_EventScript_NoPokemon:",1)[0]
        self.assertIn("CountPartyAliveNonEggMons",female)
        self.assertIn("MSGBOX_YESNO",female)
        # Brendan's copy is gone from the room; May's binding stays.
        self.assertIn("goto_if_eq VAR_LAST_TALKED, LOCALID_MAYS_BEDROOM_TECH_GIRL,",female)
        battle=next(s.strip() for s in female.splitlines() if s.strip().startswith("trainerbattle LOCALID_MAYS_BEDROOM_TECH_GIRL,"))
        self.assertIn("TRAINER_TECH_TRAINER_F",battle)
        self.assertTrue(battle.endswith(", TRUE"))
        self.assertNotIn("removeobject",female)
        self.assertNotIn("FLAG_BADGE",female)


if __name__=="__main__":
    unittest.main()
