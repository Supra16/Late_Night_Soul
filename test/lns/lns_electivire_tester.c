#include "global.h"
#include "test/battle.h"
#include "electivire_tester.h"
#include "overworld.h"
#include "constants/event_objects.h"
#include "constants/opponents.h"

TEST("LNS: home Mega tester uses a safe existing trainer slot and appended object ID")
{
    const struct MapHeader *house = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F), MAP_NUM(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F));
    EXPECT_EQ(TRAINER_ELECTIVIRE_TESTER, 876);
    EXPECT(TRAINER_ELECTIVIRE_TESTER < TRAINERS_COUNT);
    EXPECT(TRAINERS_COUNT <= MAX_TRAINERS_COUNT);
    EXPECT_EQ(LOCALID_HOME_ELECTIVIRE_TESTER, 9);
    EXPECT_EQ(house->events->objectEventCount, 9);
    EXPECT_EQ(house->events->objectEvents[8].localId, 9);
    EXPECT_EQ(house->events->objectEvents[8].x, 7);
    EXPECT_EQ(house->events->objectEvents[8].y, 6);
    EXPECT_EQ(house->events->objectEvents[8].flagId, 0);
}

TEST("LNS: home Mega tester template migration ignores other maps")
{
    s8 group = gSaveBlock1Ptr->location.mapGroup, num = gSaveBlock1Ptr->location.mapNum;
    struct ObjectEventTemplate saved = gSaveBlock1Ptr->objectEventTemplates[8];
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_OLDALE_TOWN);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_OLDALE_TOWN);
    gSaveBlock1Ptr->objectEventTemplates[8].localId = 42;
    ElectivireTester_EnsureObject();
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[8].localId, 42);
    gSaveBlock1Ptr->objectEventTemplates[8] = saved;
    gSaveBlock1Ptr->location.mapGroup = group;
    gSaveBlock1Ptr->location.mapNum = num;
}

TEST("LNS: upstairs preview trainer is beside the scientists with a unique local ID")
{
    const struct MapHeader *room = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F), MAP_NUM(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F));
    EXPECT_EQ(room->events->objectEventCount, 19);
    EXPECT_EQ(LOCALID_BEDROOM_ELECTIVIRE_TESTER, 19);
    EXPECT_EQ(room->events->objectEvents[18].localId, LOCALID_BEDROOM_ELECTIVIRE_TESTER);
    EXPECT_EQ(room->events->objectEvents[18].x, 6);
    EXPECT_EQ(room->events->objectEvents[18].y, 3);
    EXPECT_EQ(room->events->objectEvents[18].flagId, 0);
    EXPECT(LOCALID_BEDROOM_ELECTIVIRE_TESTER != LOCALID_HOME_ELECTIVIRE_TESTER);
}

AI_SINGLE_BATTLE_TEST("LNS: Tech Girl's single Electivire configuration automatically Mega Evolves on turn one")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_BASIC_TRAINER);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_ELECTIVIRE) { Level(100); Item(ITEM_ELECTIVIRITE); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, opponent);
    } THEN {
        EXPECT_EQ(opponent->species, SPECIES_ELECTIVIRE_MEGA);
    }
}

TEST("LNS: Tech Girl remains only in May's bedroom after Brendan's tech trainers were removed")
{
    const struct MapHeader *brendan = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F), MAP_NUM(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F));
    const struct MapHeader *may = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_LITTLEROOT_TOWN_MAYS_HOUSE_2F), MAP_NUM(MAP_LITTLEROOT_TOWN_MAYS_HOUSE_2F));
    u32 i, found = 0;
    for (i = 0; i < brendan->events->objectEventCount; i++)
    {
        if (brendan->events->objectEvents[i].graphicsId == OBJ_EVENT_GFX_TECH_TRAINER_F
            || brendan->events->objectEvents[i].graphicsId == OBJ_EVENT_GFX_TECH_TRAINER_M)
            found = 1;
    }
    EXPECT_EQ(found, 0);
    EXPECT_EQ(LOCALID_MAYS_BEDROOM_TECH_GIRL, 19);
    EXPECT_EQ(may->events->objectEvents[18].localId, 19);
    EXPECT_EQ(may->events->objectEvents[18].graphicsId, OBJ_EVENT_GFX_TECH_TRAINER_F);
    EXPECT_EQ(TRAINER_TECH_TRAINER_F, 886);
}
