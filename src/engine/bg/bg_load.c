#include "engine/bg/bg_load.h"
#include "engine/bg/bg_affine.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "link/training_menu.h"
#include "menus/widgets/text_list.h"
#include "nitro/g2d.h"

/* Frees the task's block of the heap and ends. */
void tickFreeLater(void) {
    struct FreeLaterTask *task = (struct FreeLaterTask *) getCurrentTask();

    heapFree(task->block);
    endTask(task);
}

/* Frees a block of the main heap at the next frame, by a task of its own
 * (tickFreeLater). */
void freeLater(void *block) {
    struct FreeLaterTask *task;

    if (block == NULL) {
        return;
    }
    task             = createTask(&tickFreeLater, 0x101);
    task->task.onEnd = NULL;
    task->block      = block;
}

/* data_021e33c4. */
s8 getMainBgIndex(void) {
    return data_021e33c4;
}

/* data_021e33b8. */
s8 getSubBgIndex(void) {
    return data_021e33b8;
}

/* Does nothing. */
void emptyBgHook(void) {}

/* Clears a rectangle of the main screen's background. */
void clearMainBgArea(s16 x, s16 y, s16 width, s16 height) {
    struct ScreenCopy copy;

    copy.bg        = getMainBgIndex();
    copy.unk2      = 0;
    copy.unk4      = 0;
    copy.x         = x;
    copy.y         = y;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = width;
    copy.height    = height;
    copy.src       = NULL;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &copy);
}

/* Clears a rectangle of the sub screen's background. */
void clearSubBgArea(s16 x, s16 y, s16 width, s16 height) {
    struct ScreenCopy copy;

    copy.bg        = getSubBgIndex();
    copy.unk2      = 0;
    copy.unk4      = 0;
    copy.x         = x;
    copy.y         = y;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = width;
    copy.height    = height;
    copy.src       = NULL;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    copySubBgScreenAndFlush((u8 *) &copy);
}

/* Does nothing. */
void emptyBgLinkHook(void) {}

/* Draws a text in a two-tile-high main screen canvas, its width taken from the
 * font. */
void drawMainBgText(s32 x, s32 y, u16 *text, s32 font, u16 tiles) {
    struct TextWindow window;
    s32 width;
    struct TextWindow *image = &window;

    if (font != 0) {
        setTextFlag80();
    }
    width       = findTextTerminator(text);
    image->unk4 = getMainBgIndex();
    image->unkA = tiles + 1;
    image->font = font;
    if (font == 0) {
        width = measureShortTextWidth(0, text) + 1;
    }
    image->width  = width;
    image->height = 2;
    image->unk1C  = allocVramTransferData(image->width * 0x40);
    image->unk20  = allocVramTransferData(image->width * 0x4);
    image->flags  = 0;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowImage(x, y, image);
    if (font != 0) {
        clearTextFlag80();
    }
    if (window.width == 0 || window.height == 0) {
        return;
    }
    freeWindowImage(&window);
    CLEAR(&window, sizeof(window));
}

/* Draws a text in a two-tile-high main screen canvas, with the font's width
 * and the given tiles and flags. */
void drawMainBgTextWithFlags(s32 x, s32 y, u16 *text, s32 font, u16 tiles, u32 flags) {
    s32 width;

    width = findTextTerminator(text);
    if (font == 0) {
        width = measureShortTextWidth(0, text) + 1;
    }
    drawMainBgTextWidth(x, y, text, font, tiles, flags, width);
}

/* Draws a text in a two-tile-high main screen canvas, with the given width,
 * tiles and flags. */
void drawMainBgTextWidth(s32 x, s32 y, void *text, s32 font, u16 tiles, u32 flags, s16 width) {
    struct TextWindow window;
    struct TextWindow *image = &window;

    if (font != 0) {
        setTextFlag80();
    }
    image->unk4   = getMainBgIndex();
    image->unkA   = tiles + 1;
    image->font   = font;
    image->width  = width;
    image->height = 2;
    image->unk1C  = allocVramTransferData(image->width * 0x40);
    image->unk20  = allocVramTransferData(image->width * 0x4);
    image->flags  = flags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowImage(x, y, image);
    if (font != 0) {
        clearTextFlag80();
    }
    if (window.width == 0 || window.height == 0) {
        return;
    }
    freeWindowImage(&window);
    CLEAR(&window, sizeof(window));
}

/* Draws a text in a two-tile-high sub screen canvas, with the given width,
 * tiles and flags. */
void drawSubBgTextWidth(s32 x, s32 y, void *text, s32 font, u16 tiles, u32 flags, s16 width) {
    struct TextWindow window;
    struct TextWindow *image = &window;

    if (font != 0) {
        setTextFlag80();
    }
    image->unk4   = getSubBgIndex();
    image->unkA   = tiles + 1;
    image->font   = font;
    image->width  = width;
    image->height = 2;
    image->unk1C  = allocVramTransferData(image->width * 0x40);
    image->unk20  = allocVramTransferData(image->width * 0x4);
    image->flags  = flags | 1;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowImage(x, y, image);
    if (font != 0) {
        clearTextFlag80();
    }
    if (window.width == 0 || window.height == 0) {
        return;
    }
    freeWindowImage(&window);
    CLEAR(&window, sizeof(window));
}

/* The same for the main screen (loadMainBgGraphicsEntry). */
s32 loadMainBgGraphicsDefault(void *unk0, s32 unk1, s32 unk2, s32 unk3) {
    loadMainBgGraphicsEntry(unk0, unk1, unk2, unk3, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
}

/* Loads a background of the sub screen from the table of getBgGraphicsFiles, with
 * loadSubBgGraphicsEntry's other arguments at their defaults. */
void loadSubBgGraphicsDefault(void *unk0, s32 unk1, s32 unk2, s32 unk3) {
    loadSubBgGraphicsEntry(unk0, unk1, unk2, unk3, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
}

/* Loads the graphics of table entry index into gfx and puts them on the main
 * screen's background bg. */
void loadMainBgGraphicsEntry(struct BgGraphics *gfx, s32 index, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY,
                             s16 width, s16 height, s16 srcWidth, s16 srcHeight) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    const char **files;
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;

    files            = getBgGraphicsFiles(index);
    gfx->paletteFile = loadPaletteFile(&gfx->palette, files[0]);
    gfx->charFile    = loadCharFile(&gfx->chars, files[1]);
    gfx->screenFile  = loadScreenFile(&gfx->screen, files[2]);
    chars            = gfx->chars;
    copy.src         = chars->data;
    copy.dest        = (void *) data_0210ad50[bg]();
    copy.size        = chars->size;
    queueVramTransfer(&copy);
    palette = gfx->palette;
    loadMainPalette((u16) (paletteRow << 4), (u16) (getPaletteSize((s32) gfx->paletteFile, palette) >> 1),
                    (s32) palette->pRawData);
    screenData       = gfx->screen;
    screen.bg        = bg;
    screen.unk2      = 0;
    screen.unk4      = paletteRow;
    screen.x         = x;
    screen.y         = y;
    screen.srcX      = srcX;
    screen.srcY      = srcY;
    screen.width     = width;
    screen.height    = height;
    screen.src       = screenData->data;
    screen.srcWidth  = srcWidth;
    screen.srcHeight = srcHeight;
    copyMainBgScreenAndFlush((u8 *) &screen);
}

/* Loads the graphics of table entry index into gfx and puts them on the sub
 * screen's background bg. */
void loadSubBgGraphicsEntry(struct BgGraphics *gfx, s32 index, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY,
                            s16 width, s16 height, s16 srcWidth, s16 srcHeight) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    const char **files;
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;

    files            = getBgGraphicsFiles(index);
    gfx->paletteFile = loadPaletteFile(&gfx->palette, files[0]);
    gfx->charFile    = loadCharFile(&gfx->chars, files[1]);
    gfx->screenFile  = loadScreenFile(&gfx->screen, files[2]);
    chars            = gfx->chars;
    copy.src         = chars->data;
    copy.dest        = (void *) data_0210ad20[bg]();
    copy.size        = chars->size;
    queueVramTransfer(&copy);
    palette = gfx->palette;
    loadSubPalette((u16) (paletteRow << 4), (u16) (getPaletteSize((s32) gfx->paletteFile, palette) >> 1),
                   (s32) palette->pRawData);
    screenData       = gfx->screen;
    screen.bg        = bg;
    screen.unk2      = 0;
    screen.unk4      = paletteRow;
    screen.x         = x;
    screen.y         = y;
    screen.srcX      = srcX;
    screen.srcY      = srcY;
    screen.width     = width;
    screen.height    = height;
    screen.src       = screenData->data;
    screen.srcWidth  = srcWidth;
    screen.srcHeight = srcHeight;
    copySubBgScreenAndFlush((u8 *) &screen);
}
