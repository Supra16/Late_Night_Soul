#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "field_specials.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/vars.h"

TEST("LNS: Petalburg roadblock cleanup preserves story and unrelated templates")
{
    struct ObjectEventTemplate oldBoy = gSaveBlock1Ptr->objectEventTemplates[7];
    struct ObjectEventTemplate oldScott = gSaveBlock1Ptr->objectEventTemplates[8];
    s8 oldNum = gSaveBlock1Ptr->location.mapNum, oldGroup = gSaveBlock1Ptr->location.mapGroup;
    bool32 oldHide = FlagGet(FLAG_HIDE_PETALBURG_GYM_BOY);
    u16 cityState = VarGet(VAR_PETALBURG_CITY_STATE);
    u16 gymState = VarGet(VAR_PETALBURG_GYM_STATE);
    u16 scottState = VarGet(VAR_SCOTT_PETALBURG_ENCOUNTER);
    s16 oldX = gSaveBlock1Ptr->pos.x, oldY = gSaveBlock1Ptr->pos.y;
    gSaveBlock1Ptr->objectEventTemplates[7] = (struct ObjectEventTemplate){
        .localId = LOCALID_GYM_BOY, .x = 5, .y = 11, .flagId = 0,
    };
    gSaveBlock1Ptr->objectEventTemplates[8] = (struct ObjectEventTemplate){
        .localId = LOCALID_PETALBURG_SCOTT, .x = 13, .y = 12,
        .flagId = FLAG_HIDE_PETALBURG_CITY_SCOTT,
    };
    FlagClear(FLAG_HIDE_PETALBURG_GYM_BOY);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_OLDALE_TOWN);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_OLDALE_TOWN);
    PetalburgCity_ClearRoadblock();
    EXPECT(!FlagGet(FLAG_HIDE_PETALBURG_GYM_BOY));
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[7].flagId, 0);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_PETALBURG_CITY);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_PETALBURG_CITY);
    PetalburgCity_ClearRoadblock();
    PetalburgCity_ClearRoadblock();
    EXPECT(FlagGet(FLAG_HIDE_PETALBURG_GYM_BOY));
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[7].flagId, FLAG_HIDE_PETALBURG_GYM_BOY);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[8].flagId, FLAG_HIDE_PETALBURG_CITY_SCOTT);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[8].x, 13);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[8].y, 12);
    EXPECT_EQ(VarGet(VAR_PETALBURG_CITY_STATE), cityState);
    EXPECT_EQ(VarGet(VAR_PETALBURG_GYM_STATE), gymState);
    EXPECT_EQ(VarGet(VAR_SCOTT_PETALBURG_ENCOUNTER), scottState);
    EXPECT_EQ(gSaveBlock1Ptr->pos.x, oldX);
    EXPECT_EQ(gSaveBlock1Ptr->pos.y, oldY);
    gSaveBlock1Ptr->objectEventTemplates[7] = oldBoy;
    gSaveBlock1Ptr->objectEventTemplates[8] = oldScott;
    gSaveBlock1Ptr->location.mapNum = oldNum;
    gSaveBlock1Ptr->location.mapGroup = oldGroup;
    if (!oldHide)
        FlagClear(FLAG_HIDE_PETALBURG_GYM_BOY);
}
