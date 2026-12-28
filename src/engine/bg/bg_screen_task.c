#define ENGINE_BG_BG_SCREEN_TASK_SOURCE
#include "engine/bg/bg_screen_task.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "nitro/g2d.h"
#include "nitro/gx.h"

/* Loads the graphics of table entry index into gfx and puts them on the main
 * screen's background bg. */
void loadMainBgGraphicsEntryWithSlot(struct BgGraphics *gfx, s32 index, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX,
                                     s16 srcY, s16 width, s16 height, s16 srcWidth, s16 srcHeight, s16 charSlot) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    const char **files;
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    files            = getBgGraphicsFiles(index);
    gfx->paletteFile = loadPaletteFile(&gfx->palette, files[0]);
    gfx->charFile    = loadCharFile(&gfx->chars, files[1]);
    gfx->screenFile  = loadScreenFile(&gfx->screen, files[2]);
    chars            = gfx->chars;
    copy.src         = chars->data;
    copy.dest        = (void *) (data_0210ad30[bg]() + charSlot * 0x20);
    copy.size        = chars->size;
    queueVramTransfer(&copy);
    palette = gfx->palette;
    size    = getPaletteSize((s32) gfx->paletteFile, palette);
    loadMainPalette((u16) (paletteRow << 4), (u16) (size >> 1), (s32) palette->pRawData);
    screenData       = gfx->screen;
    screen.bg        = bg;
    screen.unk2      = charSlot;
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

/* Puts gfx's graphics on the main screen's background bg. */
void putMainBgGraphics(struct BgGraphics *gfx, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height,
                       s16 srcWidth, s16 srcHeight) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    u16 count;

    if (gfx == NULL) {
        return;
    }
    chars = gfx->chars;
    if (chars != NULL) {
        copy.src  = chars->data;
        copy.dest = (void *) data_0210ad40[bg]();
        copy.size = chars->size;
        queueVramTransfer(&copy);
    }
    palette = gfx->palette;
    if (palette != NULL) {
        count = getPaletteSize((s32) gfx->paletteFile, palette) >> 1;
        loadMainPalette((u16) (paletteRow << 4), count, (s32) palette->pRawData);
    }
    screenData = gfx->screen;
    if (screenData == NULL) {
        return;
    }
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

/* Puts gfx's graphics on the sub screen's background bg. */
void putSubBgGraphics(struct BgGraphics *gfx, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height,
                      s16 srcWidth, s16 srcHeight) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    u16 count;

    if (gfx == NULL) {
        return;
    }
    chars = gfx->chars;
    if (chars != NULL) {
        copy.src  = chars->data;
        copy.dest = (void *) data_0210ad10[bg]();
        copy.size = chars->size;
        queueVramTransfer(&copy);
    }
    palette = gfx->palette;
    if (palette != NULL) {
        count = getPaletteSize((s32) gfx->paletteFile, palette) >> 1;
        loadSubPalette((u16) (paletteRow << 4), count, (s32) palette->pRawData);
    }
    screenData = gfx->screen;
    if (screenData == NULL) {
        return;
    }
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

/* Puts gfx's graphics on the main screen's background bg, with charSlot the
 * slot of its characters. */
void putMainBgGraphicsWithSlot(struct BgGraphics *gfx, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY, s16 width,
                               s16 height, s16 srcWidth, s16 srcHeight, s16 charSlot) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    u16 count;

    if (gfx == NULL) {
        return;
    }
    chars = gfx->chars;
    if (chars != NULL) {
        copy.src  = chars->data;
        copy.dest = (void *) (data_0210ad00[bg]() + charSlot * 0x20);
        copy.size = chars->size;
        queueVramTransfer(&copy);
    }
    palette = gfx->palette;
    if (palette != NULL) {
        count = getPaletteSize((s32) gfx->paletteFile, palette) >> 1;
        loadMainPalette((u16) (paletteRow << 4), count, (s32) palette->pRawData);
    }
    screenData = gfx->screen;
    if (screenData == NULL) {
        return;
    }
    screen.bg        = bg;
    screen.unk2      = charSlot;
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

/* Frees a background's palette, character and screen files. A void pointer
 * for the callers that pass a u8 *. */
void freeBgGraphics(void *graphics) {
    struct BgGraphics *bg = graphics;
    void *file;

    file = bg->paletteFile;
    if (file != NULL) {
        heapFree(file);
        bg->paletteFile = NULL;
    }
    file = bg->charFile;
    if (file != NULL) {
        heapFree(file);
        bg->charFile = NULL;
    }
    file = bg->screenFile;
    if (file == NULL) {
        return;
    }
    heapFree(file);
    bg->screenFile = NULL;
}

/* Sets up both screens' displays and backgrounds' controls for the
 * backgrounds a scene uses. */
void setupBgScreenDisplay(void) {
    initMainVramStacks(1, 0, 1, 1, 1);
    initSubVramStacks(1, 0, 1, 1, 1);
    REG_POWCNT1 |= 0x8000;
    GX_SetBankForBG(1);
    GX_SetBankForSubBG(4);
    GX_SetBankForOBJ(2);
    GX_SetBankForSubOBJ(8);
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);
    REG_DISPCNT    = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xFFCFFFEF) | 0x00200010;
    setMainLayersShown(0x1F);
    setSubLayersShown(0x1F);
    setMainBgPriorities(0, 1, 2, 3);
    setSubBgPriorities(0, 1, 2, 3);
    REG_DISPCNT &= ~0x38000000;
    REG_DISPCNT &= ~0x07000000;
    GX_SetBankForBGExtPltt(0x10);
    GX_SetBankForOBJExtPltt(0x20);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4004;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x4208;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4410;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4614;
    REG_BG0CNT    = (REG_BG0CNT & 0x43) | 0x4004;
    REG_BG1CNT    = (REG_BG1CNT & 0x43) | 0x4208;
    REG_BG2CNT    = (REG_BG2CNT & 0x43) | 0x4410;
    REG_BG3CNT    = (REG_BG3CNT & 0x43) | 0x4614;
}

/* Starts the task of tickBgScreen's screen, after setting up the display
 * (setupBgScreenDisplay), with the graphics of its two backgrounds. */
void startBgScreenTask(void *arg) {
    struct BgScreenTask *task;

    setupBgScreenDisplay();
    task              = createTask(tickBgScreen, 0x11B);
    BG_SCREEN_TASK_ID = getTaskId(task);
    BG_SCREEN_TASK    = task;
    task->task.onEnd  = freeBgScreenTask;
    task->arg         = arg;
    task->state       = 0;
    task->graphics    = heapAlloc(2 * sizeof(struct BgGraphics), 4);
    memset(task->graphics, 0, 2 * sizeof(struct BgGraphics));
}

/* The end of startBgScreenTask's task: frees its graphics' block. */
void freeBgScreenTask(void) {
    struct BgScreenTask *task = (struct BgScreenTask *) getCurrentTask();

    heapFree(task->graphics);
    BG_SCREEN_TASK_ID = -1;
    BG_SCREEN_TASK    = NULL;
}
