#ifndef GUARD_SURYA_TRYOUT_H
#define GUARD_SURYA_TRYOUT_H

u16 SuryaTryout_GetRound(void);
void SuryaTryout_Setup(void);
u16 SuryaTryout_FinishLoading(void);
void SuryaTryout_Resume(void);
u16 SuryaTryout_GetStatus(void);
u16 SuryaTryout_SecondsAtFrame(u32 start, u32 now);
bool32 SuryaTryout_HalfwayDue(u32 start, u32 now, bool32 alreadyShown);
void SuryaTryout_ResetField(void);
u16 SuryaTryout_PreparePush(void);
u16 SuryaTryout_CheckGoal(void);

#endif
