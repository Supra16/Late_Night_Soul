// Late Night Soul: Rotom Saksham, SAKSHAM's final PokAcmon (data/maps/SakshamLabProto).
#include "global.h"
#include "test/test.h"
#include "test/battle.h"
#include "test/overworld_script.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "item.h"
#include "lns_trainer_custom.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "string_util.h"
#include "constants/abilities.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/species.h"

TEST("LNS: Rotom Saksham is a standalone Rotom species with its own art")
{
    const struct SpeciesInfo *saksham = &gSpeciesInfo[SPECIES_ROTOM_SAKSHAM];
    const struct SpeciesInfo *rotom = &gSpeciesInfo[SPECIES_ROTOM];

    EXPECT_EQ(SPECIES_ROTOM_SAKSHAM, 1577);
    EXPECT_EQ((u32)saksham->natDexNum, (u32)rotom->natDexNum);
    EXPECT(StringCompare(saksham->speciesName, COMPOUND_STRING("Sakbot")) == 0);
    EXPECT_EQ(saksham->types[0], TYPE_ELECTRIC);
    EXPECT_EQ(saksham->types[1], TYPE_GHOST);
    EXPECT_EQ(saksham->abilities[0], ABILITY_LEVITATE);
    EXPECT_EQ(saksham->baseHP, 50);
    EXPECT_EQ(saksham->baseAttack, 65);
    EXPECT_EQ(saksham->baseDefense, 107);
    EXPECT_EQ(saksham->baseSpeed, 86);
    EXPECT_EQ(saksham->baseSpAttack, 105);
    EXPECT_EQ(saksham->baseSpDefense, 107);
    EXPECT_EQ(saksham->frontPicSize, MON_COORDS_SIZE(64, 64));
    EXPECT_EQ(saksham->backPicSize, MON_COORDS_SIZE(64, 64));
    EXPECT_EQ(saksham->frontPicYOffset, 0);
    EXPECT_EQ(saksham->backPicYOffset, 0);
    EXPECT_EQ((u32)saksham->iconPalIndex, 0);
    EXPECT(saksham->frontPic != NULL);
    EXPECT(saksham->backPic != NULL);
    EXPECT(saksham->palette != NULL);
    EXPECT(saksham->iconSprite != NULL);
    EXPECT(saksham->frontPic != rotom->frontPic);
    EXPECT(saksham->backPic != rotom->backPic);
    EXPECT(saksham->iconSprite != rotom->iconSprite);
    // Standalone species: no appliance form change table.
    EXPECT(saksham->formSpeciesIdTable == NULL);
    EXPECT(saksham->formChangeTable == NULL);
    EXPECT(saksham->levelUpLearnset == rotom->levelUpLearnset);
    EXPECT(saksham->teachableLearnset == rotom->teachableLearnset);
}

TEST("LNS: Rotom Saksham's send-out line is for SAKSHAM's Rotom only")
{
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    gBattlerPositions[0] = B_POSITION_PLAYER_LEFT;
    gBattlerPositions[1] = B_POSITION_OPPONENT_LEFT;
    TRAINER_BATTLE_PARAM.opponentA = TRAINER_FLANNERY_1;
    gBattleMons[1].species = SPECIES_ROTOM_SAKSHAM;
    gBattleMons[0].species = SPECIES_ROTOM_SAKSHAM;

    EXPECT(LNS_IsSakshamRotomSendOut(B_BATTLER_1));
    EXPECT(!LNS_IsSakshamRotomSendOut(B_BATTLER_0));

    gBattleMons[1].species = SPECIES_ROTOM;
    EXPECT(!LNS_IsSakshamRotomSendOut(B_BATTLER_1));

    gBattleMons[1].species = SPECIES_ROTOM_SAKSHAM;
    gBattleTypeFlags = 0;
    EXPECT(!LNS_IsSakshamRotomSendOut(B_BATTLER_1));

    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    TRAINER_BATTLE_PARAM.opponentA = TRAINER_NORMAN_1;
    EXPECT(!LNS_IsSakshamRotomSendOut(B_BATTLER_1));
}

TEST("LNS: the Saksham lab party shortcut spares SAKSHAM's full team")
{
    struct WarpData saved = gSaveBlock1Ptr->location;
    u32 i;

    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
    );
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_SAKSHAM_LAB_PROTO);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SAKSHAM_LAB_PROTO);

    // Everyone else in the lab still sends out only their first PokAcmon.
    LNS_TryShortenTestParty(gParties[B_TRAINER_PLAYER], TRAINER_CINDY_2);
    EXPECT_EQ(CalculatePlayerPartyCount(), 1);

    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
    );
    // SAKSHAM keeps all six so his Rotom Saksham can be sent out last.
    LNS_TryShortenTestParty(gParties[B_TRAINER_PLAYER], TRAINER_FLANNERY_1);
    EXPECT_EQ(CalculatePlayerPartyCount(), PARTY_SIZE);
    for (i = 0; i < PARTY_SIZE; i++)
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES), SPECIES_WOBBUFFET);

    gSaveBlock1Ptr->location = saved;
    ZeroPlayerPartyMons();
}
