#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "script.h"
#include "sprite.h"
#include "task.h"
#include "test/test.h"
#include "constants/flags.h"
#include "constants/maps.h"

extern void StartTeerthMagnemiteChallenge(void);
extern void StopTeerthMagnemiteChallenge(void);

TEST("Teerth Magnemite lookup uses the engine's inverted success convention")
{
    u8 i, objectId;
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
        if (!gObjectEvents[i].active)
            break;
    ASSUME(i < OBJECT_EVENTS_COUNT);
    gObjectEvents[i].active = TRUE;
    gObjectEvents[i].localId = 2;
    gObjectEvents[i].mapNum = 250;
    gObjectEvents[i].mapGroup = 250;
    EXPECT_EQ(TryGetObjectEventIdByLocalIdAndMap(2, 250, 250, &objectId), FALSE);
    EXPECT_EQ(objectId, i);
    EXPECT_EQ(TryGetObjectEventIdByLocalIdAndMap(3, 250, 250, &objectId), TRUE);
    gObjectEvents[i].active = FALSE;
}

TEST("Teerth Magnemite creates an electric blast after 120 active frames")
{
    u8 i, monSprite, playerSprite;
    u8 oldGroup = gSaveBlock1Ptr->location.mapGroup;
    u8 oldNum = gSaveBlock1Ptr->location.mapNum;
    bool8 oldFinished = FlagGet(FLAG_UNUSED_0x040);

    ResetTasks();
    ResetSpriteData();
    ScriptContext_Init();
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
        if (!gObjectEvents[i].active)
            break;
    ASSUME(i < OBJECT_EVENTS_COUNT);
    monSprite = CreateInvisibleSprite(SpriteCallbackDummy);
    playerSprite = CreateInvisibleSprite(SpriteCallbackDummy);
    ASSUME(monSprite < MAX_SPRITES && playerSprite < MAX_SPRITES);
    gSprites[monSprite].x = 40;
    gSprites[monSprite].y = 40;
    gSprites[playerSprite].x = 120;
    gSprites[playerSprite].y = 80;
    gPlayerAvatar.spriteId = playerSprite;
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_TEERTH_PROJECTOR);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_TEERTH_PROJECTOR);
    gObjectEvents[i].active = TRUE;
    gObjectEvents[i].localId = 2;
    gObjectEvents[i].mapGroup = MAP_GROUP(MAP_TEERTH_PROJECTOR);
    gObjectEvents[i].mapNum = MAP_NUM(MAP_TEERTH_PROJECTOR);
    gObjectEvents[i].spriteId = monSprite;
    FlagClear(FLAG_UNUSED_0x040);

    StartTeerthMagnemiteChallenge();
    for (u16 frame = 0; frame < 120; frame++)
        RunTasks();
    EXPECT(gSprites[2].inUse);

    StopTeerthMagnemiteChallenge();
    gObjectEvents[i].active = FALSE;
    DestroySprite(&gSprites[monSprite]);
    DestroySprite(&gSprites[playerSprite]);
    gSaveBlock1Ptr->location.mapGroup = oldGroup;
    gSaveBlock1Ptr->location.mapNum = oldNum;
    if (oldFinished)
        FlagSet(FLAG_UNUSED_0x040);
}
