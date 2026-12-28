#include "global.h"
#include "test/test.h"
#include "surya_calendar.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "main.h"
#include "overworld.h"
#include "sprite.h"
#include "script.h"
#include "event_object_movement.h"
#include "constants/event_objects.h"
#include "event_data.h"
#include "constants/flags.h"

extern u32 FldEff_Shadow(void);

extern const u8 SPECIAL_SuryaSecret_Follow;
extern const u8 SPECIAL_SuryaSecret_Wait;
extern const u8 SPECIAL_SuryaSecret_Start;
extern const u8 SPECIAL_SuryaSecret_UnlockShortcut;
extern const u8 SPECIAL_SuryaSecret_PrepareCratePush;
extern const u8 SPECIAL_SuryaSecret_SaveCrate;
extern const u8 SPECIAL_SuryaSecret_PrepareReset;
extern u16 (*const gSpecials[])(void);

TEST("LNS: FOLLOW and WAIT specials point to native code rather than script labels")
{
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_SuryaSecret_Follow], (uintptr_t)SuryaSecret_Follow);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_SuryaSecret_Wait], (uintptr_t)SuryaSecret_Wait);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_SuryaSecret_Start], (uintptr_t)SuryaSecret_Start);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_SuryaSecret_UnlockShortcut], (uintptr_t)SuryaSecret_UnlockShortcut);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_SuryaSecret_PrepareCratePush], (uintptr_t)SuryaSecret_PrepareCratePush);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_SuryaSecret_SaveCrate], (uintptr_t)SuryaSecret_SaveCrate);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_SuryaSecret_PrepareReset], (uintptr_t)SuryaSecret_PrepareReset);
}

TEST("LNS: red study gate requires two different actors on matching plates")
{
    EXPECT(SuryaSecret_OnPlatePair(0, 4, 11, 6, 9));
    EXPECT(SuryaSecret_OnPlatePair(0, 6, 9, 4, 11));
    EXPECT(!SuryaSecret_OnPlatePair(0, 4, 11, 4, 11));
    EXPECT(!SuryaSecret_OnPlatePair(0, 6, 10, 4, 11));
}

TEST("LNS: temporary study bridge requires Nihaal waiting on the blue plate")
{
    EXPECT(SuryaSecret_BridgeHeld(FALSE, 11, 11));
    EXPECT(!SuryaSecret_BridgeHeld(TRUE, 11, 11));
    EXPECT(!SuryaSecret_BridgeHeld(FALSE, 11, 12));
    EXPECT(!SuryaSecret_BridgeHeld(FALSE, 4, 11));
    EXPECT(!SuryaSecret_OnPlatePair(1, 4, 11, 6, 9));
}

TEST("LNS: final study gate accepts every assignment of three occupants to three plates")
{
    static const s16 plates[3][2] = {{26,6},{30,9},{26,13}};
    for (u32 p = 0; p < 3; p++)
        for (u32 n = 0; n < 3; n++)
            for (u32 c = 0; c < 3; c++)
                EXPECT_EQ(SuryaSecret_FinalSwitches(
                    plates[p][0], plates[p][1], plates[n][0], plates[n][1], plates[c][0], plates[c][1]),
                    p != n && p != c && n != c);
    EXPECT(!SuryaSecret_FinalSwitches(30, 9, 26, 13, 25, 6));
    EXPECT(!SuryaSecret_FinalSwitches(30, 9, 30, 9, 26, 6));
    EXPECT(!SuryaSecret_FinalSwitches(30, 9, 26, 12, 26, 6));
    EXPECT(!SuryaSecret_FinalSwitches(25, 6, 26, 13, 30, 9));
}

TEST("LNS: final-room observation waits for both partners and is not repeated")
{
    EXPECT(!SuryaSecret_FinalHintDue(24, 5, 23, 5, FALSE));
    EXPECT(SuryaSecret_FinalHintDue(25, 5, 24, 5, FALSE));
    EXPECT(SuryaSecret_FinalHintDue(25, 13, 25, 14, FALSE));
    EXPECT(!SuryaSecret_FinalHintDue(25, 13, 25, 14, TRUE));
    EXPECT(!SuryaSecret_FinalHintDue(20, 4, 20, 5, FALSE));
    EXPECT(!SuryaSecret_FinalHintDue(28, 3, 28, 2, FALSE));
}

TEST("LNS: early study resume cannot allocate sprites against the previous map")
{
    MainCallback oldCallback = gMain.callback2;
    s8 oldNum = gSaveBlock1Ptr->location.mapNum;
    s8 oldGroup = gSaveBlock1Ptr->location.mapGroup;
    u32 before = 0, after = 0;
    for (u32 i = 0; i < MAX_SPRITES; i++)
        before += gSprites[i].inUse;
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SURYA_CALENDAR);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_SURYA_CALENDAR);
    gMain.callback2 = CB2_LoadMap;
    for (u32 visit = 0; visit < 16; visit++)
        EXPECT_EQ(SuryaSecret_Start(), 0);
    for (u32 i = 0; i < MAX_SPRITES; i++)
        after += gSprites[i].inUse;
    EXPECT_EQ(before, after);
    gMain.callback2 = oldCallback;
    gSaveBlock1Ptr->location.mapNum = oldNum;
    gSaveBlock1Ptr->location.mapGroup = oldGroup;
}

TEST("LNS: study actors never allocate weather-palette shadow rings")
{
    s32 saved[3];
    u32 before = 0, after = 0;
    for (u32 i = 0; i < 3; i++)
        saved[i] = gFieldEffectArguments[i];
    for (u32 i = 0; i < MAX_SPRITES; i++)
        before += gSprites[i].inUse;
    gFieldEffectArguments[1] = MAP_NUM(MAP_SURYA_CALENDAR);
    gFieldEffectArguments[2] = MAP_GROUP(MAP_SURYA_CALENDAR);
    for (u32 visit = 0; visit < 8; visit++)
        for (u32 actor = 0; actor < 4; actor++)
        {
            gFieldEffectArguments[0] = actor;
            EXPECT_EQ(FldEff_Shadow(), 0);
        }
    for (u32 i = 0; i < MAX_SPRITES; i++)
        after += gSprites[i].inUse;
    EXPECT_EQ(before, after);
    for (u32 i = 0; i < 3; i++)
        gFieldEffectArguments[i] = saved[i];
}

TEST("LNS: study follower keeps each corner instead of cutting across sideways movement")
{
    struct SuryaSecretTrail trail = {0};
    s16 x, y;
    SuryaSecret_TrailReset(&trail, 4, 10);
    SuryaSecret_TrailRecord(&trail, 5, 10);
    SuryaSecret_TrailRecord(&trail, 5, 9);
    SuryaSecret_TrailRecord(&trail, 6, 9);
    EXPECT(SuryaSecret_TrailTarget(&trail, 3, 10, &x, &y));
    EXPECT_EQ(x, 4);
    EXPECT_EQ(y, 10);
    EXPECT(SuryaSecret_TrailTarget(&trail, 4, 10, &x, &y));
    EXPECT_EQ(x, 5);
    EXPECT_EQ(y, 10);
    EXPECT(SuryaSecret_TrailTarget(&trail, 5, 10, &x, &y));
    EXPECT_EQ(x, 5);
    EXPECT_EQ(y, 9);
    EXPECT(!SuryaSecret_TrailTarget(&trail, 5, 9, &x, &y));
}

TEST("LNS: study follower never targets the player on a reversal")
{
    struct SuryaSecretTrail trail = {0};
    s16 x, y;
    SuryaSecret_TrailReset(&trail, 4, 10);
    SuryaSecret_TrailRecord(&trail, 5, 10);
    SuryaSecret_TrailRecord(&trail, 4, 10);
    EXPECT(SuryaSecret_TrailTarget(&trail, 3, 10, &x, &y));
    EXPECT_EQ(x, 5);
    EXPECT_EQ(y, 10);
    EXPECT(!SuryaSecret_TrailTarget(&trail, 5, 10, &x, &y));
}

TEST("LNS: study follower does not step sideways for idle facing changes")
{
    struct SuryaSecretTrail trail = {0};
    s16 x, y;
    SuryaSecret_TrailReset(&trail, 4, 10);
    for (u32 frame = 0; frame < 120; frame++)
        SuryaSecret_TrailRecord(&trail, 4, 10);
    EXPECT(!SuryaSecret_TrailTarget(&trail, 3, 10, &x, &y));
    EXPECT_EQ(trail.count, 0);
    SuryaSecret_TrailRecord(&trail, 5, 10);
    SuryaSecret_TrailReset(&trail, 10, 10);
    EXPECT(!SuryaSecret_TrailTarget(&trail, 3, 10, &x, &y));
}

TEST("LNS: study running breadcrumbs stay bounded and a warp clears the old route")
{
    struct SuryaSecretTrail trail = {0};
    s16 x, y;
    SuryaSecret_TrailReset(&trail, 0, 10);
    for (u32 step = 1; step <= 200; step++)
        SuryaSecret_TrailRecord(&trail, step, 10);
    EXPECT_EQ(trail.count, SURYA_SECRET_TRAIL_CAPACITY);
    EXPECT(trail.head < SURYA_SECRET_TRAIL_CAPACITY);
    EXPECT(SuryaSecret_TrailTarget(&trail, -1, 10, &x, &y));
    EXPECT_EQ(x, 200 - SURYA_SECRET_TRAIL_CAPACITY);
    EXPECT_EQ(y, 10);
    SuryaSecret_TrailRecord(&trail, 4, 14);
    EXPECT_EQ(trail.count, 0);
    EXPECT(!SuryaSecret_TrailTarget(&trail, -1, 10, &x, &y));
}

TEST("LNS: study follower yields for backtracking but WAIT and the crate remain solid")
{
    struct ObjectEvent oldPlayer = gObjectEvents[0], oldNpc = gObjectEvents[1];
    u8 oldAvatarId = gPlayerAvatar.objectEventId;
    s8 oldNum = gSaveBlock1Ptr->location.mapNum, oldGroup = gSaveBlock1Ptr->location.mapGroup;
    bool32 oldAppointment = FlagGet(FLAG_SURYA_APPOINTMENT_RECEIVED);
    bool32 oldFocus = FlagGet(FLAG_SURYA_FOCUS_EXCUSE);
    struct ObjectEvent crate = {.active = TRUE, .localId = LOCALID_SURYA_SECRET_CRATE};
    // A native unit test hasn't entered an overworld: initialize its script
    // context as the field loader would (zero is CONTEXT_RUNNING, not idle).
    ScriptContext_Init();
    UnlockPlayerFieldControls();
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SURYA_CALENDAR);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_SURYA_CALENDAR);
    gPlayerAvatar.objectEventId = 0;
    gObjectEvents[0] = (struct ObjectEvent){
        .active = TRUE, .isPlayer = TRUE, .localId = OBJ_EVENT_ID_PLAYER,
        .mapNum = MAP_NUM(MAP_SURYA_CALENDAR), .mapGroup = MAP_GROUP(MAP_SURYA_CALENDAR),
        .currentCoords = {10, 10}, .previousCoords = {10, 11},
    };
    gObjectEvents[1] = (struct ObjectEvent){
        .active = TRUE, .localId = LOCALID_SURYA_SECRET_NIHAAL,
        .mapNum = MAP_NUM(MAP_SURYA_CALENDAR), .mapGroup = MAP_GROUP(MAP_SURYA_CALENDAR),
        .currentCoords = {9, 10}, .previousCoords = {9, 10},
    };
    FlagClear(FLAG_SURYA_APPOINTMENT_RECEIVED);
    FlagClear(FLAG_SURYA_FOCUS_EXCUSE);
    SuryaSecret_Follow(); // A premature command must not arm FOLLOW for later.
    FlagSet(FLAG_SURYA_APPOINTMENT_RECEIVED);
    FlagSet(FLAG_SURYA_FOCUS_EXCUSE);
    EXPECT(!SuryaSecret_FollowerCollisionExempt(&gObjectEvents[0], &gObjectEvents[1], 9, 10));
    SuryaSecret_Follow();
    EXPECT(SuryaSecret_FollowerCollisionExempt(&gObjectEvents[0], &gObjectEvents[1], 9, 10));
    EXPECT(SuryaSecret_FollowerCollisionExempt(&gObjectEvents[1], &gObjectEvents[0], 10, 11));
    EXPECT(!SuryaSecret_FollowerCollisionExempt(&gObjectEvents[1], &gObjectEvents[0], 10, 10));
    EXPECT(!SuryaSecret_FollowerCollisionExempt(&gObjectEvents[0], &crate, 9, 10));
    LockPlayerFieldControls();
    EXPECT(!SuryaSecret_FollowerCollisionExempt(&gObjectEvents[0], &gObjectEvents[1], 9, 10));
    UnlockPlayerFieldControls();
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SURYA_CAFE);
    EXPECT(!SuryaSecret_FollowerCollisionExempt(&gObjectEvents[0], &gObjectEvents[1], 9, 10));
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SURYA_CALENDAR);
    SuryaSecret_Wait();
    EXPECT(!SuryaSecret_FollowerCollisionExempt(&gObjectEvents[0], &gObjectEvents[1], 9, 10));
    gObjectEvents[0] = oldPlayer;
    gObjectEvents[1] = oldNpc;
    gPlayerAvatar.objectEventId = oldAvatarId;
    gSaveBlock1Ptr->location.mapNum = oldNum;
    gSaveBlock1Ptr->location.mapGroup = oldGroup;
    if (!oldAppointment)
        FlagClear(FLAG_SURYA_APPOINTMENT_RECEIVED);
    if (!oldFocus)
        FlagClear(FLAG_SURYA_FOCUS_EXCUSE);
}
