#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "field_specials.h"
#include "constants/flags.h"
#include "constants/event_objects.h"
#include "constants/vars.h"

TEST("LNS: Oldale roadblock cleanup updates old templates without skipping the adventure")
{
    struct ObjectEventTemplate oldMan = gSaveBlock1Ptr->objectEventTemplates[2];
    struct ObjectEventTemplate oldClerk = gSaveBlock1Ptr->objectEventTemplates[1];
    s8 oldNum = gSaveBlock1Ptr->location.mapNum, oldGroup = gSaveBlock1Ptr->location.mapGroup;
    u16 oldState = VarGet(VAR_OLDALE_TOWN_STATE);
    bool32 oldHide = FlagGet(FLAG_HIDE_OLDALE_FOOTPRINTS_MAN);
    bool32 oldAdventure = FlagGet(FLAG_ADVENTURE_STARTED);
    s16 oldX = gSaveBlock1Ptr->pos.x, oldY = gSaveBlock1Ptr->pos.y;
    gSaveBlock1Ptr->objectEventTemplates[2] = (struct ObjectEventTemplate){
        .localId = LOCALID_FOOTPRINTS_MAN, .x = 1, .y = 11, .flagId = 0,
    };
    gSaveBlock1Ptr->objectEventTemplates[1] = (struct ObjectEventTemplate){
        .localId = LOCALID_OLDALE_MART_EMPLOYEE, .x = 13, .y = 14, .flagId = 0,
    };
    FlagClear(FLAG_HIDE_OLDALE_FOOTPRINTS_MAN);
    VarSet(VAR_OLDALE_TOWN_STATE, 0);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_LITTLEROOT_TOWN);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_LITTLEROOT_TOWN);
    OldaleTown_ClearRoadblock();
    EXPECT(!FlagGet(FLAG_HIDE_OLDALE_FOOTPRINTS_MAN));
    EXPECT_EQ(VarGet(VAR_OLDALE_TOWN_STATE), 0);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_OLDALE_TOWN);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_OLDALE_TOWN);
    OldaleTown_ClearRoadblock();
    OldaleTown_ClearRoadblock(); // Returning from menus remains harmless.
    EXPECT(FlagGet(FLAG_HIDE_OLDALE_FOOTPRINTS_MAN));
    EXPECT_EQ(VarGet(VAR_OLDALE_TOWN_STATE), 1);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[2].flagId, FLAG_HIDE_OLDALE_FOOTPRINTS_MAN);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[1].flagId, 0);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[1].x, 13);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[1].y, 14);
    EXPECT_EQ(FlagGet(FLAG_ADVENTURE_STARTED), oldAdventure);
    EXPECT_EQ(gSaveBlock1Ptr->pos.x, oldX);
    EXPECT_EQ(gSaveBlock1Ptr->pos.y, oldY);
    gSaveBlock1Ptr->objectEventTemplates[2] = oldMan;
    gSaveBlock1Ptr->objectEventTemplates[1] = oldClerk;
    gSaveBlock1Ptr->location.mapNum = oldNum;
    gSaveBlock1Ptr->location.mapGroup = oldGroup;
    VarSet(VAR_OLDALE_TOWN_STATE, oldState);
    if (!oldHide)
        FlagClear(FLAG_HIDE_OLDALE_FOOTPRINTS_MAN);
}
