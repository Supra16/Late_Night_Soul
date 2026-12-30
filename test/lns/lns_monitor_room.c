#include "global.h"
#include "test/test.h"
#include "event_object_movement.h"
#include "monitor_room.h"
#include "overworld.h"
#include "constants/event_objects.h"
#include "constants/layouts.h"
#include "constants/trainer_types.h"

TEST("LNS: monitor room replaces Rustboro layout with stable bidirectional exit slots")
{
    const struct MapHeader *room = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_RUSTBORO_CITY_GYM), MAP_NUM(MAP_RUSTBORO_CITY_GYM));
    const struct MapHeader *city = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_RUSTBORO_CITY), MAP_NUM(MAP_RUSTBORO_CITY));
    EXPECT_EQ(room->mapLayoutId, LAYOUT_RUSTBORO_CITY_GYM);
    EXPECT_EQ(room->mapLayout->width, 20);
    EXPECT_EQ(room->mapLayout->height, 30);
    EXPECT_EQ(room->events->warpCount, 2);
    for (u32 i = 0; i < 2; i++)
    {
        const struct WarpEvent *warp = &room->events->warps[i];
        EXPECT_EQ(warp->x, 9 + i);
        EXPECT_EQ(warp->y, 29);
        EXPECT_EQ(warp->warpId, 0);
        EXPECT_EQ(warp->mapNum, MAP_NUM(MAP_RUSTBORO_CITY));
        EXPECT_EQ(warp->mapGroup, MAP_GROUP(MAP_RUSTBORO_CITY));
        EXPECT_EQ(room->mapLayout->map[29 * 20 + 9 + i] & 0xC00, 0);
    }
    EXPECT_EQ(city->events->warps[0].mapNum, MAP_NUM(MAP_RUSTBORO_CITY_GYM));
    EXPECT_EQ(city->events->warps[0].mapGroup, MAP_GROUP(MAP_RUSTBORO_CITY_GYM));
}

TEST("LNS: monitor room uses animated overworld trainers and screen confrontation with Peeko")
{
    const struct MapHeader *room = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_RUSTBORO_CITY_GYM), MAP_NUM(MAP_RUSTBORO_CITY_GYM));
    const struct ObjectEventGraphicsInfo *guard = GetObjectEventGraphicsInfo(OBJ_EVENT_GFX_MONITOR_GUARD);
    const struct ObjectEventGraphicsInfo *operator = GetObjectEventGraphicsInfo(OBJ_EVENT_GFX_MONITOR_OPERATOR);
    EXPECT_EQ(room->events->objectEventCount, 5);
    EXPECT_EQ(room->events->coordEventCount, 2);
    EXPECT_EQ(room->events->bgEventCount, 0);
    EXPECT_EQ(room->events->objectEvents[0].graphicsId, OBJ_EVENT_GFX_SCIENTIST_F);
    EXPECT_EQ(room->events->objectEvents[0].trainerType, TRAINER_TYPE_NONE);
    EXPECT_EQ(room->events->objectEvents[0].movementType, MOVEMENT_TYPE_FACE_UP);
    for (u32 i = 0; i < 5; i++)
    {
        EXPECT_EQ(room->events->objectEvents[i].localId, i + 1);
    }
    EXPECT_EQ(room->events->objectEvents[0].flagId, FLAG_TEMP_2);
    EXPECT_EQ(room->events->objectEvents[1].flagId, 0);
    EXPECT_EQ(room->events->objectEvents[2].flagId, 0);
    EXPECT_EQ(room->events->objectEvents[3].flagId, FLAG_TEMP_3);
    EXPECT_EQ(room->events->objectEvents[4].flagId, FLAG_TEMP_1);
    EXPECT_EQ(room->events->objectEvents[1].trainerType, TRAINER_TYPE_NORMAL);
    EXPECT_EQ(room->events->objectEvents[2].trainerType, TRAINER_TYPE_NORMAL);
    EXPECT_EQ(room->events->objectEvents[3].graphicsId, OBJ_EVENT_GFX_SPECIES(SLAKOTH));
    EXPECT_EQ(room->events->objectEvents[3].x, 10);
    EXPECT_EQ(room->events->objectEvents[3].y, 6);
    EXPECT_EQ(room->events->objectEvents[4].graphicsId, OBJ_EVENT_GFX_EXPERT_M);
    EXPECT_EQ(room->events->objectEvents[4].x, 9);
    EXPECT_EQ(room->events->objectEvents[4].y, 13);
    EXPECT_EQ(guard->width, 16);
    EXPECT_EQ(guard->height, 32);
    EXPECT_EQ(operator->width, 32);
    EXPECT_EQ(operator->height, 32);
    EXPECT(guard->inanimate);
    EXPECT(operator->inanimate);
    EXPECT_EQ(guard->paletteTag, OBJ_EVENT_PAL_TAG_MONITOR_ROOM);
    EXPECT_EQ(operator->paletteTag, guard->paletteTag);
}

TEST("LNS: monitor resume refresh preserves other templates and rejects mismatched maps")
{
    struct MapHeader oldHeader = gMapHeader;
    struct ObjectEventTemplate oldTemplates[6];
    s8 oldNum = gSaveBlock1Ptr->location.mapNum;
    s8 oldGroup = gSaveBlock1Ptr->location.mapGroup;
    memcpy(oldTemplates, gSaveBlock1Ptr->objectEventTemplates, sizeof(oldTemplates));
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_RUSTBORO_CITY_GYM), MAP_NUM(MAP_RUSTBORO_CITY_GYM));
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_RUSTBORO_CITY_GYM);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_RUSTBORO_CITY_GYM);
    memset(gSaveBlock1Ptr->objectEventTemplates, 0, sizeof(oldTemplates));
    gSaveBlock1Ptr->objectEventTemplates[5].x = 23;
    EXPECT(MonitorRoom_RefreshTemplates());
    EXPECT(MonitorRoom_RefreshTemplates());
    for (u32 i = 0; i < 5; i++)
    {
        EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[i].localId, i + 1);
        EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[i].x, gMapHeader.events->objectEvents[i].x);
        EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[i].graphicsId, gMapHeader.events->objectEvents[i].graphicsId);
    }
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[5].x, 23);
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN));
    EXPECT(!MonitorRoom_RefreshTemplates());
    EXPECT_EQ(MonitorRoom_RefreshStaging(), FALSE);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_OLDALE_TOWN);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_OLDALE_TOWN);
    EXPECT(!MonitorRoom_RefreshTemplates());
    memcpy(gSaveBlock1Ptr->objectEventTemplates, oldTemplates, sizeof(oldTemplates));
    gSaveBlock1Ptr->location.mapNum = oldNum;
    gSaveBlock1Ptr->location.mapGroup = oldGroup;
    gMapHeader = oldHeader;
}
