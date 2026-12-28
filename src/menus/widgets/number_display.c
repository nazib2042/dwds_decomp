#include "menus/widgets/number_display.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/window/window_draw.h"
#include "menus/widgets/text_list.h"
#include "menus/widgets/unit_panel_slots.h"

/* Opens a number display, unless it is open, from its parameters. */
void openNumberDisplay(s16 index, struct NumberDisplayParams *params) {
    struct NumberDisplay *display = &NUMBER_DISPLAYS[index];

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->window    = params->window;
    display->flags     = PANEL_IN_USE | PANEL_CHANGED;
    display->x         = params->x;
    display->y         = params->y;
    display->values[0] = params->values[0];
    display->values[1] = params->values[1];
    display->values[2] = params->values[2];
    display->values[3] = params->values[3];
    display->unkE      = params->unkE;
    display->unk10     = params->unk10;
    display->unk12     = params->unk12;
    display->unk14     = params->unk14;
    display->unk16     = 50;
    memset(&display->images[0], 0, sizeof(struct WindowImage));
    memset(&display->images[1], 0, sizeof(struct WindowImage));
    memset(&display->images[2], 0, sizeof(struct WindowImage));
    memset(&display->images[3], 0, sizeof(struct WindowImage));
}

/* Frees a number display's images and empties it. */
void closeNumberDisplay(s16 index) {
    struct NumberDisplay *display = &NUMBER_DISPLAYS[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    if (display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        memset(&display->images[1], 0, sizeof(struct WindowImage));
    }
    if (display->images[2].width != 0 && display->images[2].height != 0) {
        freeWindowImage(&display->images[2]);
        memset(&display->images[2], 0, sizeof(struct WindowImage));
    }
    if (display->images[3].width != 0 && display->images[3].height != 0) {
        freeWindowImage(&display->images[3]);
        memset(&display->images[3], 0, sizeof(struct WindowImage));
    }
    memset(display, 0, sizeof(struct NumberDisplay));
}

/* Sets a number display's numbers and has it drawn again. */
void setNumberDisplayValues(s16 index, s16 value0, s16 value1, s16 value2, s16 value3) {
    struct NumberDisplay *display = &NUMBER_DISPLAYS[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    display->flags |= PANEL_CHANGED;
    display->values[0] = value0;
    display->values[1] = value1;
    display->values[2] = value2;
    display->values[3] = value3;
}

/* Draws the number displays that have changed: their window backgrounds, then
 * their four numbers, each in an image of its own. */
void drawNumberDisplays(void) {
    struct NumberDisplay *display;
    struct WindowImage *image;
    u16 *buffer;
    s32 i;
    s32 negative;
    s16 value;

    for (i = 0; i < NUMBER_DISPLAY_COUNT; i++) {
        display = &NUMBER_DISPLAYS[i];
        if (!(display->flags & PANEL_IN_USE) || !(display->flags & PANEL_CHANGED)) {
            continue;
        }
        display->flags &= ~PANEL_CHANGED;
        fillWindowMap24(display->window, display->x, display->y, 6, 10, 0);

        if (display->images[0].width != 0 && display->images[0].height != 0) {
            freeWindowImage(&display->images[0]);
            memset(&display->images[0], 0, sizeof(struct WindowImage));
        }
        value = display->values[0];
        if (value != 0) {
            negative = 0;
            if (value < 0) {
                value *= -1;
                negative = 1;
            }
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(value, countDigits(value), buffer + 1, 0);
            if (negative) {
                setTextFlag400();
                buffer[0] = 0x18;
            } else {
                setTextFlag20();
                buffer[0] = 0x17;
            }
            findTextTerminator(buffer);
            image         = &display->images[0];
            image->bg     = display->unkE;
            image->tiles  = (s16) (display->unk10 + 0x11);
            image->file   = display->unk12;
            image->width  = 4;
            image->height = 2;
            image->pixels = allocVramTransferData(0x100);
            image->map    = allocVramTransferData(0x10);
            image->flags  = display->unk14 | 8;
            initTextCanvas(image);
            printTextToCanvas(image, buffer, 0, 9999);
            drawWindowPictureBg2(image, display->x, display->y, display->window);
            if (negative) {
                clearTextFlag400();
            } else {
                clearTextFlag20();
            }
        }

        if (display->images[1].width != 0 && display->images[1].height != 0) {
            freeWindowImage(&display->images[1]);
            memset(&display->images[1], 0, sizeof(struct WindowImage));
        }
        value = display->values[1];
        if (value != 0) {
            negative = 0;
            if (value < 0) {
                value *= -1;
                negative = 1;
            }
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(value, countDigits(value), buffer + 1, 0);
            if (negative) {
                setTextFlag400();
                buffer[0] = 0x18;
            } else {
                setTextFlag20();
                buffer[0] = 0x17;
            }
            countTextLengthUpTo16(buffer);
            image         = &display->images[1];
            image->bg     = display->unkE;
            image->tiles  = (s16) (display->unk10 + 0x19);
            image->file   = display->unk12;
            image->width  = 4;
            image->height = 2;
            image->pixels = allocVramTransferData(0x100);
            image->map    = allocVramTransferData(0x10);
            image->flags  = display->unk14 | 8;
            initTextCanvas(image);
            printTextToCanvas(image, buffer, 0, 9999);
            drawWindowPictureBg2(image, display->x, (s16) (display->y + 2), display->window);
            if (negative) {
                clearTextFlag400();
            } else {
                clearTextFlag20();
            }
        }

        if (display->images[2].width != 0 && display->images[2].height != 0) {
            freeWindowImage(&display->images[2]);
            memset(&display->images[2], 0, sizeof(struct WindowImage));
        }
        value = display->values[2];
        if (value != 0) {
            negative = 0;
            if (value < 0) {
                value *= -1;
                negative = 1;
            }
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(value, countDigits(value), buffer + 1, 0);
            if (negative) {
                setTextFlag400();
                buffer[0] = 0x18;
            } else {
                setTextFlag20();
                buffer[0] = 0x17;
            }
            countTextLengthUpTo16(buffer);
            image         = &display->images[2];
            image->bg     = display->unkE;
            image->tiles  = (s16) (display->unk10 + 0x21);
            image->file   = display->unk12;
            image->width  = 4;
            image->height = 2;
            image->pixels = allocVramTransferData(0x100);
            image->map    = allocVramTransferData(0x10);
            image->flags  = display->unk14 | 8;
            initTextCanvas(image);
            printTextToCanvas(image, buffer, 0, 9999);
            drawWindowPictureBg2(image, display->x, (s16) (display->y + 4), display->window);
            if (negative) {
                clearTextFlag400();
            } else {
                clearTextFlag20();
            }
        }

        if (display->images[3].width != 0 && display->images[3].height != 0) {
            freeWindowImage(&display->images[3]);
            memset(&display->images[3], 0, sizeof(struct WindowImage));
        }
        value = display->values[3];
        if (value != 0) {
            negative = 0;
            if (value < 0) {
                value *= -1;
                negative = 1;
            }
            buffer = (u16 *) allocVramTransferData(8);
            formatNumber(value, countDigits(value), buffer + 1, 0);
            if (negative) {
                setTextFlag400();
                buffer[0] = 0x18;
            } else {
                setTextFlag20();
                buffer[0] = 0x17;
            }
            countTextLengthUpTo16(buffer);
            image         = &display->images[3];
            image->bg     = display->unkE;
            image->tiles  = (s16) (display->unk10 + 0x29);
            image->file   = display->unk12;
            image->width  = 4;
            image->height = 2;
            image->pixels = allocVramTransferData(0x100);
            image->map    = allocVramTransferData(0x10);
            image->flags  = display->unk14 | 8;
            initTextCanvas(image);
            printTextToCanvas(image, buffer, 0, 9999);
            drawWindowPictureBg2(image, display->x, (s16) (display->y + 6), display->window);
            if (negative) {
                clearTextFlag400();
            } else {
                clearTextFlag20();
            }
        }
    }
}
