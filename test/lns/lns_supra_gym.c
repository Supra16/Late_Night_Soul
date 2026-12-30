#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "overworld.h"
#include "sprite.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/flags.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"

TEST("LNS: Supra's couch requires ordered backrests and interchangeable squares")
{
    struct MapHeader oldHeader = gMapHeader;
    struct WarpData oldLocation = gSaveBlock1Ptr->location;
    const u8 group = MAP_GROUP(MAP_SUPRA_GYM_COUCH);
    const u8 number = MAP_NUM(MAP_SUPRA_GYM_COUCH);

    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(group, number);
    gSaveBlock1Ptr->location.mapGroup = group;
    gSaveBlock1Ptr->location.mapNum = number;
    LoadObjEventTemplatesFromHeader();

    RUN_OVERWORLD_SCRIPT(callnative Supra_CheckCouchLayout, TRUE;);
    EXPECT_EQ(gSpecialVar_Result, 0);
    SetObjEventTemplateCoords(LOCALID_SUPRA_COUCH1, 7, 6);
    SetObjEventTemplateCoords(LOCALID_SUPRA_COUCH2, 8, 6);
    SetObjEventTemplateCoords(LOCALID_SUPRA_COUCH3, 9, 6);
    RUN_OVERWORLD_SCRIPT(callnative Supra_CheckCouchLayout, TRUE;);
    EXPECT_EQ(gSpecialVar_Result, 3);

    static const u8 squares[] = {
        LOCALID_SUPRA_COUCH9, LOCALID_SUPRA_COUCH7, LOCALID_SUPRA_COUCH5,
        LOCALID_SUPRA_COUCH8, LOCALID_SUPRA_COUCH6, LOCALID_SUPRA_COUCH4,
    };
    for (u32 i = 0; i < ARRAY_COUNT(squares); i++)
        SetObjEventTemplateCoords(squares[i], 7 + i % 3, 7 + i / 3);
    RUN_OVERWORLD_SCRIPT(callnative Supra_CheckCouchLayout, TRUE;);
    EXPECT_EQ(gSpecialVar_Result, 9);

    SetObjEventTemplateCoords(LOCALID_SUPRA_COUCH1, 9, 6);
    SetObjEventTemplateCoords(LOCALID_SUPRA_COUCH3, 7, 6);
    RUN_OVERWORLD_SCRIPT(callnative Supra_CheckCouchLayout, TRUE;);
    EXPECT_EQ(gSpecialVar_Result, 7);

    LoadObjEventTemplatesFromHeader();
    RUN_OVERWORLD_SCRIPT(callnative Supra_CheckCouchLayout, TRUE;);
    EXPECT_EQ(gSpecialVar_Result, 0);

    gMapHeader = oldHeader;
    gSaveBlock1Ptr->location = oldLocation;
}

TEST("LNS: Supra gym progression doors restore from save flags")
{
    struct MapHeader oldHeader = gMapHeader;

    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_SUPRA_GYM_COUCH), MAP_NUM(MAP_SUPRA_GYM_COUCH));
    FlagClear(FLAG_SUPRA_COUCH_SOLVED);
    InitMap();
    EXPECT(MapGridGetCollisionAt(8 + MAP_OFFSET, 4 + MAP_OFFSET));
    FlagSet(FLAG_SUPRA_COUCH_SOLVED);
    InitMap();
    EXPECT(!MapGridGetCollisionAt(8 + MAP_OFFSET, 4 + MAP_OFFSET));
    EXPECT_EQ(MapGridGetMetatileIdAt(7 + MAP_OFFSET, 6 + MAP_OFFSET), 0x239);
    EXPECT_EQ(MapGridGetMetatileIdAt(9 + MAP_OFFSET, 8 + MAP_OFFSET), 0x23C);
    FlagClear(FLAG_SUPRA_COUCH_SOLVED);

    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_SUPRA_GYM_HOTEL), MAP_NUM(MAP_SUPRA_GYM_HOTEL));
    FlagClear(FLAG_SUPRA_MANUSHRI_WON);
    FlagClear(FLAG_SUPRA_CURTAIN_OPEN);
    InitMap();
    EXPECT_EQ(MapGridGetMetatileIdAt(28 + MAP_OFFSET, 1 + MAP_OFFSET), 0x249);
    for (u32 x = 25; x <= 27; x++)
        EXPECT(MapGridGetCollisionAt(x + MAP_OFFSET, 5 + MAP_OFFSET));
    FlagSet(FLAG_SUPRA_CURTAIN_OPEN);
    InitMap();
    for (u32 x = 25; x <= 27; x++)
        EXPECT(!MapGridGetCollisionAt(x + MAP_OFFSET, 5 + MAP_OFFSET));
    EXPECT_EQ(MapGridGetMetatileIdAt(28 + MAP_OFFSET, 1 + MAP_OFFSET), 0x249);
    FlagClear(FLAG_SUPRA_CURTAIN_OPEN);
    FlagSet(FLAG_SUPRA_MANUSHRI_WON);
    InitMap();
    EXPECT_EQ(MapGridGetMetatileIdAt(28 + MAP_OFFSET, 1 + MAP_OFFSET), 0x24A);
    for (u32 x = 25; x <= 27; x++)
        EXPECT(!MapGridGetCollisionAt(x + MAP_OFFSET, 5 + MAP_OFFSET));
    FlagClear(FLAG_SUPRA_MANUSHRI_WON);

    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_SUPRA_GYM_FUNCTION), MAP_NUM(MAP_SUPRA_GYM_FUNCTION));
    FlagClear(FLAG_SUPRA_DOUBLE_WON);
    InitMap();
    EXPECT(MapGridGetCollisionAt(19 + MAP_OFFSET, 12 + MAP_OFFSET));
    FlagSet(FLAG_SUPRA_DOUBLE_WON);
    InitMap();
    EXPECT(!MapGridGetCollisionAt(19 + MAP_OFFSET, 12 + MAP_OFFSET));
    FlagClear(FLAG_SUPRA_DOUBLE_WON);

    gMapHeader = oldHeader;
}

TEST("LNS: Supra and the lobby guests spawn with registered Emerald graphics")
{
    static const u16 rooms[] = {MAP_SUPRA_GYM_COUCH, MAP_SUPRA_GYM_HOTEL, MAP_SUPRA_GYM_FUNCTION};
    struct MapHeader oldHeader = gMapHeader;
    struct WarpData oldLocation = gSaveBlock1Ptr->location;
    const struct ObjectEventGraphicsInfo *fallback = GetObjectEventGraphicsInfo(OBJ_EVENT_GFX_NINJA_BOY);

    EXPECT(GetObjectEventGraphicsInfo(OBJ_EVENT_GFX_COOLTRAINER_M) == fallback);
    for (u32 i = 0; i < ARRAY_COUNT(rooms); i++)
    {
        u8 group = MAP_GROUP(rooms[i]);
        u8 number = MAP_NUM(rooms[i]);
        gMapHeader = *Overworld_GetMapHeaderByGroupAndId(group, number);
        gSaveBlock1Ptr->location.mapGroup = group;
        gSaveBlock1Ptr->location.mapNum = number;
        ResetObjectEvents();
        ResetSpriteData();
        FreeAllSpritePalettes();
        for (u32 j = 0; j < gMapHeader.events->objectEventCount; j++)
        {
            const struct ObjectEventTemplate *object = &gMapHeader.events->objectEvents[j];
            EXPECT(GetObjectEventGraphicsInfo(object->graphicsId) != fallback);
            EXPECT(TrySpawnObjectEventTemplate(object, number, group, 0, 0) != OBJECT_EVENTS_COUNT);
        }
    }
    ResetObjectEvents();
    ResetSpriteData();
    FreeAllSpritePalettes();
    gMapHeader = oldHeader;
    gSaveBlock1Ptr->location = oldLocation;
}
