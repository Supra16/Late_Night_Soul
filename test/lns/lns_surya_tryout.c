#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "surya_tryout.h"
#include "event_object_movement.h"
#include "constants/flags.h"
#include "constants/event_objects.h"

TEST("LNS: Surya's time trial preserves completion but not partial old rounds")
{
    FlagClear(FLAG_SURYA_TRYOUT_ROUND_1);
    FlagClear(FLAG_SURYA_TRYOUT_ROUND_2);
    FlagClear(FLAG_SURYA_TRYOUT_ROUND_3);
    EXPECT_EQ(SuryaTryout_GetRound(), 0);
    FlagSet(FLAG_SURYA_TRYOUT_ROUND_1);
    EXPECT_EQ(SuryaTryout_GetRound(), 0);
    FlagSet(FLAG_SURYA_TRYOUT_ROUND_2);
    EXPECT_EQ(SuryaTryout_GetRound(), 0);
    FlagSet(FLAG_SURYA_TRYOUT_ROUND_3);
    EXPECT_EQ(SuryaTryout_GetRound(), 3);
}

TEST("LNS: soccer countdown expires at two minutes including counter wrap")
{
    EXPECT_EQ(SuryaTryout_SecondsAtFrame(100, 100), 120);
    EXPECT_EQ(SuryaTryout_SecondsAtFrame(100, 159), 120);
    EXPECT_EQ(SuryaTryout_SecondsAtFrame(100, 160), 119);
    EXPECT_EQ(SuryaTryout_SecondsAtFrame(100, 3699), 61);
    EXPECT_EQ(SuryaTryout_SecondsAtFrame(100, 3700), 60);
    EXPECT_EQ(SuryaTryout_SecondsAtFrame(100, 7299), 1);
    EXPECT_EQ(SuryaTryout_SecondsAtFrame(100, 7300), 0);
    EXPECT_EQ(SuryaTryout_SecondsAtFrame(0xFFFFFFF0u, 0xFFFFFFF0u + 7200u), 0);
}

TEST("LNS: halfway notice is due once after sixty seconds and never after expiry")
{
    EXPECT(!SuryaTryout_HalfwayDue(100, 3699, FALSE));
    EXPECT(SuryaTryout_HalfwayDue(100, 3700, FALSE));
    EXPECT(!SuryaTryout_HalfwayDue(100, 3700, TRUE));
    EXPECT(!SuryaTryout_HalfwayDue(100, 7300, FALSE));
}
TEST("LNS: soccer ball is native-sized and its palette is isolated")
{
    const struct ObjectEventGraphicsInfo *ball = GetObjectEventGraphicsInfo(OBJ_EVENT_GFX_SURYA_SOCCER_BALL);
    EXPECT_EQ(ball->width, 16);
    EXPECT_EQ(ball->height, 16);
    EXPECT_EQ(ball->images[0].size, 128);
    EXPECT(ball->inanimate);
    EXPECT(ball->paletteTag != OBJ_EVENT_PAL_TAG_TECH_TRAINER_F);
}
