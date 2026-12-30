#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "nihaal_gallery.h"
#include "overworld.h"
#include "script_movement.h"
#include "constants/event_objects.h"
#include "constants/flags.h"

static EWRAM_DATA s16 sExitQueue[NIHAAL_EXIT_CELLS] = {0};
static EWRAM_DATA s16 sExitParent[NIHAAL_EXIT_CELLS] = {0};
static EWRAM_DATA u8 sExitDirection[NIHAAL_EXIT_CELLS] = {0};
static EWRAM_DATA u8 sExitReverse[NIHAAL_EXIT_CELLS] = {0};
static EWRAM_DATA u8 sExitFloor[NIHAAL_EXIT_CELLS] = {0};
static EWRAM_DATA u8 sExitMovement[NIHAAL_EXIT_CELLS + 1] = {0};

static const u8 sCastIds[] = {
    LOCALID_SCENIC_GALLERY_NIHAAL,
    LOCALID_SCENIC_GALLERY_OPERATIVE,
    LOCALID_SCENIC_GALLERY_DUGTRIO,
    LOCALID_SCENIC_GALLERY_JT,
};

static bool32 InScenicTown(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_OLDALE_TOWN)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_OLDALE_TOWN);
}

bool32 NihaalGallery_IsRetiredYard(u16 group, u16 num)
{
    // The removed yard occupied the formerly appended (1,14) slot. Never
    // dereference that old map ID while continuing a save from that build.
    return group == 1 && num == 14;
}

static u16 StartCameraAtPlayer(void)
{
    u8 id;
    struct ObjectEvent *player;
    if (gPlayerAvatar.objectEventId >= OBJECT_EVENTS_COUNT)
        return FALSE;
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (!player->active || !player->isPlayer)
        return FALSE;
    if (!TryGetObjectEventIdByLocalIdAndMap(LOCALID_CAMERA,
            gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
        return FALSE;
    id = SpawnSpecialObjectEventParameterized(OBJ_EVENT_GFX_BOY_1,
        MOVEMENT_TYPE_FACE_DOWN, LOCALID_CAMERA,
        player->currentCoords.x, player->currentCoords.y,
        ELEVATION_DEFAULT);
    if (id >= OBJECT_EVENTS_COUNT || !gObjectEvents[id].active)
        return FALSE;
    gObjectEvents[id].invisible = TRUE;
    CameraObjectSetFollowedSpriteId(gObjectEvents[id].spriteId);
    return TRUE;
}

u16 NihaalGallery_StartCamera(void)
{
    if (!InScenicTown()
     || !FlagGet(FLAG_NIHAAL_GALLERY_PENDING)
     || FlagGet(FLAG_NIHAAL_GALLERY_DONE))
        return FALSE;
    return StartCameraAtPlayer();
}

static bool32 InPendingHouseScene(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F)
        && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F)
        && FlagGet(FLAG_NIHAAL_GALLERY_PENDING)
        && !FlagGet(FLAG_NIHAAL_GALLERY_DONE);
}

u16 NihaalGallery_PlanExit(const u8 *floor, s16 x, s16 y, s16 blockX, s16 blockY,
    bool32 player, u8 *movement, u16 capacity)
{
    static const s8 dx[] = {0, -1, 1, 0};
    static const s8 dy[] = {1, 0, 0, -1};
    static const u8 walk[] = {MOVEMENT_ACTION_WALK_FAST_DOWN, MOVEMENT_ACTION_WALK_FAST_LEFT,
        MOVEMENT_ACTION_WALK_FAST_RIGHT, MOVEMENT_ACTION_WALK_FAST_UP};
    static const u8 run[] = {MOVEMENT_ACTION_PLAYER_RUN_DOWN, MOVEMENT_ACTION_PLAYER_RUN_LEFT,
        MOVEMENT_ACTION_PLAYER_RUN_RIGHT, MOVEMENT_ACTION_PLAYER_RUN_UP};
    const u16 goal = 12 * NIHAAL_EXIT_WIDTH + 8;
    s16 start, at;
    u16 head = 0, tail = 0, length = 0;
    if (capacity == 0)
        return 0;
    movement[0] = MOVEMENT_ACTION_STEP_END;
    if (x < 0 || x >= NIHAAL_EXIT_WIDTH || y < 0 || y >= NIHAAL_EXIT_HEIGHT)
        return 0;
    start = y * NIHAAL_EXIT_WIDTH + x;
    if (!floor[start] || !floor[goal])
        return 0;
    for (u32 i = 0; i < NIHAAL_EXIT_CELLS; i++)
        sExitParent[i] = -1;
    sExitParent[start] = start;
    sExitQueue[tail++] = start;
    while (head < tail && sExitParent[goal] < 0)
    {
        at = sExitQueue[head++];
        for (u32 d = 0; d < ARRAY_COUNT(dx); d++)
        {
            s16 nx = at % NIHAAL_EXIT_WIDTH + dx[d], ny = at / NIHAAL_EXIT_WIDTH + dy[d];
            s16 next;
            if (nx < 0 || nx >= NIHAAL_EXIT_WIDTH || ny < 0 || ny >= NIHAAL_EXIT_HEIGHT
             || (nx == blockX && ny == blockY))
                continue;
            next = ny * NIHAAL_EXIT_WIDTH + nx;
            if (!floor[next] || sExitParent[next] >= 0)
                continue;
            sExitParent[next] = at;
            sExitDirection[next] = d;
            sExitQueue[tail++] = next;
        }
    }
    if (sExitParent[goal] < 0)
        return 0;
    for (at = goal; at != start; at = sExitParent[at])
        sExitReverse[length++] = (player ? run : walk)[sExitDirection[at]];
    if (length + 1 > capacity)
        return 0;
    for (u32 i = 0; i < length; i++)
        movement[i] = sExitReverse[length - i - 1];
    movement[length] = MOVEMENT_ACTION_STEP_END;
    return length + 1;
}

static u16 StartHouseExit(bool32 playerExit)
{
    u8 id;
    struct ObjectEvent *actor, *player;
    if (!InPendingHouseScene() || gPlayerAvatar.objectEventId >= OBJECT_EVENTS_COUNT
     || gMapHeader.mapLayout->width != NIHAAL_EXIT_WIDTH
     || gMapHeader.mapLayout->height != NIHAAL_EXIT_HEIGHT)
        return FALSE;
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (!player->active || !player->isPlayer)
        return FALSE;
    if (playerExit)
        id = gPlayerAvatar.objectEventId;
    else if (TryGetObjectEventIdByLocalIdAndMap(1,
        gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
        return FALSE;
    if (id >= OBJECT_EVENTS_COUNT)
        return FALSE;
    actor = &gObjectEvents[id];
    if (!actor->active)
        return FALSE;
    for (u32 y = 0; y < NIHAAL_EXIT_HEIGHT; y++)
        for (u32 x = 0; x < NIHAAL_EXIT_WIDTH; x++)
            sExitFloor[y * NIHAAL_EXIT_WIDTH + x] = MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET) == 0;
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        struct ObjectEvent *other = &gObjectEvents[i];
        s16 x = other->currentCoords.x - MAP_OFFSET, y = other->currentCoords.y - MAP_OFFSET;
        if (i != id && other->active
         && other->mapNum == gSaveBlock1Ptr->location.mapNum
         && other->mapGroup == gSaveBlock1Ptr->location.mapGroup
         && x >= 0 && x < NIHAAL_EXIT_WIDTH && y >= 0 && y < NIHAAL_EXIT_HEIGHT)
            sExitFloor[y * NIHAAL_EXIT_WIDTH + x] = FALSE;
    }
    if (!NihaalGallery_PlanExit(sExitFloor,
        actor->currentCoords.x - MAP_OFFSET, actor->currentCoords.y - MAP_OFFSET,
        playerExit ? -1 : player->currentCoords.x - MAP_OFFSET,
        playerExit ? -1 : player->currentCoords.y - MAP_OFFSET,
        playerExit, sExitMovement, ARRAY_COUNT(sExitMovement)))
        return FALSE;
    actor->directionOverwrite = DIR_NONE;
    if (ScriptMovement_StartObjectMovementScript(playerExit ? LOCALID_PLAYER : 1,
        gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, sExitMovement))
        return FALSE; // ScriptMovement reports TRUE on failure.
    CameraObjectSetFollowedSpriteId(actor->spriteId);
    return TRUE;
}

u16 NihaalGallery_StartNihaalExit(void)
{
    return StartHouseExit(FALSE);
}

u16 NihaalGallery_StartPlayerExit(void)
{
    return StartHouseExit(TRUE);
}

void NihaalGallery_RestorePlayerCamera(void)
{
    if (gPlayerAvatar.objectEventId < OBJECT_EVENTS_COUNT
     && gObjectEvents[gPlayerAvatar.objectEventId].active
     && gObjectEvents[gPlayerAvatar.objectEventId].isPlayer)
        CameraObjectSetFollowedSpriteId(GetPlayerAvatarSpriteId());
}

void NihaalGallery_HideBystander(void)
{
    if (!InScenicTown())
        return;
    FlagSet(FLAG_HIDE_OLDALE_GIRL);
    if (gSaveBlock1Ptr->objectEventTemplates[0].localId == LOCALID_OLDALE_RETIRED_GIRL)
        gSaveBlock1Ptr->objectEventTemplates[0].flagId = FLAG_HIDE_OLDALE_GIRL;
    RemoveObjectEventByLocalIdAndMap(LOCALID_OLDALE_RETIRED_GIRL,
        MAP_NUM(MAP_OLDALE_TOWN), MAP_GROUP(MAP_OLDALE_TOWN));
}

u16 NihaalGallery_PrepareTownActors(void)
{
    u32 i;
    u8 id;
    if (!InScenicTown()
     || !FlagGet(FLAG_NIHAAL_GALLERY_PENDING)
     || FlagGet(FLAG_NIHAAL_GALLERY_DONE)
     || gMapHeader.events->objectEventCount < 8)
        return FALSE;
    // Slots 1-4 predate this scene and must retain their saved positions.
    // Validate the header before copying/spawning any appended template.
    for (i = 0; i < ARRAY_COUNT(sCastIds); i++)
        if (gMapHeader.events->objectEvents[4 + i].localId != sCastIds[i])
            return FALSE;
    NihaalGallery_HideBystander();
    FlagClear(FLAG_NIHAAL_GALLERY_HIDE_CAST);
    for (i = 0; i < ARRAY_COUNT(sCastIds); i++)
    {
        gSaveBlock1Ptr->objectEventTemplates[4 + i] = gMapHeader.events->objectEvents[4 + i];
        if (TryGetObjectEventIdByLocalIdAndMap(sCastIds[i],
                MAP_NUM(MAP_OLDALE_TOWN), MAP_GROUP(MAP_OLDALE_TOWN), &id))
            TrySpawnObjectEvent(sCastIds[i], MAP_NUM(MAP_OLDALE_TOWN), MAP_GROUP(MAP_OLDALE_TOWN));
        if (TryGetObjectEventIdByLocalIdAndMap(sCastIds[i],
                MAP_NUM(MAP_OLDALE_TOWN), MAP_GROUP(MAP_OLDALE_TOWN), &id)
         || id >= OBJECT_EVENTS_COUNT || !gObjectEvents[id].active)
            return FALSE;
    }
    return TRUE;
}

void NihaalGallery_ClearTownCast(void)
{
    u32 i;
    if (!InScenicTown())
        return;
    FlagSet(FLAG_NIHAAL_GALLERY_HIDE_CAST);
    for (i = 0; i < ARRAY_COUNT(sCastIds); i++)
        RemoveObjectEventByLocalIdAndMap(sCastIds[i],
            MAP_NUM(MAP_OLDALE_TOWN), MAP_GROUP(MAP_OLDALE_TOWN));
}
