#include "global.h"
#include "petalburg_intro.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "overworld.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "script_movement.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/layouts.h"
#include "constants/vars.h"

static EWRAM_DATA u8 sApproachMovement[PETALBURG_APPROACH_CELLS + 1] = {0};

static bool32 IsPetalburgCity(void)
{
    return gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_PETALBURG_CITY)
        && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_PETALBURG_CITY);
}

void PetalburgIntro_PrepareMap(void)
{
    u16 state;
    if (!IsPetalburgCity())
        return;
    // Only obsolete introduction states are retired. Earned badges, trainer
    // victories, later gym states, party data and Teerth's errands are retained.
    FlagSet(FLAG_HIDE_PETALBURG_CITY_WALLY);
    FlagSet(FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD);
    FlagSet(FLAG_HIDE_PETALBURG_GYM_WALLY);
    FlagSet(FLAG_HIDE_PETALBURG_GYM_NORMAN);
    state = VarGet(VAR_PETALBURG_CITY_STATE);
    if (state == 2 || state == 4)
    {
        VarSet(VAR_PETALBURG_CITY_STATE, 0);
        FlagClear(FLAG_HIDE_MAP_NAME_POPUP);
        FlagClear(FLAG_DONT_TRANSITION_MUSIC);
    }
    if (VarGet(VAR_PETALBURG_GYM_STATE) < 2)
        VarSet(VAR_PETALBURG_GYM_STATE, 2);
}

bool32 PetalburgIntro_RefreshCarTemplate(void)
{
    const struct ObjectEventTemplate *template;
    if (!IsPetalburgCity())
        return FALSE;
    if (gMapHeader.mapLayoutId != LAYOUT_PETALBURG_CITY
     || gMapHeader.events == NULL || gMapHeader.events->objectEventCount <= 9)
        return FALSE;
    template = &gMapHeader.events->objectEvents[9];
    if (template->localId != LOCALID_PETALBURG_TEERTH_CAR
     || template->graphicsId != OBJ_EVENT_GFX_TEERTH_DRIVING_RED)
        return FALSE;
    // Append just the new actor to old cached maps; don't reset other NPCs.
    gSaveBlock1Ptr->objectEventTemplates[9] = *template;
    return TRUE;
}

void PetalburgIntro_EnsureCar(void)
{
    u8 id;
    if (!IsPetalburgCity())
        return;
    // Live field only: never spawn sprites from ON_RESUME/ON_TRANSITION.
    RemoveObjectEventByLocalIdAndMap(LOCALID_PETALBURG_WALLY,
        MAP_NUM(MAP_PETALBURG_CITY), MAP_GROUP(MAP_PETALBURG_CITY));
    RemoveObjectEventByLocalIdAndMap(LOCALID_PETALBURG_WALLYS_DAD,
        MAP_NUM(MAP_PETALBURG_CITY), MAP_GROUP(MAP_PETALBURG_CITY));
    if (!PetalburgIntro_RefreshCarTemplate())
        return;
    if (TryGetObjectEventIdByLocalIdAndMap(LOCALID_PETALBURG_TEERTH_CAR,
        MAP_NUM(MAP_PETALBURG_CITY), MAP_GROUP(MAP_PETALBURG_CITY), &id))
        TrySpawnObjectEvent(LOCALID_PETALBURG_TEERTH_CAR,
            MAP_NUM(MAP_PETALBURG_CITY), MAP_GROUP(MAP_PETALBURG_CITY));
    else if (gObjectEvents[id].currentCoords.x != 13 + MAP_OFFSET
          || gObjectEvents[id].currentCoords.y != 9 + MAP_OFFSET)
        TryMoveObjectEventToMapCoords(LOCALID_PETALBURG_TEERTH_CAR,
            MAP_NUM(MAP_PETALBURG_CITY), MAP_GROUP(MAP_PETALBURG_CITY), 13, 9);
}

u16 PetalburgIntro_PlanApproach(const u8 *floor, s16 x, s16 y, u8 *movement, u16 capacity)
{
    static const s8 dx[] = {0, -1, 1, 0};
    static const s8 dy[] = {-1, 0, 0, 1};
    static const u8 walk[] = {MOVEMENT_ACTION_WALK_NORMAL_UP, MOVEMENT_ACTION_WALK_NORMAL_LEFT,
        MOVEMENT_ACTION_WALK_NORMAL_RIGHT, MOVEMENT_ACTION_WALK_NORMAL_DOWN};
    s16 parent[PETALBURG_APPROACH_CELLS], queue[PETALBURG_APPROACH_CELLS];
    u8 direction[PETALBURG_APPROACH_CELLS], reverse[PETALBURG_APPROACH_CELLS];
    const s16 goal = PETALBURG_APPROACH_WIDTH + 4; // Map (14,10), south of car.
    s16 start, at;
    u16 head = 0, tail = 0, length = 0;
    if (capacity == 0)
        return 0;
    movement[0] = MOVEMENT_ACTION_STEP_END;
    if (x < 0 || x >= PETALBURG_APPROACH_WIDTH || y < 0 || y >= PETALBURG_APPROACH_HEIGHT)
        return 0;
    start = y * PETALBURG_APPROACH_WIDTH + x;
    if (!floor[start] || !floor[goal])
        return 0;
    for (u32 i = 0; i < PETALBURG_APPROACH_CELLS; i++)
        parent[i] = -1;
    parent[start] = start;
    queue[tail++] = start;
    while (head < tail && parent[goal] < 0)
    {
        at = queue[head++];
        for (u32 d = 0; d < ARRAY_COUNT(dx); d++)
        {
            s16 nx = at % PETALBURG_APPROACH_WIDTH + dx[d];
            s16 ny = at / PETALBURG_APPROACH_WIDTH + dy[d];
            s16 next;
            if (nx < 0 || nx >= PETALBURG_APPROACH_WIDTH || ny < 0 || ny >= PETALBURG_APPROACH_HEIGHT)
                continue;
            next = ny * PETALBURG_APPROACH_WIDTH + nx;
            if (!floor[next] || parent[next] >= 0)
                continue;
            parent[next] = at;
            direction[next] = d;
            queue[tail++] = next;
        }
    }
    if (parent[goal] < 0)
        return 0;
    for (at = goal; at != start; at = parent[at])
        reverse[length++] = walk[direction[at]];
    if (length + 1 > capacity)
        return 0;
    for (u32 i = 0; i < length; i++)
        movement[i] = reverse[length - i - 1];
    movement[length] = MOVEMENT_ACTION_STEP_END;
    return length + 1;
}

u16 PetalburgIntro_StartApproach(void)
{
    u8 floor[PETALBURG_APPROACH_CELLS], carId, playerId = gPlayerAvatar.objectEventId;
    struct ObjectEvent *player;
    if (!IsPetalburgCity() || gMapHeader.mapLayoutId != LAYOUT_PETALBURG_CITY
     || FlagGet(FLAG_TEERTH_PETALBURG_INTRO_DONE) || playerId >= OBJECT_EVENTS_COUNT)
        return FALSE;
    player = &gObjectEvents[playerId];
    if (!player->active || !player->isPlayer
     || TryGetObjectEventIdByLocalIdAndMap(LOCALID_PETALBURG_TEERTH_CAR,
        MAP_NUM(MAP_PETALBURG_CITY), MAP_GROUP(MAP_PETALBURG_CITY), &carId))
        return FALSE;
    if (gObjectEvents[carId].currentCoords.x != 13 + MAP_OFFSET
     || gObjectEvents[carId].currentCoords.y != 9 + MAP_OFFSET)
        return FALSE;
    for (u32 y = 0; y < PETALBURG_APPROACH_HEIGHT; y++)
        for (u32 x = 0; x < PETALBURG_APPROACH_WIDTH; x++)
            floor[y * PETALBURG_APPROACH_WIDTH + x] =
                MapGridGetCollisionAt(x + 10 + MAP_OFFSET, y + 9 + MAP_OFFSET) == 0;
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *other = &gObjectEvents[i];
        s16 x = other->currentCoords.x - MAP_OFFSET - 10;
        s16 y = other->currentCoords.y - MAP_OFFSET - 9;
        if (i != playerId && other->active
         && other->mapNum == MAP_NUM(MAP_PETALBURG_CITY)
         && other->mapGroup == MAP_GROUP(MAP_PETALBURG_CITY)
         && x >= 0 && x < PETALBURG_APPROACH_WIDTH && y >= 0 && y < PETALBURG_APPROACH_HEIGHT)
            floor[y * PETALBURG_APPROACH_WIDTH + x] = FALSE;
    }
    if (!PetalburgIntro_PlanApproach(floor,
        player->currentCoords.x - MAP_OFFSET - 10,
        player->currentCoords.y - MAP_OFFSET - 9,
        sApproachMovement, ARRAY_COUNT(sApproachMovement)))
        return FALSE;
    player->directionOverwrite = DIR_NONE;
    return !ScriptMovement_StartObjectMovementScript(LOCALID_PLAYER,
        MAP_NUM(MAP_PETALBURG_CITY), MAP_GROUP(MAP_PETALBURG_CITY), sApproachMovement);
}

u16 PetalburgIntro_PlayerNeedsRecovery(void)
{
    struct ObjectEvent *player;
    s16 x, y;
    if (!IsPetalburgCity() || gMapHeader.mapLayoutId != LAYOUT_PETALBURG_CITY
     || gPlayerAvatar.objectEventId >= OBJECT_EVENTS_COUNT)
        return FALSE;
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (!player->active || !player->isPlayer)
        return FALSE;
    x = player->currentCoords.x - MAP_OFFSET;
    y = player->currentCoords.y - MAP_OFFSET;
    // An older outdoor save may be standing where the car/closed gate is now.
    return x >= 13 && x <= 17 && y >= 7 && y <= 9;
}
