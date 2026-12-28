#ifndef GUARD_SURYA_QUEST_H
#define GUARD_SURYA_QUEST_H

#include "event_data.h"
#include "constants/flags.h"

static inline bool32 SuryaQuest_ChallengesReady(void)
{
    return FlagGet(FLAG_SURYA_APPOINTMENT_RECEIVED)
        && FlagGet(FLAG_SURYA_FOCUS_EXCUSE);
}

#endif
