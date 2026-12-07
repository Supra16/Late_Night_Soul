#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "menu.h"
#include "string_util.h"
#include "text.h"
#include "window.h"
#include "lns_saksham_proto.h"
#include "constants/characters.h"
#include "constants/opponents.h"
#include "constants/vars.h"

// Late Night Soul: SAKSHAM LAB prototype (throwaway spike). All dialogue lives in
// data/maps/SakshamLabProto/scripts.inc; this file only scores words and buffers letters.

#define WORDLE_LENGTH 5
#define WORDHUNT_MIN_LENGTH 4

static const u8 sWordleAnswer[] = _("BLITZ");
static const u8 sDoorWord[] = _("CHESS");

// Wordle feedback, one token per letter: color, letter, mark.
static const u8 sColorRightSpot[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}");
static const u8 sColorWrongSpot[] = _("{COLOR BLUE}{SHADOW LIGHT_BLUE}");
static const u8 sColorNotInWord[] = _("{COLOR DARK_GRAY}{SHADOW LIGHT_GRAY}");
static const u8 sMarkRightSpot[] = _("+ ");
static const u8 sMarkWrongSpot[] = _("? ");
static const u8 sMarkNotInWord[] = _("- ");

// Word Hunt grid. Every word below was checked on it with 8-neighbour paths and no
// tile used twice (the solver lives outside the repo; see the prototype notes).
static const u8 sWordHuntGrid[4][4] = {
    { CHAR_K, CHAR_N, CHAR_I, CHAR_G },
    { CHAR_R, CHAR_O, CHAR_H, CHAR_T },
    { CHAR_O, CHAR_O, CHAR_K, CHAR_S },
    { CHAR_P, CHAR_A, CHAR_W, CHAR_N },
};

static const u8 *const sWordHuntWords[] = {
    COMPOUND_STRING("KNIGHTS"), COMPOUND_STRING("KNIGHT"), COMPOUND_STRING("NIGHTS"), COMPOUND_STRING("NIGHT"),
    COMPOUND_STRING("THINK"), COMPOUND_STRING("THORN"), COMPOUND_STRING("STINK"), COMPOUND_STRING("SHORN"),
    COMPOUND_STRING("SHOWN"), COMPOUND_STRING("SWOON"), COMPOUND_STRING("SWOOP"), COMPOUND_STRING("SWORN"),
    COMPOUND_STRING("SHOOK"), COMPOUND_STRING("ROOKS"), COMPOUND_STRING("ROOK"), COMPOUND_STRING("PAWNS"),
    COMPOUND_STRING("PAWN"), COMPOUND_STRING("PAWS"), COMPOUND_STRING("HOOKS"), COMPOUND_STRING("HOOK"),
    COMPOUND_STRING("NOOKS"), COMPOUND_STRING("NOOK"), COMPOUND_STRING("HONK"), COMPOUND_STRING("HOOP"),
    COMPOUND_STRING("HORN"), COMPOUND_STRING("KNIT"), COMPOUND_STRING("POOR"), COMPOUND_STRING("PORK"),
    COMPOUND_STRING("SHOP"), COMPOUND_STRING("SHOW"), COMPOUND_STRING("SWAP"), COMPOUND_STRING("THIN"),
    COMPOUND_STRING("WORK"), COMPOUND_STRING("WORN"), COMPOUND_STRING("ROWS"), COMPOUND_STRING("WOKS"),
    COMPOUND_STRING("OAKS"), COMPOUND_STRING("SHIN"), COMPOUND_STRING("NIGH"), COMPOUND_STRING("SHOO"),
};

STATIC_ASSERT(ARRAY_COUNT(sWordHuntWords) <= 48, WordHuntWordsFitThreeVars);

static const u16 sWordHuntFoundVars[] = {
    VAR_LAB_WORDHUNT_FOUND_LO, VAR_LAB_WORDHUNT_FOUND_MID, VAR_LAB_WORDHUNT_FOUND_HI,
};

// The five letter trainers, in the order the hall meets them, and the tile each one
// gives. The tiles spell CHESS scrambled, so the door is an anagram.
static const u16 sTileTrainers[] = { TRAINER_KIRK, TRAINER_SHAWN, TRAINER_BEN, TRAINER_VIVIAN, TRAINER_ANGELO };
static const u8 sTileLetters[] = { CHAR_S, CHAR_E, CHAR_C, CHAR_S, CHAR_H };

// EWRAM starts zeroed, so track "shown" separately instead of a WINDOW_NONE sentinel.
static EWRAM_DATA bool8 sGridShown = FALSE;
static EWRAM_DATA u8 sGridWindowId = 0;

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

static bool32 IsWordFound(u32 index)
{
    return (VarGet(sWordHuntFoundVars[index / 16]) >> (index % 16)) & 1;
}

void LNS_Lab_WordHuntCount(void)
{
    u32 i, count = 0;

    for (i = 0; i < ARRAY_COUNT(sWordHuntWords); i++)
    {
        if (IsWordFound(i))
            count++;
    }
    gSpecialVar_0x8005 = count;
}

void LNS_Lab_WordHuntCheck(void)
{
    u32 i;

    if (NormalizeTypedWord(gStringVar2) < WORDHUNT_MIN_LENGTH)
    {
        gSpecialVar_Result = 3;
    }
    else
    {
        gSpecialVar_Result = 0;
        for (i = 0; i < ARRAY_COUNT(sWordHuntWords); i++)
        {
            if (StringCompare(gStringVar2, sWordHuntWords[i]) != 0)
                continue;
            if (IsWordFound(i))
            {
                gSpecialVar_Result = 2;
            }
            else
            {
                u16 var = sWordHuntFoundVars[i / 16];
                VarSet(var, VarGet(var) | (1 << (i % 16)));
                gSpecialVar_Result = 1;
            }
            break;
        }
    }
    LNS_Lab_WordHuntCount();
}

void LNS_Lab_ShowWordHuntGrid(void)
{
    struct WindowTemplate template;
    u32 row, col;

    if (sGridShown)
        return;
    // Same tile range and frame as the coins box, which never shows at the same time.
    SetWindowTemplateFields(&template, 0, 2, 2, 7, 8, 15, 0x141);
    sGridWindowId = AddWindow(&template);
    sGridShown = TRUE;
    FillWindowPixelBuffer(sGridWindowId, PIXEL_FILL(1));
    PutWindowTilemap(sGridWindowId);
    DrawStdFrameWithCustomTileAndPalette(sGridWindowId, FALSE, 0x214, 0xE);
    for (row = 0; row < 4; row++)
    {
        for (col = 0; col < 4; col++)
        {
            u8 letter[2] = { sWordHuntGrid[row][col], EOS };
            AddTextPrinterParameterized(sGridWindowId, FONT_NORMAL, letter, 4 + col * 13, row * 16, TEXT_SKIP_DRAW, NULL);
        }
    }
    CopyWindowToVram(sGridWindowId, COPYWIN_FULL);
}

void LNS_Lab_HideWordHuntGrid(void)
{
    if (!sGridShown)
        return;
    ClearStdWindowAndFrame(sGridWindowId, TRUE);
    RemoveWindow(sGridWindowId);
    sGridShown = FALSE;
}

void LNS_Lab_BufferTiles(void)
{
    u8 *out = gStringVar1;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTileTrainers); i++)
    {
        *out++ = HasTrainerBeenFought(sTileTrainers[i]) ? sTileLetters[i] : CHAR_QUESTION_MARK;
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
