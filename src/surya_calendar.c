#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_camera.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "surya_calendar.h"
#include "surya_quest.h"
#include "surya_calendar_generated.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/songs.h"

#define STUDY_WIDTH SURYA_CALENDAR_WIDTH
#define STUDY_HEIGHT SURYA_CALENDAR_HEIGHT
#define STUDY_CELLS (STUDY_WIDTH * STUDY_HEIGHT)

extern const u8 SuryaSecret_EventScript_GateOpened[];
extern const u8 SuryaSecret_EventScript_FinalRoomHint[];
static EWRAM_DATA bool8 sFollowing = FALSE;
static EWRAM_DATA bool8 sNoticePending = FALSE;
static EWRAM_DATA u8 sNotice = 0;
static EWRAM_DATA s16 sTargetX = 0;
static EWRAM_DATA s16 sTargetY = 0;
static EWRAM_DATA struct SuryaSecretTrail sTrail = {0};
static EWRAM_DATA bool8 sBridgeOpen = FALSE;
static EWRAM_DATA bool8 sResetFinal = FALSE;
// Bounded BFS scratch space belongs in EWRAM, not the small field-task stack.
static EWRAM_DATA s16 sQueue[STUDY_CELLS] = {0};
static EWRAM_DATA u8 sFirst[STUDY_CELLS] = {0};
static EWRAM_DATA bool8 sSeen[STUDY_CELLS] = {FALSE};
static void Task_StudyPartner(u8 taskId);

static bool32 InStudy(void)
{
    return gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SURYA_CALENDAR)
        && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SURYA_CALENDAR);
}

static struct ObjectEvent *Partner(void)
{
    u8 id;
    if (TryGetObjectEventIdByLocalIdAndMap(LOCALID_SURYA_SECRET_NIHAAL,
        gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
        return NULL;
    return &gObjectEvents[id];
}

static void ApplyGate(u32 gate, bool32 redraw)
{
    static const s16 xs[] = {8,20,28};
    static const s16 ys[] = {9,8,4};
    static const u16 metatiles[] = {SURYA_CALENDAR_GATE_1_OPEN,
        SURYA_CALENDAR_GATE_2_OPEN,SURYA_CALENDAR_GATE_3_OPEN};
    s16 x = xs[gate], y = ys[gate];
    u16 metatile = metatiles[gate];
    MapGridSetMetatileIdAt(x + MAP_OFFSET, y + MAP_OFFSET, metatile);
    if (redraw)
        CurrentMapDrawMetatileAt(x + MAP_OFFSET, y + MAP_OFFSET);
    if (gate == 1)
    {
        MapGridSetMetatileIdAt(23 + MAP_OFFSET, 5 + MAP_OFFSET, SURYA_CALENDAR_ENTRY_OPEN);
        if (redraw)
            CurrentMapDrawMetatileAt(23 + MAP_OFFSET, 5 + MAP_OFFSET);
    }
}

void SuryaSecret_Load(void)
{
    if (!InStudy())
        return;
    // Older study saves have only two templates. Append the crate without
    // touching their Nihaal/Steph identities, positions, or recruitment flags.
    if (gSaveBlock1Ptr->objectEventTemplates[2].localId != LOCALID_SURYA_SECRET_CRATE)
        gSaveBlock1Ptr->objectEventTemplates[2] = gMapHeader.events->objectEvents[2];
    if (FlagGet(FLAG_SURYA_CALENDAR_GATE_1))
        ApplyGate(0, FALSE);
    if (FlagGet(FLAG_SURYA_CALENDAR_GATE_2))
        ApplyGate(1, FALSE);
    if (FlagGet(FLAG_SURYA_CALENDAR_GATE_3) || FlagGet(FLAG_SURYA_CALENDAR_OBTAINED))
        ApplyGate(2, FALSE);
    sBridgeOpen = FALSE;
}

void SuryaSecret_Setup(void)
{
    sFollowing = FALSE;
    sTrail.initialized = FALSE;
    sTrail.count = 0;
    sNoticePending = FALSE;
    if (InStudy())
    {
        SetObjEventTemplateCoords(LOCALID_SURYA_SECRET_NIHAAL,
            sResetFinal ? 25 : 4, sResetFinal ? 14 : 12);
        SetObjEventTemplateCoords(LOCALID_SURYA_SECRET_CRATE, 25, 12);
    }
    sResetFinal = FALSE;
}

u16 SuryaSecret_Start(void)
{
    struct ObjectEvent *npc;
    struct ObjectEvent *player;
    u8 crateId;
    if (!InStudy() || gMain.callback2 != CB2_Overworld
     || gPlayerAvatar.objectEventId >= OBJECT_EVENTS_COUNT)
        return 0;
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (!player->active || !player->isPlayer || player->spriteId >= MAX_SPRITES
     || !gSprites[player->spriteId].inUse)
        return 0;
    npc = Partner();
    if (npc == NULL)
    {
        TrySpawnObjectEvent(LOCALID_SURYA_SECRET_NIHAAL,
            gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
        npc = Partner();
        if (npc == NULL)
            return 0;
    }
    if (MapGridGetCollisionAt(player->currentCoords.x, player->currentCoords.y)
     && !(player->currentCoords.x == 14 + MAP_OFFSET && player->currentCoords.y == 8 + MAP_OFFSET))
        return 1; // Reload an older save standing where the new pit now is.
    if (TryGetObjectEventIdByLocalIdAndMap(LOCALID_SURYA_SECRET_CRATE,
        gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &crateId))
        TrySpawnObjectEvent(LOCALID_SURYA_SECRET_CRATE,
            gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
    npc->trackedByCamera = FALSE;
    if (npc->currentCoords.x == player->currentCoords.x
     && npc->currentCoords.y == player->currentCoords.y)
        TryMoveObjectEventToMapCoords(LOCALID_SURYA_SECRET_NIHAAL,
            gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, 3, 12);
    if (FindTaskIdByFunc(Task_StudyPartner) == TASK_NONE)
        CreateTask(Task_StudyPartner, 79);
    return 0;
}

void SuryaSecret_Follow(void)
{
    struct ObjectEvent *npc = Partner();
    struct ObjectEvent *player = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (!InStudy() || !SuryaQuest_ChallengesReady() || npc == NULL)
        return;
    sFollowing = TRUE;
    SuryaSecret_TrailReset(&sTrail, player->currentCoords.x, player->currentCoords.y);
}

void SuryaSecret_Wait(void)
{
    sFollowing = FALSE;
    sTrail.count = 0;
}

void SuryaSecret_TrailReset(struct SuryaSecretTrail *trail, s16 px, s16 py)
{
    trail->head = trail->count = 0;
    trail->playerX = px;
    trail->playerY = py;
    trail->initialized = TRUE;
}

static void PopTrail(struct SuryaSecretTrail *trail)
{
    trail->head = (trail->head + 1) % SURYA_SECRET_TRAIL_CAPACITY;
    trail->count--;
}

void SuryaSecret_TrailRecord(struct SuryaSecretTrail *trail, s16 px, s16 py)
{
    s16 dx, dy;
    u32 tail;
    if (!trail->initialized)
    {
        SuryaSecret_TrailReset(trail, px, py);
        return;
    }
    dx = px - trail->playerX;
    dy = py - trail->playerY;
    if ((dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy) > 1)
    {
        SuryaSecret_TrailReset(trail, px, py);
        return; // A warp/reload is not a walkable breadcrumb.
    }
    if (!dx && !dy)
        return; // Facing changes and idle frames never move the follower.
    // Backtracking must not leave a waypoint underneath the player.
    for (u32 i = 0; i < trail->count; i++)
    {
        u32 index = (trail->head + i) % SURYA_SECRET_TRAIL_CAPACITY;
        if (trail->x[index] == px && trail->y[index] == py)
        {
            for (u32 j = 0; j <= i; j++)
                PopTrail(trail);
            break;
        }
    }
    if (trail->count == SURYA_SECRET_TRAIL_CAPACITY)
        PopTrail(trail);
    tail = (trail->head + trail->count) % SURYA_SECRET_TRAIL_CAPACITY;
    trail->x[tail] = trail->playerX;
    trail->y[tail] = trail->playerY;
    trail->count++;
    trail->playerX = px;
    trail->playerY = py;
}

bool32 SuryaSecret_TrailTarget(struct SuryaSecretTrail *trail, s16 nx, s16 ny, s16 *tx, s16 *ty)
{
    while (trail->count)
    {
        u32 head = trail->head;
        if ((trail->x[head] == nx && trail->y[head] == ny)
         || (trail->x[head] == trail->playerX && trail->y[head] == trail->playerY))
        {
            PopTrail(trail);
            continue;
        }
        *tx = trail->x[head];
        *ty = trail->y[head];
        return TRUE;
    }
    return FALSE;
}

bool32 SuryaSecret_FollowerCollisionExempt(const struct ObjectEvent *moving, const struct ObjectEvent *other, s16 x, s16 y)
{
    if (!sFollowing || !InStudy() || !SuryaQuest_ChallengesReady()
     || ScriptContext_IsEnabled() || ArePlayerFieldControlsLocked())
        return FALSE;
    if (other->localId == LOCALID_SURYA_SECRET_NIHAAL && moving->isPlayer
     && other->mapNum == MAP_NUM(MAP_SURYA_CALENDAR) && other->mapGroup == MAP_GROUP(MAP_SURYA_CALENDAR))
        return TRUE; // Permit the standard follower swap on a reversal.
    if (moving->localId == LOCALID_SURYA_SECRET_NIHAAL && other->isPlayer
     && moving->mapNum == MAP_NUM(MAP_SURYA_CALENDAR) && moving->mapGroup == MAP_GROUP(MAP_SURYA_CALENDAR))
        return x != other->currentCoords.x || y != other->currentCoords.y;
    // Only the player's vacated/reserved previous tile is exempt for Nihaal.
    // WAIT, the crate, Steph, walls, and all objects in other maps stay solid.
    return FALSE;
}

u16 SuryaSecret_GateNotice(void)
{
    return sNotice;
}

bool32 SuryaSecret_OnPlatePair(u32 pair, s16 px, s16 py, s16 nx, s16 ny)
{
    return pair == 0 && ((px == 4 && py == 11 && nx == 6 && ny == 9)
        || (px == 6 && py == 9 && nx == 4 && ny == 11));
}

bool32 SuryaSecret_BridgeHeld(bool32 following, s16 nx, s16 ny)
{
    return !following && nx == 11 && ny == 11;
}

static u32 FinalPlateBit(s16 x, s16 y)
{
    if (x == 26 && y == 6)
        return 1;
    if (x == 30 && y == 9)
        return 2;
    if (x == 26 && y == 13)
        return 4;
    return 0;
}

bool32 SuryaSecret_FinalSwitches(s16 px, s16 py, s16 nx, s16 ny, s16 cx, s16 cy)
{
    u32 player = FinalPlateBit(px, py), partner = FinalPlateBit(nx, ny), crate = FinalPlateBit(cx, cy);
    return player && partner && crate && (player | partner | crate) == 7;
}

bool32 SuryaSecret_FinalHintDue(s16 px, s16 py, s16 nx, s16 ny, bool32 alreadyShown)
{
    return !alreadyShown && px >= 24 && px <= 31 && py >= 5 && py <= 14
        && nx >= 24 && nx <= 31 && ny >= 5 && ny <= 14;
}

u16 SuryaSecret_UnlockShortcut(void)
{
    struct ObjectEvent *player;
    if (!InStudy() || !SuryaQuest_ChallengesReady() || !FlagGet(FLAG_SURYA_CALENDAR_GATE_1))
        return FALSE;
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    // The lever must be reached on the far bank; it cannot be called remotely.
    {
        s16 dx = player->currentCoords.x - MAP_OFFSET - 20;
        s16 dy = player->currentCoords.y - MAP_OFFSET - 3;
        if ((dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy) != 1)
            return FALSE;
    }
    FlagSet(FLAG_SURYA_CALENDAR_GATE_2);
    ApplyGate(1, TRUE);
    PlaySE(SE_PIN);
    return TRUE;
}

u16 SuryaSecret_PrepareCratePush(void)
{
    u8 id;
    s16 x, y;
    enum Direction direction = GetPlayerFacingDirection();
    struct ObjectEvent *crate;
    if (!InStudy() || !SuryaQuest_ChallengesReady() || !FlagGet(FLAG_SURYA_CALENDAR_GATE_2)
     || TryGetObjectEventIdByLocalIdAndMap(LOCALID_SURYA_SECRET_CRATE,
        gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
        return DIR_NONE;
    crate = &gObjectEvents[id];
    x = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.x;
    y = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.y;
    MoveCoords(direction, &x, &y);
    if (x != crate->currentCoords.x || y != crate->currentCoords.y)
        return DIR_NONE;
    MoveCoords(direction, &x, &y);
    // Crate stays in the final room, never in a doorway or on the bridge.
    if (x < MAP_OFFSET + 24 || x > MAP_OFFSET + 31
     || y < MAP_OFFSET + 5 || y > MAP_OFFSET + 14
     || GetCollisionAtCoords(crate, x, y, direction) != COLLISION_NONE)
        return DIR_NONE;
    return direction;
}

void SuryaSecret_SaveCrate(void)
{
    u8 id;
    if (InStudy() && !TryGetObjectEventIdByLocalIdAndMap(LOCALID_SURYA_SECRET_CRATE,
        gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
        SetObjEventTemplateCoords(LOCALID_SURYA_SECRET_CRATE,
            gObjectEvents[id].currentCoords.x - MAP_OFFSET,
            gObjectEvents[id].currentCoords.y - MAP_OFFSET);
}

void SuryaSecret_PrepareReset(void)
{
    sFollowing = FALSE;
    sTrail.count = 0;
    sResetFinal = FlagGet(FLAG_SURYA_CALENDAR_GATE_2);
}

static bool32 OnBridge(struct ObjectEvent *object)
{
    return (object->currentCoords.x == 14 + MAP_OFFSET && object->currentCoords.y == 8 + MAP_OFFSET)
        || (object->previousCoords.x == 14 + MAP_OFFSET && object->previousCoords.y == 8 + MAP_OFFSET);
}

static void UpdateBridge(struct ObjectEvent *npc, struct ObjectEvent *player)
{
    // Never retract beneath an actor, including while a walking step finishes.
    bool32 open = SuryaSecret_BridgeHeld(sFollowing,
        npc->currentCoords.x - MAP_OFFSET, npc->currentCoords.y - MAP_OFFSET)
        || OnBridge(player) || OnBridge(npc);
    if (open != sBridgeOpen)
    {
        sBridgeOpen = open;
        MapGridSetMetatileIdAt(14 + MAP_OFFSET, 8 + MAP_OFFSET,
            open ? SURYA_CALENDAR_BRIDGE_OPEN : SURYA_CALENDAR_BRIDGE_CLOSED);
        CurrentMapDrawMetatileAt(14 + MAP_OFFSET, 8 + MAP_OFFSET);
    }
}

static enum Direction NextPartnerStep(struct ObjectEvent *npc)
{
    s16 head = 0, tail = 0;
    s16 sx = npc->currentCoords.x - MAP_OFFSET, sy = npc->currentCoords.y - MAP_OFFSET;
    s16 tx = sTargetX - MAP_OFFSET, ty = sTargetY - MAP_OFFSET;
    static const s8 dx[] = {0, 0, -1, 1};
    static const s8 dy[] = {1, -1, 0, 0};
    static const u8 dirs[] = {DIR_SOUTH, DIR_NORTH, DIR_WEST, DIR_EAST};
    if (sx < 0 || sy < 0 || sx >= STUDY_WIDTH || sy >= STUDY_HEIGHT
     || tx < 0 || ty < 0 || tx >= STUDY_WIDTH || ty >= STUDY_HEIGHT)
        return DIR_NONE;
    for (u32 i = 0; i < STUDY_CELLS; i++)
        sSeen[i] = FALSE;
    sQueue[tail++] = sy * STUDY_WIDTH + sx;
    sSeen[sy * STUDY_WIDTH + sx] = TRUE;
    sFirst[sy * STUDY_WIDTH + sx] = DIR_NONE;
    while (head < tail)
    {
        s16 cell = sQueue[head++];
        s16 x = cell % STUDY_WIDTH, y = cell / STUDY_WIDTH;
        if (x == tx && y == ty)
            return sFirst[cell];
        for (u32 i = 0; i < 4; i++)
        {
            s16 nx = x + dx[i], ny = y + dy[i], next;
            u8 id;
            if (nx < 0 || ny < 0 || nx >= STUDY_WIDTH || ny >= STUDY_HEIGHT)
                continue;
            next = ny * STUDY_WIDTH + nx;
            if (sSeen[next] || MapGridGetCollisionAt(nx + MAP_OFFSET, ny + MAP_OFFSET))
                continue;
            id = GetObjectEventIdByXY(nx + MAP_OFFSET, ny + MAP_OFFSET);
            if (id != OBJECT_EVENTS_COUNT && &gObjectEvents[id] != npc)
                continue;
            sSeen[next] = TRUE;
            sFirst[next] = head == 1 ? dirs[i] : sFirst[cell];
            sQueue[tail++] = next;
        }
    }
    return DIR_NONE;
}

static void Task_StudyPartner(u8 taskId)
{
    struct ObjectEvent *npc, *player;
    if (!InStudy())
    {
        sFollowing = FALSE;
        sTrail.initialized = FALSE;
        sTrail.count = 0;
        DestroyTask(taskId);
        return;
    }
    if (gMain.callback2 != CB2_Overworld || gPlayerAvatar.objectEventId >= OBJECT_EVENTS_COUNT)
        return;
    if (!SuryaQuest_ChallengesReady())
    {
        sFollowing = FALSE;
        sTrail.count = 0;
        return;
    }
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (!player->active || !player->isPlayer)
        return;
    // Record every tile change, including while Nihaal is finishing a step or
    // the player is running. Waiting until both stop loses the corner history.
    if (sFollowing)
        SuryaSecret_TrailRecord(&sTrail, player->currentCoords.x, player->currentCoords.y);
    if (ScriptContext_IsEnabled() || ArePlayerFieldControlsLocked())
        return;
    npc = Partner();
    if (npc == NULL)
        return;
    ObjectEventClearHeldMovementIfFinished(npc);
    if (ObjectEventIsHeldMovementActive(npc))
        return;
    SetObjEventTemplateCoords(LOCALID_SURYA_SECRET_NIHAAL,
        npc->currentCoords.x - MAP_OFFSET, npc->currentCoords.y - MAP_OFFSET);
    UpdateBridge(npc, player);
    if (!sFollowing && gPlayerAvatar.tileTransitionState == T_TILE_TRANSITION)
        return;
    if (sNoticePending)
    {
        sNoticePending = FALSE;
        ScriptContext_SetupScript(SuryaSecret_EventScript_GateOpened);
        return;
    }
    // A single observation when both partners reach the last room, not an
    // always-running map script or a walkthrough at the previous lever.
    if (FlagGet(FLAG_SURYA_CALENDAR_GATE_2) && !FlagGet(FLAG_SURYA_CALENDAR_GATE_3)
     && !FlagGet(FLAG_SURYA_CALENDAR_OBTAINED) && !gPaletteFade.active
     && gPlayerAvatar.tileTransitionState != T_TILE_TRANSITION
     && SuryaSecret_FinalHintDue(
        player->currentCoords.x - MAP_OFFSET, player->currentCoords.y - MAP_OFFSET,
        npc->currentCoords.x - MAP_OFFSET, npc->currentCoords.y - MAP_OFFSET,
        FlagGet(FLAG_SURYA_CALENDAR_FINAL_HINT)))
    {
        ScriptContext_SetupScript(SuryaSecret_EventScript_FinalRoomHint);
        return;
    }
    if (!sFollowing)
    {
        if (!FlagGet(FLAG_SURYA_CALENDAR_GATE_1) && SuryaSecret_OnPlatePair(0,
            player->currentCoords.x - MAP_OFFSET, player->currentCoords.y - MAP_OFFSET,
            npc->currentCoords.x - MAP_OFFSET, npc->currentCoords.y - MAP_OFFSET))
        {
            FlagSet(FLAG_SURYA_CALENDAR_GATE_1);
            ApplyGate(0, TRUE);
            PlaySE(SE_PIN);
            sNotice = 1;
            sNoticePending = TRUE;
        }
        if (FlagGet(FLAG_SURYA_CALENDAR_GATE_2) && !FlagGet(FLAG_SURYA_CALENDAR_GATE_3))
        {
            u8 id;
            if (!TryGetObjectEventIdByLocalIdAndMap(LOCALID_SURYA_SECRET_CRATE,
                gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id)
             && SuryaSecret_FinalSwitches(
                player->currentCoords.x - MAP_OFFSET, player->currentCoords.y - MAP_OFFSET,
                npc->currentCoords.x - MAP_OFFSET, npc->currentCoords.y - MAP_OFFSET,
                gObjectEvents[id].currentCoords.x - MAP_OFFSET,
                gObjectEvents[id].currentCoords.y - MAP_OFFSET))
            {
                FlagSet(FLAG_SURYA_CALENDAR_GATE_3);
                ApplyGate(2, TRUE);
                PlaySE(SE_PIN);
                sNotice = 3;
                sNoticePending = TRUE;
            }
        }
        return;
    }
    if (SuryaSecret_TrailTarget(&sTrail, npc->currentCoords.x, npc->currentCoords.y, &sTargetX, &sTargetY))
    {
        enum Direction dir;
        s16 x = npc->currentCoords.x, y = npc->currentCoords.y;
        dir = NextPartnerStep(npc);
        if (dir == DIR_NONE)
            return;
        MoveCoords(dir, &x, &y);
        if (GetCollisionAtCoords(npc, x, y, dir) == COLLISION_NONE)
            // Always animate a full normal-speed walking step. A longer trail
            // must not make him sprint/clip into position behind the player.
            ObjectEventSetHeldMovement(npc, GetWalkNormalMovementAction(dir));
    }
}
