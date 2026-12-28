#include "engine/text/text_args.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/system.h"
#include "engine/text/expand_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "link/exchange_data.h"

#define STAGE_COUNT 6
#define EXP_CURVE_COUNT 3
#define TAMER_RANK_COUNT 6
#define GROWTH_COUNT 7
#define PERSONALITY_COUNT 8
#define TYPE_COUNT 11
#define TEXT_ARG_COUNT 8

struct PowersOfTen {
    u64 values[14];
};

struct StageTable {
    s16 entries[STAGE_COUNT];
};

struct ExpCurveTable {
    s16 entries[EXP_CURVE_COUNT];
};

struct TamerRankTable {
    s16 entries[TAMER_RANK_COUNT];
};

struct GrowthTable {
    s16 entries[GROWTH_COUNT];
};

struct PersonalityTable {
    s16 entries[PERSONALITY_COUNT];
};

struct TypeTable {
    s16 entries[TYPE_COUNT];
};

/* Writes a 64-bit number as text in digits digits: characters 1 to 10 stand
 * for the digits 0 to 9, 0 is a blank, and the last digit is always shown.
 * flags: 1 leading zeros, 2, 4 and 8 add the characters 0xC, 0x35 and 0x34
 * after the number. Returns a pointer to the terminator. */
u16 *formatNumber64(u64 value, s32 digits, u16 *buffer, s32 flags) {
    struct PowersOfTen powers = *(struct PowersOfTen *) data_02117bd0;
    u16 *p;
    s32 i;
    s32 digit;
    BOOL started;
    s32 saved;

    saved   = flags;
    p       = buffer;
    i       = digits;
    started = FALSE;
    do {
        digit = (u16) _ll_udiv(value, powers.values[i]);
        if (digit != 0) {
            if (!started) {
                started = TRUE;
            }
            value -= (u64) digit * powers.values[i];
            digit = (u16) (digit + 1);
        } else {
            if (i == 1) {
                flags = 1;
            }
            if (!(flags & 1) && !started) {
                digit = 0;
            } else {
                digit = 1;
            }
        }
        *p = digit;
        p++;
    } while (--i != 0);
    if (saved & 4) {
        *p++ = 0x35;
    }
    if (saved & 8) {
        *p++ = 0x34;
    }
    if (saved & 2) {
        *p++ = 0x0C;
    }
    *p = 0xFFFF;
    return p;
}

/* Prints a number into a text buffer, with a sign in front of it and the
 * leading zeros left as blanks. Returns the pointer formatNumber gave. */
u16 *formatSignedNumberText(s32 value, s32 digits, u16 *buffer) {
    s32 i;
    u16 *end;

    end = formatNumber(value < 0 ? -value : value, digits, buffer, 0);
    i   = 0;
    while (buffer[i] == 0) {
        i++;
    }
    if (value > 0) {
        buffer[i - 1] = 0x17;
    } else if (value < 0) {
        buffer[i - 1] = 0x18;
    }
    return end;
}

/* Counts the characters of a text's first line before a terminator or a
 * control code from 0xF000. */
s32 countTextLineChars(u16 *text) {
    s32 i;
    s32 count;
    u16 c;

    count = 0;
    i     = 0;
    while ((c = text[i]) != 0xFFFF && c != 0xFFFE && c != 0xFFFD) {
        if (c < 0xF000) {
            count++;
        }
        i++;
    }
    return count;
}

/* Prints a text into a window picture (measureTextWidth) with flag 0x10000. */
void measureTextWidthFlagged(void *text, void *picture) {
    measureTextWidth(text, picture, 0x10000);
}

/* Counts the lines of a text: one more for each 0xFFFD before its
 * terminator. */
s32 countTextLines(u16 *text) {
    s32 i;
    s32 lines;
    u16 c;

    i     = 0;
    lines = 1;
    while ((c = text[i]) != 0xFFFF && c != 0xFFFE) {
        if (c == 0xFFFD) {
            lines++;
        }
        i++;
    }
    return lines;
}

/* Empties the 8 text arguments. */
void clearTextArgs(void) {
    s32 i;

    for (i = 0; i < TEXT_ARG_COUNT; i++) {
        TEXT_ARGS[i][0] = 0xFFFF;
    }
}

/* Copies a text, as expandText gives it, into one of the 8 text arguments
 * (TEXT_ARGS), and returns that argument. */
void *setTextArg(s16 index, void *text) {
    void *entry;

    entry = getTextArg(index);
    copyText(expandText(text), entry);
    return entry;
}

/* Sets a text argument to a number (setNumberTextArgFlags). */
void *setNumberTextArg(s16 index, s32 value, s32 digits) {
    return setNumberTextArgFlags(index, value, digits, 0);
}

/* Sets a text argument to a number, written by formatNumber. */
void *setNumberTextArgFlags(s16 index, s32 value, s32 digits, s32 flags) {
    u16 buffer[32];

    formatNumber(value, digits, buffer, flags);
    return setTextArg(index, buffer);
}

/* Returns one of the 8 text arguments. */
void *getTextArg(s16 index) {
    return TEXT_ARGS[index];
}

/* Returns the name of a Digimon's type, Dragon to ALL (texts 8 to 18 of
 * data_0210b7f0), or NULL. */
void *getTypeName(u32 index) {
    s32 *archive          = data_0210b7f0;
    struct TypeTable type = *(struct TypeTable *) data_02117b98;

    if (index >= TYPE_COUNT) {
        return NULL;
    }
    return (u8 *) archive + archive[type.entries[index]];
}

/* Returns the name of a Digimon's personality, Lazy to Graceful (texts 0 to
 * 7), or NULL. */
void *getPersonalityName(u32 index) {
    s32 *archive                        = data_0210b7f0;
    struct PersonalityTable personality = *(struct PersonalityTable *) data_02117b88;

    if (index >= PERSONALITY_COUNT) {
        return NULL;
    }
    return (u8 *) archive + archive[personality.entries[index]];
}

/* Returns the name of a stage, In-Training to Armor (texts 32 to 37 of
 * data_0210b7f0), or NULL. */
void *getStageName(u32 index) {
    s32 *archive            = data_0210b7f0;
    struct StageTable stage = *(struct StageTable *) data_02117b6c;

    if (index >= STAGE_COUNT) {
        return NULL;
    }
    return (u8 *) archive + archive[stage.entries[index]];
}

/* Returns the name of a Digimon's growth, Balance to MP type (texts 46 to 52
 * of data_0210b7f0), or NULL. */
void *getGrowthName(u32 index) {
    s32 *archive              = data_0210b7f0;
    struct GrowthTable growth = *(struct GrowthTable *) data_02117b78;

    if (index >= GROWTH_COUNT) {
        return NULL;
    }
    return (u8 *) archive + archive[growth.entries[index]];
}

/* Returns the name of an exp curve, Early, Normal or Late (texts 53 to 55),
 * or NULL. */
void *getExpCurveName(u32 index) {
    s32 *archive               = data_0210b7f0;
    struct ExpCurveTable curve = *(struct ExpCurveTable *) data_02117b58;

    if (index >= EXP_CURVE_COUNT) {
        return NULL;
    }
    return (u8 *) archive + archive[curve.entries[index]];
}

/* Returns the name of a tamer rank, Normal Tamer to Tamer King (texts 56
 * to 61), or NULL. */
void *getTamerRankName(u32 index) {
    s32 *archive               = data_0210b7f0;
    struct TamerRankTable rank = *(struct TamerRankTable *) data_02117b60;

    if (index >= TAMER_RANK_COUNT) {
        return NULL;
    }
    return (u8 *) archive + archive[rank.entries[index]];
}

/* Returns the name of an area (data_0210b014). */
void *getAreaName(s32 index) {
    return getTableString(data_0210b014, index);
}

/* Returns one of the texts of data_0210e960. */
void *getMenuHelpText(s32 index) {
    return (u8 *) data_0210e960 + data_0210e960[index];
}

/* Measures a text into a window picture: sums its glyph widths and the extra
 * spacing of the picture's slot until its terminator, switching fonts on
 * 0xFFEF. */
s32 measureTextWidth(u16 *text, struct WindowImage *picture, s32 flags) {
    struct WindowImage image = *picture;
    s16 width;
    s16 i;
    BOOL running;
    u16 c;

    i       = 0;
    width   = 0;
    running = TRUE;
    while (running) {
        c = text[i];
        switch (c) {
            case 0:
                if (i == 0 || (flags & 0x10000) != 0) {
                    if (image.flags & 1) {
                        width += getSubGlyphWidth(image.file, c);
                    } else {
                        width += getMainGlyphWidth(image.file, c);
                    }
                    width += image.unkE;
                } else {
                    running = FALSE;
                }
                i++;
                break;
            case 0xFFFF:
            case 0xFFFE:
            case 0xFFFD:
            case 0xFFFB:
                running = FALSE;
                break;
            case 0xFFFC:
            case 0xFFF5:
            case 0xFFF4:
            case 0xFFF3:
            case 0xFFF2:
            case 0xFFF1:
            case 0xFFF0:
            case 0xFFEE:
            case 0xFFEB:
            case 0xFFEA:
            case 0xFFE9:
            case 0xFFE8:
            case 0xFFE6:
                i++;
                break;
            case 0xFFEF:
                if (image.file == 1) {
                    setWindowImageFile(&image, 2);
                } else {
                    setWindowImageFile(&image, 1);
                }
                i++;
                break;
            default:
                if (image.flags & 1) {
                    width += getSubGlyphWidth(image.file, c);
                } else {
                    width += getMainGlyphWidth(image.file, c);
                }
                width += image.unkE;
                i++;
                break;
        }
    }
    return width;
}

/* Starts the link exchange of the farms' visit through the link of
 * clearWifiMatchingResult (tickWifiExchangeTask). */
void startFarmVisitExchangeTask(void) {
    struct ExchangeTask *task;

    task          = createTask(&tickWifiExchangeTask, 0x113);
    task->state   = 0;
    task->wait    = 0;
    data_021da414 = getTaskId(task);
}

/* The same through the link of setLinkSessionExchangeBuffers (tickLocalExchangeTask). */
void startExchangeTask(void) {
    struct ExchangeTask *task;

    task          = createTask(&tickLocalExchangeTask, 0x113);
    task->state   = 0;
    task->wait    = 0;
    data_021da414 = getTaskId(task);
}
