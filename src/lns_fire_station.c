#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "overworld.h"
#include "script.h"
#include "script_movement.h"
#include "constants/event_object_movement.h"
#include "constants/map_event_ids.h"
#include "constants/metatile_labels.h"
#include "constants/vars.h"

static const struct Coords16 sVentShutters[][2] =
{
    {{7, 6}, {2, 14}},
    {{7, 7}, {3, 16}},
};

static const struct Coords16 sVentPanels[] = {{1, 8}, {13, 13}};
static const struct Coords16 sContainmentStall = {7, 5};
static const u8 sRunAction[] =
{
    [DIR_SOUTH] = MOVEMENT_ACTION_WALK_FAST_DOWN,
    [DIR_NORTH] = MOVEMENT_ACTION_WALK_FAST_UP,
    [DIR_WEST] = MOVEMENT_ACTION_WALK_FAST_LEFT,
    [DIR_EAST] = MOVEMENT_ACTION_WALK_FAST_RIGHT,
};
static EWRAM_DATA u8 sAdhyaMovement[25] = {0};

static bool32 SameTile(struct Coords16 a, struct Coords16 b)
{
    return a.x == b.x && a.y == b.y;
}

void FireStation_UpdateVentTiles(struct ScriptContext *ctx)
{
    u32 vent, side;
    u16 state = VarGet(VAR_TEMP_5);

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);
    for (vent = 0; vent < ARRAY_COUNT(sVentShutters); vent++)
    {
        u32 closedSide = (state >> vent) & 1;
        for (side = 0; side < 2; side++)
        {
            struct Coords16 gate = sVentShutters[vent][side];
            u16 entry = side == closedSide
                ? METATILE_MauvilleGym_CrewDivider | MAPGRID_IMPASSABLE
                : METATILE_MauvilleGym_CrewFloor | PACK_ELEVATION(3);
            MapGridSetMetatileEntryAt(gate.x + MAP_OFFSET, gate.y + MAP_OFFSET, entry);
        }
        MapGridSetMetatileEntryAt(sVentPanels[vent].x + MAP_OFFSET, sVentPanels[vent].y + MAP_OFFSET,
            (closedSide ? METATILE_MauvilleGym_PumpPanelOn : METATILE_MauvilleGym_PumpPanelOff) | MAPGRID_IMPASSABLE);
    }
}

void FireStation_ToggleVent(struct ScriptContext *ctx)
{
    u8 vent = ScriptReadByte(ctx);
    u16 state;
    struct Coords16 player;
    struct Coords16 adhya = {VarGet(VAR_TEMP_8), VarGet(VAR_TEMP_9)};
    struct Coords16 close;

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);
    gSpecialVar_Result = FALSE;
    if (vent >= ARRAY_COUNT(sVentShutters))
        return;

    state = VarGet(VAR_TEMP_5) ^ (1 << vent);
    close = sVentShutters[vent][(state >> vent) & 1];
    PlayerGetDestCoords(&player.x, &player.y);
    player.x -= MAP_OFFSET;
    player.y -= MAP_OFFSET;
    if (SameTile(close, player) || SameTile(close, adhya))
        return;

    VarSet(VAR_TEMP_5, state);
    FireStation_UpdateVentTiles(ctx);
    gSpecialVar_Result = TRUE;
}

static bool32 CanAdhyaRunThrough(struct Coords16 tile)
{
    if (tile.x < 2 || tile.x > 12 || tile.y < 5 || tile.y > 16)
        return FALSE;
    return MapGridGetCollisionAt(tile.x + MAP_OFFSET, tile.y + MAP_OFFSET) == 0;
}

static bool32 IsDeadEnd(struct Coords16 tile)
{
    return !SameTile(tile, sContainmentStall)
        && MapGridGetMetatileIdAt(tile.x + MAP_OFFSET, tile.y + MAP_OFFSET) == METATILE_MauvilleGym_DrillStripe;
}

void FireStation_FlushAdhya(struct ScriptContext *ctx)
{
    u8 objectId, length = 0;
    u8 mapNum = gSaveBlock1Ptr->location.mapNum;
    u8 mapGroup = gSaveBlock1Ptr->location.mapGroup;
    enum Direction direction = GetPlayerFacingDirection();
    struct Coords16 start, end, next;
    bool32 doublesBack;

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE | SCREFF_HARDWARE);
    gSpecialVar_Result = 0;
    if (direction < DIR_SOUTH || direction > DIR_EAST
     || TryGetObjectEventIdByLocalIdAndMap(LOCALID_FIRE_STATION_ADHYA, mapNum, mapGroup, &objectId))
        return;

    start = gObjectEvents[objectId].currentCoords;
    start.x -= MAP_OFFSET;
    start.y -= MAP_OFFSET;
    end = next = start;
    MoveCoords(direction, &next.x, &next.y);
    while (CanAdhyaRunThrough(next))
    {
        end = next;
        sAdhyaMovement[length++] = sRunAction[direction];
        MoveCoords(direction, &next.x, &next.y);
    }
    if (length == 0)
        return;

    doublesBack = IsDeadEnd(end);
    if (doublesBack)
    {
        u8 distance = length;
        for (u8 step = 0; step < distance; step++)
            sAdhyaMovement[length++] = sRunAction[GetOppositeDirection(direction)];
        end = start;
    }
    sAdhyaMovement[length] = MOVEMENT_ACTION_STEP_END;
    if (ScriptMovement_StartObjectMovementScript(LOCALID_FIRE_STATION_ADHYA, mapNum, mapGroup, sAdhyaMovement))
        return;

    VarSet(VAR_TEMP_8, end.x);
    VarSet(VAR_TEMP_9, end.y);
    SetObjEventTemplateCoords(LOCALID_FIRE_STATION_ADHYA, end.x, end.y);
    gSpecialVar_Result = doublesBack ? 2 : 1;
    if (SameTile(end, sContainmentStall))
        VarSet(VAR_TEMP_4, 3);
}
