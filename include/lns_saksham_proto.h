#ifndef GUARD_LNS_SAKSHAM_PROTO_H
#define GUARD_LNS_SAKSHAM_PROTO_H

// Late Night Soul: helpers for the SAKSHAM LAB prototype (throwaway spike).
// Called from data/maps/SakshamLabProto/scripts.inc with callnative. Each reads the
// word the player typed into gStringVar2 (special EnterCode) and returns in VAR_RESULT.

// Wordle: 0 = not 5 letters, 1 = scored (feedback in gStringVar1), 2 = solved.
void LNS_Lab_WordleGuess(void);

// Word Hunt: 0 = not on the list, 1 = new word, 2 = already found, 3 = too short.
// The found-word count goes to VAR_0x8005.
void LNS_Lab_WordHuntCheck(void);
void LNS_Lab_WordHuntCount(void);
void LNS_Lab_ShowWordHuntGrid(void);
void LNS_Lab_HideWordHuntGrid(void);

// Letter tiles won from the five trainers, in trainer order, into gStringVar1.
void LNS_Lab_BufferTiles(void);

// SAKSHAM's door: 1 if the typed word is CHESS.
void LNS_Lab_CheckDoorWord(void);

#endif // GUARD_LNS_SAKSHAM_PROTO_H
