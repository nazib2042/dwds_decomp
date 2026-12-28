#include "menus/widgets/compare_colors.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/system/display.h"
#include "engine/text/text_banks.h"
#include "items/inventory_queries.h"

/* Whether the touch is inside one of the rectangles, each four halfwords of x,
 * y, width and height; FALSE while there is no touch. */
s32 isTouchInRects(s16 *rects, s32 count) {
    s16 x = -1;
    s16 y = -1;
    s32 i;

    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        x = getTouchX();
        y = getTouchY();
    }
    for (i = 0; i < count; i++) {
        if (rects[i * 4] <= x && rects[i * 4] + rects[i * 4 + 2] >= x && rects[i * 4 + 1] <= y &&
            rects[i * 4 + 1] + rects[i * 4 + 3] >= y) {
            return 1;
        }
    }
    return 0;
}

/* Makes the two-digit text of the stock slot of item: 0x67 followed by the
 * count. NULL when there is no slot. */
u16 *formatItemStockCount(s32 item) {
    struct ItemSlot *slot;
    u16 *text;

    slot = getItemSlot((u16) item);
    if (slot == NULL) {
        return NULL;
    }
    text = (u16 *) allocVramTransferData(8);
    formatNumber(slot->count, 2, text + 1, 0);
    text[0] = 0x67;
    return text;
}

/* Colors the rows of a comparison (of items, equipment or skills): for each
 * row set, colors 6 and 7, 8 and 9, ... 0xE and 0xF of palette `palette` in
 * red and yellow (cool 0) or in blue and cyan (cool set). unk7 picks the
 * palette buffer (getMainPaletteColor or getSubPaletteColor) and what flushes it. */
void colorCompareRows(s32 cool, s32 row0, s32 row1, s32 row2, s32 row3, s32 row4, s32 palette, u8 unk7) {
    if (unk7 == 0) {
        if (cool == 0) {
            if (row0 != 0) {
                blendColorsToward(COMPARE_YELLOW, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x906)));
                blendColorsToward(COMPARE_RED, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x907)));
            }
            if (row1 != 0) {
                blendColorsToward(COMPARE_YELLOW, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x908)));
                blendColorsToward(COMPARE_RED, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x909)));
            }
            if (row2 != 0) {
                blendColorsToward(COMPARE_YELLOW, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90A)));
                blendColorsToward(COMPARE_RED, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90B)));
            }
            if (row3 != 0) {
                blendColorsToward(COMPARE_YELLOW, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90C)));
                blendColorsToward(COMPARE_RED, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90D)));
            }
            if (row4 != 0) {
                blendColorsToward(COMPARE_YELLOW, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90E)));
                blendColorsToward(COMPARE_RED, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90F)));
            }
        } else {
            if (row0 != 0) {
                blendColorsToward(COMPARE_CYAN, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x906)));
                blendColorsToward(COMPARE_BLUE, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x907)));
            }
            if (row1 != 0) {
                blendColorsToward(COMPARE_CYAN, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x908)));
                blendColorsToward(COMPARE_BLUE, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x909)));
            }
            if (row2 != 0) {
                blendColorsToward(COMPARE_CYAN, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90A)));
                blendColorsToward(COMPARE_BLUE, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90B)));
            }
            if (row3 != 0) {
                blendColorsToward(COMPARE_CYAN, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90C)));
                blendColorsToward(COMPARE_BLUE, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90D)));
            }
            if (row4 != 0) {
                blendColorsToward(COMPARE_CYAN, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90E)));
                blendColorsToward(COMPARE_BLUE, 1, 0x10, getMainPaletteColor((s16) ((palette * 0x10) + 0x90F)));
            }
        }
        markMainPalettesDirty();
        return;
    }
    if (cool == 0) {
        if (row0 != 0) {
            blendColorsToward(COMPARE_YELLOW, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x906)));
            blendColorsToward(COMPARE_RED, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x907)));
        }
        if (row1 != 0) {
            blendColorsToward(COMPARE_YELLOW, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x908)));
            blendColorsToward(COMPARE_RED, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x909)));
        }
        if (row2 != 0) {
            blendColorsToward(COMPARE_YELLOW, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90A)));
            blendColorsToward(COMPARE_RED, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90B)));
        }
        if (row3 != 0) {
            blendColorsToward(COMPARE_YELLOW, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90C)));
            blendColorsToward(COMPARE_RED, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90D)));
        }
        if (row4 != 0) {
            blendColorsToward(COMPARE_YELLOW, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90E)));
            blendColorsToward(COMPARE_RED, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90F)));
        }
    } else {
        if (row0 != 0) {
            blendColorsToward(COMPARE_CYAN, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x906)));
            blendColorsToward(COMPARE_BLUE, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x907)));
        }
        if (row1 != 0) {
            blendColorsToward(COMPARE_CYAN, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x908)));
            blendColorsToward(COMPARE_BLUE, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x909)));
        }
        if (row2 != 0) {
            blendColorsToward(COMPARE_CYAN, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90A)));
            blendColorsToward(COMPARE_BLUE, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90B)));
        }
        if (row3 != 0) {
            blendColorsToward(COMPARE_CYAN, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90C)));
            blendColorsToward(COMPARE_BLUE, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90D)));
        }
        if (row4 != 0) {
            blendColorsToward(COMPARE_CYAN, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90E)));
            blendColorsToward(COMPARE_BLUE, 1, 0x10, getSubPaletteColor((s16) ((palette * 0x10) + 0x90F)));
        }
    }
    markSubPalettesDirty();
}
