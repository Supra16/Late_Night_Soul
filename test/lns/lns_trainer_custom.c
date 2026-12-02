// Late Night Soul: checks the per-boss hooks in src/lns_trainer_custom.c.
// Test builds swap gTrainers for the test suite's own trainers, so these tests
// drive the hooks directly with a trainer ID instead of loading a real party.
// Team contents are checked by tools/lns/check_scripts.py instead.
#include "global.h"
#include "test/test.h"
#include "battle.h"
#include "battle_setup.h"
#include "lns_trainer_custom.h"
#include "constants/abilities.h"
#include "constants/opponents.h"
#include "constants/species.h"

static void SetUpTrainerBattle(u32 opponentA, u32 flags)
{
    gBattleTypeFlags = flags;
    gBattlerPositions[0] = B_POSITION_PLAYER_LEFT;
    gBattlerPositions[1] = B_POSITION_OPPONENT_LEFT;
    TRAINER_BATTLE_PARAM.opponentA = opponentA;
}

TEST("LNS: Sid's Slaking battles with Wonder Guard")
{
    SetUpTrainerBattle(TRAINER_BRAWLY_1, BATTLE_TYPE_TRAINER);
    gBattleMons[1].species = SPECIES_SLAKING;
    gBattleMons[1].ability = ABILITY_TRUANT;
    LNS_TryApplyTrainerAbilityOverride(1);
    EXPECT_EQ(gBattleMons[1].ability, ABILITY_WONDER_GUARD);
}

TEST("LNS: ability overrides only touch the listed species")
{
    SetUpTrainerBattle(TRAINER_BRAWLY_1, BATTLE_TYPE_TRAINER);
    gBattleMons[1].species = SPECIES_NOCTOWL;
    gBattleMons[1].ability = ABILITY_INSOMNIA;
    LNS_TryApplyTrainerAbilityOverride(1);
    EXPECT_EQ(gBattleMons[1].ability, ABILITY_INSOMNIA);
}

TEST("LNS: ability overrides never touch the player's side")
{
    SetUpTrainerBattle(TRAINER_BRAWLY_1, BATTLE_TYPE_TRAINER);
    gBattleMons[0].species = SPECIES_SLAKING;
    gBattleMons[0].ability = ABILITY_TRUANT;
    LNS_TryApplyTrainerAbilityOverride(0);
    EXPECT_EQ(gBattleMons[0].ability, ABILITY_TRUANT);
}

TEST("LNS: ability overrides skip wild battles")
{
    SetUpTrainerBattle(TRAINER_BRAWLY_1, 0);
    gBattleMons[1].species = SPECIES_SLAKING;
    gBattleMons[1].ability = ABILITY_TRUANT;
    LNS_TryApplyTrainerAbilityOverride(1);
    EXPECT_EQ(gBattleMons[1].ability, ABILITY_TRUANT);
}

TEST("LNS: Sid's Mega Evolution names his Binoculars")
{
    SetUpTrainerBattle(TRAINER_BRAWLY_1, BATTLE_TYPE_TRAINER);
    EXPECT(LNS_GetMegaReactingString(1) != NULL);
    EXPECT(LNS_GetMegaReactingString(0) == NULL);
}

TEST("LNS: other trainers keep the default Mega Ring message")
{
    SetUpTrainerBattle(TRAINER_JOCELYN, BATTLE_TYPE_TRAINER);
    EXPECT(LNS_GetMegaReactingString(1) == NULL);
}

TEST("LNS: Caroline's battle opens with the EXcommunicated line")
{
    EXPECT(LNS_GetTrainerIntroString(TRAINER_JOCELYN) != NULL);
    EXPECT(LNS_GetTrainerIntroString(TRAINER_BRAWLY_1) == NULL);
}
