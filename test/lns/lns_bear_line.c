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
