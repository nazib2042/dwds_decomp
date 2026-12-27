#include "menus/digimon/status_screen.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/window/window.h"
#include "menus/digimon/data.h"
#include "menus/digimon/status_screen_open.h"
#include "menus/digimon/status_screen_pages.h"
#include "menus/digimon/status_screen_techniques.h"
#include "menus/widgets/digimon_detail.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"

/* Runs the status screen's task: its state machine. It opens and closes the
 * screen's windows and each page's displays as the back button moves between
 * them, closes the screen when the last back button is used, and redraws the
 * Digimon's battle model each frame. */
void tickStatusScreen(void) {
    struct StatusScreen *screen;

    screen = (struct StatusScreen *) getCurrentTask();
    switch (screen->state) {
        case 0:
            screen->windows[1] = createMenuWindow(2, 1, -0x11, 7);
            screen->windows[2] = createMenuWindow(0, 0, -0x11, 2);
            screen->windows[3] = createMenuWindow(0xB, 0, 0x20, 0xE);
            func_ov006_0228cc70();
            func_ov006_0228cb14(screen);
            func_ov006_0228ca34(screen);
            func_ov006_0228c378(screen);
            createMainSpriteAt(0x222, 0xA4, 0xB0, 0xF, 0, screen->unk28);
            screen->state++;
            break;
        case 1: {
            struct WindowSlideParams params;

            if (isMainFading() != 0) {
                break;
            }
            params.window = screen->windows[1];
            params.x      = 1;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = screen->windows[2];
            params.x      = 1;
            params.y      = 2;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = screen->windows[3];
            params.x      = 0x11;
            params.y      = 0xE;
            params.speed  = 1;
            startWindowSlide(&params);
            screen->state++;
            break;
        }
        case 2: {
            s32 window1Done;
            s32 window2Done;
            s32 window3Done;

            window1Done = isWindowSlideDone(screen->windows[1]);
            window2Done = isWindowSlideDone(screen->windows[2]);
            window3Done = isWindowSlideDone(screen->windows[3]);
            if (window1Done != 0 && window2Done != 0 && window3Done != 0) {
                screen->state++;
            }
            break;
        }
        case 3:
            func_0205b76c(0xB, &screen->work->text[0], 2, 0, 2, 1);
            screen->state = 0xA;
            createBackButton((s16 *) &screen->state, 0x2332, 0x10, 0xA8, 0x30, 0x10, 2);
            break;
        /* match depends on the empty cases 0xA, 0x1E and 0x32: they make the
         * switch's jump table and dispatch tree lay out like the ROM's. */
        case 0xA:
            break;
        case 0x3F2: {
            struct WindowCloseParams params;

            params.window = screen->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[3];
            params.flags  = 2;
            startWindowClose(&params);
            func_0205b5b4(2, 0);
            func_ov006_0228caf4();
            func_ov006_0228ca14();
            func_ov006_0228c358(screen);
            closeBackButton();
            screen->state++;
            break;
        }
        case 0x3F3: {
            s32 window1Closed;
            s32 window2Closed;
            s32 window3Closed;
            s32 buttonsClosed;

            window1Closed = isWindowCloseDone(screen->windows[1]);
            window2Closed = isWindowCloseDone(screen->windows[2]);
            window3Closed = isWindowCloseDone(screen->windows[3]);
            buttonsClosed = func_ov006_0228c2ec(screen);
            if (window1Closed != 0 && window2Closed != 0 && window3Closed != 0 && buttonsClosed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x3F4:
            if (screen->windows[1] != 0xFF) {
                closeWindow(screen->windows[1]);
                screen->windows[1] = 0xFF;
            }
            if (screen->windows[2] != 0xFF) {
                closeWindow(screen->windows[2]);
                screen->windows[2] = 0xFF;
            }
            if (screen->windows[3] != 0xFF) {
                closeWindow(screen->windows[3]);
                screen->windows[3] = 0xFF;
            }
            screen->state = 0x14;
            break;
        case 0x7DA: {
            struct WindowCloseParams params;

            params.window = screen->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[3];
            params.flags  = 2;
            startWindowClose(&params);
            func_0205b5b4(2, 0);
            func_ov006_0228caf4();
            func_ov006_0228ca14();
            func_ov006_0228c358(screen);
            closeBackButton();
            screen->state++;
            break;
        }
        case 0x7DB: {
            s32 window1Closed;
            s32 window2Closed;
            s32 window3Closed;
            s32 buttonsClosed;

            window1Closed = isWindowCloseDone(screen->windows[1]);
            window2Closed = isWindowCloseDone(screen->windows[2]);
            window3Closed = isWindowCloseDone(screen->windows[3]);
            buttonsClosed = func_ov006_0228c2ec(screen);
            if (window1Closed != 0 && window2Closed != 0 && window3Closed != 0 && buttonsClosed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x7DC:
            if (screen->windows[1] != 0xFF) {
                closeWindow(screen->windows[1]);
                screen->windows[1] = 0xFF;
            }
            if (screen->windows[2] != 0xFF) {
                closeWindow(screen->windows[2]);
                screen->windows[2] = 0xFF;
            }
            if (screen->windows[3] != 0xFF) {
                closeWindow(screen->windows[3]);
                screen->windows[3] = 0xFF;
            }
            screen->state = 0x28;
            break;
        case 0x14:
            screen->windows[7] = createMenuWindow(1, 1, 0x20, 7);
            screen->windows[8] = createMenuWindow(4, 0, -0x20, 3);
            screen->windows[2] = createMenuWindow(0, 1, -0x11, 7);
            func_0205b76c(0xC, &screen->work->text[0], 2, 0, 2, 1);
            func_ov006_0228c780(screen);
            createMainSpriteAt(0x224, 0xA4, 0xB0, 0xF, 0, screen->unk28);
            setSubBattleChrFlags(0, 0x10);
            screen->state++;
            break;
        case 0x15: {
            struct WindowSlideParams params;

            params.window = screen->windows[7];
            params.x      = 0x10;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = screen->windows[8];
            params.x      = 2;
            params.y      = 3;
            params.speed  = 2;
            startWindowSlide(&params);
            params.window = screen->windows[2];
            params.x      = 1;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            screen->state++;
            break;
        }
        case 0x16: {
            s32 window7Done;
            s32 window8Done;
            s32 window2Done;

            window7Done = isWindowSlideDone(screen->windows[7]);
            window8Done = isWindowSlideDone(screen->windows[8]);
            window2Done = isWindowSlideDone(screen->windows[2]);
            if (window7Done != 0 && window8Done != 0 && window2Done != 0) {
                screen->state++;
            }
            break;
        }
        case 0x17:
            openStatusTechniqueButtons(screen);
            createBackButton((s16 *) &screen->state, 0x406, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0x1E;
            break;
        case 0x1E:
            break;
        case 0x406: {
            struct WindowCloseParams params;

            playSound(3);
            closeStatusTechniqueButtons(screen);
            params.window = screen->windows[7];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[8];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            func_ov006_0228c740();
            screen->state++;
            break;
        }
        case 0x407: {
            s32 window7Closed;
            s32 window8Closed;
            s32 window2Closed;

            window7Closed = isWindowCloseDone(screen->windows[7]);
            window8Closed = isWindowCloseDone(screen->windows[8]);
            window2Closed = isWindowCloseDone(screen->windows[2]);
            if (window7Closed != 0 && window8Closed != 0 && window2Closed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x408:
            if (screen->windows[7] != 0xFF) {
                closeWindow(screen->windows[7]);
                screen->windows[7] = 0xFF;
            }
            if (screen->windows[8] != 0xFF) {
                closeWindow(screen->windows[8]);
                screen->windows[8] = 0xFF;
            }
            if (screen->windows[2] != 0xFF) {
                closeWindow(screen->windows[2]);
                screen->windows[2] = 0xFF;
            }
            clearSubBattleChrFlags(0, 0x10);
            screen->state = 0;
            break;
        case 0x28:
            screen->windows[4] = createMenuWindow(0, 1, -0x11, 7);
            screen->windows[5] = createMenuWindow(3, 0, -0x11, 2);
            screen->windows[6] = createMenuWindow(8, 0, 0x20, 4);
            func_0205b76c(0xD, &screen->work->text[0], 2, 0, 2, 1);
            func_ov006_0228c660(screen);
            func_ov006_0228c960(screen);
            createMainSpriteAt(0x223, 0xA4, 0xB0, 0xF, 0, screen->unk28);
            screen->state++;
            break;
        case 0x29: {
            struct WindowSlideParams params;

            params.window = screen->windows[4];
            params.x      = 1;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = screen->windows[5];
            params.x      = 1;
            params.y      = 2;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = screen->windows[6];
            params.x      = 0x10;
            params.y      = 4;
            params.speed  = 1;
            startWindowSlide(&params);
            screen->state++;
            break;
        }
        case 0x2A: {
            s32 window4Done;
            s32 window5Done;
            s32 window6Done;

            window4Done = isWindowSlideDone(screen->windows[4]);
            window5Done = isWindowSlideDone(screen->windows[5]);
            window6Done = isWindowSlideDone(screen->windows[6]);
            if (window4Done != 0 && window5Done != 0 && window6Done != 0) {
                screen->state++;
            }
            break;
        }
        case 0x2B:
            createBackButton((s16 *) &screen->state, 0x41A, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0x32;
            break;
        case 0x32:
            break;
        case 0x41A: {
            struct WindowCloseParams params;

            playSound(3);
            params.window = screen->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[5];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[6];
            params.flags  = 2;
            startWindowClose(&params);
            func_ov006_0228c940();
            func_ov006_0228c630();
            screen->state++;
            break;
        }
        case 0x41B: {
            s32 window4Closed;
            s32 window5Closed;
            s32 window6Closed;

            window4Closed = isWindowCloseDone(screen->windows[4]);
            window5Closed = isWindowCloseDone(screen->windows[5]);
            window6Closed = isWindowCloseDone(screen->windows[6]);
            if (window4Closed != 0 && window5Closed != 0 && window6Closed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x41C:
            if (screen->windows[4] != 0xFF) {
                closeWindow(screen->windows[4]);
                screen->windows[4] = 0xFF;
            }
            if (screen->windows[5] != 0xFF) {
                closeWindow(screen->windows[5]);
                screen->windows[5] = 0xFF;
            }
            if (screen->windows[6] != 0xFF) {
                closeWindow(screen->windows[6]);
                screen->windows[6] = 0xFF;
            }
            screen->state = 0;
            break;
        case 0x2332:
            playSound(3);
            screen->state = 0x384;
            break;
        case 0x384:
            if (isMainFading() == 0) {
                func_ov006_0228e290(screen);
                screen->state++;
            }
            break;
        case 0x385:
            endTask(screen);
            break;
        default:
            break;
    }
    func_ov006_0228cbc0(screen);
}

/* Loads the graphics of the status screen's three backgrounds: entries 0xF,
 * 0xF and 4 of data_0213537c (/dat/bg/m_bg02 twice and md_flame00). */
void loadStatusScreenBgs(void) {
    const char **files;

    files                           = func_0204871c(0xF);
    data_ov006_0229f4cc.paletteFile = loadPaletteFile(&data_ov006_0229f4cc.palette, files[0]);
    data_ov006_0229f4cc.charFile    = loadCharFile(&data_ov006_0229f4cc.chars, files[1]);
    data_ov006_0229f4cc.screenFile  = loadScreenFile(&data_ov006_0229f4cc.screen, files[2]);

    files                           = func_0204871c(0xF);
    data_ov006_0229f4fc.paletteFile = loadPaletteFile(&data_ov006_0229f4fc.palette, files[0]);
    data_ov006_0229f4fc.charFile    = loadCharFile(&data_ov006_0229f4fc.chars, files[1]);
    data_ov006_0229f4fc.screenFile  = loadScreenFile(&data_ov006_0229f4fc.screen, files[2]);

    files                           = func_0204871c(4);
    data_ov006_0229f4e4.paletteFile = loadPaletteFile(&data_ov006_0229f4e4.palette, files[0]);
    data_ov006_0229f4e4.charFile    = loadCharFile(&data_ov006_0229f4e4.chars, files[1]);
    data_ov006_0229f4e4.screenFile  = loadScreenFile(&data_ov006_0229f4e4.screen, files[2]);
}

/* Stops the screen's palette effects and frees the backgrounds' graphics. */
void freeStatusScreenBgs(struct StatusScreen *screen) {
    stopSubPaletteEffectsButFades(screen->subPaletteEffect);
    stopMainPaletteEffectsButFades(screen->mainPaletteEffect);
    if (data_ov006_0229f4cc.paletteFile != NULL) {
        heapFree(data_ov006_0229f4cc.paletteFile);
        data_ov006_0229f4cc.paletteFile = NULL;
    }
    if (data_ov006_0229f4cc.charFile != NULL) {
        heapFree(data_ov006_0229f4cc.charFile);
        data_ov006_0229f4cc.charFile = NULL;
    }
    if (data_ov006_0229f4cc.screenFile != NULL) {
        heapFree(data_ov006_0229f4cc.screenFile);
        data_ov006_0229f4cc.screenFile = NULL;
    }
    if (data_ov006_0229f4fc.paletteFile != NULL) {
        heapFree(data_ov006_0229f4fc.paletteFile);
        data_ov006_0229f4fc.paletteFile = NULL;
    }
    if (data_ov006_0229f4fc.charFile != NULL) {
        heapFree(data_ov006_0229f4fc.charFile);
        data_ov006_0229f4fc.charFile = NULL;
    }
    if (data_ov006_0229f4fc.screenFile != NULL) {
        heapFree(data_ov006_0229f4fc.screenFile);
        data_ov006_0229f4fc.screenFile = NULL;
    }
    if (data_ov006_0229f4e4.paletteFile != NULL) {
        heapFree(data_ov006_0229f4e4.paletteFile);
        data_ov006_0229f4e4.paletteFile = NULL;
    }
    if (data_ov006_0229f4e4.charFile != NULL) {
        heapFree(data_ov006_0229f4e4.charFile);
        data_ov006_0229f4e4.charFile = NULL;
    }
    if (data_ov006_0229f4e4.screenFile != NULL) {
        heapFree(data_ov006_0229f4e4.screenFile);
        data_ov006_0229f4e4.screenFile = NULL;
    }
}

/* Copies the status screen's three backgrounds' characters and screens to
 * VRAM, loads their palettes, starts the palette effects and resets the BG
 * offsets. */
void func_ov006_0228ce30(struct StatusScreen *screen) {
    struct VramCopy copy         = {0};
    struct ScreenCopy screenCopy = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    chars     = data_ov006_0229f4cc.chars;
    copy.src  = chars->data;
    copy.dest = (void *) func_020db54c();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_ov006_0229f4cc.palette;
    size    = getPaletteSize((s32) data_ov006_0229f4cc.paletteFile, palette);
    loadSubPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    screen->subPaletteEffect = func_02083e78(2, 0xE, 6, 1, 10000);
    screenData               = data_ov006_0229f4cc.screen;
    screenCopy.bg            = 0;
    screenCopy.unk2          = 0;
    screenCopy.unk4          = 0;
    screenCopy.x             = 0;
    screenCopy.y             = 0;
    screenCopy.srcX          = 0;
    screenCopy.srcY          = 0;
    screenCopy.width         = 0x20;
    screenCopy.height        = 0x20;
    screenCopy.src           = screenData->data;
    screenCopy.srcWidth      = 0x20;
    screenCopy.srcHeight     = 0x20;
    copySubBgScreenAndFlush((u8 *) &screenCopy);

    chars     = data_ov006_0229f4fc.chars;
    copy.src  = chars->data;
    copy.dest = (void *) func_020db56c();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_ov006_0229f4fc.palette;
    size    = getPaletteSize((s32) data_ov006_0229f4fc.paletteFile, palette);
    loadMainPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    screen->mainPaletteEffect = func_02083ea8(2, 0xE, 6, 1, 10000);
    screenData                = data_ov006_0229f4fc.screen;
    screenCopy.bg             = 0;
    screenCopy.unk2           = 0;
    screenCopy.unk4           = 0;
    screenCopy.x              = 0;
    screenCopy.y              = 0;
    screenCopy.srcX           = 0;
    screenCopy.srcY           = 0;
    screenCopy.width          = 0x20;
    screenCopy.height         = 0x20;
    screenCopy.src            = screenData->data;
    screenCopy.srcWidth       = 0x20;
    screenCopy.srcHeight      = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screenCopy);

    chars     = data_ov006_0229f4e4.chars;
    copy.src  = chars->data;
    copy.dest = (void *) (func_020db4a0() + 0x7000);
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_ov006_0229f4e4.palette;
    size    = getPaletteSize((s32) data_ov006_0229f4e4.paletteFile, palette);
    loadMainPalette(0x50, (u16) (size >> 1), (s32) palette->pRawData);
    screenData           = data_ov006_0229f4e4.screen;
    screenCopy.bg        = 2;
    screenCopy.unk2      = 0x380;
    screenCopy.unk4      = 5;
    screenCopy.x         = 0;
    screenCopy.y         = 0;
    screenCopy.srcX      = 0;
    screenCopy.srcY      = 0;
    screenCopy.width     = 0x20;
    screenCopy.height    = 0x20;
    screenCopy.src       = screenData->data;
    screenCopy.srcWidth  = 0x20;
    screenCopy.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screenCopy);

    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Clears both screens' backgrounds and sprites and switches their blending
 * off, as main's clearScreens does. */
void func_ov006_0228cd80(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    func_020da564();
    func_020da550();
    func_020da52c();
    func_020da508();
    G2_BlendNone();
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    func_020da4b8();
    func_020da4a4();
    func_020da47c();
    func_020da454();
    G2S_BlendNone();
}

/* Loads the fonts the status screen writes with (data_02127184's): font_dg,
 * font00, font_s and font_s2 on each screen. */
void loadStatusScreenFonts(void) {
    func_020a9c40(1, 3, 0xF);
    func_020a9c40(2, 5, 0xF);
    func_020a9c40(4, 7, 0xF);
    func_020a9c40(5, 9, 0xF);
    func_020a9ae0(1, 2, 0xF);
    func_020a9ae0(2, 4, 0xF);
    func_020a9ae0(4, 6, 0xF);
    func_020a9ae0(5, 8, 0xF);
}

/* Unloads the fonts of loadStatusScreenFonts. */
void unloadStatusScreenFonts(void) {
    func_020a98a8(1);
    func_020a98a8(2);
    func_020a98a8(4);
    func_020a98a8(5);
    func_020a9844(1);
    func_020a9844(2);
    func_020a9844(4);
    func_020a9844(5);
}

/* Has func_ov006_0228cbc0 draw again, if the status screen is up. */
void func_ov006_0228cc70(void) {
    struct StatusScreen *screen = findTask(STATUS_SCREEN_TASK_ID);

    if (screen != NULL) {
        screen->flags |= 1;
    }
}

/* Draws the status screen's Digimon battle character on the sub screen
 * again, and sets its BG priority. */
void func_ov006_0228cbc0(struct StatusScreen *screen) {
    struct SpriteOffset *offset;
    s32 chr;

    if (screen->flags & 1) {
        screen->flags &= ~1;
        chr    = func_020a31d8(screen->species);
        offset = getSpriteOffset(chr);
        startSubBattleChrPlaceTask(chr, offset->x + 0xC0, offset->y + offset->y / 2 + 0xA6, 0, 0, 0, 0, 0, 5,
                                   screen->task.priority, 1);
    }
    setSubBattleChrPriority(0, 3);
}

/* Shows the Digimon's drawDigimonDetail display in the first window. */
void func_ov006_0228cb14(struct StatusScreen *screen) {
    struct Params02059d8c params;

    func_020a29c4(screen->species, &screen->work->digimon);
    screen->work->digimon.expCurve = 0xFF;
    screen->work->digimon.unk1D    = 0xFF;
    params.digimon                 = &screen->work->digimon;
    params.window                  = screen->windows[1];
    params.x                       = 1;
    params.y                       = 1;
    params.unkC                    = 0;
    params.unkE                    = 1;
    params.unk10                   = 2;
    params.unk12                   = 0xE;
    params.unk14[0]                = 0;
    params.unk14[1]                = 0;
    params.unk14[2]                = 0;
    params.unk14[3]                = 0;
    params.unk14[4]                = 0;
    params.unk1E                   = 2;
    params.unk20                   = 2;
    params.unk22                   = 0x50;
    params.unk24                   = 2;
    params.unk26                   = 9;
    drawDigimonDetail(0, &params);
}

/* Closes the Digimon's details that func_ov006_0228cb14 draws. */
void func_ov006_0228caf4(void) {
    freeDigimonDetailSprites(0);
    func_02059c50(0);
}
