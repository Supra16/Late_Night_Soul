#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "string_util.h"
#include "text.h"
#include "lns_saksham_proto.h"
#include "constants/characters.h"
#include "constants/opponents.h"
#include "constants/vars.h"

// Late Night Soul: SAKSHAM LAB prototype (throwaway spike). All dialogue lives in
// data/maps/SakshamLabProto/scripts.inc; this file only scores words and buffers letters.

#define WORDLE_LENGTH 5

static const u8 sWordleAnswer[] = _("MENSA");
static const u8 sDoorWord[] = _("ALYSSA");

// Wordle feedback, one token per letter: color, letter, mark.
static const u8 sColorRightSpot[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}");
static const u8 sColorWrongSpot[] = _("{COLOR BLUE}{SHADOW LIGHT_BLUE}");
static const u8 sColorNotInWord[] = _("{COLOR DARK_GRAY}{SHADOW LIGHT_GRAY}");
static const u8 sMarkRightSpot[] = _("+ ");
static const u8 sMarkWrongSpot[] = _("? ");
static const u8 sMarkNotInWord[] = _("- ");

// The three chess robots and the two-letter tile each one gives: ROOK (TERRY's slot) SL,
// BISHOP (LUCAS_2's) AY, KNIGHT (MIKE_1's) AS. The letters inside each tile are scrambled
// too, so the door word ALYSSA is only an anagram of the six letters (board: AY AS SL).
static const u16 sTileTrainers[] = { TRAINER_LUCAS_2, TRAINER_MIKE_1, TRAINER_TERRY };
static const u8 sTileLetters[][2] = { { CHAR_A, CHAR_Y }, { CHAR_A, CHAR_S }, { CHAR_S, CHAR_L } };

// Uppercases the typed word in place and drops spaces. Returns its length.
static u32 NormalizeTypedWord(u8 *str)
{
    u32 src, dest = 0;

    for (src = 0; str[src] != EOS; src++)
    {
        u8 c = str[src];
        if (c == CHAR_SPACE)
            continue;
        if (c >= CHAR_a && c <= CHAR_z)
            c = c - CHAR_a + CHAR_A;
        str[dest++] = c;
    }
    str[dest] = EOS;
    return dest;
}

static bool32 IsAllLetters(const u8 *str)
{
    for (; *str != EOS; str++)
    {
        if (*str < CHAR_A || *str > CHAR_Z)
            return FALSE;
    }
    return TRUE;
}

void LNS_Lab_WordleGuess(void)
{
    u8 *guess = gStringVar2;
    u8 *out = gStringVar1;
    u8 state[WORDLE_LENGTH];
    bool8 answerUsed[WORDLE_LENGTH] = {0};
    u32 i, j, rightSpots = 0;
    enum { NOT_IN_WORD, WRONG_SPOT, RIGHT_SPOT };

    if (NormalizeTypedWord(guess) != WORDLE_LENGTH || !IsAllLetters(guess))
    {
        gSpecialVar_Result = 0;
        return;
    }

    // Two passes, so a repeated letter is only marked as often as the answer has it.
    for (i = 0; i < WORDLE_LENGTH; i++)
    {
        state[i] = NOT_IN_WORD;
        if (guess[i] == sWordleAnswer[i])
        {
            state[i] = RIGHT_SPOT;
            answerUsed[i] = TRUE;
            rightSpots++;
        }
    }
    for (i = 0; i < WORDLE_LENGTH; i++)
    {
        if (state[i] == RIGHT_SPOT)
            continue;
        for (j = 0; j < WORDLE_LENGTH; j++)
        {
            if (!answerUsed[j] && guess[i] == sWordleAnswer[j])
            {
                state[i] = WRONG_SPOT;
                answerUsed[j] = TRUE;
                break;
            }
        }
    }

    out[0] = EOS;
    for (i = 0; i < WORDLE_LENGTH; i++)
    {
        u8 letter[2] = { guess[i], EOS };
        if (state[i] == RIGHT_SPOT)
            StringAppend(out, sColorRightSpot);
        else if (state[i] == WRONG_SPOT)
            StringAppend(out, sColorWrongSpot);
        else
            StringAppend(out, sColorNotInWord);
        StringAppend(out, letter);
        if (state[i] == RIGHT_SPOT)
            StringAppend(out, sMarkRightSpot);
        else if (state[i] == WRONG_SPOT)
            StringAppend(out, sMarkWrongSpot);
        else
            StringAppend(out, sMarkNotInWord);
    }
    gSpecialVar_Result = (rightSpots == WORDLE_LENGTH) ? 2 : 1;
}

void LNS_Lab_BufferTiles(void)
{
    u8 *out = gStringVar1;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTileTrainers); i++)
    {
        bool32 won = HasTrainerBeenFought(sTileTrainers[i]);

        *out++ = won ? sTileLetters[i][0] : CHAR_QUESTION_MARK;
        *out++ = won ? sTileLetters[i][1] : CHAR_QUESTION_MARK;
        if (i != ARRAY_COUNT(sTileTrainers) - 1)
            *out++ = CHAR_SPACE;
    }
    *out = EOS;
}

void LNS_Lab_CheckDoorWord(void)
{
    NormalizeTypedWord(gStringVar2);
    gSpecialVar_Result = (StringCompare(gStringVar2, sDoorWord) == 0);
}
