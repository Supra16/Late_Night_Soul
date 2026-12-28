#ifndef GUARD_PETALBURG_INTRO_H
#define GUARD_PETALBURG_INTRO_H

#define PETALBURG_APPROACH_WIDTH 11
#define PETALBURG_APPROACH_HEIGHT 5
#define PETALBURG_APPROACH_CELLS (PETALBURG_APPROACH_WIDTH * PETALBURG_APPROACH_HEIGHT)

void PetalburgIntro_PrepareMap(void);
bool32 PetalburgIntro_RefreshCarTemplate(void);
void PetalburgIntro_EnsureCar(void);
u16 PetalburgIntro_PlanApproach(const u8 *floor, s16 x, s16 y, u8 *movement, u16 capacity);
u16 PetalburgIntro_StartApproach(void);
u16 PetalburgIntro_PlayerNeedsRecovery(void);

#endif
