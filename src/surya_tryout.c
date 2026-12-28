#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "field_camera.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "script.h"
#include "sound.h"
#include "surya_tryout.h"
#include "surya_quest.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/songs.h"
#include "surya_tryout_generated.h"

#define TRIAL_FRAMES (120 * 60)

extern const u8 SuryaTryout_EventScript_Timeout[];
extern const u8 SuryaTryout_EventScript_Halfway[];
static EWRAM_DATA bool8 sRunning = FALSE;
static EWRAM_DATA bool8 sStartAfterWarp = FALSE;
static EWRAM_DATA u8 sGoalIndex = 0;
static EWRAM_DATA bool8 sHalfwayShown = FALSE;
static EWRAM_DATA u32 sStartFrame = 0;
static void Task_TryoutTimer(u8 taskId);

u16 SuryaTryout_GetRound(void)
{
    if (sRunning)
        return sGoalIndex;
    return FlagGet(FLAG_SURYA_TRYOUT_ROUND_3) ? 3 : 0;
}

static bool32 IsTryoutRoom(void)
{
    return gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SURYA_TRYOUT)
        && gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SURYA_TRYOUT);
}

u16 SuryaTryout_SecondsAtFrame(u32 start, u32 now)
{
    u32 elapsed = now - start;
    if (elapsed >= TRIAL_FRAMES)
        return 0;
    return (TRIAL_FRAMES - elapsed + 59) / 60;
}

u16 SuryaTryout_GetStatus(void)
{
    if (sRunning)
        return SuryaTryout_SecondsAtFrame(sStartFrame, gMain.vblankCounter1) ? 1 : 2;
    return FlagGet(FLAG_SURYA_TRYOUT_ROUND_3) ? 3 : 0;
}

bool32 SuryaTryout_HalfwayDue(u32 start, u32 now, bool32 alreadyShown)
{
    u16 seconds = SuryaTryout_SecondsAtFrame(start, now);
    return !alreadyShown && seconds > 0 && seconds <= 60;
}

static void StopTimer(void)
{
    u8 taskId = FindTaskIdByFunc(Task_TryoutTimer);
    sRunning = FALSE;
    if (taskId != TASK_NONE)
        DestroyTask(taskId);
}

void SuryaTryout_Resume(void)
{
    if (!IsTryoutRoom() || !sRunning)
        return;
    if (FindTaskIdByFunc(Task_TryoutTimer) == TASK_NONE)
    {
        u8 taskId = CreateTask(Task_TryoutTimer, 80);
        gTasks[taskId].data[0] = -1;
        gTasks[taskId].data[1] = -1;
    }
}

static void FollowPlayer(void)
{
    for (u32 i = 0; i < OBJECT_EVENTS_COUNT; i++)
        gObjectEvents[i].trackedByCamera = (i == gPlayerAvatar.objectEventId);
    CameraObjectSetFollowedSpriteId(gPlayerAvatar.spriteId);
}

static void Task_TryoutTimer(u8 taskId)
{
    u16 seconds;
    (void)taskId;
    if (!IsTryoutRoom() || !SuryaQuest_ChallengesReady())
    {
        sStartAfterWarp = FALSE;
        StopTimer();
        return;
    }
    if (gMain.callback2 != CB2_Overworld)
        return;
    seconds = SuryaTryout_SecondsAtFrame(sStartFrame, gMain.vblankCounter1);
    if (!ScriptContext_IsEnabled()
     && !ArePlayerFieldControlsLocked() && !gPaletteFade.active
     && gPlayerAvatar.tileTransitionState != T_TILE_TRANSITION)
    {
        if (seconds == 0)
        {
            StopTimer();
            ScriptContext_SetupScript(SuryaTryout_EventScript_Timeout);
        }
        else if (SuryaTryout_HalfwayDue(sStartFrame, gMain.vblankCounter1, sHalfwayShown))
        {
            sHalfwayShown = TRUE;
            ScriptContext_SetupScript(SuryaTryout_EventScript_Halfway);
        }
    }
}

void SuryaTryout_Setup(void)
{
    if (!IsTryoutRoom())
        return;
    StopTimer();
    sGoalIndex = 0;
    sHalfwayShown = FALSE;
    // Partial goals are attempt-local now. Keep an already-earned completion
    // and Simi recruitment, so old saves can still replay for practice.
    if (!FlagGet(FLAG_SURYA_TRYOUT_ROUND_3))
    {
        FlagClear(FLAG_SURYA_TRYOUT_ROUND_1);
        FlagClear(FLAG_SURYA_TRYOUT_ROUND_2);
    }
    FlagClear(FLAG_SURYA_TRYOUT_HIDE_BALL);
    SetObjEventTemplateCoords(LOCALID_SURYA_TRYOUT_BALL, sTryoutRounds[0].ballX, sTryoutRounds[0].ballY);
}

void SuryaTryout_ResetField(void)
{
    if (!IsTryoutRoom() || !SuryaQuest_ChallengesReady())
        return;
    StopTimer();
    sGoalIndex = 0;
    sStartAfterWarp = TRUE;
    // The script does a same-map warp. Do NOT teleport live objects here:
    // a full field reload also rebuilds camera origin and sprite offsets.
}

u16 SuryaTryout_FinishLoading(void)
{
    u8 id;
    struct ObjectEvent *player;
    if (!IsTryoutRoom())
        return 0;
    FollowPlayer();
    if (TryGetObjectEventIdByLocalIdAndMap(LOCALID_SURYA_TRYOUT_BALL,
        gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
        return 0;
    player = &gObjectEvents[gPlayerAvatar.objectEventId];
    if (player->currentCoords.x == gObjectEvents[id].currentCoords.x
     && player->currentCoords.y == gObjectEvents[id].currentCoords.y)
        return 1; // Script reloads at the safe start using the warp/camera path.
    if (sStartAfterWarp)
    {
        sStartAfterWarp = FALSE;
        if (!SuryaQuest_ChallengesReady())
            return 0;
        sStartFrame = gMain.vblankCounter1;
        sRunning = TRUE;
        SuryaTryout_Resume();
    }
    return 0;
}

u16 SuryaTryout_PreparePush(void)
{
    u8 id;
    s16 x, y;
    enum Direction direction = GetPlayerFacingDirection();
    struct ObjectEvent *ball;
    if (!IsTryoutRoom() || !SuryaQuest_ChallengesReady() || SuryaTryout_GetStatus() != 1)
        return DIR_NONE;
    if (TryGetObjectEventIdByLocalIdAndMap(LOCALID_SURYA_TRYOUT_BALL,
        gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
        return DIR_NONE;
    ball = &gObjectEvents[id];
    x = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.x;
    y = gObjectEvents[gPlayerAvatar.objectEventId].currentCoords.y;
    MoveCoords(direction, &x, &y);
    if (x != ball->currentCoords.x || y != ball->currentCoords.y)
        return DIR_NONE;
    MoveCoords(direction, &x, &y);
    // Never push the ball out through the pitch's entrance.
    if (x < MAP_OFFSET + 4 || x > MAP_OFFSET + 12
     || y < MAP_OFFSET + 4 || y > MAP_OFFSET + 10)
        return DIR_NONE;
    if (GetCollisionAtCoords(ball, x, y, direction) != COLLISION_NONE)
        return DIR_NONE;
    return direction;
}

u16 SuryaTryout_CheckGoal(void)
{
    u8 id;
    u32 round = sGoalIndex;
    if (!IsTryoutRoom() || !SuryaQuest_ChallengesReady()
     || SuryaTryout_GetStatus() != 1 || round >= ARRAY_COUNT(sTryoutRounds))
        return 0;
    if (TryGetObjectEventIdByLocalIdAndMap(LOCALID_SURYA_TRYOUT_BALL,
        gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
        return 0;
    if (gObjectEvents[id].currentCoords.x != sTryoutRounds[round].goalX + MAP_OFFSET
     || gObjectEvents[id].currentCoords.y != sTryoutRounds[round].goalY + MAP_OFFSET)
        return 0;
    sGoalIndex++;
    PlaySE(SE_PIN);
    if (round == 2)
    {
        FlagSet(FLAG_SURYA_TRYOUT_ROUND_1);
        FlagSet(FLAG_SURYA_TRYOUT_ROUND_2);
        FlagSet(FLAG_SURYA_TRYOUT_ROUND_3);
        StopTimer();
    }
    return round + 1;
}
