#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Peg lowers Speed and displays its custom message")
{
    GIVEN {
        ASSUME(MoveHasAdditionalEffectWithChance(MOVE_PEG, MOVE_EFFECT_STAT_MINUS, 100));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_PEG); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PEG, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
        MESSAGE("That was rough! The opposing Wobbuffet has a limp!");
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
    }
}

SINGLE_BATTLE_TEST("Peg's Speed drop is blocked by Shield Dust")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_VIVILLON) { Ability(ABILITY_SHIELD_DUST); }
    } WHEN {
        TURN { MOVE(player, MOVE_PEG); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PEG, player);
        HP_BAR(opponent);
        NONE_OF {
            ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
            MESSAGE("That was rough! The opposing Vivillon has a limp!");
        }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Peg shows its limp message when used by the opponent")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_NAGANADEL);
    } WHEN {
        TURN { MOVE(opponent, MOVE_PEG); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PEG, opponent);
        HP_BAR(player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
        MESSAGE("That was rough! Wobbuffet has a limp!");
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
    }
}

SINGLE_BATTLE_TEST("Peg from level 25 Naganadel lowers level 100 Mewtwo's Speed")
{
    GIVEN {
        PLAYER(SPECIES_MEWTWO) { Level(100); }
        OPPONENT(SPECIES_NAGANADEL) { Level(25); Moves(MOVE_PEG); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_PEG); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PEG, opponent);
        HP_BAR(player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
        MESSAGE("That was rough! Mewtwo has a limp!");
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
    }
}

SINGLE_BATTLE_TEST("Peg lowers Speed after Teerth's first four Pokemon faint")
{
    GIVEN {
        PLAYER(SPECIES_MEWTWO) { Level(100); }
        OPPONENT(SPECIES_CINDERACE) { Level(20); }
        OPPONENT(SPECIES_WHIMSICOTT) { Level(20); }
        OPPONENT(SPECIES_GOLDEEN) { Level(21); }
        OPPONENT(SPECIES_PIDGEY) { Level(22); }
        OPPONENT(SPECIES_NAGANADEL) { Level(25); Moves(MOVE_PEG); }
    } WHEN {
        TURN { MOVE(player, MOVE_PSYCHIC); SEND_OUT(opponent, 1); }
        TURN { MOVE(player, MOVE_PSYCHIC); SEND_OUT(opponent, 2); }
        TURN { MOVE(player, MOVE_PSYCHIC); SEND_OUT(opponent, 3); }
        TURN { MOVE(player, MOVE_PSYCHIC); SEND_OUT(opponent, 4); }
        TURN { MOVE(player, MOVE_SPLASH); MOVE(opponent, MOVE_PEG); }
    } SCENE {
        MESSAGE("That was rough! Mewtwo has a limp!");
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
    }
}
