#include "global.h"
#include "test/battle.h"
#include "battle_main.h"
#include "battle_util.h"
#include "string_util.h"
#include "constants/hold_effects.h"

TEST("LNS: Electivire family has exact requested base stats and totals")
{
    const enum Species species[] = {SPECIES_ELEKID, SPECIES_ELECTABUZZ, SPECIES_ELECTIVIRE, SPECIES_ELECTIVIRE_MEGA};
    const u16 stats[][6] = {
        {27, 63, 18, 65, 37, 95},
        {40, 58, 32, 95, 85, 105},
        {75, 123, 67, 95, 85, 95},
        {75, 167, 100, 85, 85, 128},
    };
    const u16 totals[] = {305, 415, 540, 640};
    for (u32 i = 0; i < ARRAY_COUNT(species); i++)
    {
        const struct SpeciesInfo *s = &gSpeciesInfo[species[i]];
        EXPECT_EQ(s->baseHP, stats[i][0]);
        EXPECT_EQ(s->baseAttack, stats[i][1]);
        EXPECT_EQ(s->baseDefense, stats[i][2]);
        EXPECT_EQ(s->baseSpAttack, stats[i][3]);
        EXPECT_EQ(s->baseSpDefense, stats[i][4]);
        EXPECT_EQ(s->baseSpeed, stats[i][5]);
        EXPECT_EQ(s->baseHP + s->baseAttack + s->baseDefense + s->baseSpAttack + s->baseSpDefense + s->baseSpeed, totals[i]);
    }
    EXPECT_EQ(gSpeciesInfo[SPECIES_ELECTIVIRE].abilities[0], ABILITY_MOTOR_DRIVE);
    for (u32 i = 0; i < 3; i++)
        EXPECT_EQ(gSpeciesInfo[SPECIES_ELECTIVIRE_MEGA].abilities[i], ABILITY_DREAMERS_COURAGE);
}

TEST("LNS: Dreamer's Courage has an appended ID and its complete display name")
{
    const u8 expectedName[] = _("Dreamer's Courage");
    EXPECT_EQ(ABILITY_AURA_GUARD, 319);
    EXPECT_EQ(ABILITY_DREAMERS_COURAGE, 320);
    EXPECT_EQ(ABILITIES_COUNT, 322);
    EXPECT_EQ(StringCompare(gAbilitiesInfo[ABILITY_DREAMERS_COURAGE].name, expectedName), 0);
}

SINGLE_BATTLE_TEST("LNS: Dreamer's Courage activates on Mega Evolution even when already asleep")
{
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE) {
            Ability(ABILITY_MOTOR_DRIVE); Item(ITEM_ELECTIVIRITE);
            Status1(STATUS1_SLEEP_TURN(3));
        }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->ability, ABILITY_DREAMERS_COURAGE);
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, STATUS1_SLEEP_TURN(2));
    }
}

SINGLE_BATTLE_TEST("LNS: Dreamer's Courage acts asleep and loses Attack boost on natural waking")
{
    s16 sleepingDamage, sleepingDamage2, awakeDamage;
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE_MEGA) {
            Ability(ABILITY_DREAMERS_COURAGE); Attack(100); Speed(100);
            Status1(STATUS1_SLEEP_TURN(3));
        }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1000); MaxHP(1000); Defense(100); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &sleepingDamage);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &sleepingDamage2);
        MESSAGE("Electivire woke up!");
        STATUS_ICON(player, none: TRUE);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &awakeDamage);
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, 0);
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
        EXPECT_EQ(GetBattlerTotalSpeedStat(0, ABILITY_DREAMERS_COURAGE, HOLD_EFFECT_NONE), 100);
        EXPECT_EQ(sleepingDamage, sleepingDamage2);
        EXPECT_MUL_EQ(awakeDamage, Q_4_12(1.5), sleepingDamage);
    }
}

SINGLE_BATTLE_TEST("LNS: Dreamer's Courage boosts Speed by 50 percent only while asleep")
{
    bool32 asleep;
    PARAMETRIZE { asleep = FALSE; }
    PARAMETRIZE { asleep = TRUE; }
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE_MEGA) {
            Ability(ABILITY_DREAMERS_COURAGE); Speed(100);
            Status1(asleep ? STATUS1_SLEEP_TURN(3) : STATUS1_NONE);
        }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(140); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        if (asleep) {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        } else {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
            ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        }
    } THEN {
        EXPECT_EQ(GetBattlerTotalSpeedStat(0, ABILITY_DREAMERS_COURAGE, HOLD_EFFECT_NONE), asleep ? 150 : 100);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("LNS: Dreamer's Courage does not boost special attacks", s16 damage)
{
    bool32 asleep;
    PARAMETRIZE { asleep = FALSE; }
    PARAMETRIZE { asleep = TRUE; }
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE_MEGA) {
            Ability(ABILITY_DREAMERS_COURAGE);
            Status1(asleep ? STATUS1_SLEEP_TURN(3) : STATUS1_NONE);
        }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SWIFT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWIFT, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_NE(results[0].damage, 0);
    }
}

SINGLE_BATTLE_TEST("LNS: Dreamer's Courage preserves ordinary sleep for other abilities")
{
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE) { Ability(ABILITY_MOTOR_DRIVE); Status1(STATUS1_SLEEP_TURN(3)); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        MESSAGE("Electivire is fast asleep.");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, STATUS1_SLEEP_TURN(2));
    }
}

SINGLE_BATTLE_TEST("LNS: Dreamer's Courage allows every hit of a sleeping multi-hit move")
{
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE_MEGA) {
            Ability(ABILITY_DREAMERS_COURAGE); Status1(STATUS1_SLEEP_TURN(3));
        }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1000); MaxHP(1000); }
    } WHEN {
        TURN { MOVE(player, MOVE_DOUBLE_KICK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DOUBLE_KICK, player);
        HP_BAR(opponent);
        HP_BAR(opponent);
        MESSAGE("The Pokémon was hit 2 times!");
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, STATUS1_SLEEP_TURN(2));
    }
}

SINGLE_BATTLE_TEST("LNS: Dreamer's Courage does not cancel a sleeping multi-turn chain")
{
    s16 firstDamage, secondDamage;
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE_MEGA) {
            Ability(ABILITY_DREAMERS_COURAGE); Status1(STATUS1_SLEEP_TURN(3));
        }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1000); MaxHP(1000); }
    } WHEN {
        TURN { MOVE(player, MOVE_ROLLOUT); }
        TURN { SKIP_TURN(player); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ROLLOUT, player);
        HP_BAR(opponent, captureDamage: &firstDamage);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ROLLOUT, player);
        HP_BAR(opponent, captureDamage: &secondDamage);
    } THEN {
        EXPECT_MUL_EQ(firstDamage, Q_4_12(2.0), secondDamage);
    }
}

SINGLE_BATTLE_TEST("LNS: Neutralizing Gas suppresses Dreamer's Courage and restores sleep prevention")
{
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE_MEGA) {
            Ability(ABILITY_DREAMERS_COURAGE); Speed(100); Status1(STATUS1_SLEEP_TURN(3));
        }
        OPPONENT(SPECIES_WEEZING) { Ability(ABILITY_NEUTRALIZING_GAS); Speed(50); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_NEUTRALIZING_GAS);
        MESSAGE("Electivire is fast asleep.");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
    } THEN {
        EXPECT_NE(GetBattlerAbility(0), ABILITY_DREAMERS_COURAGE);
        EXPECT_EQ(GetBattlerTotalSpeedStat(0, GetBattlerAbility(0), HOLD_EFFECT_NONE), 100);
    }
}

SINGLE_BATTLE_TEST("LNS: an external wake-up immediately removes Dreamer's Courage boosts", s16 damage)
{
    bool32 asleep;
    PARAMETRIZE { asleep = FALSE; }
    PARAMETRIZE { asleep = TRUE; }
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE_MEGA) {
            Ability(ABILITY_DREAMERS_COURAGE); Speed(100); HP(1000); MaxHP(1000);
            Status1(asleep ? STATUS1_SLEEP_TURN(3) : STATUS1_NONE);
        }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(200); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_WAKE_UP_SLAP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WAKE_UP_SLAP, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, 0);
        EXPECT_EQ(GetBattlerTotalSpeedStat(0, ABILITY_DREAMERS_COURAGE, HOLD_EFFECT_NONE), 100);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("LNS: Dreamer's Courage works with Rest and keeps normal sleep duration")
{
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE_MEGA) {
            Ability(ABILITY_DREAMERS_COURAGE); HP(50); MaxHP(100);
        }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REST); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REST, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, STATUS1_SLEEP_TURN(2));
    }
}

SINGLE_BATTLE_TEST("LNS: Dreamer's Courage retains Sleep Talk's normal behavior")
{
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE_MEGA) {
            Ability(ABILITY_DREAMERS_COURAGE); Status1(STATUS1_SLEEP_TURN(3));
            Moves(MOVE_SLEEP_TALK, MOVE_SCRATCH, MOVE_FLY, MOVE_DIG);
        }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SLEEP_TALK); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SLEEP_TALK, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, STATUS1_SLEEP_TURN(2));
    }
}
