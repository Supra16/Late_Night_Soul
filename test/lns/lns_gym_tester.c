// Late Night Soul: the Gym Tester's lab team (data/scripts/gym_tester.inc).
#include "global.h"
#include "event_data.h"
#include "item.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/species.h"

// Runs the tester's real team-giving script on a full party: the old six go to the
// PC and the party becomes exactly BEARTIC (holding the ICEBEARDITE), ALAKAZAM, GLACIARR.
TEST("LNS: the lab tester's team is exactly BEARTIC, ALAKAZAM and GLACIARR")
{
    u32 i;

    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    RUN_OVERWORLD_SCRIPT(
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
        givemon SPECIES_WOBBUFFET, 5;
    );
    EXPECT_EQ(CalculatePlayerPartyCount(), PARTY_SIZE);

    RUN_OVERWORLD_SCRIPT(
        call GymTester_EventScript_GiveLabTeam;
    );

    EXPECT_EQ(CalculatePlayerPartyCount(), 3);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_BEARTIC);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_ICEBEARDITE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), SPECIES_ALAKAZAM);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][2], MON_DATA_SPECIES), SPECIES_GLACIARR);
    for (i = 3; i < PARTY_SIZE; i++)
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES), SPECIES_NONE);
    EXPECT_EQ(CountStorageNonEggMons(), PARTY_SIZE);
    EXPECT(CheckBagHasItem(ITEM_MEGA_RING, 1));
}
