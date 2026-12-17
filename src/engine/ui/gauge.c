#include "engine/ui/gauge.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/save/game_state.h"
#include "engine/save/progress.h"
#include "engine/system/display.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/farm_groups.h"
#include "m2c_macros.h"

#define NUMBER_IN_USE 1 /* NumberSprite flags */
#define NUMBER_UNK2 2
#define MAIN_SCREEN_BGS 4 /* the backgrounds below 4 are the main screen's */
#define ID_RESERVED 0xFFFFFF00 /* ids from here on are not handed out */
#define FLAGS_CLEARED_END 0x45 /* func_020a45c0 clears 0 to 0x45 */
#define FLAGS2_START 1000 /* and 1000 to 1099 */
#define FLAGS2_END 1100

/* Builds the number's tiles, and its tile map or OAM entries, from its
 * value, unk0C and maximum. */
void func_020a4d18(struct NumberSprite *number) {
    u16 color4;
    s32 i;
    s32 y;
    s32 end;
    s32 offset;
    s32 filled;
    s32 filled2;
    s32 extra;
    s32 x;
    s32 progress;
    s32 color;
    union OamAttr *attrs;

    if (number->unk01 < MAIN_SCREEN_BGS) {
        for (i = 0; i < number->digits; i++) {
            ((s16 *) number->unk1C)[i] = (s16) ((number->unk02 + i) | (number->palette << 12));
        }
    } else {
        attrs = (union OamAttr *) number->unk1C;
        for (i = 0; i < (number->digits + 1) / 2; i++) {
            attrs[i].halfwords[0] = data_02117bb0[0xC];
            attrs[i].halfwords[1] = data_02117bb0[0xD];
            attrs[i].halfwords[2] =
                (u16) (data_02117bb0[0xE] | (number->unk02 + i) | (number->unk14 << 0xA) | (number->palette << 0xC));
            attrs[i].halfwords[3] = data_02117bb0[0xF];
        }
    }
    number->unkA0 = (s32) allocVramTransferData((number->digits + 1) * 0x20);
    func_020e2310(0, (void *) number->unkA0, (number->digits + 1) * 0x20);
    /* The clamped value becomes the number of filled pixels. */
    filled   = number->value;
    progress = number->unk0C;
    if (filled > number->unk10) {
        filled = number->unk10;
    }
    if (progress > number->unk10) {
        progress = number->unk10;
    }
    filled  = number->digits * (filled * 100 / number->unk10) * 8 / 100;
    filled2 = number->digits * (progress * 100 / number->unk10) * 8 / 100;
    if (number->value > 0 && filled < 1) {
        filled = 1;
    }
    if (number->unk0C > 0 && filled2 < 1) {
        filled2 = 1;
    }
    for (y = 0; y < 8; y++) {
        color = data_021270f4[number->unk00][y];
        if (color != 0) {
            extra  = filled2 - filled;
            x      = 0;
            offset = y * 4;
            color4 = (u16) (color << 4);
            end    = filled;
            for (; x < end; x++) {
                if (x & 1) {
                    ((u8 *) number->unkA0)[offset] |= color4;
                    if (((x + 1) & 7) == 0) {
                        offset += 0x1D;
                    } else {
                        offset++;
                    }
                } else {
                    ((u8 *) number->unkA0)[offset] = color;
                }
            }
            color  = data_0212711c[number->unk00][y];
            color4 = (u16) (color << 4);
            end += extra;
            for (; x < end; x++) {
                if (x & 1) {
                    ((u8 *) number->unkA0)[offset] |= color4;
                    if (((x + 1) & 7) == 0) {
                        offset += 0x1D;
                    } else {
                        offset++;
                    }
                } else {
                    ((u8 *) number->unkA0)[offset] = color;
                }
            }
        }
    }
    if (number->unk05 == 0) {
        return;
    }
    for (i = 0; i < number->digits * 0x20; i++) {
        if ((((u8 *) number->unkA0)[i] & 0x0F) == 0) {
            ((u8 *) number->unkA0)[i] |= number->unk05;
        }
        if ((((u8 *) number->unkA0)[i] & 0xF0) == 0) {
            ((u8 *) number->unkA0)[i] |= number->unk05 << 4;
        }
    }
}

/* Gives back the tiles of a number drawn with sprites, when it is in use. */
s32 func_020a4c9c(void *sprite) {
    struct NumberSprite *number = sprite;
    s32 inUse;
    u8 screen;
    u8 flags;

    flags = number->flags;
    inUse = flags & NUMBER_IN_USE;
    if (inUse == 0) {
        return inUse;
    }
    if (flags & NUMBER_UNK2) {
        screen = number->unk01;
        if (screen < MAIN_SCREEN_BGS) {
            return func_02085710(screen, number->unk02);
        }
        return func_02085520(screen, number->unk02);
    }
    screen = number->unk01;
    if (screen < MAIN_SCREEN_BGS) {
        return func_0208577c(screen, number->unk02);
    }
    return func_0208558c(screen, number->unk02);
}

/* Draws a number into a window at (x, y), and redraws the window. */
void func_020a4bf4(struct NumberSprite *number, s16 x, s16 y, u8 index) {
    struct Window *window;

    window = getWindow(index);
    func_020a4d18(number);
    func_020a8c40(index, x, y, number->digits, 1, number->unk1C);
    /* match depends on the s32 cast of the s8 digits: the binary narrows the
     * count to s16 again (lsl, asr) before each call. */
    if (window->flags & 1) {
        putSubBgChars((u8) window->unk2, number->unk02, (s32) number->digits, number->unkA0);
    } else {
        putMainBgChars((u8) window->unk2, number->unk02, (s32) number->digits, number->unkA0);
    }
    redrawWindow(index);
}

/* Places the number at (x, y), updating its OAM entries. */
void func_020a4ad4(struct NumberSprite *number, s16 x, s16 y) {
    s32 i;
    s16 px;
    s16 py;
    union OamAttr *base;
    union OamAttr *attr;

    number->x = x;
    number->y = y;
    base      = (union OamAttr *) number->unk1C;
    for (i = 0; i < (number->digits + 1) / 2; i++) {
        if ((u16) base[i].attr[3] == 0xFFFF) {
            continue;
        }
        px = number->x + i * 0x10;
        py = number->y;
        if (px < -0x40) {
            px = -0x40;
        } else if (px > 0x100) {
            px = 0x100;
        }
        if (py < -0x40) {
            py = -0x40;
        } else if (py > 0xC0) {
            py = 0xC0;
        }
        attr             = &base[i];
        attr->words[0]   = (attr->words[0] & 0xFE00FFFF) | (((u32) px & 0x1FF) << 16);
        base[i].bytes[0] = (u8) py;
        if (number->flags & NUMBER_UNK2) {
            addSubOamEntry(attr, number->unk16);
        } else {
            addMainOamEntry(attr, number->unk16);
        }
    }
}

/* Redraws the number's OAM entries and loads its characters. */
void func_020a4980(struct NumberSprite *number) {
    s32 i;
    s16 x;
    s16 y;
    union OamAttr *base;
    union OamAttr *attr;

    func_020a4d18(number);
    base = (union OamAttr *) number->unk1C;
    for (i = 0; i < (number->digits + 1) / 2; i++) {
        if ((u16) base[i].attr[3] == 0xFFFF) {
            continue;
        }
        x = number->x + i * 0x10;
        y = number->y;
        if (x < -0x40) {
            x = -0x40;
        } else if (x > 0x100) {
            x = 0x100;
        }
        if (y < -0x40) {
            y = -0x40;
        } else if (y > 0xC0) {
            y = 0xC0;
        }
        attr             = &base[i];
        attr->words[0]   = (attr->words[0] & 0xFE00FFFF) | (((u32) x & 0x1FF) << 16);
        base[i].bytes[0] = (u8) y;
        if (number->flags & NUMBER_UNK2) {
            addSubOamEntry(attr, number->unk16);
        } else {
            addMainOamEntry(attr, number->unk16);
        }
    }
    if (number->flags & NUMBER_UNK2) {
        func_020a4818(number->unk02, number->digits, (u16 *) number->unkA0);
    } else {
        func_020a48cc(number->unk02, number->digits, (u16 *) number->unkA0);
    }
}

/* The same, on the main screen. */
void func_020a48cc(u16 vram, u16 digits, u16 *pixels) {
    s32 i;
    s32 j;
    u16 *buffer;
    s32 size = (digits + 1) * 0x40;

    buffer = (u16 *) allocVramTransferData(size);
    func_020e2310(0, buffer, size);
    for (i = 0; i < digits * 0x10; i += 0x20) {
        for (j = 0; j < 0x20; j++) {
            buffer[i * 2 + j] = pixels[j + i];
        }
    }
    putMainBgChars(4, (s16) vram, (s16) ((digits + 1) / 2 * 4), (s32) buffer);
}

/* Copies the number's pixels into a VRAM transfer buffer for a sub screen
 * background and loads them. */
void func_020a4818(u16 vram, u16 digits, u16 *pixels) {
    s32 i;
    s32 j;
    u16 *buffer;
    s32 size = (digits + 1) * 0x40;

    buffer = (u16 *) allocVramTransferData(size);
    func_020e2310(0, buffer, size);
    for (i = 0; i < digits * 0x10; i += 0x20) {
        for (j = 0; j < 0x20; j++) {
            buffer[i * 2 + j] = pixels[j + i];
        }
    }
    putSubBgChars(4, (s16) vram, (s16) ((digits + 1) / 2 * 4), (s32) buffer);
}

/* Sets a UI flag (UI_FLAGS). */
void setUiFlag(s32 flag) {
    setBit(flag, UI_FLAGS);
}

/* Clears a UI flag. */
void clearUiFlag(s32 flag) {
    clearBit(flag, UI_FLAGS);
}

/* Returns a UI flag. */
s32 getUiFlag(s32 flag) {
    return testBit(flag, UI_FLAGS);
}

/* Sets up a new game: counts the listed species, clears the save,
 * and starts the play time at 0 and the save's day at 1. */
void initNewGame(void) {
    s32 i;
    s32 count;
    struct SpeciesData *species;

    data_021da780 = 0xFFFF;
    data_021da784 = 0xFFFF;
    data_021da77c = 0xFFFF;
    data_021da778 = 0xFFFF;
    data_021da788 = 0xFFFF;
    count         = 0;
    for (i = 0; i < 426; i++) {
        species = loadSpeciesData(i);
        if (species->listed != 0) {
            count++;
        }
    }
    data_021da774 = count;
    func_020a4694(SAVE);
    setPlayTime(0, 0, 0);
    func_020a07e8(1);
}

void func_020a472c(void) {}

/* Clears the save and starts it as a new game. */
void func_020a4694(struct SaveData *save) {
    func_02030f18(save, 0, 0x7DC0);
    save->unk1E0                           = func_020a4670();
    save->lastId                           = save->unk1E0;
    M2C_FIELD(&save->playerName, u16 *, 0) = 0;
    M2C_FIELD(&save->playerName, s16 *, 2) = -1;
    save->money                            = 100;
    save->food                             = 0;
    save->unk3E34                          = 0;
    func_020a2f14();
    func_020a3074(save);
    func_020a2fa0(save);
    clearGroups();
    save->unk443C = 0;
    func_020e2310(0, &PLAY_TIME, 8);
    M2C_FIELD(&PLAY_TIME, u16 *, 4) = 0xFFFF;
}

/* Returns the product of two random numbers below 0xFFFF. */
s32 func_020a4670(void) {
    s32 random;

    random = getRandom(0xFFFF);
    return random * getRandom(0xFFFF);
}

/* Hands out the next id for a Digimon or a group: never 0 nor one of the
 * last 0x100. */
u32 takeNextId(void) {
    u32 id;

    id = SAVE->lastId;
    do {
        id++;
    } while (id == 0 || id >= ID_RESERVED);
    SAVE->lastId = id;
    return id;
}

/* Sets a game flag (GAME_FLAGS). */
void setGameFlag(s32 flag) {
    setBit(flag, GAME_FLAGS);
}

/* Clears a game flag. */
void clearGameFlag(s32 flag) {
    clearBit(flag, GAME_FLAGS);
}

/* Returns a game flag. */
s32 getGameFlag(s32 flag) {
    return testBit(flag, GAME_FLAGS);
}

/* Clears the game flags 0 to 0x45 and 1000 to 1099. */
void func_020a45c0(void) {
    s32 flag;
    s32 flag2;

    flag = 0;
    do {
        clearGameFlag(flag);
        flag++;
    } while (flag <= FLAGS_CLEARED_END);
    flag2 = FLAGS2_START;
    do {
        clearGameFlag(flag2);
        flag2++;
    } while (flag2 < FLAGS2_END);
}
