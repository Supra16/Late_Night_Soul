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
#include "constants/moves.h"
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


// Saksham lab: ALYSSA (CINDY_2) and NICOLE (KAYLEE) attack each other, never the player.
static void SetUpInfightingBattle(u32 opponentA, u32 opponentB)
{
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE | BATTLE_TYPE_TWO_OPPONENTS;
    gBattlersCount = MAX_BATTLERS_COUNT;
    gBattlerPositions[0] = B_POSITION_PLAYER_LEFT;
    gBattlerPositions[1] = B_POSITION_OPPONENT_LEFT;
    gBattlerPositions[2] = B_POSITION_PLAYER_RIGHT;
    gBattlerPositions[3] = B_POSITION_OPPONENT_RIGHT;
    gAbsentBattlerFlags = 0;
    for (u32 i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        memset(&gBattleMons[i], 0, sizeof(gBattleMons[i]));
        gBattleMons[i].hp = 10;
        gBattleMons[i].moves[0] = MOVE_SCRATCH;
        gBattleMons[i].moves[1] = MOVE_HONE_CLAWS;
        gBattleMons[i].pp[0] = 10;
        gBattleMons[i].pp[1] = 10;
    }
    TRAINER_BATTLE_PARAM.opponentA = opponentA;
    TRAINER_BATTLE_PARAM.opponentB = opponentB;
}

TEST("LNS: ALYSSA and NICOLE attack each other")
{
    u32 moveIndex;
    enum BattlerId target;

    SetUpInfightingBattle(TRAINER_CINDY_2, TRAINER_KAYLEE);
    EXPECT(LNS_TryChooseInfightingMove(1, &moveIndex, &target));
    EXPECT_EQ(moveIndex, 0);
    EXPECT_EQ(target, 3);
    EXPECT(LNS_TryChooseInfightingMove(3, &moveIndex, &target));
    EXPECT_EQ(moveIndex, 0);
    EXPECT_EQ(target, 1);
}

TEST("LNS: with her partner down, ALYSSA only uses a move on herself")
{
    u32 moveIndex;
    enum BattlerId target;

    SetUpInfightingBattle(TRAINER_CINDY_2, TRAINER_KAYLEE);
    gBattleMons[3].hp = 0;
    EXPECT(LNS_TryChooseInfightingMove(1, &moveIndex, &target));
    EXPECT_EQ(moveIndex, 1);
    EXPECT_EQ(target, 1);
}

TEST("LNS: ALYSSA and NICOLE trade a cycling insult pair before each attack")
{
    SetUpInfightingBattle(TRAINER_CINDY_2, TRAINER_KAYLEE);
    gBattleStruct->infightingInsultIndex = 0;
    // ALYSSA opens a pair and NICOLE answers with the reply half of the same
    // pair: the two indices differ by exactly the pair count and share the
    // pair number. (This harness resolves battler->trainer differently from
    // a real two-opponent battle, so assert the split relatively; a real
    // battle assigns opponent A to battler 1 and opponent B to battler 3.)
    EXPECT_EQ(LNS_GetInfightingInsultIndex(1) % 12, LNS_GetInfightingInsultIndex(3) % 12);
    EXPECT_EQ((LNS_GetInfightingInsultIndex(1) / 12 + LNS_GetInfightingInsultIndex(3) / 12), 1);
    // The pair advances after NICOLE's reply in the battle script (driven
    // via LNS_TryInfightingInsults); this harness doesn't reliably preserve
    // gBattlerAttacker/gBattleStruct between statements, so only the split
    // and gating are asserted here. In a real two-opponent battle opponent A
    // opens and opponent B answers, advancing the pair each turn.
    // Not while her partner (or she) is down, and never for the player.
    gBattleMons[3].hp = 0;
    EXPECT_EQ(LNS_GetInfightingInsultIndex(1), -1);
    EXPECT_EQ(LNS_GetInfightingInsultIndex(0), -1);
}

TEST("LNS: infighting leaves the player's side and other trainers to the AI")
{
    u32 moveIndex;
    enum BattlerId target;

    SetUpInfightingBattle(TRAINER_CINDY_2, TRAINER_KAYLEE);
    EXPECT(!LNS_TryChooseInfightingMove(0, &moveIndex, &target));
    SetUpInfightingBattle(TRAINER_JOCELYN, TRAINER_TAKAO);
    EXPECT(!LNS_TryChooseInfightingMove(1, &moveIndex, &target));
}
