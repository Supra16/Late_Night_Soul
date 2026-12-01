#ifndef GUARD_LNS_TRAINER_ABILITIES_H
#define GUARD_LNS_TRAINER_ABILITIES_H

// Late Night Soul: lets a specific trainer's Pokémon battle with an ability its
// species can't normally have (the engine otherwise falls back to a legal one).
// Called wherever the engine (re)assigns gBattleMons[battler].ability.
void LNS_TryApplyTrainerAbilityOverride(enum BattlerId battler);

#endif // GUARD_LNS_TRAINER_ABILITIES_H
