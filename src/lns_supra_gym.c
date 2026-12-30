#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "malloc.h"
#include "overworld.h"
#include "script.h"
#include "script_movement.h"
#include "constants/event_objects.h"
#include "constants/map_event_ids.h"
#include "constants/maps.h"

void Supra_CheckCouchLayout(struct ScriptContext *ctx)
{
    static const u8 localIds[] = {
        LOCALID_SUPRA_COUCH1, LOCALID_SUPRA_COUCH2, LOCALID_SUPRA_COUCH3,
        LOCALID_SUPRA_COUCH4, LOCALID_SUPRA_COUCH5, LOCALID_SUPRA_COUCH6,
        LOCALID_SUPRA_COUCH7, LOCALID_SUPRA_COUCH8, LOCALID_SUPRA_COUCH9,
    };
    u16 occupied = 0;

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);
    for (u32 i = 0; i < ARRAY_COUNT(localIds); i++)
    {
        const struct ObjectEventTemplate *couch = GetObjectEventTemplateByLocalIdAndMap(
            localIds[i], MAP_NUM(MAP_SUPRA_GYM_COUCH), MAP_GROUP(MAP_SUPRA_GYM_COUCH));
        if (couch == NULL)
            continue;

        // The backrest pieces have separate slots. The six ottomans share
        // any slot in the two rows below, counted once per occupied tile.
        if (i < 3)
        {
            if (couch->y == 6 && couch->x == 7 + (s16)i)
                occupied |= 1 << i;
        }
        else if (couch->x >= 7 && couch->x <= 9 && couch->y >= 7 && couch->y <= 8)
        {
            occupied |= 1 << ((couch->y - 6) * 3 + (couch->x - 7));
        }
    }

    gSpecialVar_Result = 0;
    for (u32 i = 0; i < ARRAY_COUNT(localIds); i++)
        gSpecialVar_Result += (occupied >> i) & 1;
}

// The hotel is the largest room using these cutscenes (31 by 24).
#define SUPRA_ROUTE_CELLS (31 * 24)
static EWRAM_DATA u8 sSupraDeparture[SUPRA_ROUTE_CELLS + 1] = {0};

void Supra_StartDeparture(struct ScriptContext *ctx)
{
    static const struct
    {
        s8 dx, dy;
        u8 movement;
    } directions[] = {
        { 1, 0, MOVEMENT_ACTION_WALK_FAST_RIGHT },
        {-1, 0, MOVEMENT_ACTION_WALK_FAST_LEFT },
        { 0, 1, MOVEMENT_ACTION_WALK_FAST_DOWN },
        { 0,-1, MOVEMENT_ACTION_WALK_FAST_UP },
    };
    const u8 localId = ScriptReadByte(ctx);
    const s32 exitX = ScriptReadByte(ctx);
    const s32 exitY = ScriptReadByte(ctx);
    const u8 mapNum = gSaveBlock1Ptr->location.mapNum;
    const u8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    const u8 objectId = GetObjectEventIdByLocalIdAndMap(localId, mapNum, mapGroup);
    const s32 width = gMapHeader.mapLayout->width;
    const s32 height = gMapHeader.mapLayout->height;

    struct
    {
        u16 queue[SUPRA_ROUTE_CELLS];
        u8 steps[SUPRA_ROUTE_CELLS];
    } *route;

    Script_RequestEffects(SCREFF_V1 | SCREFF_HARDWARE);
    gSpecialVar_Result = FALSE;
    gSpecialVar_0x8004 = localId;
    if (objectId == OBJECT_EVENTS_COUNT || width * height > SUPRA_ROUTE_CELLS
     || exitX >= width || exitY >= height)
        return;

    const s32 startX = gObjectEvents[objectId].currentCoords.x - MAP_OFFSET;
    const s32 startY = gObjectEvents[objectId].currentCoords.y - MAP_OFFSET;
    if (startX < 0 || startY < 0 || startX >= width || startY >= height)
        return;

    const s32 start = startY * width + startX;
    const s32 exit = exitY * width + exitX;
    if (start == exit)
        return;

    route = AllocZeroed(sizeof(*route));
    if (route == NULL)
        return;
    route->queue[0] = start;
    route->steps[start] = ARRAY_COUNT(directions) + 1;
    for (u32 read = 0, count = 1; read < count && route->steps[exit] == 0; read++)
    {
        const s32 from = route->queue[read];
        for (u32 i = 0; i < ARRAY_COUNT(directions); i++)
        {
            const s32 x = from % width + directions[i].dx;
            const s32 y = from / width + directions[i].dy;
            if (x < 0 || x >= width || y < 0 || y >= height)
                continue;

            const s32 to = y * width + x;
            if (route->steps[to] != 0 || MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET))
                continue;

            const u8 occupant = GetObjectEventIdByPosition(x + MAP_OFFSET, y + MAP_OFFSET, ELEVATION_TRANSITION);
            if (occupant != OBJECT_EVENTS_COUNT && gObjectEvents[occupant].localId != OBJ_EVENT_ID_FOLLOWER)
                continue;

            route->steps[to] = i + 1;
            route->queue[count++] = to;
        }
    }

    if (route->steps[exit] != 0)
    {
        u8 *movement = &sSupraDeparture[SUPRA_ROUTE_CELLS];
        *movement = MOVEMENT_ACTION_STEP_END;
        for (s32 at = exit; at != start;)
        {
            const u32 i = route->steps[at] - 1;
            *--movement = directions[i].movement;
            at -= directions[i].dy * width + directions[i].dx;
        }
        gSpecialVar_Result = !ScriptMovement_StartObjectMovementScript(localId, mapNum, mapGroup, movement);
    }

    Free(route);
}
