#include "global.h"
#include "test/test.h"
#include "data.h"
#include "event_object_movement.h"
#include "trainer_util.h"
#include "constants/event_objects.h"
#include "constants/opponents.h"
#include "constants/trainers.h"

TEST("LNS: new tech trainers have unique supported trainer and portrait IDs")
{
    // The test ROM substitutes fixture parties for gTrainers. Validate real
    // party data separately with the source/generated-data checks.
    EXPECT(TRAINER_TECH_TRAINER_M != TRAINER_TECH_TRAINER_F);
    EXPECT(TRAINER_TECH_TRAINER_M < TRAINERS_COUNT);
    EXPECT(TRAINER_TECH_TRAINER_F < TRAINERS_COUNT);
    EXPECT(TRAINERS_COUNT <= MAX_TRAINERS_COUNT);
    EXPECT(TRAINER_PIC_TECH_TRAINER_M != TRAINER_PIC_TECH_TRAINER_F);
    EXPECT(TRAINER_PIC_TECH_TRAINER_M < TRAINER_PIC_COUNT);
    EXPECT(TRAINER_PIC_TECH_TRAINER_F < TRAINER_PIC_COUNT);
}

TEST("LNS: tech trainers have native sized sprites and complete walking frames")
{
    const struct ObjectEventGraphicsInfo *male = GetObjectEventGraphicsInfo(OBJ_EVENT_GFX_TECH_TRAINER_M);
    const struct ObjectEventGraphicsInfo *female = GetObjectEventGraphicsInfo(OBJ_EVENT_GFX_TECH_TRAINER_F);
    EXPECT_EQ(male->width, 16);
    EXPECT_EQ(male->height, 32);
    EXPECT_EQ(female->width, 16);
    EXPECT_EQ(female->height, 32);
    EXPECT(male->paletteTag != female->paletteTag);
    // Ascending-frame sheets have ONE descriptor with relativeFrames set.
    // Indexing nine descriptors reads unrelated arrays placed after it.
    EXPECT(male->images[0].data != NULL);
    EXPECT(female->images[0].data != NULL);
    EXPECT(male->images[0].relativeFrames);
    EXPECT(female->images[0].relativeFrames);
    EXPECT_EQ(male->images[0].size, 256);
    EXPECT_EQ(female->images[0].size, 256);
}
