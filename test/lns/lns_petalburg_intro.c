#include "global.h"
#include "test/test.h"
#include "test/overworld_script.h"
#include "event_data.h"
#include "overworld.h"
#include "petalburg_intro.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/event_object_movement.h"

TEST("LNS: all Petalburg proximity triggers walk to the car without crossing blocked tiles")
{
    const struct MapHeader *map = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_PETALBURG_CITY), MAP_NUM(MAP_PETALBURG_CITY));
    u8 floor[PETALBURG_APPROACH_CELLS], movement[PETALBURG_APPROACH_CELLS + 1];
    u32 count = 0;
    for (u32 y = 0; y < PETALBURG_APPROACH_HEIGHT; y++)
        for (u32 x = 0; x < PETALBURG_APPROACH_WIDTH; x++)
            floor[y * PETALBURG_APPROACH_WIDTH + x] =
                (map->mapLayout->map[(y + 9) * 30 + x + 10] & 0xC00) == 0;
    for (u32 i = 0; i < map->events->coordEventCount; i++)
    {
        const struct CoordEvent *trigger = &map->events->coordEvents[i];
        s16 x = trigger->x - 10, y = trigger->y - 9;
        u16 length;
        if (trigger->trigger != VAR_TEMP_1)
            continue;
        count++;
        length = PetalburgIntro_PlanApproach(floor, x, y, movement, sizeof(movement));
        EXPECT(length > 1);
        EXPECT_EQ(movement[length - 1], MOVEMENT_ACTION_STEP_END);
        for (u32 step = 0; step + 1 < length; step++)
        {
            switch (movement[step])
            {
            case MOVEMENT_ACTION_WALK_NORMAL_UP: y--; break;
            case MOVEMENT_ACTION_WALK_NORMAL_DOWN: y++; break;
            case MOVEMENT_ACTION_WALK_NORMAL_LEFT: x--; break;
            case MOVEMENT_ACTION_WALK_NORMAL_RIGHT: x++; break;
            default: EXPECT(FALSE); break;
            }
            EXPECT(x >= 0 && x < PETALBURG_APPROACH_WIDTH);
            EXPECT(y >= 0 && y < PETALBURG_APPROACH_HEIGHT);
            EXPECT(floor[y * PETALBURG_APPROACH_WIDTH + x]);
        }
        EXPECT_EQ(x + 10, 14);
        EXPECT_EQ(y + 9, 10);
    }
    EXPECT_EQ(count, 13);
}

TEST("LNS: Petalburg approach rejects blocked goals and short buffers and routes around actors")
{
    u8 floor[PETALBURG_APPROACH_CELLS], movement[PETALBURG_APPROACH_CELLS + 1];
    memset(floor, 1, sizeof(floor));
    // Occupied tile immediately west of the start: the planner must detour.
    floor[PETALBURG_APPROACH_WIDTH + 8] = FALSE;
    EXPECT(PetalburgIntro_PlanApproach(floor, 9, 1, movement, sizeof(movement)) > 6);
    floor[PETALBURG_APPROACH_WIDTH + 4] = FALSE;
    EXPECT_EQ(PetalburgIntro_PlanApproach(floor, 9, 1, movement, sizeof(movement)), 0);
    EXPECT_EQ(movement[0], MOVEMENT_ACTION_STEP_END);
    floor[PETALBURG_APPROACH_WIDTH + 4] = TRUE;
    EXPECT_EQ(PetalburgIntro_PlanApproach(floor, 9, 1, movement, 1), 0);
    EXPECT_EQ(movement[0], MOVEMENT_ACTION_STEP_END);
    EXPECT_EQ(PetalburgIntro_PlanApproach(floor, -1, 1, movement, sizeof(movement)), 0);
    EXPECT_EQ(PetalburgIntro_PlanApproach(floor, 9, 5, movement, sizeof(movement)), 0);
}

TEST("LNS: Petalburg intro retires only obsolete tutorial states and preserves gym progress")
{
    const u16 flags[] = {
        FLAG_HIDE_PETALBURG_CITY_WALLY, FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD,
        FLAG_HIDE_PETALBURG_GYM_WALLY, FLAG_HIDE_PETALBURG_GYM_NORMAN,
        FLAG_HIDE_MAP_NAME_POPUP, FLAG_DONT_TRANSITION_MUSIC,
    };
    bool32 oldFlags[ARRAY_COUNT(flags)];
    s8 oldNum = gSaveBlock1Ptr->location.mapNum, oldGroup = gSaveBlock1Ptr->location.mapGroup;
    u16 oldCity = VarGet(VAR_PETALBURG_CITY_STATE), oldGym = VarGet(VAR_PETALBURG_GYM_STATE);
    bool32 oldBadge = FlagGet(FLAG_BADGE05_GET), oldIntro = FlagGet(FLAG_TEERTH_PETALBURG_INTRO_DONE);
    bool32 oldDefeated = FlagGet(FLAG_TEERTH_DEFEATED), oldKeys = FlagGet(FLAG_TEERTH_CAR_KEYS_RECEIVED);
    for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
    {
        oldFlags[i] = FlagGet(flags[i]);
        FlagClear(flags[i]);
    }
    VarSet(VAR_PETALBURG_CITY_STATE, 2);
    VarSet(VAR_PETALBURG_GYM_STATE, 0);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_OLDALE_TOWN);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_OLDALE_TOWN);
    PetalburgIntro_PrepareMap();
    EXPECT_EQ(VarGet(VAR_PETALBURG_CITY_STATE), 2);
    EXPECT_EQ(VarGet(VAR_PETALBURG_GYM_STATE), 0);
    EXPECT(!FlagGet(FLAG_HIDE_PETALBURG_CITY_WALLY));
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_PETALBURG_CITY);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_PETALBURG_CITY);
    PetalburgIntro_PrepareMap();
    EXPECT_EQ(VarGet(VAR_PETALBURG_CITY_STATE), 0);
    EXPECT_EQ(VarGet(VAR_PETALBURG_GYM_STATE), 2);
    EXPECT(FlagGet(FLAG_HIDE_PETALBURG_CITY_WALLY));
    VarSet(VAR_PETALBURG_CITY_STATE, 4);
    VarSet(VAR_PETALBURG_GYM_STATE, 8);
    PetalburgIntro_PrepareMap();
    EXPECT_EQ(VarGet(VAR_PETALBURG_CITY_STATE), 0);
    EXPECT_EQ(VarGet(VAR_PETALBURG_GYM_STATE), 8);
    VarSet(VAR_PETALBURG_CITY_STATE, 5);
    PetalburgIntro_PrepareMap();
    EXPECT_EQ(VarGet(VAR_PETALBURG_CITY_STATE), 5);
    EXPECT_EQ(FlagGet(FLAG_BADGE05_GET), oldBadge);
    EXPECT_EQ(FlagGet(FLAG_TEERTH_PETALBURG_INTRO_DONE), oldIntro);
    EXPECT_EQ(FlagGet(FLAG_TEERTH_DEFEATED), oldDefeated);
    EXPECT_EQ(FlagGet(FLAG_TEERTH_CAR_KEYS_RECEIVED), oldKeys);
    for (u32 i = 0; i < ARRAY_COUNT(flags); i++)
    {
        if (oldFlags[i]) FlagSet(flags[i]);
        else FlagClear(flags[i]);
    }
    VarSet(VAR_PETALBURG_CITY_STATE, oldCity);
    VarSet(VAR_PETALBURG_GYM_STATE, oldGym);
    gSaveBlock1Ptr->location.mapNum = oldNum;
    gSaveBlock1Ptr->location.mapGroup = oldGroup;
}

TEST("LNS: Petalburg red car refresh appends only its own cached template without spawning")
{
    struct MapHeader oldHeader = gMapHeader;
    struct ObjectEventTemplate oldCar = gSaveBlock1Ptr->objectEventTemplates[9];
    struct ObjectEventTemplate oldScott = gSaveBlock1Ptr->objectEventTemplates[8];
    s8 oldNum = gSaveBlock1Ptr->location.mapNum, oldGroup = gSaveBlock1Ptr->location.mapGroup;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_PETALBURG_CITY), MAP_NUM(MAP_PETALBURG_CITY));
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_PETALBURG_CITY);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_PETALBURG_CITY);
    gSaveBlock1Ptr->objectEventTemplates[9] = (struct ObjectEventTemplate){0};
    gSaveBlock1Ptr->objectEventTemplates[8].x = 23;
    EXPECT(PetalburgIntro_RefreshCarTemplate());
    EXPECT(PetalburgIntro_RefreshCarTemplate());
    EXPECT_EQ(LOCALID_PETALBURG_TEERTH_CAR, 10);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[9].localId, LOCALID_PETALBURG_TEERTH_CAR);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[9].graphicsId, OBJ_EVENT_GFX_TEERTH_DRIVING_RED);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[9].x, 13);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[9].y, 9);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[8].x, 23);
    // A resume can update location before reconstructing the map header.
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN));
    EXPECT(!PetalburgIntro_RefreshCarTemplate());
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_OLDALE_TOWN);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_OLDALE_TOWN);
    EXPECT(!PetalburgIntro_RefreshCarTemplate());
    gMapHeader = oldHeader;
    gSaveBlock1Ptr->objectEventTemplates[9] = oldCar;
    gSaveBlock1Ptr->objectEventTemplates[8] = oldScott;
    gSaveBlock1Ptr->location.mapNum = oldNum;
    gSaveBlock1Ptr->location.mapGroup = oldGroup;
}

TEST("LNS: Petalburg car intro completion is repeat-safe and does not complete Teerth's errands")
{
    bool32 oldIntro = FlagGet(FLAG_TEERTH_PETALBURG_INTRO_DONE);
    bool32 oldKeys = FlagGet(FLAG_TEERTH_CAR_KEYS_RECEIVED);
    bool32 oldDefeated = FlagGet(FLAG_TEERTH_DEFEATED);
    u16 oldTemp = VarGet(VAR_TEMP_1);
    FlagClear(FLAG_TEERTH_PETALBURG_INTRO_DONE);
    RUN_OVERWORLD_SCRIPT(call PetalburgCity_EventScript_FinishCarIntro;);
    RUN_OVERWORLD_SCRIPT(call PetalburgCity_EventScript_FinishCarIntro;);
    EXPECT(FlagGet(FLAG_TEERTH_PETALBURG_INTRO_DONE));
    EXPECT_EQ(VarGet(VAR_TEMP_1), 1);
    EXPECT_EQ(FlagGet(FLAG_TEERTH_CAR_KEYS_RECEIVED), oldKeys);
    EXPECT_EQ(FlagGet(FLAG_TEERTH_DEFEATED), oldDefeated);
    if (!oldIntro) FlagClear(FLAG_TEERTH_PETALBURG_INTRO_DONE);
    VarSet(VAR_TEMP_1, oldTemp);
}
