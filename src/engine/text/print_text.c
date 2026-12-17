#include "engine/text/print_text.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/palette/palette_fade.h"
#include "engine/text/expand_text.h"
#include "engine/text/font.h"
#include "engine/text/text_labels.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"

#define MAIN_SCREEN_BGS 4 /* the backgrounds below 4 are the main screen's */
#define PALETTE_COLORS 0x10
#define SUB_PALETTES 0x900
#define NUMBER_IN_USE 1 /* NumberSprite flags */
#define NUMBER_UNK2 2
#define NO_LIMIT 9999

/* Clears flag 0x80 of the text flags (data_021e33cc). */
void func_020a5830(void) {
    data_021e33cc &= ~0x80;
}

/* Sets flag 0x400 of the text flags. */
void func_020a5818(void) {
    data_021e33cc |= 0x400;
}

/* Clears flag 0x400 of the text flags. */
void func_020a5800(void) {
    data_021e33cc &= ~0x400;
}

/* Sets the text flags. */
void func_020a57f0(s16 flags) {
    data_021e33cc = flags;
}

/* Sets data_021e33c8. */
void func_020a57e0(s16 value) {
    data_021e33c8 = value;
}

/* Prints a text into a text canvas, from character index and up to limit
 * characters. The control codes toggle the text flags, switch the font, fill
 * the canvas, start a new line or end the text. Returns the index it stopped
 * at. */
s32 func_020a5338(void *canvas, void *text, u16 index, u16 limit) {
    /* match depends on the u16 parameters, the declaration order, the local
     * flags pointer and the s32 textWidth: they give the original's registers
     * and stack use. */
    struct TextWindow *window = canvas;
    u16 *chars                = text;
    struct GfxSlot *slot;
    u16 *header;
    u16 *flags;
    u16 c;
    BOOL running;
    s32 count;
    s32 textWidth;

    if (window->flags & 1) {
        slot = func_020a9764(window->font);
    } else {
        slot = func_020a97c8(window->font);
    }
    header = slot->unk18;
    flags  = &data_021e33cc;
    index &= 0xFFF;
    running = TRUE;
    count   = 0;
    if (window->flags & 4) {
        if (window->flags & 2) {
            textWidth     = func_0209d090(&chars[index]);
            window->unk16 = (window->width * 8 - textWidth * window->unk10) / 2;
        } else {
            window->unk16 = (window->width * 8 - func_0209d080(&chars[index], window)) / 2;
        }
    }
    if (window->flags & 8) {
        if (window->flags & 2) {
            textWidth     = func_0209d090(&chars[index]);
            window->unk16 = window->width * 8 - textWidth * window->unk10;
        } else {
            window->unk16 = window->width * 8 - func_0209d080(&chars[index], window);
        }
        if (window->unk16 < 0) {
            window->unk16 = 0;
        }
    }
    while (running) {
        c = chars[index];
        /* match depends on this order of the case labels: it gives the
         * original's layout of the handlers. */
        switch (c) {
            case 0xFFFF:
                index   = 0;
                running = FALSE;
                break;
            case 0xFFFE:
                index   = 0x4000;
                running = FALSE;
                break;
            case 0xFFFD:
                window->unk16 = 0;
                window->unk18 += header[3];
                if (window->flags & 4) {
                    if (window->flags & 2) {
                        textWidth     = func_0209d090(&chars[index + 1]);
                        window->unk16 = (window->width * 8 - textWidth * window->unk10) / 2;
                    } else {
                        window->unk16 = (window->width * 8 - func_0209d080(&chars[index + 1], window)) / 2;
                    }
                }
                if (window->flags & 8) {
                    if (window->flags & 2) {
                        textWidth     = func_0209d090(&chars[index + 1]);
                        window->unk16 = window->width * 8 - textWidth * window->unk10;
                    } else {
                        window->unk16 = window->width * 8 - func_0209d080(&chars[index + 1], window);
                    }
                    if (window->unk16 < 0) {
                        window->unk16 = 0;
                    }
                }
                index++;
                break;
            case 0xFFFC:
                break;
            case 0xFFFB:
                /* match depends on reading unk8 as u16 and truncating the
                 * width times height count to s16. */
                func_020a6ae8(window->unk1C, (u16) window->unk8, (s16) (window->width * window->height));
                index++;
                window->unk16 = 0;
                window->unk18 = 0;
                break;
            case 0xFFF5:
            case 0xFFF4:
            case 0xFFF3:
            case 0xFFF2:
            case 0xFFF1:
            case 0xFFF0:
                index++;
                break;
            case 0xFFEF:
                if ((*flags) & 0x10) {
                    (*flags) &= ~0x10;
                    func_020a60bc(window, 2);
                } else {
                    (*flags) |= 0x10;
                    func_020a60bc(window, 1);
                }
                index++;
                break;
            case 0xFFEE:
                if ((*flags) & 0x20) {
                    (*flags) &= ~0x20;
                } else {
                    (*flags) |= 0x20;
                }
                index++;
                break;
            case 0xFFEB:
                if ((*flags) & 0x40) {
                    (*flags) &= ~0x40;
                } else {
                    (*flags) |= 0x40;
                }
                index++;
                break;
            case 0xFFE9:
                if ((*flags) & 0x80) {
                    (*flags) &= ~0x80;
                } else {
                    (*flags) |= 0x80;
                }
                index++;
                break;
            case 0xFFEA:
                if ((*flags) & 0x100) {
                    (*flags) &= ~0x100;
                } else {
                    (*flags) |= 0x100;
                }
                index++;
                break;
            case 0xFFE8:
                if ((*flags) & 0x200) {
                    (*flags) &= ~0x200;
                } else {
                    (*flags) |= 0x200;
                }
                index++;
                break;
            case 0xFFE6:
                if ((*flags) & 0x400) {
                    (*flags) &= ~0x400;
                } else {
                    (*flags) |= 0x400;
                }
                index++;
                break;
            default:
                /* match depends on testing the failure first: it gives the
                 * original's branch order. */
                if (!func_020a6128(window, c)) {
                    index |= 0x8000;
                    running = FALSE;
                } else {
                    index++;
                    count++;
                }
                break;
        }
        if (count >= limit) {
            running = FALSE;
        }
    }
    return index;
}

/* Prints a text, as func_0209e344 gives it, into a text canvas
 * (func_020a5338). */
u16 func_020a5304(void *canvas, void *text) {
    return func_020a5338(canvas, func_0209e344(text), 0, NO_LIMIT);
}

/* The same, with the text flags cleared. */
u16 func_020a52c0(void *canvas, void *text) {
    data_021e33cc = 0;
    return func_020a5338(canvas, func_0209e344(text), 0, NO_LIMIT);
}

/* The same, with func_0209e238 on the text first. */
u16 func_020a5268(void *canvas, void *text, s32 value) {
    void *handle;

    data_021e33cc = 0;
    handle        = func_0209e344(text);
    func_0209e238(handle, canvas, value);
    return func_020a5338(canvas, handle, 0, NO_LIMIT);
}

/* Prints a text as it is into a text canvas, after func_020a6a40. */
u16 func_020a522c(void *canvas, void *text) {
    func_020a6a40(canvas);
    return func_020a5338(canvas, text, 0, NO_LIMIT);
}

/* Sets up a number drawn with sprites: its tiles, unless it has some, and
 * its palette. */
void func_020a5134(void *sprite) {
    struct NumberSprite *number = sprite;
    u16 vram;
    s32 size;

    if (number->unk01 < MAIN_SCREEN_BGS) {
        vram = number->palette * PALETTE_COLORS;
    } else {
        vram = number->palette * PALETTE_COLORS + SUB_PALETTES;
    }
    number->flags = 0;
    if (number->unk02 == 0xFFFF) {
        if (number->unk01 < MAIN_SCREEN_BGS) {
            size          = number->digits;
            number->unk02 = allocMainVram(number->unk01, (s16) size);
        } else {
            size          = (number->digits + 1) / 2;
            number->unk02 = func_02085670(number->unk01, (s16) size);
        }
        number->flags |= NUMBER_IN_USE;
    }
    switch (number->unk00) {
        case 0:
        case 1:
            loadMainPalette(vram, PALETTE_COLORS, (s32) data_02127144);
            break;
        case 2:
        case 3:
        case 4:
            loadMainPalette(vram, PALETTE_COLORS, (s32) data_02127164);
            break;
    }
}

/* The same as func_020a5134, with the other tiles (NUMBER_UNK2). */
void func_020a503c(void *sprite) {
    struct NumberSprite *number = sprite;
    u16 vram;
    s32 size;

    if (number->unk01 < MAIN_SCREEN_BGS) {
        vram = number->palette * PALETTE_COLORS;
    } else {
        vram = number->palette * PALETTE_COLORS + SUB_PALETTES;
    }
    number->flags = NUMBER_UNK2;
    if (number->unk02 == 0xFFFF) {
        if (number->unk01 < MAIN_SCREEN_BGS) {
            size          = number->digits;
            number->unk02 = allocSubVram(number->unk01, (s16) size);
        } else {
            size          = (number->digits + 1) / 2;
            number->unk02 = func_020855f8(number->unk01, (s16) size);
        }
        number->flags |= NUMBER_IN_USE;
    }
    switch (number->unk00) {
        case 0:
        case 1:
            loadSubPalette(vram, PALETTE_COLORS, (s32) data_02127144);
            break;
        case 2:
        case 3:
        case 4:
            loadSubPalette(vram, PALETTE_COLORS, (s32) data_02127164);
            break;
    }
}
