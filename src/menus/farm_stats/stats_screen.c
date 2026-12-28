#include "menus/farm_stats/stats_screen.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/progress.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/window/window.h"
#include "menus/digimon/digivolve_screen.h"
#include "menus/experience/experience_screen.h"
#include "menus/farm_stats/ability_pages.h"
#include "menus/farm_stats/sections.h"
#include "menus/farm_stats/stats_open.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/mmap.h"

/* Runs the View Stats screen's task: its state machine. It opens and closes
 * the screen's windows and each section's displays as the back button moves
 * between them, fades out for the experiences and digivolution screens, and
 * redraws the Digimon's battle model each frame. */
void func_020cbde8(void) {
    struct StatsScreen *screen;

    screen = (struct StatsScreen *) getCurrentTask();
    switch (screen->state) {
        case 0:
            screen->windows[1] = createMenuWindow(2, 1, -0x11, 7);
            screen->windows[2] = createMenuWindow(0, 0, -0x11, 2);
            screen->windows[3] = createMenuWindow(0xb, 0, 0x20, 0xe);
            func_020cb5ec();
            func_020cb4b4(screen);
            func_020cb3fc(screen);
            func_020cadbc(screen);
            createMainSpriteAt(0x222, 0xa4, 0xb0, 0xf, 0, screen->unk28);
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
            params.y      = 0xe;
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
            func_0205b76c(0xb, (struct TextWindow *) screen->buffer, 2, 0, 2, 1);
            screen->state = 0xa;
            createBackButton((s16 *) &screen->state, 0x2332, 0x10, 0xa8, 0x30, 0x10, 2);
            break;
        /* match depends on the empty cases 0xa, 0x1e and 0x32: they make the
         * switch's jump table and dispatch tree lay out like the ROM's. */
        case 0xa:
            break;
        case 0x3f2: {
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
            func_020cb494();
            func_020cb3dc();
            func_020cad9c(screen);
            closeBackButton();
            screen->state++;
            break;
        }
        case 0x3f3: {
            s32 window1Closed;
            s32 window2Closed;
            s32 window3Closed;
            s32 buttonsClosed;

            window1Closed = isWindowCloseDone(screen->windows[1]);
            window2Closed = isWindowCloseDone(screen->windows[2]);
            window3Closed = isWindowCloseDone(screen->windows[3]);
            buttonsClosed = func_020cad30(screen);
            if (window1Closed != 0 && window2Closed != 0 && window3Closed != 0 && buttonsClosed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x3f4:
            if (screen->windows[1] != 0xff) {
                closeWindow(screen->windows[1]);
                screen->windows[1] = 0xff;
            }
            if (screen->windows[2] != 0xff) {
                closeWindow(screen->windows[2]);
                screen->windows[2] = 0xff;
            }
            if (screen->windows[3] != 0xff) {
                closeWindow(screen->windows[3]);
                screen->windows[3] = 0xff;
            }
            screen->state = 0x14;
            break;
        case 0x7da: {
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
            func_020cb494();
            func_020cb3dc();
            func_020cad9c(screen);
            closeBackButton();
            screen->state++;
            break;
        }
        case 0x7db: {
            s32 window1Closed;
            s32 window2Closed;
            s32 window3Closed;
            s32 buttonsClosed;

            window1Closed = isWindowCloseDone(screen->windows[1]);
            window2Closed = isWindowCloseDone(screen->windows[2]);
            window3Closed = isWindowCloseDone(screen->windows[3]);
            buttonsClosed = func_020cad30(screen);
            if (window1Closed != 0 && window2Closed != 0 && window3Closed != 0 && buttonsClosed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x7dc:
            if (screen->windows[1] != 0xff) {
                closeWindow(screen->windows[1]);
                screen->windows[1] = 0xff;
            }
            if (screen->windows[2] != 0xff) {
                closeWindow(screen->windows[2]);
                screen->windows[2] = 0xff;
            }
            if (screen->windows[3] != 0xff) {
                closeWindow(screen->windows[3]);
                screen->windows[3] = 0xff;
            }
            screen->state = 0x28;
            break;
        case 0xbc2: {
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
            func_020cb494();
            func_020cb3dc();
            func_020cad9c(screen);
            closeBackButton();
            screen->state++;
            break;
        }
        case 0xbc3: {
            s32 window1Closed;
            s32 window2Closed;
            s32 window3Closed;
            s32 buttonsClosed;

            window1Closed = isWindowCloseDone(screen->windows[1]);
            window2Closed = isWindowCloseDone(screen->windows[2]);
            window3Closed = isWindowCloseDone(screen->windows[3]);
            buttonsClosed = func_020cad30(screen);
            if (window1Closed != 0 && window2Closed != 0 && window3Closed != 0 && buttonsClosed != 0) {
                screen->state++;
            }
            break;
        }
        case 0xbc4:
            if (screen->windows[1] != 0xff) {
                closeWindow(screen->windows[1]);
                screen->windows[1] = 0xff;
            }
            if (screen->windows[2] != 0xff) {
                closeWindow(screen->windows[2]);
                screen->windows[2] = 0xff;
            }
            if (screen->windows[3] != 0xff) {
                closeWindow(screen->windows[3]);
                screen->windows[3] = 0xff;
            }
            screen->state = 0x3c;
            break;
        case 0xfaa: {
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
            func_020cb494();
            func_020cb3dc();
            func_020cad9c(screen);
            closeBackButton();
            screen->state++;
            break;
        }
        case 0xfab: {
            s32 window1Closed;
            s32 window2Closed;
            s32 window3Closed;
            s32 buttonsClosed;

            window1Closed = isWindowCloseDone(screen->windows[1]);
            window2Closed = isWindowCloseDone(screen->windows[2]);
            window3Closed = isWindowCloseDone(screen->windows[3]);
            buttonsClosed = func_020cad30(screen);
            if (window1Closed != 0 && window2Closed != 0 && window3Closed != 0 && buttonsClosed != 0) {
                screen->state++;
            }
            break;
        }
        case 0xfac:
            if (screen->windows[1] != 0xff) {
                closeWindow(screen->windows[1]);
                screen->windows[1] = 0xff;
            }
            if (screen->windows[2] != 0xff) {
                closeWindow(screen->windows[2]);
                screen->windows[2] = 0xff;
            }
            if (screen->windows[3] != 0xff) {
                closeWindow(screen->windows[3]);
                screen->windows[3] = 0xff;
            }
            screen->state = 0x50;
            break;
        case 0x14:
            screen->windows[7] = createMenuWindow(1, 1, 0x20, 7);
            screen->windows[8] = createMenuWindow(4, 0, -0x20, 3);
            screen->windows[2] = createMenuWindow(0, 1, -0x11, 7);
            func_0205b76c(0xc, (struct TextWindow *) screen->buffer, 2, 0, 2, 1);
            func_020cb19c(screen);
            createMainSpriteAt(0x224, 0xa4, 0xb0, 0xf, 0, screen->unk28);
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
            func_020ca0a8(screen);
            createBackButton((s16 *) &screen->state, 0x406, 0x10, 0xa8, 0x30, 0x10, 2);
            screen->state = 0x1e;
            break;
        case 0x1e:
            break;
        case 0x406: {
            struct WindowCloseParams params;

            func_020ca070(screen);
            params.window = screen->windows[7];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[8];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            func_020cb15c();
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
            if (screen->windows[7] != 0xff) {
                closeWindow(screen->windows[7]);
                screen->windows[7] = 0xff;
            }
            if (screen->windows[8] != 0xff) {
                closeWindow(screen->windows[8]);
                screen->windows[8] = 0xff;
            }
            if (screen->windows[2] != 0xff) {
                closeWindow(screen->windows[2]);
                screen->windows[2] = 0xff;
            }
            clearSubBattleChrFlags(0, 0x10);
            screen->state = 0;
            freeTextBank();
            break;
        case 0x28:
            screen->windows[4] = createMenuWindow(0, 1, -0x11, 7);
            screen->windows[5] = createMenuWindow(3, 0, -0x11, 2);
            screen->windows[6] = createMenuWindow(8, 0, 0x20, 4);
            screen->windows[9] = createMenuWindow(0xe, 0, 0x20, 0xf);
            func_0205b76c(0xd, (struct TextWindow *) screen->buffer, 2, 0, 2, 1);
            func_020cb0a4(screen);
            func_020cb350(screen);
            createMainSpriteAt(0x223, 0xa4, 0xb0, 0xf, 0, screen->unk28);
            screen->state++;
            break;
        case 0x29: {
            struct WindowSlideParams params;
            struct SpeciesData *species;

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
            params.window = screen->windows[9];
            params.x      = 0x10;
            params.y      = 0xf;
            params.speed  = 1;
            startWindowSlide(&params);
            species = loadSpeciesData(screen->digimon->species);
            func_020c9a28(species->unk28, screen->windows[9], 1, 1, screen->unk64, 2, 0);
            screen->state++;
            break;
        }
        case 0x2a: {
            s32 window4Done;
            s32 window5Done;
            s32 window6Done;
            s32 window9Done;

            window4Done = isWindowSlideDone(screen->windows[4]);
            window5Done = isWindowSlideDone(screen->windows[5]);
            window6Done = isWindowSlideDone(screen->windows[6]);
            window9Done = isWindowSlideDone(screen->windows[9]);
            if (window4Done != 0 && window5Done != 0 && window6Done != 0 && window9Done != 0) {
                screen->state++;
            }
            break;
        }
        case 0x2b:
            openAbilityPages(screen);
            createBackButton((s16 *) &screen->state, 0x41a, 0x10, 0xa8, 0x30, 0x10, 2);
            screen->state = 0x32;
            break;
        case 0x32:
            break;
        case 0x41a: {
            struct WindowCloseParams params;

            params.window = screen->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[5];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[6];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = screen->windows[9];
            params.flags  = 2;
            startWindowClose(&params);
            func_020cb330();
            func_020cb074();
            screen->state++;
            break;
        }
        case 0x41b: {
            s32 window4Closed;
            s32 window5Closed;
            s32 window6Closed;
            s32 window9Closed;

            window4Closed = isWindowCloseDone(screen->windows[4]);
            window5Closed = isWindowCloseDone(screen->windows[5]);
            window6Closed = isWindowCloseDone(screen->windows[6]);
            window9Closed = isWindowCloseDone(screen->windows[9]);
            if (window4Closed != 0 && window5Closed != 0 && window6Closed != 0 && window9Closed != 0) {
                screen->state++;
            }
            break;
        }
        case 0x41c:
            if (screen->windows[4] != 0xff) {
                closeWindow(screen->windows[4]);
                screen->windows[4] = 0xff;
            }
            if (screen->windows[5] != 0xff) {
                closeWindow(screen->windows[5]);
                screen->windows[5] = 0xff;
            }
            if (screen->windows[6] != 0xff) {
                closeWindow(screen->windows[6]);
                screen->windows[6] = 0xff;
            }
            if (screen->windows[9] != 0xff) {
                closeWindow(screen->windows[9]);
                screen->windows[9] = 0xff;
            }
            screen->state = 0;
            freeTextBank();
            break;
        case 0x3c:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xa00, 0x7fd, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xa00, 0x7fd, 0, 0, 4);
            screen->state++;
            return;
        case 0x3d:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            func_020cd508(screen);
            screen->state++;
            return;
        case 0x3e:
            func_0209f980((s32) screen->digimon);
            screen->state++;
            return;
        case 0x3f:
            if (func_0209ed64() == 0) {
                screen->state++;
            }
            return;
        case 0x40:
            func_020cd0ec();
            return;
        case 0x50:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xa00, 0x7fd, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xa00, 0x7fd, 0, 0, 4);
            screen->state++;
            return;
        case 0x51:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            func_020cd508(screen);
            screen->state++;
            return;
        case 0x52:
            openDigivolveScreen(screen->digimon);
            screen->state++;
            return;
        case 0x53:
            if (isDigivolveScreenClosed() == 1) {
                screen->state++;
            }
            return;
        case 0x54:
            func_020cd0ec();
            return;
        case 0x2332:
            playSound(3);
            screen->state = 0x384;
            break;
        case 0x384:
            if (isMainFading() == 0) {
                func_020cd508(screen);
                screen->state++;
            }
            break;
        case 0x385:
            endTask(screen);
            break;
        default:
            break;
    }
    func_020cb538(screen);
}

/* Loads the screen's three backgrounds, entries 0xF, 0xF and 4 of
 * data_0213537c. */
void loadStatsScreenBgs(void) {
    const char **files;

    files                     = func_0204871c(0xF);
    data_021f5c8c.paletteFile = loadPaletteFile(&data_021f5c8c.palette, files[0]);
    data_021f5c8c.charFile    = loadCharFile(&data_021f5c8c.chars, files[1]);
    data_021f5c8c.screenFile  = loadScreenFile(&data_021f5c8c.screen, files[2]);
    files                     = func_0204871c(0xF);
    data_021f5cbc.paletteFile = loadPaletteFile(&data_021f5cbc.palette, files[0]);
    data_021f5cbc.charFile    = loadCharFile(&data_021f5cbc.chars, files[1]);
    data_021f5cbc.screenFile  = loadScreenFile(&data_021f5cbc.screen, files[2]);
    files                     = func_0204871c(4);
    data_021f5ca4.paletteFile = loadPaletteFile(&data_021f5ca4.palette, files[0]);
    data_021f5ca4.charFile    = loadCharFile(&data_021f5ca4.chars, files[1]);
    data_021f5ca4.screenFile  = loadScreenFile(&data_021f5ca4.screen, files[2]);
}

/* Frees what the screen holds of func_02083e78/func_02083ea8 and the files of
 * its three backgrounds. */
void freeStatsScreenBgs(struct StatsScreen *screen) {
    void *file;

    stopSubPaletteEffectsButFades(screen->unk40);
    stopMainPaletteEffectsButFades(screen->unk44);
    file = data_021f5c8c.paletteFile;
    if (file != NULL) {
        heapFree(file);
        data_021f5c8c.paletteFile = NULL;
    }
    file = data_021f5c8c.charFile;
    if (file != NULL) {
        heapFree(file);
        data_021f5c8c.charFile = NULL;
    }
    file = data_021f5c8c.screenFile;
    if (file != NULL) {
        heapFree(file);
        data_021f5c8c.screenFile = NULL;
    }
    file = data_021f5cbc.paletteFile;
    if (file != NULL) {
        heapFree(file);
        data_021f5cbc.paletteFile = NULL;
    }
    file = data_021f5cbc.charFile;
    if (file != NULL) {
        heapFree(file);
        data_021f5cbc.charFile = NULL;
    }
    file = data_021f5cbc.screenFile;
    if (file != NULL) {
        heapFree(file);
        data_021f5cbc.screenFile = NULL;
    }
    file = data_021f5ca4.paletteFile;
    if (file != NULL) {
        heapFree(file);
        data_021f5ca4.paletteFile = NULL;
    }
    file = data_021f5ca4.charFile;
    if (file != NULL) {
        heapFree(file);
        data_021f5ca4.charFile = NULL;
    }
    file = data_021f5ca4.screenFile;
    if (file == NULL) {
        return;
    }
    heapFree(file);
    data_021f5ca4.screenFile = NULL;
}

/* Copies the View Stats screen's three backgrounds' characters and screens to
 * VRAM, loads their palettes, starts the palette effects and resets the BG
 * offsets. */
void func_020cb7ac(struct StatsScreen *screen) {
    struct VramCopy copy         = {0};
    struct ScreenCopy screenCopy = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    chars     = data_021f5c8c.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2S_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_021f5c8c.palette;
    size    = getPaletteSize((s32) data_021f5c8c.paletteFile, palette);
    loadSubPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    screen->unk40        = func_02083e78(2, 0xE, 6, 1, 10000);
    screenData           = data_021f5c8c.screen;
    screenCopy.bg        = 0;
    screenCopy.unk2      = 0;
    screenCopy.unk4      = 0;
    screenCopy.x         = 0;
    screenCopy.y         = 0;
    screenCopy.srcX      = 0;
    screenCopy.srcY      = 0;
    screenCopy.width     = 0x20;
    screenCopy.height    = 0x20;
    screenCopy.src       = screenData->data;
    screenCopy.srcWidth  = 0x20;
    screenCopy.srcHeight = 0x20;
    copySubBgScreenAndFlush((u8 *) &screenCopy);

    chars     = data_021f5cbc.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_021f5cbc.palette;
    size    = getPaletteSize((s32) data_021f5cbc.paletteFile, palette);
    loadMainPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    screen->unk44        = func_02083ea8(2, 0xE, 6, 1, 10000);
    screenData           = data_021f5cbc.screen;
    screenCopy.bg        = 0;
    screenCopy.unk2      = 0;
    screenCopy.unk4      = 0;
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

    chars     = data_021f5ca4.chars;
    copy.src  = chars->data;
    copy.dest = (void *) (G2_GetBG2CharPtr() + 0x7000);
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = data_021f5ca4.palette;
    size    = getPaletteSize((s32) data_021f5ca4.paletteFile, palette);
    loadMainPalette(0x50, (u16) (size >> 1), (s32) palette->pRawData);
    screenData           = data_021f5ca4.screen;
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

/* Clears both screens' background and object VRAM and OAM, and turns their
 * blending off. */
void func_020cb6fc(void) {
    MIi_CpuClearFast(0, HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    G2_BlendNone();
    MIi_CpuClearFast(0, HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    G2S_BlendNone();
}

/* Takes entries 1, 2, 4 and 5 of func_020a9c40 and of func_020a9ae0. */
void func_020cb66c(void) {
    func_020a9c40(1, 3, 0xF);
    func_020a9c40(2, 5, 0xF);
    func_020a9c40(4, 7, 0xF);
    func_020a9c40(5, 9, 0xF);
    func_020a9ae0(1, 2, 0xF);
    func_020a9ae0(2, 4, 0xF);
    func_020a9ae0(4, 6, 0xF);
    func_020a9ae0(5, 8, 0xF);
}

/* Lets go of what func_020cb66c took (func_020a98a8, func_020a9844). */
void func_020cb61c(void) {
    func_020a98a8(1);
    func_020a98a8(2);
    func_020a98a8(4);
    func_020a98a8(5);
    func_020a9844(1);
    func_020a9844(2);
    func_020a9844(4);
    func_020a9844(5);
}

/* Has the open View Stats screen draw its Digimon's battle model again. */
void func_020cb5ec(void) {
    struct StatsScreen *screen;

    screen = findTask(STATS_SCREEN_TASK_ID);
    if (screen != NULL) {
        screen->flags |= STATS_SHOW_MODEL;
    }
}

/* Draws the View Stats screen's Digimon's battle model on the sub screen
 * again, and sets its BG priority. */
void func_020cb538(struct StatsScreen *screen) {
    struct SpriteOffset *offset;
    s32 chr;

    if (screen->flags & STATS_SHOW_MODEL) {
        screen->flags &= ~STATS_SHOW_MODEL;
        chr    = func_020a31d8(screen->digimon->species);
        offset = getSpriteOffset(chr);
        startSubBattleChrPlaceTask(chr, offset->x + 0xC0, offset->y + offset->y / 2 + 0xA6, 0, 0, 0, 0, 0, 5,
                                   screen->task.priority, 1);
    }
    setSubBattleChrPriority(0, 1);
}
