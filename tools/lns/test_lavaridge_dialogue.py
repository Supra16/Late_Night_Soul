#!/usr/bin/env python3
"""Lavaridge Town dialogue checks.

Every human NPC reachable in Lavaridge Town and its buildings praises SAKSHAM
for automating their life. The town's LAB_ROBOT townsfolk answer like eager,
generic AI assistants instead. Existing services (egg gift, Charcoal gift,
shops, nurse, MIMIC tutor) must keep working, and all new lines must fit the
GBA text box.
"""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAPS = ROOT / "data" / "maps"
LINE_RE = re.compile(r'^\s*\.string "(.*)"\s*$')
LABEL_RE = re.compile(r'^([A-Za-z_][A-Za-z0-9_]*)::?\s*$')

MAX_LINE = 36
MAX_LINES_PER_PAGE = 3


def read_map(name):
    return json.loads((MAPS / name / "map.json").read_text(encoding="utf-8"))


def parse_blocks(path):
    """Return label -> list of raw .string contents, plus label -> raw command lines."""
    strings, commands = {}, {}
    current = None
    for raw in path.read_text(encoding="utf-8").splitlines():
        line = raw.split("@", 1)[0].rstrip()
        m = LABEL_RE.match(line)
        if m:
            current = m.group(1)
            strings[current] = []
            commands[current] = []
            continue
        if current is None or not line.strip():
            continue
        sm = LINE_RE.match(line)
        if sm:
            strings[current].append(sm.group(1))
        else:
            commands[current].append(line.strip())
    return strings, commands


def all_blocks():
    files = {
        "town": MAPS / "LavaridgeTown/scripts.inc",
        "house": MAPS / "LavaridgeTown_House/scripts.inc",
        "herb": MAPS / "LavaridgeTown_HerbShop/scripts.inc",
        "mart": MAPS / "LavaridgeTown_Mart/scripts.inc",
        "pc": MAPS / "LavaridgeTown_PokemonCenter_1F/scripts.inc",
        "lab": MAPS / "SakshamLabProto/scripts.inc",
        "move_tutors": ROOT / "data/scripts/move_tutors.inc",
    }
    out = {}
    for key, path in files.items():
        out[key] = parse_blocks(path)
    return out


class LavaridgeDialogueTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.town = read_map("LavaridgeTown")
        cls.house = read_map("LavaridgeTown_House")
        cls.herb = read_map("LavaridgeTown_HerbShop")
        cls.mart = read_map("LavaridgeTown_Mart")
        cls.pc = read_map("LavaridgeTown_PokemonCenter_1F")
        cls.blocks = all_blocks()

        cls.human_texts = {
            # text label -> phrase that must appear in that text
            "LavaridgeTown_Text_GrandmaGrandsonAgent": ["SAKSHAM", "grandson", "agent", "hot", "hero"],
            "LavaridgeTown_Text_GrandmaHealthAgent": ["SAKSHAM", "doctor", "pills", "insurance", "hero"],
            "LavaridgeTown_House_Text_TvAndTrainingBot": ["SAKSHAM", "bot", "train", "TV", "hero"],
            "LavaridgeTown_House_Text_MimicTutorPraise": ["SAKSHAM", "hero", "scheduling", "paperwork"],
            "LavaridgeTown_HerbShop_Text_WelcomeToHerbShop": ["SAKSHAM", "automated", "hero"],
            "LavaridgeTown_HerbShop_Text_YouveComeToLookAtHerbalMedicine": ["SAKSHAM", "bot", "CHARCOAL"],
            "LavaridgeTown_HerbShop_Text_ExplainCharcoal": ["SAKSHAM", "CHARCOAL", "Praise SAKSHAM"],
            "LavaridgeTown_HerbShop_Text_HerbalMedicineWorksButMonWillDislike": ["SAKSHAM", "agent", "hero"],
            "LavaridgeTown_Mart_Text_ClerkPraise": ["SAKSHAM", "automated", "hero"],
            "LavaridgeTown_Mart_Text_XSpeedFirstStrike": ["SAKSHAM", "bot", "X SPEED", "hero"],
            "LavaridgeTown_Mart_Text_LocalSpecialtyOnMtChimney": ["SAKSHAM", "drone", "MT. CHIMNEY", "hero"],
            "LavaridgeTown_PokemonCenter_1F_Text_NursePraise": ["SAKSHAM", "automated", "hero"],
            "LavaridgeTown_PokemonCenter_1F_Text_TrainersPokemonSpendTimeTogether": ["SAKSHAM", "agent", "hero"],
            "LavaridgeTown_PokemonCenter_1F_Text_HotSpringCanInvigorate": ["SAKSHAM", "bot", "hero"],
            "LavaridgeTown_PokemonCenter_1F_Text_TrainersShouldRestToo": ["SAKSHAM", "agents", "hero"],
        }
        # Post-beat variants: VAR_LAB_SAKSHAM_DEFEATED == 1. Each keeps the
        # NPC's pre-beat topic, swaps the praise for the "harder now, but
        # human/appreciating what matters" sentiment, and never calls
        # SAKSHAM a hero any more.
        cls.free_texts = {
            "LavaridgeTown_Text_GrandmaGrandsonFree": ["agent is gone", "grandson", "call him myself"],
            "LavaridgeTown_Text_GrandmaHealthFree": ["No agent", "doctor", "insurance"],
            "LavaridgeTown_House_Text_TvAndTrainingFree": ["Bot's gone", "training", "TV"],
            "LavaridgeTown_HerbShop_Text_WelcomeFree": ["my own shifts"],
            "LavaridgeTown_HerbShop_Text_HerbalFree": ["studies", "POKéMON"],
            "LavaridgeTown_HerbShop_Text_CharcoalFreeGift": ["kiln", "CHARCOAL"],
            "LavaridgeTown_HerbShop_Text_ExplainCharcoalFree": ["kiln", "CHARCOAL"],
            "LavaridgeTown_Mart_Text_ClerkFree": ["myself now", "customer"],
            "LavaridgeTown_Mart_Text_XSpeedFree": ["X SPEED", "bot"],
            "LavaridgeTown_Mart_Text_LocalSpecialtyFree": ["MT. CHIMNEY", "climbed"],
            "LavaridgeTown_PokemonCenter_1F_Text_NurseFree": ["myself again", "heal"],
            "LavaridgeTown_PokemonCenter_1F_Text_HotSpringFree": ["bot levels", "train"],
            "LavaridgeTown_PokemonCenter_1F_Text_TogetherFree": ["agent picks", "together"],
            "LavaridgeTown_PokemonCenter_1F_Text_RestFree": ["homework", "by hand"],
            "SakshamLabProto_Text_RishiFree": ["VEMIREDDY", "cancelled", "Claude Max"],
            "SakshamLabProto_Text_SiddanthFree": ["SIDDANTH", "toss nothing"],
            "SakshamLabProto_Text_AlyssaFree": ["ALYSSA", "WORD HUNT"],
            "SakshamLabProto_Text_NicoleFree": ["NICOLE", "SPLITWISE"],
        }
        # human script label -> post-beat script label it must branch to
        cls.free_branches = {
            "town": {
                "LavaridgeTown_EventScript_HotSpringsOldWoman1": "LavaridgeTown_EventScript_GrandmaGrandsonFree",
                "LavaridgeTown_EventScript_HotSpringsOldWoman2": "LavaridgeTown_EventScript_GrandmaHealthFree",
            },
            "house": {
                "LavaridgeTown_House_EventScript_OldMan": "LavaridgeTown_House_EventScript_OldManFree",
            },
            "herb": {
                "LavaridgeTown_HerbShop_EventScript_Clerk": "LavaridgeTown_HerbShop_EventScript_ClerkFree",
                "LavaridgeTown_HerbShop_EventScript_ExpertM": "LavaridgeTown_HerbShop_EventScript_ExpertMFree",
                "LavaridgeTown_HerbShop_EventScript_OldMan": "LavaridgeTown_HerbShop_EventScript_OldManFree",
            },
            "mart": {
                "LavaridgeTown_Mart_EventScript_Clerk": "LavaridgeTown_Mart_EventScript_ClerkFree",
                "LavaridgeTown_Mart_EventScript_ExpertM": "LavaridgeTown_Mart_EventScript_ExpertMFree",
                "LavaridgeTown_Mart_EventScript_OldWoman": "LavaridgeTown_Mart_EventScript_OldWomanFree",
            },
            "pc": {
                "LavaridgeTown_PokemonCenter_1F_EventScript_Nurse": "LavaridgeTown_PokemonCenter_1F_EventScript_NurseFree",
                "LavaridgeTown_PokemonCenter_1F_EventScript_Youngster": "LavaridgeTown_PokemonCenter_1F_EventScript_YoungsterFree",
                "LavaridgeTown_PokemonCenter_1F_EventScript_Woman": "LavaridgeTown_PokemonCenter_1F_EventScript_WomanFree",
                "LavaridgeTown_PokemonCenter_1F_EventScript_Gentleman": "LavaridgeTown_PokemonCenter_1F_EventScript_GentlemanFree",
            },
            "lab": {
                "SakshamLabProto_EventScript_Rishi": "SakshamLabProto_EventScript_RishiFree",
                "SakshamLabProto_EventScript_Siddanth": "SakshamLabProto_EventScript_SiddanthFree",
                "SakshamLabProto_EventScript_Alyssa": "SakshamLabProto_EventScript_AlyssaFree",
                "SakshamLabProto_EventScript_Nicole": "SakshamLabProto_EventScript_NicoleFree",
            },
        }
        cls.robot_texts = {
            "LavaridgeTown_Text_RobotGreeter": ["Certainly!", "happy to help", "summary", "anything else"],
            "LavaridgeTown_Text_RobotSprings": ["As an AI", "optimize", "Step 1", "already booked"],
            "LavaridgeTown_Text_RobotSandBath": ["Certainly!", "priority", "already buried", "already did"],
            "LavaridgeTown_Text_RobotLifestyle": ["Great question!", "personal", "relax", "anything else"],
            "LavaridgeTown_Text_EggBotOffer": ["Certainly!", "EGG", "pre-approved", "hatching"],
            "LavaridgeTown_Text_EggBotPleased": ["Wonderful choice", "handle the rest"],
            "LavaridgeTown_Text_EggBotPartyFull": ["Apologies!", "party", "Thank you!"],
            "LavaridgeTown_Text_EggBotDeclined": ["Understood!", "preference", "Have a great day!"],
            "LavaridgeTown_Text_EggBotAfter": ["Thank you for choosing", "explain this again"],
        }

    def text(self, label):
        for key in ("town", "house", "herb", "mart", "pc", "lab", "move_tutors"):
            strings = self.blocks[key][0]
            if label in strings:
                self.assertTrue(strings[label], f"{label} has no .string lines")
                return "".join(strings[label])
        self.fail(f"missing text label {label}")

    def commands(self, key, label):
        strings, commands = self.blocks[key]
        self.assertIn(label, commands, f"missing script label {label}")
        return "\n".join(commands[label])

    def test_town_object_slots_and_sprites_are_preserved(self):
        events = self.town["object_events"]
        self.assertEqual(len(events), 9)
        expected = [
            ("OBJ_EVENT_GFX_LAB_ROBOT", 8, 7, "LavaridgeTown_EventScript_ExpertF", "0"),
            ("OBJ_EVENT_GFX_LAB_ROBOT_2", 8, 8, "LavaridgeTown_EventScript_ExpertM", "0"),
            ("OBJ_EVENT_GFX_LAB_ROBOT", 5, 8, "LavaridgeTown_EventScript_OldMan", "0"),
            ("OBJ_EVENT_GFX_LAB_ROBOT_2", 10, 13, "LavaridgeTown_EventScript_Twin", "0"),
            ("OBJ_EVENT_GFX_HOT_SPRINGS_OLD_WOMAN", 4, 4, "LavaridgeTown_EventScript_HotSpringsOldWoman1", "0"),
            ("OBJ_EVENT_GFX_HOT_SPRINGS_OLD_WOMAN", 5, 4, "LavaridgeTown_EventScript_HotSpringsOldWoman2", "0"),
            ("OBJ_EVENT_GFX_VAR_3", 6, 16, "0x0", "FLAG_HIDE_LAVARIDGE_TOWN_RIVAL_ON_BIKE"),
            ("OBJ_EVENT_GFX_VAR_0", 12, 15, "0x0", "FLAG_HIDE_LAVARIDGE_TOWN_RIVAL"),
            ("OBJ_EVENT_GFX_LAB_ROBOT", 4, 7, "LavaridgeTown_EventScript_EggWoman", "0"),
        ]
        self.assertEqual(
            [(e["graphics_id"], e["x"], e["y"], e["script"], e["flag"]) for e in events],
            expected,
        )
        # The interactive non-robot townsfolk are the two hot-spring old women.
        humans = [i for i, e in enumerate(events) if e["graphics_id"] == "OBJ_EVENT_GFX_HOT_SPRINGS_OLD_WOMAN"]
        self.assertEqual(humans, [4, 5])
        # Rival spawn flags and warps are untouched.
        self.assertEqual(len(self.town["warp_events"]), 6)
        self.assertEqual(self.town["warp_events"][1]["dest_map"], "MAP_SAKSHAM_LAB_PROTO")

    def test_other_lavaridge_maps_keep_their_objects(self):
        self.assertEqual(
            [(o["graphics_id"], o["script"]) for o in self.house["object_events"]],
            [
                ("OBJ_EVENT_GFX_OLD_MAN", "LavaridgeTown_House_EventScript_OldMan"),
                ("OBJ_EVENT_GFX_ZIGZAGOON_2", "LavaridgeTown_House_EventScript_Zigzagoon"),
                ("OBJ_EVENT_GFX_NINJA_BOY", "LavaridgeTown_House_EventScript_MimicTutor"),
            ],
        )
        self.assertEqual(
            [(o["x"], o["y"], o["script"]) for o in self.herb["object_events"]],
            [
                (3, 2, "LavaridgeTown_HerbShop_EventScript_Clerk"),
                (7, 5, "LavaridgeTown_HerbShop_EventScript_OldMan"),
                (9, 3, "LavaridgeTown_HerbShop_EventScript_ExpertM"),
            ],
        )
        self.assertEqual(
            [(o["x"], o["y"], o["script"]) for o in self.mart["object_events"]],
            [
                (1, 3, "LavaridgeTown_Mart_EventScript_Clerk"),
                (4, 2, "LavaridgeTown_Mart_EventScript_ExpertM"),
                (9, 5, "LavaridgeTown_Mart_EventScript_OldWoman"),
            ],
        )
        self.assertEqual(
            [(o["x"], o["y"], o["script"]) for o in self.pc["object_events"]],
            [
                (7, 2, "LavaridgeTown_PokemonCenter_1F_EventScript_Nurse"),
                (11, 8, "LavaridgeTown_PokemonCenter_1F_EventScript_Youngster"),
                (10, 6, "LavaridgeTown_PokemonCenter_1F_EventScript_Woman"),
                (1, 3, "LavaridgeTown_PokemonCenter_1F_EventScript_Gentleman"),
            ],
        )

    def test_each_human_text_praises_saksham(self):
        for label, phrases in self.human_texts.items():
            body = self.text(label)
            self.assertTrue(
                "SAKSHAM" in body and ("hero" in body.lower() or "praise saksham" in body.lower()),
                f"{label} must praise SAKSHAM as a hero",
            )
            for phrase in phrases:
                self.assertIn(phrase, body, f"{label} is missing {phrase!r}")

    def test_post_beat_humans_drop_the_praise_and_keep_their_topics(self):
        for label, phrases in self.free_texts.items():
            body = self.text(label)
            self.assertNotIn("hero", body.lower(), f"{label} should not praise SAKSHAM any more")
            for phrase in phrases:
                self.assertIn(phrase, body, f"{label} is missing {phrase!r}")
        for key, branches in self.free_branches.items():
            for script, free_script in branches.items():
                cmd = self.commands(key, script)
                self.assertIn("goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, " + free_script, cmd)
                self.assertIn("release", cmd)
                free_cmd = self.commands(key, free_script)
                self.assertIn("release", free_cmd)
        # Post-beat shop/nurse flows keep working: mart opens, heal runs.
        self.assertIn(
            "pokemart LavaridgeTown_HerbShop_Pokemart",
            self.commands("herb", "LavaridgeTown_HerbShop_EventScript_ClerkFree"),
        )
        self.assertIn(
            "pokemart LavaridgeTown_Mart_Pokemart",
            self.commands("mart", "LavaridgeTown_Mart_EventScript_ClerkFree"),
        )
        nurse_free = self.commands("pc", "LavaridgeTown_PokemonCenter_1F_EventScript_NurseFree")
        self.assertIn("call Common_EventScript_PkmnCenterNurse", nurse_free)
        # The Charcoal gift still works post-beat, with its own lines.
        charcoal_free = self.commands("herb", "LavaridgeTown_HerbShop_EventScript_OldManFree")
        self.assertIn("giveitem ITEM_CHARCOAL", charcoal_free)
        self.assertIn("setflag FLAG_RECEIVED_CHARCOAL", charcoal_free)
        self.assertIn("release", charcoal_free)

    def test_town_script_labels_route_to_the_expected_texts(self):
        town = {k: "\n".join(v) for k, v in self.blocks["town"][1].items()}
        self.assertIn("LavaridgeTown_Text_RobotGreeter", town["LavaridgeTown_EventScript_ExpertF"])
        self.assertIn("LavaridgeTown_Text_RobotSprings", town["LavaridgeTown_EventScript_ExpertM"])
        self.assertIn("LavaridgeTown_Text_RobotSandBath", town["LavaridgeTown_EventScript_OldMan"])
        self.assertIn("LavaridgeTown_Text_RobotLifestyle", town["LavaridgeTown_EventScript_Twin"])
        self.assertIn("LavaridgeTown_Text_GrandmaGrandsonAgent", town["LavaridgeTown_EventScript_HotSpringsOldWoman1"])
        self.assertIn("LavaridgeTown_Text_GrandmaHealthAgent", town["LavaridgeTown_EventScript_HotSpringsOldWoman2"])
        self.assertIn("LavaridgeTown_Text_TownSign", town["LavaridgeTown_EventScript_TownSign"])
        self.assertIn("LavaridgeTown_Text_GymSign", town["LavaridgeTown_EventScript_GymSign"])
        self.assertNotIn("FLANNERY", self.text("LavaridgeTown_Text_GymSign"))
        for phrase in ("SAKSHAM", "robots"):
            self.assertIn(phrase, self.text("LavaridgeTown_Text_TownSign"))
        for phrase in ("SAKSHAM", "machines"):
            self.assertIn(phrase, self.text("LavaridgeTown_Text_GymSign"))
        # The egg bot's other branches live in their own script labels.
        for label, text in (
            ("LavaridgeTown_EventScript_ReceivedEgg", "LavaridgeTown_Text_EggBotAfter"),
            ("LavaridgeTown_EventScript_NoRoomForEgg", "LavaridgeTown_Text_EggBotPartyFull"),
            ("LavaridgeTown_EventScript_DeclineEgg", "LavaridgeTown_Text_EggBotDeclined"),
        ):
            self.assertIn(text, town[label])
            self.assertIn("release", town[label])

    def test_robots_speak_like_generic_ai_assistants(self):
        for label, phrases in self.robot_texts.items():
            body = self.text(label)
            self.assertNotIn("SAKSHAM", body, f"robot text {label} should not praise SAKSHAM")
            for phrase in phrases:
                self.assertIn(phrase, body, f"{label} is missing {phrase!r}")

    def test_robots_are_powered_off_after_saksham_is_beaten(self):
        # Every town robot branches to the shared shutdown on the beaten flag;
        # pre-beat it keeps its eager AI-assistant lines.
        self.assertEqual(self.text("LavaridgeTown_Text_RobotOff"), "POWERED OFF$")
        for script in (
            "LavaridgeTown_EventScript_ExpertF",
            "LavaridgeTown_EventScript_ExpertM",
            "LavaridgeTown_EventScript_OldMan",
            "LavaridgeTown_EventScript_Twin",
            "LavaridgeTown_EventScript_EggWoman",
        ):
            cmd = self.commands("town", script)
            self.assertIn("VAR_LAB_SAKSHAM_DEFEATED", cmd, script)
        off = self.commands("town", "LavaridgeTown_EventScript_RobotOff")
        self.assertIn("LavaridgeTown_Text_RobotOff", off)
        self.assertIn("release", off)
        # The lab's chess robots shut down the same way.
        self.assertEqual(self.text("SakshamLabProto_Text_RobotOff"), "POWERED OFF$")
        for script in (
            "SakshamLabProto_EventScript_Rook",
            "SakshamLabProto_EventScript_Bishop",
            "SakshamLabProto_EventScript_Knight",
        ):
            cmd = self.commands("lab", script)
            self.assertIn("goto_if_ne VAR_LAB_SAKSHAM_DEFEATED, 0, SakshamLabProto_EventScript_RobotOff", cmd)
            self.assertIn("trainerbattle_single", cmd)
        lab_off = self.commands("lab", "SakshamLabProto_EventScript_RobotOff")
        self.assertIn("SakshamLabProto_Text_RobotOff", lab_off)

    def test_every_interactive_npc_in_the_five_maps_is_covered(self):
        # script label -> text labels that must appear in it
        expected = {
            "town": {
                "LavaridgeTown_EventScript_ExpertF": ["RobotGreeter"],
                "LavaridgeTown_EventScript_ExpertM": ["RobotSprings"],
                "LavaridgeTown_EventScript_OldMan": ["RobotSandBath"],
                "LavaridgeTown_EventScript_Twin": ["RobotLifestyle"],
                "LavaridgeTown_EventScript_HotSpringsOldWoman1": ["GrandmaGrandsonAgent"],
                "LavaridgeTown_EventScript_HotSpringsOldWoman2": ["GrandmaHealthAgent"],
                "LavaridgeTown_EventScript_EggWoman": [
                    "LavaridgeTown_Text_EggBotOffer",
                    "LavaridgeTown_Text_EggBotPleased",
                    "LavaridgeTown_Text_EggBotReceived",
                ],
            },
            "house": {
                "LavaridgeTown_House_EventScript_OldMan": ["LavaridgeTown_House_Text_TvAndTrainingBot"],
            },
            "herb": {
                "LavaridgeTown_HerbShop_EventScript_Clerk": ["WelcomeToHerbShop"],
                "LavaridgeTown_HerbShop_EventScript_OldMan": ["YouveComeToLookAtHerbalMedicine", "ExplainCharcoal"],
                "LavaridgeTown_HerbShop_EventScript_ExpertM": ["HerbalMedicineWorksButMonWillDislike"],
            },
            "mart": {
                "LavaridgeTown_Mart_EventScript_Clerk": ["ClerkPraise", "gText_PotionKingWelcome"],
                "LavaridgeTown_Mart_EventScript_ExpertM": ["XSpeedFirstStrike"],
                "LavaridgeTown_Mart_EventScript_OldWoman": ["LocalSpecialtyOnMtChimney"],
            },
            "pc": {
                "LavaridgeTown_PokemonCenter_1F_EventScript_Nurse": ["NursePraise", "Common_EventScript_PkmnCenterNurse"],
                "LavaridgeTown_PokemonCenter_1F_EventScript_Youngster": ["HotSpringCanInvigorate"],
                "LavaridgeTown_PokemonCenter_1F_EventScript_Woman": ["TrainersPokemonSpendTimeTogether"],
                "LavaridgeTown_PokemonCenter_1F_EventScript_Gentleman": ["TrainersShouldRestToo"],
            },
        }
        for key, scripts in expected.items():
            for script, needles in scripts.items():
                cmd = self.commands(key, script)
                for needle in needles:
                    self.assertIn(needle, cmd, f"{script} must reference {needle}")

        mimic = self.commands("move_tutors", "LavaridgeTown_House_EventScript_MimicTutor")
        self.assertIn("LavaridgeTown_House_Text_MimicTutorPraise", mimic)
        self.assertIn("move_tutor MOVE_MIMIC", mimic)

    def test_functional_paths_are_preserved(self):
        egg = self.commands("town", "LavaridgeTown_EventScript_EggWoman")
        for needle in (
            "goto_if_set FLAG_RECEIVED_LAVARIDGE_EGG, LavaridgeTown_EventScript_ReceivedEgg",
            "msgbox LavaridgeTown_Text_EggBotOffer, MSGBOX_YESNO",
            "goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_EventScript_NoRoomForEgg",
            "setflag FLAG_RECEIVED_LAVARIDGE_EGG",
            "giveegg SPECIES_WYNAUT",
            "release",
        ):
            self.assertIn(needle, egg)
        for label in (
            "LavaridgeTown_EventScript_ReceivedEgg",
            "LavaridgeTown_EventScript_NoRoomForEgg",
            "LavaridgeTown_EventScript_DeclineEgg",
        ):
            self.assertIn("release", self.commands("town", label))

        herb_clerk = self.commands("herb", "LavaridgeTown_HerbShop_EventScript_Clerk")
        self.assertIn("pokemart LavaridgeTown_HerbShop_Pokemart", herb_clerk)
        herb_shop = self.commands("herb", "LavaridgeTown_HerbShop_Pokemart")
        for item in ("ITEM_ENERGY_POWDER", "ITEM_ENERGY_ROOT", "ITEM_HEAL_POWDER", "ITEM_REVIVAL_HERB"):
            self.assertIn(item, herb_shop)
        herb_old = self.commands("herb", "LavaridgeTown_HerbShop_EventScript_OldMan")
        for needle in (
            "goto_if_set FLAG_RECEIVED_CHARCOAL, LavaridgeTown_HerbShop_EventScript_ExplainCharcoal",
            "giveitem ITEM_CHARCOAL",
            "Common_EventScript_ShowBagIsFull",
            "setflag FLAG_RECEIVED_CHARCOAL",
        ):
            self.assertIn(needle, herb_old)

        mart_clerk = self.commands("mart", "LavaridgeTown_Mart_EventScript_Clerk")
        self.assertIn("gText_PotionKingWelcome", mart_clerk)
        self.assertIn("pokemart LavaridgeTown_Mart_Pokemart", mart_clerk)
        self.assertIn("gText_PotionKingThanks", mart_clerk)
        mart_shop = self.commands("mart", "LavaridgeTown_Mart_Pokemart")
        self.assertIn("ITEM_GREAT_BALL", mart_shop)
        self.assertIn("ITEM_X_SPEED", mart_shop)

        nurse = self.commands("pc", "LavaridgeTown_PokemonCenter_1F_EventScript_Nurse")
        self.assertIn("setvar VAR_0x800B, LOCALID_LAVARIDGE_NURSE", nurse)
        self.assertIn("call Common_EventScript_PkmnCenterNurse", nurse)
        self.assertIn("waitbuttonpress", nurse)
        self.assertIn("release", nurse)

        zig = self.commands("house", "LavaridgeTown_House_EventScript_Zigzagoon")
        self.assertIn("playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL", zig)

        mimic = self.commands("move_tutors", "LavaridgeTown_House_EventScript_MimicTutor")
        self.assertIn(
            "move_tutor MOVE_MIMIC, MoveTutor_MimicTeach, MoveTutor_Text_MimicWhichMon, "
            "MoveTutor_EventScript_MimicDeclined, MoveTutor_EventScript_MimicTaught, FLAG_MOVE_TUTOR_TAUGHT_MIMIC",
            mimic,
        )

    def test_new_text_fits_gba_textboxes(self):
        labels = list(self.human_texts) + list(self.free_texts) + list(self.robot_texts) + [
            "LavaridgeTown_Text_RobotOff",
            "SakshamLabProto_Text_RobotOff",
            "LavaridgeTown_Text_EggBotReceived",
            "LavaridgeTown_House_Text_Zigzagoon",
            "LavaridgeTown_Text_TownSign",
            "LavaridgeTown_Text_GymSign",
        ]
        for label in labels:
            body = self.text(label)
            self.assertTrue(body.endswith("$"), f"{label} must end with $")
            pages = body.split("\\p")
            for pno, page in enumerate(pages):
                lines = page.rstrip("$").split("\\n")
                expanded = []
                for line in lines:
                    expanded.extend(line.split("\\l"))
                self.assertLessEqual(
                    len(expanded), MAX_LINES_PER_PAGE,
                    f"{label} page {pno + 1} has too many lines: {expanded}",
                )
                for line in expanded:
                    shown = line.replace("{PLAYER}", "SUPRA")
                    self.assertLessEqual(
                        len(shown), MAX_LINE,
                        f"{label} page {pno + 1} line too long ({len(shown)}): {line!r}",
                    )
        # The sign texts keep their two-line page shape.
        self.assertEqual(self.text("LavaridgeTown_Text_TownSign").count("\\p"), 2)

    def test_dialogue_docs_describe_the_town(self):
        dialogue = (ROOT / "DIALOGUE.md").read_text(encoding="utf-8")
        self.assertIn("## Lavaridge Town", dialogue)
        self.assertIn("Lavaridge Town: SAKSHAM", dialogue)
        self.assertIn("My grandson used to call me", dialogue)
        self.assertIn("SAKSHAM set up a bot to train", dialogue)
        self.assertIn("As an AI, I have no pores.", dialogue)
        doc = ROOT / "docs/lavaridge-town.md"
        self.assertTrue(doc.is_file(), "docs/lavaridge-town.md is missing")


if __name__ == "__main__":
    unittest.main()
