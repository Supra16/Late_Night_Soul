#include "global.h"
#include "test/battle.h"

// Late Night Soul: the bear line. Cubchoo -> GLACIARR (Lv 20) -> Beartic (Lv 37);
// Beartic holding the ICEBEARDITE Mega Evolves into ICEBEARD.

SINGLE_BATTLE_TEST("LNS: Beartic holding the ICEBEARDITE Mega Evolves into ICEBEARD")
{
    GIVEN {
        PLAYER(SPECIES_BEARTIC) { Item(ITEM_ICEBEARDITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_ICEBEARD);
        EXPECT_EQ(player->ability, ABILITY_IRON_FIST);
        EXPECT_EQ(GetSpeciesType(SPECIES_ICEBEARD, 1), TYPE_FIGHTING);
    }
}

TEST("LNS: Cubchoo evolves into GLACIARR at 20, GLACIARR into Beartic at 37")
{
    const struct Evolution *cubchoo = GetSpeciesEvolutions(SPECIES_CUBCHOO);
    const struct Evolution *glaciarr = GetSpeciesEvolutions(SPECIES_GLACIARR);

    EXPECT_EQ(cubchoo[0].method, EVO_LEVEL);
    EXPECT_EQ(cubchoo[0].param, 20);
    EXPECT_EQ(cubchoo[0].targetSpecies, SPECIES_GLACIARR);
    EXPECT_EQ(cubchoo[1].method, EVOLUTIONS_END);
    EXPECT_EQ(glaciarr[0].param, 37);
    EXPECT_EQ(glaciarr[0].targetSpecies, SPECIES_BEARTIC);
    EXPECT(GetSpeciesEvolutions(SPECIES_BEARTIC) == NULL
        || GetSpeciesEvolutions(SPECIES_BEARTIC)[0].method == EVOLUTIONS_END);
}

// The lab tester's BEARTIC holds the ICEBEARDITE. It must stay BEARTIC until the
// player chooses Mega Evolution, and be BEARTIC again after the battle.
SINGLE_BATTLE_TEST("LNS: Beartic holding the ICEBEARDITE stays Beartic unless the player Mega Evolves")
{
    GIVEN {
        PLAYER(SPECIES_BEARTIC) { Item(ITEM_ICEBEARDITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        NONE_OF { ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_BEARTIC);
    }
}

SINGLE_BATTLE_TEST("LNS: Beartic Mega Evolves on the turn the player chooses it, and reverts after battle")
{
    GIVEN {
        PLAYER(SPECIES_BEARTIC) { Item(ITEM_ICEBEARDITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        MESSAGE("Beartic used Celebrate!");
        MESSAGE("The opposing Wobbuffet used Celebrate!");
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        MESSAGE("Beartic has Mega Evolved into Mega ICEBEARD!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_ICEBEARD);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_BEARTIC);
    }
}
