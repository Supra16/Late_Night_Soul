"""Exact Electivire-line rebalance and sleep-only ability wiring."""
from pathlib import Path
import re
import unittest

ROOT=Path(__file__).resolve().parents[2]


def text(path):
    return (ROOT/path).read_text(encoding="utf-8")


def species(name):
    return text("src/data/pokemon/species_info/gen_1_families.h").split(
        f"[SPECIES_{name}] =",1)[1].split("\n    },",1)[0]


def stats(name):
    values=[]
    for field in ("baseHP","baseAttack","baseDefense","baseSpAttack","baseSpDefense","baseSpeed"):
        expr=re.search(rf"\.{field}\s*=\s*(.*?),",species(name)).group(1)
        modern=re.search(r"\?\s*(\d+)\s*:",expr)
        values.append(int(modern.group(1) if modern else expr))
    return values


class DreamersCourageTests(unittest.TestCase):
    def test_exact_bsts_and_requested_distributions(self):
        expected={
            "ELEKID":([27,63,18,65,37,95],305),
            "ELECTABUZZ":([40,58,32,95,85,105],415),
            "ELECTIVIRE":([75,123,67,95,85,95],540),
            "ELECTIVIRE_MEGA":([75,167,100,85,85,128],640),
        }
        for name,(values,total) in expected.items():
            self.assertEqual(stats(name),values)
            self.assertEqual(sum(stats(name)),total)

    def test_lowest_three_stats_only_and_confirmed_elekid_rounding(self):
        self.assertEqual([a-b for a,b in zip([45,63,37,65,55,95],stats("ELEKID"))],
                         [18,0,19,0,18,0])
        self.assertEqual([a-b for a,b in zip([65,83,57,95,85,105],stats("ELECTABUZZ"))],
                         [25,25,25,0,0,0])

    def test_mega_adds_100_and_transfers_ten_special_attack_to_attack(self):
        base=stats("ELECTIVIRE")
        mega=stats("ELECTIVIRE_MEGA")
        self.assertEqual([b-a for a,b in zip(base,mega)],[0,44,33,-10,0,33])
        self.assertEqual(sum(mega)-sum(base),100)

    def test_new_ability_is_mega_only_and_ids_are_not_reused(self):
        ability=text("include/constants/abilities.h")
        self.assertIn("ABILITY_AURA_GUARD = 319",ability)
        self.assertIn("ABILITY_DREAMERS_COURAGE = 320",ability)
        self.assertEqual(species("ELECTIVIRE_MEGA").count("ABILITY_DREAMERS_COURAGE"),3)
        for name in ("ELEKID","ELECTABUZZ","ELECTIVIRE"):
            self.assertNotIn("ABILITY_DREAMERS_COURAGE",species(name))
        self.assertIn("ABILITY_MOTOR_DRIVE",species("ELECTIVIRE"))

    def test_display_name_fits_without_truncating_the_apostrophe_or_space(self):
        limit=int(re.search(r"#define ABILITY_NAME_LENGTH\s+(\d+)",
                            text("include/constants/global.h")).group(1))
        self.assertGreaterEqual(limit,len("Dreamer's Courage"))
        self.assertIn('.name = _("Dreamer\'s Courage")',text("src/data/abilities.h"))

    def test_sleep_action_bypass_does_not_replace_sleep_countdown_or_special_sleep_moves(self):
        native=text("src/battle_move_resolution.c")
        sleep=native.split("static enum CancelerResult CancelerAsleepOrFrozen",1)[1].split(
            "static enum CancelerResult CancelerObedience",1)[0]
        self.assertIn("status1 -= toSub",sleep)
        self.assertIn("BattleScript_MoveUsedWokeUp",sleep)
        self.assertIn("cv->moveEffect == EFFECT_SNORE",sleep)
        self.assertIn("cv->moveEffect == EFFECT_SLEEP_TALK",sleep)
        self.assertIn("cv->abilities[cv->battlerAtk] == ABILITY_DREAMERS_COURAGE",sleep)
        self.assertIn("RecordAbilityBattle(cv->battlerAtk, ABILITY_DREAMERS_COURAGE)",sleep)

    def test_bonuses_use_sleep_and_effective_ability_not_persistent_stat_stages(self):
        speed=text("src/battle_main.c").split("u32 GetBattlerTotalSpeedStat",1)[1].split(
            "s32 GetChosenMovePriority",1)[0]
        self.assertIn("ABILITY_DREAMERS_COURAGE && (gBattleMons[battler].status1 & STATUS1_SLEEP)",speed)
        attack=text("src/battle_util.c").split("case ABILITY_DREAMERS_COURAGE:",1)[1].split("break;",1)[0]
        self.assertIn("STATUS1_SLEEP",attack)
        self.assertIn("IsBattleMovePhysical(move)",attack)
        self.assertIn("UQ_4_12(1.5)",attack)
        self.assertNotIn("statStages",attack)

    def test_ai_knows_usable_moves_and_multihit_does_not_stop_after_first_hit(self):
        ai=text("src/battle_ai_util.c")
        self.assertIn("gAiLogicData->abilities[battler] == ABILITY_DREAMERS_COURAGE",ai)
        multi=text("src/battle_move_resolution.c").split(
            "enum BattleMoveEffects chosenEffect = GetMoveEffect(gChosenMove)",1)[1]
        self.assertIn("cv->abilities[cv->battlerAtk] == ABILITY_DREAMERS_COURAGE",multi)

    def test_evolutions_and_rest_learnset_and_gift_moveset(self):
        self.assertIn(".evolutions = EVOLUTION({EVO_LEVEL, 16, SPECIES_ELECTABUZZ})",species("ELEKID"))
        buzz=species("ELECTABUZZ")
        self.assertIn(".evolutions = EVOLUTION({EVO_LEVEL, 36, SPECIES_ELECTIVIRE})",buzz)
        self.assertNotIn("EVO_TRADE",buzz)
        self.assertNotIn("EVO_ITEM, ITEM_ELECTIRIZER",buzz)
        learnset=text("src/data/pokemon/level_up_learnsets/gen_9.h").split(
            "static const struct LevelUpMove sElectivireLevelUpLearnset[] = {",1)[1].split("LEVEL_UP_END",1)[0]
        self.assertIn("LEVEL_UP_MOVE( 0, MOVE_REST)",learnset)
        gift=text("data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc").split(
            "LateNight_EventScript_GiveElectivireMon::",1)[1].split("return",1)[0]
        self.assertIn("move4=MOVE_REST",gift)


if __name__=="__main__":
    unittest.main()
