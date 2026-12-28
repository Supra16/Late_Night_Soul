#include "global.h"
#include "test/test.h"
#include "surya_quest.h"
#include "surya_tryout.h"
#include "surya_calendar.h"

TEST("LNS: cafe challenges require both the appointment slip and perfect focus excuse")
{
    bool32 oldAppointment = FlagGet(FLAG_SURYA_APPOINTMENT_RECEIVED);
    bool32 oldFocus = FlagGet(FLAG_SURYA_FOCUS_EXCUSE);
    FlagClear(FLAG_SURYA_APPOINTMENT_RECEIVED);
    FlagClear(FLAG_SURYA_FOCUS_EXCUSE);
    EXPECT(!SuryaQuest_ChallengesReady());
    FlagSet(FLAG_SURYA_APPOINTMENT_RECEIVED);
    EXPECT(!SuryaQuest_ChallengesReady());
    FlagClear(FLAG_SURYA_APPOINTMENT_RECEIVED);
    FlagSet(FLAG_SURYA_FOCUS_EXCUSE);
    EXPECT(!SuryaQuest_ChallengesReady());
    FlagSet(FLAG_SURYA_APPOINTMENT_RECEIVED);
    EXPECT(SuryaQuest_ChallengesReady());
    if (!oldAppointment)
        FlagClear(FLAG_SURYA_APPOINTMENT_RECEIVED);
    if (!oldFocus)
        FlagClear(FLAG_SURYA_FOCUS_EXCUSE);
}

TEST("LNS: native soccer and study controls cannot bypass the cafe story gate")
{
    s8 oldNum = gSaveBlock1Ptr->location.mapNum, oldGroup = gSaveBlock1Ptr->location.mapGroup;
    bool32 oldAppointment = FlagGet(FLAG_SURYA_APPOINTMENT_RECEIVED);
    bool32 oldFocus = FlagGet(FLAG_SURYA_FOCUS_EXCUSE);
    bool32 oldComplete = FlagGet(FLAG_SURYA_TRYOUT_ROUND_3);
    bool32 oldGate = FlagGet(FLAG_SURYA_CALENDAR_GATE_1);
    FlagClear(FLAG_SURYA_APPOINTMENT_RECEIVED);
    FlagClear(FLAG_SURYA_FOCUS_EXCUSE);
    FlagSet(FLAG_SURYA_TRYOUT_ROUND_3); // Earned progress must remain earned.
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SURYA_TRYOUT);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_SURYA_TRYOUT);
    SuryaTryout_ResetField();
    EXPECT_EQ(SuryaTryout_GetStatus(), 3);
    EXPECT_EQ(SuryaTryout_PreparePush(), DIR_NONE);
    EXPECT_EQ(SuryaTryout_CheckGoal(), 0);
    EXPECT(FlagGet(FLAG_SURYA_TRYOUT_ROUND_3));
    FlagSet(FLAG_SURYA_CALENDAR_GATE_1);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_SURYA_CALENDAR);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_SURYA_CALENDAR);
    EXPECT_EQ(SuryaSecret_UnlockShortcut(), FALSE);
    EXPECT_EQ(SuryaSecret_PrepareCratePush(), DIR_NONE);
    EXPECT(FlagGet(FLAG_SURYA_CALENDAR_GATE_1));
    gSaveBlock1Ptr->location.mapNum = oldNum;
    gSaveBlock1Ptr->location.mapGroup = oldGroup;
    if (oldAppointment)
        FlagSet(FLAG_SURYA_APPOINTMENT_RECEIVED);
    if (oldFocus)
        FlagSet(FLAG_SURYA_FOCUS_EXCUSE);
    if (!oldComplete)
        FlagClear(FLAG_SURYA_TRYOUT_ROUND_3);
    if (!oldGate)
        FlagClear(FLAG_SURYA_CALENDAR_GATE_1);
}
