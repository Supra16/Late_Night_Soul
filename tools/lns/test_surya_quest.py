#!/usr/bin/env python3
"""Regression checks for Surya's appointment/recruitment/battle quest."""
from pathlib import Path
import json
import re
import struct
import unittest

ROOT = Path(__file__).resolve().parents[2]


def text(path):
    return (ROOT/path).read_text(encoding="utf-8")


def load(path):
    return json.loads(text(path))


def words(path):
    raw = (ROOT/path).read_bytes()
    return struct.unpack(f"<{len(raw)//2}H",raw)


class QuestVM:
    """Small source-script harness; presentation/engine commands are stubbed.

    Exercises real branch/call/reward logic, not emulator rendering or input.
    """
    def __init__(self, sources=None):
        self.code = []
        self.labels = {}
        if sources is None:
            sources = text("data/scripts/surya_quest.inc")+ "\n"+text("data/maps/SuryaTryout/scripts.inc")+"\n"+text("data/scripts/surya_calendar.inc")
        for raw in sources.splitlines():
            line = raw.split("@",1)[0].strip()
            if not line:
                continue
            if line.endswith(":"):
                self.labels[line.rstrip(":")] = len(self.code)
            else:
                self.code.append(line)
        self.flags = set()
        self.vars = {"VAR_RESULT":1}
        self.items = set()
        self.removed = set()
        self.positions = {}
        self.answer = 1
        self.party = 1
        self.win = True
        self.bag_full = False
        self.battles = 0
        self.player = (10,7)
        self.log = []
        self.player_steps = []
        self.specials = []
        self.special_results = {}
        self.menu_choice = 0

    def run(self,label):
        pc = self.labels[label]
        stack = []
        def val(s):
            return {"TRUE":1,"FALSE":0,"YES":1,"NO":0}.get(s,self.vars.get(s,int(s) if s.isdigit() else s))
        for _ in range(2000):
            line = self.code[pc]
            pc += 1
            op,_,tail = line.partition(" ")
            args = [a.strip() for a in tail.split(",")]
            branch = None
            call = False
            if op=="end":
                return
            if op=="return":
                if not stack:
                    return
                pc = stack.pop()
                continue
            if op in ("setflag","clearflag"):
                (self.flags.add if op=="setflag" else self.flags.discard)(args[0])
            elif op in ("setvar","addvar"):
                self.vars[args[0]] = (self.vars.get(args[0],0) if op=="addvar" else 0)+val(args[1])
            elif op=="goto":
                branch = args[0]
            elif op=="call":
                branch,call = args[0],True
            elif op.startswith(("goto_if_","call_if_")):
                kind = op.split("_if_",1)[1]
                if kind in ("set","unset"):
                    condition = (args[0] in self.flags)==(kind=="set")
                else:
                    a,b = val(args[0]),val(args[1])
                    condition = {"eq":a==b,"ne":a!=b,"lt":a<b,"gt":a>b}[kind]
                if condition:
                    branch,call = args[-1],op.startswith("call")
            elif op=="specialvar":
                self.specials.append(args[1])
                if args[1] in self.special_results:
                    self.vars[args[0]] = self.special_results[args[1]]
                elif args[1]=="SuryaTryout_GetStatus":
                    self.vars[args[0]] = 0
                elif args[1]=="SuryaTryout_GetRound":
                    self.vars[args[0]] = next((i for i in range(3) if f"FLAG_SURYA_TRYOUT_ROUND_{i+1}" not in self.flags),3)
                else:
                    self.vars[args[0]] = self.party
            elif op=="special":
                self.specials.append(args[0])
            elif op=="multichoice":
                self.vars["VAR_RESULT"] = self.menu_choice
            elif op=="getplayerxy":
                self.vars[args[0]],self.vars[args[1]] = self.player
            elif op=="msgbox":
                self.log.append(args[0])
                if args[-1]=="MSGBOX_YESNO":
                    self.vars["VAR_RESULT"] = self.answer
            elif op=="applymovement":
                self.log.append(args[1])
                if args[0]=="OBJ_EVENT_ID_PLAYER":
                    x,y = self.player
                    for command in self.code[self.labels[args[1]]:]:
                        if command=="step_end":
                            break
                        if command.startswith("walk_"):
                            direction = command.rsplit("_",1)[-1]
                            dx,dy = {"up":(0,-1),"down":(0,1),"left":(-1,0),"right":(1,0)}[direction]
                            x,y = x+dx,y+dy
                            self.player_steps.append((x,y))
                    self.player = (x,y)
            elif op=="giveitem":
                self.log.append("GIVE:"+args[0])
                self.vars["VAR_RESULT"] = 0 if self.bag_full else 1
                if not self.bag_full:
                    self.items.add(args[0])
            elif op=="removeobject":
                self.removed.add(args[0])
            elif op=="setobjectxyperm":
                self.positions[args[0]] = tuple(map(int,args[1:]))
            elif op=="trainerbattle":
                # The actual trainer command binds this object before the
                # common trainer-reveal snippet applies its movement.
                assert args[0]=="LOCALID_SURYA_MEDITATING", "Battle lacks Surya's NPC binding"
                self.vars["VAR_LAST_TALKED"] = args[0]
                self.log.append("BATTLE")
                self.battles += 1
                if not self.win:
                    return  # Engine whiteout terminates the field script.
            if branch and branch in self.labels:
                if call:
                    stack.append(pc)
                pc = self.labels[branch]
        raise AssertionError("Quest script did not terminate")


class SuryaQuestTests(unittest.TestCase):
    def setUp(self):
        self.script = text("data/scripts/surya_quest.inc")
        self.cafe = load("data/maps/SuryaCafe/map.json")
        self.med = load("data/maps/SuryaMeditation/map.json")
        self.grid = words("data/layouts/SuryaMeditation/map.bin")

    def section(self,start,end):
        return self.script.split(start+":",1)[1].split(end+":",1)[0]

    def test_quest_flags_are_unique_outside_teerth_and_persistent(self):
        pairs = re.findall(r"#define (FLAG_SURYA_\w+)\s+(0x[0-9A-Fa-f]+)",text("include/constants/flags.h"))
        self.assertEqual(len(pairs),23)
        self.assertEqual(len({int(v,16) for _,v in pairs}),len(pairs))  # values renumbered by main merge; uniqueness is the invariant
        self.assertNotIn("clearflag FLAG_SURYA_QUEST_DEFEATED",self.script)
        self.assertNotIn("clearflag FLAG_SURYA_SCENE_DONE",self.script)

    def test_beauty_recruits_transfer_between_maps(self):
        for name in ("RIA","SIMI","STEPH"):
            cafe_id = f"LOCALID_SURYA_CAFE_{name}"
            source = self.cafe
            if name=="SIMI":
                source = load("data/maps/SuryaTryout/map.json")
                cafe_id = "LOCALID_SURYA_TRYOUT_SIMI"
            elif name=="STEPH":
                source = load("data/maps/SuryaCalendar/map.json")
                cafe_id = "LOCALID_SURYA_SECRET_STEPH"
            c = next(e for e in source["object_events"] if e.get("local_id")==cafe_id)
            m = next(e for e in self.med["object_events"] if e.get("local_id")==f"LOCALID_SURYA_MED_{name}")
            self.assertEqual(c["graphics_id"],"OBJ_EVENT_GFX_BEAUTY")
            self.assertEqual(m["graphics_id"],"OBJ_EVENT_GFX_BEAUTY")
            self.assertEqual(c["flag"],f"FLAG_SURYA_{name}_RECRUITED")
            self.assertEqual(m["flag"],f"FLAG_SURYA_HIDE_MED_{name}")
            recruit_code = self.script+text("data/maps/SuryaTryout/scripts.inc")+text("data/scripts/surya_calendar.inc")
            self.assertIn(f"removeobject {cafe_id}",recruit_code)
            self.assertIn(f"clearflag FLAG_SURYA_HIDE_MED_{name}",self.script)

    def test_appointment_and_all_three_recruits_gate_scene(self):
        check = self.section("SuryaQuest_CheckScene","SuryaQuest_StartScene")
        for flag in ("FOCUS_EXCUSE","RIA_RECRUITED","SIMI_RECRUITED","STEPH_RECRUITED"):
            self.assertIn(f"goto_if_unset FLAG_SURYA_{flag}, SuryaQuest_DisableScene",check)
        self.assertIn("goto_if_set FLAG_SURYA_SCENE_DONE, SuryaQuest_DisableScene",check)
        self.assertIn("giveitem ITEM_SURYA_APPOINTMENT_SLIP",self.script)
        self.assertIn("goto_if_unset FLAG_SURYA_APPOINTMENT_RECEIVED",self.script)
        self.assertIn("goto_if_eq VAR_RESULT, FALSE, SuryaQuest_SlipFull",self.script)
        self.assertIn("goto_if_unset FLAG_SURYA_FOCUS_EXCUSE, SuryaQuest_NotRecruiting",self.script)

    def test_cutscene_movement_does_not_cross_furniture_or_girls(self):
        movement = self.section("SuryaQuest_WalkToPlayer","SuryaQuest_Text_Appointment")
        x,y = 8,4
        occupied = {(6,6),(11,6),(8,7),(10,7)}
        steps = {"down":(0,1),"left":(-1,0),"right":(1,0),"up":(0,-1)}
        for direction in re.findall(r"walk_(down|left|right|up)",movement):
            dx,dy = steps[direction]
            x,y = x+dx,y+dy
            if (x,y)!=(8,5):  # First scripted step is off the raised platform.
                self.assertFalse(self.grid[y*17+x]&0xC00,(x,y))
            self.assertNotIn((x,y),occupied)
        self.assertEqual((x,y),(10,6))
        self.assertIn("setobjectxyperm LOCALID_SURYA_MEDITATING, 10, 6",self.script)
        self.assertIn("setobjectxyperm LOCALID_SURYA_MED_RIA, 6, 6",self.script)
        self.assertIn("setobjectxyperm LOCALID_SURYA_MED_SIMI, 11, 6",self.script)

    def test_cushion_animation_changes_pixels_but_restores_original_tiles(self):
        constants = dict((n,int(v)) for n,v in re.findall(r"\.equ (\w+), (\d+)",text("data/layouts/SuryaMeditation/cushion-frames.inc")))
        self.assertEqual(len(constants),18)
        still = [constants[f"SURYA_CUSHION_STILL_{i}"] for i in range(6)]
        left = [constants[f"SURYA_CUSHION_LEFT_{i}"] for i in range(6)]
        right = [constants[f"SURYA_CUSHION_RIGHT_{i}"] for i in range(6)]
        self.assertNotEqual(still,left)
        self.assertNotEqual(left,right)
        for i,(x,y) in enumerate(( (x,y) for y in (4,5) for x in (7,8,9) )):
            self.assertEqual(still[i],self.grid[y*17+x]&1023)
            self.assertTrue(self.grid[y*17+x]&0xC00)
        shake = self.section("SuryaQuest_ShakeCushion","SuryaQuest_CushionLeft")
        self.assertIn("call SuryaQuest_CushionStill",shake)

    def test_battle_retry_and_rewards_do_not_reset_or_duplicate_badges(self):
        self.assertIn("trainerbattle LOCALID_SURYA_MEDITATING, TRAINER_ROXANNE_1",self.script)
        self.assertLess(self.script.index("setflag FLAG_SURYA_SCENE_DONE"),self.script.index("\n\ttrainerbattle "))
        self.assertIn("call_if_unset FLAG_BADGE01_GET, SuryaQuest_AwardBadge",self.script)
        self.assertIn("call_if_unset FLAG_RECEIVED_TM_ROCK_TOMB, SuryaQuest_AwardTM",self.script)
        self.assertIn("setflag FLAG_SURYA_REMATCH_BOOKED",self.script)
        self.assertIn("clearflag FLAG_SURYA_REMATCH_BOOKED",self.script)
        self.assertIn("CountPartyAliveNonEggMons",self.script)
        self.assertIn("TRAINER_SLIDE_DEFENDER_TAKES_FIRST_DOWN",text("src/trainer_slide.c"))
        self.assertIn("That was an intentional setback.",text("src/trainer_slide.c"))

    def test_appointment_item_does_not_renumber_existing_items(self):
        items = text("include/constants/items.h")
        self.assertIn("ITEM_TEERTH_CAR_KEYS = 881",items)
        self.assertIn("ITEM_SURYA_APPOINTMENT_SLIP = 882",items)
        self.assertIn("[ITEM_SURYA_APPOINTMENT_SLIP]",text("src/data/items.h"))

    def prepare_quest(self):
        vm = QuestVM()
        vm.run("SuryaQuest_EventScript_Surya")
        self.assertIn("FLAG_SURYA_APPOINTMENT_REQUESTED",vm.flags)
        vm.run("SuryaQuest_EventScript_Assistant")
        self.assertIn("ITEM_SURYA_APPOINTMENT_SLIP",vm.items)
        vm.run("SuryaQuest_EventScript_Surya")
        self.assertIn("FLAG_SURYA_FOCUS_EXCUSE",vm.flags)
        # Story-flow fixtures assume the separate soccer minigame is cleared.
        for i in range(1,4):
            vm.flags.add(f"FLAG_SURYA_TRYOUT_ROUND_{i}")
        vm.flags.add("FLAG_SURYA_CALENDAR_OBTAINED")
        return vm

    def test_full_quest_flow_and_assistant_booked_rematch(self):
        vm = self.prepare_quest()
        for name in ("Ria","Simi","Steph"):
            vm.run("SuryaQuest_EventScript_Recruit"+name)
        self.assertEqual(len(vm.removed),3)
        vm.run("SuryaQuest_OnTransition")
        self.assertFalse(any("HIDE_MED" in f for f in vm.flags))
        vm.run("SuryaQuest_CheckScene")
        self.assertEqual(vm.battles,1)
        self.assertIn("FLAG_SURYA_QUEST_DEFEATED",vm.flags)
        self.assertIn("FLAG_BADGE01_GET",vm.flags)
        self.assertIn("FLAG_RECEIVED_TM_ROCK_TOMB",vm.flags)
        self.assertEqual(vm.vars["VAR_PETALBURG_GYM_STATE"],1)
        vm.run("SuryaQuest_EventScript_Surya")
        self.assertEqual(vm.battles,1)  # No unscheduled rematch.
        vm.run("SuryaQuest_EventScript_Assistant")
        vm.run("SuryaQuest_EventScript_Surya")
        self.assertEqual(vm.battles,2)
        self.assertNotIn("FLAG_SURYA_REMATCH_BOOKED",vm.flags)
        self.assertEqual(vm.vars["VAR_PETALBURG_GYM_STATE"],1)

    def test_early_recruitment_decline_and_partial_recruitment_do_not_start_battle(self):
        vm = QuestVM()
        vm.run("SuryaQuest_EventScript_RecruitRia")
        self.assertNotIn("FLAG_SURYA_RIA_RECRUITED",vm.flags)
        vm = self.prepare_quest()
        vm.answer = 0
        vm.run("SuryaQuest_EventScript_RecruitRia")
        self.assertEqual(vm.removed,set())
        vm.answer = 1
        vm.run("SuryaQuest_EventScript_RecruitRia")
        vm.run("SuryaQuest_CheckScene")
        self.assertEqual(vm.battles,0)
        vm.run("SuryaQuest_OnTransition")
        self.assertNotIn("FLAG_SURYA_HIDE_MED_RIA",vm.flags)
        self.assertIn("FLAG_SURYA_HIDE_MED_SIMI",vm.flags)

    def test_loss_resumes_at_meeting_without_replaying_scene_or_giving_rewards(self):
        vm = self.prepare_quest()
        for name in ("Ria","Simi","Steph"):
            vm.run("SuryaQuest_EventScript_Recruit"+name)
        vm.win = False
        vm.run("SuryaQuest_CheckScene")
        self.assertIn("FLAG_SURYA_SCENE_DONE",vm.flags)
        self.assertNotIn("FLAG_SURYA_QUEST_DEFEATED",vm.flags)
        self.assertNotIn("FLAG_BADGE01_GET",vm.flags)
        vm.run("SuryaQuest_OnTransition")
        self.assertEqual(vm.positions["LOCALID_SURYA_MEDITATING"],(10,6))
        vm.run("SuryaQuest_CheckScene")
        self.assertEqual(vm.battles,1)
        vm.win = True
        vm.run("SuryaQuest_EventScript_Surya")
        self.assertEqual(vm.battles,2)
        self.assertIn("FLAG_SURYA_QUEST_DEFEATED",vm.flags)

    def test_full_key_item_pocket_and_no_healthy_party_are_recoverable(self):
        vm = QuestVM()
        vm.run("SuryaQuest_EventScript_Surya")
        vm.bag_full = True
        vm.run("SuryaQuest_EventScript_Assistant")
        self.assertNotIn("FLAG_SURYA_APPOINTMENT_RECEIVED",vm.flags)
        vm.bag_full = False
        vm.run("SuryaQuest_EventScript_Assistant")
        self.assertIn("FLAG_SURYA_APPOINTMENT_RECEIVED",vm.flags)
        vm.run("SuryaQuest_EventScript_Surya")
        for i in range(1,4):
            vm.flags.add(f"FLAG_SURYA_TRYOUT_ROUND_{i}")
        vm.flags.add("FLAG_SURYA_CALENDAR_OBTAINED")
        for name in ("Ria","Simi","Steph"):
            vm.run("SuryaQuest_EventScript_Recruit"+name)
        vm.party = 0
        vm.run("SuryaQuest_CheckScene")
        self.assertEqual(vm.battles,0)
        self.assertNotIn("FLAG_SURYA_SCENE_DONE",vm.flags)

    def test_scene_waits_for_viewing_aisle_then_plays_in_exact_order(self):
        vm = self.prepare_quest()
        for name in ("Ria","Simi","Steph"):
            vm.run("SuryaQuest_EventScript_Recruit"+name)
        vm.player = (8,12)
        vm.run("SuryaQuest_CheckScene")
        self.assertEqual(vm.battles,0)
        self.assertNotEqual(vm.vars.get("VAR_TEMP_1"),1)
        vm.player = (10,7)
        vm.log.clear()
        vm.run("SuryaQuest_CheckScene")
        expected = [
            "SuryaQuest_Text_RiaAccuses","SuryaQuest_Text_SimiAccuses",
            "SuryaQuest_Text_StephAccuses","SuryaQuest_Text_Ellipsis",
            "SuryaQuest_Text_Escape","SuryaQuest_WalkToPlayer",
            "SuryaQuest_Text_PlayerStopsHim","SuryaQuest_Text_BattleIntro","BATTLE",
        ]
        positions = [vm.log.index(label) for label in expected]
        self.assertEqual(positions,sorted(positions))
        self.assertNotIn("MAP_SCRIPT_ON_FRAME_TABLE",text("data/maps/SuryaMeditation/scripts.inc"))
        self.assertEqual({(e["x"],e["y"]) for e in self.med["coord_events"]},{(x,7) for x in range(6,16)})

    def test_both_viewing_lanes_stage_player_without_collisions(self):
        for initial_x in (6,7,9,10,11,12,13,14,15):
            vm = self.prepare_quest()
            for name in ("Ria","Simi","Steph"):
                vm.run("SuryaQuest_EventScript_Recruit"+name)
            vm.player = (initial_x,7)
            vm.run("SuryaQuest_CheckScene")
            self.assertEqual(vm.player,(10,7))
            self.assertEqual(vm.battles,1)
            for x,y in vm.player_steps:
                self.assertFalse(self.grid[y*17+x]&0xC00,(x,y))
                self.assertNotIn((x,y),{(8,4),(6,6),(11,6),(8,7)})

    def test_surya_stands_on_cushion_and_can_be_spoken_to_across_platform(self):
        actor = next(e for e in self.med["object_events"] if e.get("local_id")=="LOCALID_SURYA_MEDITATING")
        self.assertEqual((actor["x"],actor["y"]),(8,4))
        foot_x,foot_y = actor["x"]*16+8,actor["y"]*16+16
        self.assertTrue(128<=foot_x<152 and 72<=foot_y<88)
        attrs = words("data/tilesets/primary/surya_meditation/metatile_attributes.bin")
        self.assertEqual(attrs[self.grid[5*17+8]&1023],0x80)
        self.assertFalse(self.grid[6*17+8]&0xC00)

    def test_cutscene_battle_sets_real_npc_instead_of_zero_last_talked(self):
        vm = self.prepare_quest()
        vm.vars["VAR_LAST_TALKED"] = 0
        for name in ("Ria","Simi","Steph"):
            vm.run("SuryaQuest_EventScript_Recruit"+name)
        vm.run("SuryaQuest_CheckScene")
        self.assertEqual(vm.battles,1)
        self.assertEqual(vm.vars["VAR_LAST_TALKED"],"LOCALID_SURYA_MEDITATING")

    def test_receptionist_dialogue_pages_and_item_handoff_are_complete(self):
        for start,end in (("SuryaQuest_Text_EmptyCalendar","SuryaQuest_Text_Booked"),
                          ("SuryaQuest_Text_Booked","SuryaQuest_Text_PerfectFocus")):
            block = self.section(start,end)
            dialogue = "".join(re.findall(r'\.string "(.*)"',block))
            for page in dialogue.split(r"\p"):
                self.assertLessEqual(page.count(r"\n"),1,page)
        vm = QuestVM()
        vm.run("SuryaQuest_EventScript_Surya")
        vm.log.clear()
        vm.run("SuryaQuest_EventScript_Assistant")
        self.assertEqual(vm.log,[
            "SuryaQuest_Text_EmptyCalendar",
            "GIVE:ITEM_SURYA_APPOINTMENT_SLIP",
            "SuryaQuest_Text_Booked",
        ])
        calendar = self.section("SuryaQuest_Text_EmptyCalendar","SuryaQuest_Text_Booked")
        self.assertIn("He scheduled time to update his",calendar)
        self.assertIn("scheduling system.",calendar)

    def test_closed_eyes_setup_and_simi_confrontation(self):
        appointment = self.section("SuryaQuest_Text_Appointment","SuryaQuest_Text_OneEye")
        self.assertIn("Keeping his eyes closed, SURYA",appointment)
        self.assertIn("answers as if deep in meditation.",appointment)
        self.assertLess(appointment.index("Keeping his eyes closed"),appointment.index("SURYA: Please"))
        simi = self.section("SuryaQuest_Text_SimiAccuses","SuryaQuest_Text_StephAccuses")
        self.assertIn("SIMI: I did actually like you,",simi)
        self.assertIn("As a brother.",simi)
        self.assertNotIn("naive",simi)

    def test_simi_cannot_be_recruited_without_all_three_tryout_rounds(self):
        vm = self.prepare_quest()
        for i in range(1,4):
            vm.flags.discard(f"FLAG_SURYA_TRYOUT_ROUND_{i}")
        vm.run("SuryaQuest_EventScript_RecruitSimi")
        self.assertNotIn("FLAG_SURYA_SIMI_RECRUITED",vm.flags)
        for i in range(1,4):
            vm.flags.add(f"FLAG_SURYA_TRYOUT_ROUND_{i}")
        vm.run("SuryaQuest_EventScript_RecruitSimi")
        self.assertIn("FLAG_SURYA_SIMI_RECRUITED",vm.flags)

    def test_steph_requires_calendar_evidence_and_bookcase_can_be_declined(self):
        vm = self.prepare_quest()
        vm.flags.discard("FLAG_SURYA_CALENDAR_OBTAINED")
        vm.run("SuryaQuest_EventScript_RecruitSteph")
        self.assertNotIn("FLAG_SURYA_STEPH_RECRUITED",vm.flags)
        vm.flags.add("FLAG_SURYA_CALENDAR_OBTAINED")
        vm.run("SuryaQuest_EventScript_RecruitSteph")
        self.assertIn("FLAG_SURYA_STEPH_RECRUITED",vm.flags)
        vm = QuestVM()
        vm.answer = 0
        vm.run("SuryaSecret_EventScript_Bookshelf")
        self.assertNotIn("FLAG_SURYA_BOOKSHELF_OPEN",vm.flags)
        vm.answer = 1
        vm.run("SuryaSecret_EventScript_Bookshelf")
        self.assertIn("FLAG_SURYA_BOOKSHELF_OPEN",vm.flags)
        self.assertIn("SuryaSecret_Text_Reveal",vm.log)

    def test_shared_calendar_bag_full_retry_and_no_duplicate_item(self):
        vm = self.prepare_quest()
        vm.flags.discard("FLAG_SURYA_CALENDAR_OBTAINED")
        vm.flags.add("FLAG_SURYA_CALENDAR_GATE_3")
        vm.bag_full = True
        vm.run("SuryaSecret_EventScript_Calendar")
        self.assertNotIn("FLAG_SURYA_CALENDAR_OBTAINED",vm.flags)
        vm.bag_full = False
        vm.run("SuryaSecret_EventScript_Calendar")
        self.assertIn("ITEM_SURYA_SHARED_CALENDAR",vm.items)
        self.assertIn("FLAG_SURYA_CALENDAR_OBTAINED",vm.flags)
        vm.log.clear()
        vm.run("SuryaSecret_EventScript_Calendar")
        self.assertNotIn("GIVE:ITEM_SURYA_SHARED_CALENDAR",vm.log)

    def test_both_challenges_wait_for_the_slip_and_surya_focus_excuse(self):
        states = [
            set(),
            {"FLAG_SURYA_APPOINTMENT_REQUESTED"},
            {"FLAG_SURYA_APPOINTMENT_REQUESTED","FLAG_SURYA_APPOINTMENT_RECEIVED"},
            {"FLAG_SURYA_FOCUS_EXCUSE"}, # An inconsistent older/debug save.
        ]
        entries = [
            "SuryaTryout_EventScript_Simi","SuryaTryout_EventScript_Ball",
            "SuryaTryout_EventScript_Score","SuryaTryout_EventScript_Reset",
            "SuryaTryout_StartOffer","SuryaTryout_Restart",
            "SuryaSecret_EventScript_Nihaal","SuryaSecret_EventScript_Crate",
            "SuryaSecret_EventScript_ShortcutLever","SuryaSecret_EventScript_Calendar",
            "SuryaSecret_EventScript_Reset",
        ]
        for flags in states:
            for entry in entries:
                with self.subTest(flags=flags,entry=entry):
                    vm = QuestVM()
                    vm.flags = flags.copy()
                    vm.run(entry)
                    self.assertEqual(vm.specials,[])
                    self.assertEqual(vm.flags,flags)
                    self.assertEqual(vm.items,set())
                    self.assertEqual(vm.log,[("SuryaTryout_Text_WaitForQuest" if entry.startswith("SuryaTryout")
                                               else "SuryaSecret_Text_NotReady")])

    def test_slip_alone_is_not_enough_but_revisiting_surya_unlocks_both_games(self):
        vm = QuestVM()
        vm.run("SuryaQuest_EventScript_Surya")
        vm.run("SuryaQuest_EventScript_Assistant")
        self.assertIn("ITEM_SURYA_APPOINTMENT_SLIP",vm.items)
        vm.run("SuryaTryout_EventScript_Simi")
        vm.run("SuryaSecret_EventScript_Nihaal")
        self.assertNotIn("SuryaTryout_ResetField",vm.specials)
        self.assertNotIn("SuryaSecret_Follow",vm.specials)
        vm.run("SuryaQuest_EventScript_Surya")
        self.assertIn("SuryaQuest_Text_PerfectFocus",vm.log)
        vm.log.clear()
        vm.run("SuryaTryout_EventScript_Simi")
        self.assertEqual(vm.log,["SuryaTryout_Text_Challenge","SuryaTryout_Text_Instructions","SuryaTryout_Text_Start"])
        self.assertIn("SuryaTryout_ResetField",vm.specials)
        vm.run("SuryaSecret_EventScript_Nihaal")
        self.assertIn("SuryaSecret_Text_NihaalIntro",vm.log)
        self.assertIn("SuryaSecret_Follow",vm.specials)

    def test_old_completion_is_preserved_without_bypassing_the_new_start_gate(self):
        vm = QuestVM()
        for suffix in ("TRYOUT_ROUND_1","TRYOUT_ROUND_2","TRYOUT_ROUND_3",
                       "CALENDAR_GATE_1","CALENDAR_GATE_2","CALENDAR_GATE_3","CALENDAR_OBTAINED"):
            vm.flags.add("FLAG_SURYA_"+suffix)
        earned = vm.flags.copy()
        for entry in ("SuryaTryout_EventScript_Simi","SuryaTryout_EventScript_Reset",
                      "SuryaSecret_EventScript_Nihaal","SuryaSecret_EventScript_Calendar"):
            vm.run(entry)
        self.assertEqual(vm.flags,earned)
        self.assertEqual(vm.specials,[])
        self.assertNotIn("FLAG_SURYA_SIMI_RECRUITED",vm.flags)
        self.assertNotIn("FLAG_SURYA_STEPH_RECRUITED",vm.flags)

    def test_simi_reveals_freshman_year_only_after_the_approving_nod(self):
        vm = self.prepare_quest()
        vm.log.clear()
        vm.run("SuryaTryout_Win")
        self.assertEqual(vm.log[:2],["SuryaTryout_Text_ThreeGoals","SuryaTryout_Text_SimiJoins"])
        self.assertIn("FLAG_SURYA_SIMI_RECRUITED",vm.flags)
        source = text("data/maps/SuryaTryout/scripts.inc")
        instructions = source.split("SuryaTryout_Text_Instructions:",1)[1].split("SuryaTryout_Text_Start:",1)[0]
        self.assertNotIn(r"\p",instructions)
        self.assertEqual(instructions.count(".string"),2)
        self.assertIn("2 minutes",instructions)
        self.assertIn("goals 1, 2, and 3, in that order.",instructions)
        challenge = source.split("SuryaTryout_Text_Challenge:",1)[1].split("SuryaTryout_Text_Instructions:",1)[0]
        self.assertIn("varsity soccer",challenge)
        self.assertIn("higher-level pursuits",challenge)
        self.assertNotIn("dropped",challenge)
        victory = source.split("SuryaTryout_Text_SimiJoins:",1)[1].split("SuryaTryout_Text_WaitForQuest:",1)[0]
        self.assertIn("freshman year.",victory)
        self.assertIn("I'll go bother him for you.",victory)

    def test_final_room_hint_is_one_short_observation_and_runs_only_once(self):
        vm = self.prepare_quest()
        vm.flags.discard("FLAG_SURYA_CALENDAR_OBTAINED")
        vm.log.clear()
        vm.run("SuryaSecret_EventScript_FinalRoomHint")
        self.assertEqual(vm.log,[]) # The earlier room's lever isn't unlocked yet.
        vm.flags.add("FLAG_SURYA_CALENDAR_GATE_2")
        vm.run("SuryaSecret_EventScript_FinalRoomHint")
        self.assertEqual(vm.log,["SuryaSecret_Text_FinalRoomHint"])
        self.assertIn("FLAG_SURYA_CALENDAR_FINAL_HINT",vm.flags)
        vm.log.clear()
        vm.run("SuryaSecret_EventScript_FinalRoomHint")
        self.assertEqual(vm.log,[])
        for blocker in ("FLAG_SURYA_CALENDAR_GATE_3","FLAG_SURYA_CALENDAR_OBTAINED"):
            vm.flags.discard("FLAG_SURYA_CALENDAR_FINAL_HINT")
            vm.flags.add(blocker)
            vm.run("SuryaSecret_EventScript_FinalRoomHint")
            self.assertEqual(vm.log,[])
            self.assertNotIn("FLAG_SURYA_CALENDAR_FINAL_HINT",vm.flags)
            vm.flags.discard(blocker)

    def test_study_explains_teamwork_without_spelling_out_the_solutions(self):
        source = text("data/scripts/surya_calendar.inc")
        def lines(label):
            tail = source.split(label+":",1)[1]
            return tail.split("\nSuryaSecret_",1)[0]
        instructions = lines("SuryaSecret_Text_Instructions")
        self.assertEqual(instructions.count(".string"),2)
        self.assertNotIn(r"\p",instructions)
        self.assertIn("Work with NIHAAL",instructions)
        self.assertIn("pressure plates",instructions)
        self.assertIn("calendar",instructions)
        second = lines("SuryaSecret_Text_SecondGate")
        self.assertIn("through the east door with you.$",second)
        for spoiler in ("crate","SQUARE","CIRCLE","third","Final room"):
            self.assertNotIn(spoiler,second)
        first = lines("SuryaSecret_Text_FirstGate")
        self.assertNotIn("blue",first)
        hint = lines("SuryaSecret_Text_FinalRoomHint")
        self.assertEqual(hint.count(".string"),2)
        self.assertIn("Three plates?",hint)
        self.assertIn("something else",hint)
        self.assertNotIn("crate",hint.lower())
        self.assertNotIn("gold SQUARE",source)
        self.assertNotIn("gold CIRCLE",source)


if __name__=="__main__":
    unittest.main()
