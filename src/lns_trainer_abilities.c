#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_setup.h"
#include "lns_trainer_abilities.h"
#include "constants/abilities.h"
#include "constants/opponents.h"
#include "constants/species.h"

// One row per custom ability. Matches the opposing trainer and the species;
// add a row here to give any boss's Pokémon an otherwise illegal ability.
struct TrainerAbilityOverride
{
    u16 trainerId;
    u16 species;
    enum Ability ability;
};

static const struct TrainerAbilityOverride sTrainerAbilityOverrides[] =
{
    // Gym 2: SID uses Brawly's trainer slot.
    { TRAINER_BRAWLY_1, SPECIES_SLAKING, ABILITY_WONDER_GUARD },
};

void LNS_TryApplyTrainerAbilityOverride(enum BattlerId battler)
{
    u32 i, trainerId;

    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) || IsOnPlayerSide(battler))
        return;

    if (GetBattlerTrainer(battler) == B_TRAINER_OPPONENT_B)
        trainerId = TRAINER_BATTLE_PARAM.opponentB;
    else
        trainerId = TRAINER_BATTLE_PARAM.opponentA;

    for (i = 0; i < ARRAY_COUNT(sTrainerAbilityOverrides); i++)
    {
        if (sTrainerAbilityOverrides[i].trainerId == trainerId
         && sTrainerAbilityOverrides[i].species == gBattleMons[battler].species)
        {
            gBattleMons[battler].ability = sTrainerAbilityOverrides[i].ability;
            return;
        }
    }
}
