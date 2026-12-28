#ifndef GUARD_SURYA_CALENDAR_H
#define GUARD_SURYA_CALENDAR_H

#define SURYA_SECRET_TRAIL_CAPACITY 64
struct ObjectEvent;
struct SuryaSecretTrail
{
    s16 x[SURYA_SECRET_TRAIL_CAPACITY];
    s16 y[SURYA_SECRET_TRAIL_CAPACITY];
    s16 playerX, playerY;
    u8 head, count;
    bool8 initialized;
};

void SuryaSecret_Load(void);
void SuryaSecret_Setup(void);
u16 SuryaSecret_Start(void);
void SuryaSecret_Follow(void);
void SuryaSecret_Wait(void);
u16 SuryaSecret_GateNotice(void);
bool32 SuryaSecret_OnPlatePair(u32 pair, s16 px, s16 py, s16 nx, s16 ny);
bool32 SuryaSecret_BridgeHeld(bool32 following, s16 nx, s16 ny);
bool32 SuryaSecret_FinalSwitches(s16 px, s16 py, s16 nx, s16 ny, s16 cx, s16 cy);
bool32 SuryaSecret_FinalHintDue(s16 px, s16 py, s16 nx, s16 ny, bool32 alreadyShown);
u16 SuryaSecret_UnlockShortcut(void);
u16 SuryaSecret_PrepareCratePush(void);
void SuryaSecret_SaveCrate(void);
void SuryaSecret_PrepareReset(void);
void SuryaSecret_TrailReset(struct SuryaSecretTrail *trail, s16 px, s16 py);
void SuryaSecret_TrailRecord(struct SuryaSecretTrail *trail, s16 px, s16 py);
bool32 SuryaSecret_TrailTarget(struct SuryaSecretTrail *trail, s16 nx, s16 ny, s16 *tx, s16 *ty);
bool32 SuryaSecret_FollowerCollisionExempt(const struct ObjectEvent *moving, const struct ObjectEvent *other, s16 x, s16 y);

#endif
