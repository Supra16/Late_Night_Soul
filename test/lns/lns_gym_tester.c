// Late Night Soul: the Gym Tester's lab team (data/scripts/gym_tester.inc).
#include "global.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/battle.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"

// Runs the tester's real team-giving script on a full party: the old six go to the
// PC and the party becomes exactly BEARTIC (holding the ICEBEARDITE), ALAKAZAM, GLACIARR.
TEST("LNS: the lab tester's team is exactly BEARTIC, ALAKAZAM and GLACIARR")
{
    u32 i;

    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
    );
    EXPECT_EQ(CalculatePlayerPartyCount(), PARTY_SIZE);

    RUN_OVERWORLD_SCRIPT(
        call GymTester_EventScript_GiveLabTeam;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_BEARTIC);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_ICEBEARDITE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_ALAKAZAM);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_SPECIES), SPECIES_GLACIARR);
    for (i = 3; i < PARTY_SIZE; i++)
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES), SPECIES_NONE);
    EXPECT_EQ(CountStorageNonEggMons(), PARTY_SIZE);
    EXPECT(CheckBagHasItem(ITEM_MEGA_RING, 1));
}

TEST("LNS: the Flygon tester gives a Mega-ready lead and reuses it on a rematch")
{
    struct Pokemon *lead = &gParties[B_TRAINER_PLAYER][0];

    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_WOBBUFFET, 5;
        call GymTester_EventScript_PrepareFlygon;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    EXPECT_EQ(GetMonData(lead, MON_DATA_SPECIES), SPECIES_FLYGON);
    EXPECT_EQ(GetMonData(lead, MON_DATA_HELD_ITEM), ITEM_FLYGONITE);
    EXPECT_EQ(GetMonData(lead, MON_DATA_MOVE1), MOVE_QUIVER_DANCE);
    EXPECT_EQ(GetMonData(lead, MON_DATA_MOVE2), MOVE_EARTH_POWER);
    EXPECT_EQ(GetMonData(lead, MON_DATA_MOVE3), MOVE_DRAGON_PULSE);
    EXPECT_EQ(GetMonData(lead, MON_DATA_MOVE4), MOVE_BUG_BUZZ);
    EXPECT(CheckBagHasItem(ITEM_MEGA_RING, 1));

    RUN_OVERWORLD_SCRIPT(
        call GymTester_EventScript_PrepareFlygon;
    );
    EXPECT_EQ(CalculatePlayerPartyCount(), 2);
    EXPECT_EQ(GetMonData(lead, MON_DATA_SPECIES), SPECIES_FLYGON);
}

TEST("LNS: Supra's tester upgrades an existing Flygon and Arcanine to level 100")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_WOBBUFFET, 5;
        call GymTester_EventScript_PrepareFlygon;
        givemon SPECIES_ARCANINE, 60, move1=MOVE_FLAMETHROWER, move2=MOVE_EXTREME_SPEED, move3=MOVE_CRUNCH, move4=MOVE_WILL_O_WISP;
        call GymTester_EventScript_PrepareSupraTeam;
        call GymTester_EventScript_PrepareSupraTeam;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_FLYGON);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_LEVEL), 100);
    EXPECT_EQ(GetMonData(&party[1], MON_DATA_LEVEL), 5);
    EXPECT_EQ(GetMonData(&party[2], MON_DATA_SPECIES), SPECIES_ARCANINE);
    EXPECT_EQ(GetMonData(&party[2], MON_DATA_LEVEL), 100);
}

SINGLE_BATTLE_TEST("LNS: Flygonite Mega Evolves Flygon during Quiver Dance")
{
    GIVEN {
        PLAYER(SPECIES_FLYGON) { Item(ITEM_FLYGONITE); Moves(MOVE_QUIVER_DANCE); }
        OPPONENT(SPECIES_UMBREON);
    } WHEN {
        TURN { MOVE(player, MOVE_QUIVER_DANCE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_QUIVER_DANCE, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_FLYGON_MEGA);
        EXPECT_EQ(player->ability, ABILITY_SAND_SHIELD);
        EXPECT_EQ(GetSpeciesType(player->species, 0), TYPE_BUG);
        EXPECT_EQ(GetSpeciesType(player->species, 1), TYPE_DRAGON);
        EXPECT_EQ(GetSpeciesBaseStatTotal(SPECIES_TRAPINCH), 305);
        EXPECT_EQ(GetSpeciesBaseStatTotal(SPECIES_VIBRAVA), 415);
        EXPECT_EQ(GetSpeciesBaseStatTotal(SPECIES_FLYGON), 540);
        EXPECT_EQ(GetSpeciesBaseStatTotal(SPECIES_FLYGON_MEGA), 640);
        EXPECT_EQ(GetSpeciesBaseAttack(SPECIES_FLYGON_MEGA), 115);
        EXPECT_EQ(GetSpeciesBaseSpAttack(SPECIES_FLYGON_MEGA), 135);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_FLYGON);
    }
}

SINGLE_BATTLE_TEST("LNS: Sand Shield grants Ground immunity and allows critical hits")
{
    GIVEN {
        PLAYER(SPECIES_FLYGON_MEGA);
        OPPONENT(SPECIES_MEOWSCARADA) { Moves(MOVE_MUD_SLAP, MOVE_FLOWER_TRICK); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_MUD_SLAP); }
        TURN { MOVE(opponent, MOVE_FLOWER_TRICK); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_SAND_SHIELD);
        MESSAGE("It doesn't affect Flygon…");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLOWER_TRICK, opponent);
        HP_BAR(player);
        MESSAGE("A critical hit!");
    }
}

SINGLE_BATTLE_TEST("LNS: Sand Shield grants a 1.5x Ground STAB bonus", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_SAND_SHIELD; }
    PARAMETRIZE { ability = ABILITY_LEVITATE; }
    GIVEN {
        PLAYER(SPECIES_FLYGON_MEGA) { Ability(ability); Moves(MOVE_EARTH_POWER); }
        OPPONENT(SPECIES_SHUCKLE);
    } WHEN {
        TURN { MOVE(player, MOVE_EARTH_POWER); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].damage, UQ_4_12(1.5), results[0].damage);
    }
}
