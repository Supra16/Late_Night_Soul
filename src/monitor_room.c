#include "global.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "monitor_room.h"
#include "overworld.h"
#include "constants/layouts.h"

bool32 MonitorRoom_IsCurrentMap(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_RUSTBORO_CITY_GYM)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_RUSTBORO_CITY_GYM)
        && gMapHeader.mapLayoutId == LAYOUT_RUSTBORO_CITY_GYM;
}

#define MONITOR_ROOM_OBJECT_COUNT 5

bool32 MonitorRoom_RefreshTemplates(void)
{
    u8 i;

    if (!MonitorRoom_IsCurrentMap() || gMapHeader.events == NULL
        || gMapHeader.events->objectEventCount != MONITOR_ROOM_OBJECT_COUNT)
        return FALSE;
    for (i = 0; i < MONITOR_ROOM_OBJECT_COUNT; i++)
        if (gMapHeader.events->objectEvents[i].localId != i + 1)
            return FALSE;
    for (i = 0; i < MONITOR_ROOM_OBJECT_COUNT; i++)
        gSaveBlock1Ptr->objectEventTemplates[i] = gMapHeader.events->objectEvents[i];
    return TRUE;
}

u16 MonitorRoom_RefreshStaging(void)
{
    u8 i, id;
    s16 x, y;

    if (!MonitorRoom_RefreshTemplates())
        return FALSE;

    // Refresh active room objects in place and clear any retired slot (6) from older saves.
    // Called only on map entry / fresh save load, never on post-battle resume.
    for (i = 0; i < MONITOR_ROOM_OBJECT_COUNT; i++)
    {
        if (!TryGetObjectEventIdByLocalIdAndMap(i + 1, MAP_NUM(MAP_RUSTBORO_CITY_GYM),
                                              MAP_GROUP(MAP_RUSTBORO_CITY_GYM), &id))
            RemoveObjectEvent(&gObjectEvents[id]);
        TrySpawnObjectEvent(i + 1, MAP_NUM(MAP_RUSTBORO_CITY_GYM),
                           MAP_GROUP(MAP_RUSTBORO_CITY_GYM));
    }
    for (i = MONITOR_ROOM_OBJECT_COUNT; i < 6; i++)
    {
        if (!TryGetObjectEventIdByLocalIdAndMap(i + 1, MAP_NUM(MAP_RUSTBORO_CITY_GYM),
                                              MAP_GROUP(MAP_RUSTBORO_CITY_GYM), &id))
            RemoveObjectEvent(&gObjectEvents[id]);
    }

    PlayerGetDestCoords(&x, &y);
    if (MapGridGetCollisionAt(x, y) != 0)
        return TRUE;
    for (i = 0; i < MONITOR_ROOM_OBJECT_COUNT; i++)
    {
        const struct ObjectEventTemplate *template = &gMapHeader.events->objectEvents[i];
        if (x == template->x + MAP_OFFSET && y == template->y + MAP_OFFSET)
            return TRUE;
    }
    return FALSE;
}
