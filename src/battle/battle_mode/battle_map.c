#include "battle/battle_mode/battle_map.h"
#include "battle/battle_mode/battle_end_flow.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/map_scroll.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_load.h"
#include "engine/data.h"
#include "engine/debug/debug_print.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/ui/dial.h"
#include "field/map/map_task_end.h"
#include "nitro/g2d.h"

/* Sets the map's scroll back to the start and starts its task, closes the
 * debug print and sets both screens' background offsets to 0. */
void startBattleMapScroll(void) {
    resetMapScroll();
    startMapScrollTask();
    closeDebugPrint();
    setupDisplayModeScreens(0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
}

/* Loads the battle map's files and layers and sets the scroll's start. */
void loadBattleMap(s32 map, s16 x, s16 y) {
    loadBattleMapData(map);
    BATTLE_MAP_SCROLL.x[0].part.whole = x;
    BATTLE_MAP_SCROLL.y[0].part.whole = y;
    BATTLE_MAP_SCROLL.y[1].part.whole = y;
    uploadBattleMapGraphics();
}

/* Starts the battle map's scroll task, which frees the map when it ends. */
void startMapScrollTask(void) {
    struct Task *task = createTask(tickMapScrollTask, 0x116);

    BATTLE_MAP_SCROLL.taskId              = getTaskId(task);
    task->onEnd                           = freeBattleMap;
    ((struct MapScrollTask *) task)->step = 0;
}

/* Loads a battle map's two screens' files, the layers' animation and character
 * files, and clears the map's state. */
void loadBattleMapData(s32 map) {
    /* match depends on the order of these declarations and the order the
     * map's state is cleared: both set the registers the file setup uses. */
    const struct BattleMapFiles *files;
    const struct BattleMapFiles *secondFiles;
    char path[24];
    s32 i;
    const struct BattleMapLayerFile *layerFiles;
    const struct BattleMapLayerFile *secondLayerFiles;

    findTask(BATTLE_MAP_SCROLL.taskId);
    files                       = data_ov002_022587b0[map];
    secondFiles                 = data_ov002_022588c4[map];
    layerFiles                  = data_ov002_02258588[map];
    secondLayerFiles            = data_ov002_0225869c[map];
    data_ov002_0225a780.palette = NULL;
    data_ov002_0225a778         = NULL;
    data_ov002_0225a798.palette = NULL;
    data_ov002_0225a780.chars   = NULL;
    data_ov002_0225a764         = NULL;
    data_ov002_0225a780.screen  = NULL;
    data_ov002_0225a774         = NULL;
    data_ov002_0225a76c         = NULL;
    data_ov002_0225a77c         = NULL;
    data_ov002_0225a768         = NULL;
    data_ov002_0225a760         = 0;
    data_ov002_0225a798.chars   = NULL;
    data_ov002_0225a798.screen  = NULL;
    if (files != NULL) {
        if (files->palette != NULL) {
            joinPath(path, data_ov002_02256f80, files->palette);
            loadCompressedGfxAtEnd(&data_ov002_0225a780, path);
            NNS_G2dGetUnpackedPaletteData(data_ov002_0225a780.paletteFile, &data_ov002_0225a780.palette);
            getPaletteSize((s32) data_ov002_0225a780.paletteFile, data_ov002_0225a780.palette);
            data_ov002_0225a778 = data_ov002_0225a780.palette;
        }
        if (files->chars != NULL) {
            joinPath(path, data_ov002_02256f8c, files->chars);
            loadCompressedGfxAtEnd(&data_ov002_0225a780.charFile, path);
            NNS_G2dGetUnpackedBGCharacterData(data_ov002_0225a780.charFile, &data_ov002_0225a780.chars);
            data_ov002_0225a764 = data_ov002_0225a780.chars;
        }
        if (files->screen != NULL) {
            joinPath(path, data_ov002_02256f98, files->screen);
            loadCompressedGfxAtFront(&data_ov002_0225a780.screenFile, path);
            NNS_G2dGetUnpackedScreenData(data_ov002_0225a780.screenFile, &data_ov002_0225a780.screen);
            data_ov002_0225a774         = data_ov002_0225a780.screen;
            data_ov002_0225a774->width  = (u16) ((u32) data_ov002_0225a774->width >> 3);
            data_ov002_0225a774->height = (u16) ((u32) data_ov002_0225a774->height >> 3);
        }
    }
    if (layerFiles != NULL) {
        for (i = 0; i < 8; i++) {
            data_021ab8e8[i].anim      = NULL;
            data_021ab8e8[i].charsFile = NULL;
            data_021ab8e8[i].chars     = NULL;
            data_021ab8e8[i].time      = 0;
            data_021ab8e8[i].frame     = 0xFFFF;
            if (layerFiles[i].anim != NULL) {
                joinPath(path, data_ov002_02256fa4, layerFiles[i].anim);
                loadCompressedGfxAtFront(&data_021ab8e8[i].anim, path);
            }
            if (layerFiles[i].chars != NULL) {
                joinPath(path, data_ov002_02256fb0, layerFiles[i].chars);
                loadCompressedGfxAtFront(&data_021ab8e8[i].charsFile, path);
                NNS_G2dGetUnpackedBGCharacterData(data_021ab8e8[i].charsFile, &data_021ab8e8[i].chars);
            }
        }
    }
    if (secondFiles != NULL) {
        if (secondFiles->palette != NULL) {
            joinPath(path, data_ov002_02256fbc, secondFiles->palette);
            loadCompressedGfxAtEnd(&data_ov002_0225a798, path);
            NNS_G2dGetUnpackedPaletteData(data_ov002_0225a798.paletteFile, &data_ov002_0225a798.palette);
            data_ov002_0225a76c = data_ov002_0225a798.palette;
        }
        if (secondFiles->chars != NULL) {
            joinPath(path, data_ov002_02256fc8, secondFiles->chars);
            loadCompressedGfxAtEnd(&data_ov002_0225a798.charFile, path);
            NNS_G2dGetUnpackedBGCharacterData(data_ov002_0225a798.charFile, &data_ov002_0225a798.chars);
            data_ov002_0225a77c = data_ov002_0225a798.chars;
        }
        if (secondFiles->screen != NULL) {
            joinPath(path, data_ov002_02256fd4, secondFiles->screen);
            loadCompressedGfxAtFront(&data_ov002_0225a798.screenFile, path);
            NNS_G2dGetUnpackedScreenData(data_ov002_0225a798.screenFile, &data_ov002_0225a798.screen);
            data_ov002_0225a768         = data_ov002_0225a798.screen;
            data_ov002_0225a768->width  = (u16) ((u32) data_ov002_0225a768->width >> 3);
            data_ov002_0225a768->height = (u16) ((u32) data_ov002_0225a768->height >> 3);
        }
    }
    if (secondLayerFiles != NULL) {
        for (i = 0; i < 8; i++) {
            data_021ab868[i].anim      = NULL;
            data_021ab868[i].charsFile = NULL;
            data_021ab868[i].chars     = NULL;
            data_021ab868[i].time      = 0;
            data_021ab868[i].frame     = 0xFFFF;
            if (secondLayerFiles[i].anim != NULL) {
                joinPath(path, data_ov002_02256fe0, secondLayerFiles[i].anim);
                loadCompressedGfxAtFront(&data_021ab868[i].anim, path);
            }
            if (secondLayerFiles[i].chars != NULL) {
                joinPath(path, data_ov002_02256fec, secondLayerFiles[i].chars);
                loadCompressedGfxAtFront(&data_021ab868[i].charsFile, path);
                NNS_G2dGetUnpackedBGCharacterData(data_021ab868[i].charsFile, &data_021ab868[i].chars);
            }
        }
    }
}

/* Uploads the map's palettes, characters and screens, rearranges the screens'
 * tiles and frees their files. */
void uploadBattleMapGraphics(void) {
    struct VramCopy copy = {0};
    struct ScreenData *screen;
    s32 scale;

    if (data_ov002_0225a764 != NULL) {
        copyBgScreenData(3, (struct BgGraphics *) data_ov002_0225a764, 0, data_ov002_0225a764->size);
        if (data_ov002_0225a780.charFile != NULL) {
            freeLater(data_ov002_0225a780.charFile);
            data_ov002_0225a780.charFile = NULL;
        }
    }
    if (data_ov002_0225a77c != NULL) {
        copyBgScreenData(2, (struct BgGraphics *) data_ov002_0225a77c, 0, data_ov002_0225a77c->size);
        if (data_ov002_0225a798.charFile != NULL) {
            freeLater(data_ov002_0225a798.charFile);
            data_ov002_0225a798.charFile = NULL;
        }
    }
    if (data_ov002_0225a778 != NULL) {
        loadMainPalette(0, (u32) (data_ov002_0225a778->szByte << 0xF) >> 0x10, (s32) data_ov002_0225a778->pRawData);
        loadMainPalette(0xF0, 0x10, (s32) data_ov002_02256f60);
        if (data_ov002_0225a780.paletteFile != NULL) {
            freeLater(data_ov002_0225a780.paletteFile);
            data_ov002_0225a780.paletteFile = NULL;
        }
    }
    if (data_ov002_0225a76c != NULL) {
        loadMainPalette(0, (u32) (data_ov002_0225a76c->szByte << 0xF) >> 0x10, (s32) data_ov002_0225a76c->pRawData);
        if (data_ov002_0225a798.paletteFile != NULL) {
            freeLater(data_ov002_0225a798.paletteFile);
            data_ov002_0225a798.paletteFile = NULL;
        }
    }
    if (data_ov002_0225a774 != NULL) {
        screen                      = data_ov002_0225a774;
        BATTLE_MAP_SCROLL.width[0]  = screen->width;
        BATTLE_MAP_SCROLL.height[0] = screen->height;
        rearrangeScreenData(3, screen, 0, 0, (s32) data_021afd68, 0, 0, BATTLE_MAP_SCROLL.width[0],
                            BATTLE_MAP_SCROLL.height[0]);
        screen                      = data_ov002_0225a774;
        BATTLE_MAP_SCROLL.width[0]  = screen->width;
        BATTLE_MAP_SCROLL.height[0] = 0x20;
        copyWrappedMapLayerWindow(screen->data, data_021afd68, 0, 0, BATTLE_MAP_SCROLL.width[0], BATTLE_MAP_SCROLL.height[0]);
        copy.src  = data_021afd68;
        copy.dest = (void *) G2_GetBG3ScrPtr();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov002_0225a768 != NULL) {
        void *buffer = data_021b0d68;

        screen                      = data_ov002_0225a768;
        BATTLE_MAP_SCROLL.width[1]  = screen->width;
        BATTLE_MAP_SCROLL.height[1] = screen->height;
        rearrangeScreenData(2, screen, 0, 0, (s32) data_021b0d68, 0, 0, BATTLE_MAP_SCROLL.width[1],
                            BATTLE_MAP_SCROLL.height[1]);
        screen                      = data_ov002_0225a768;
        BATTLE_MAP_SCROLL.width[1]  = screen->width;
        BATTLE_MAP_SCROLL.height[1] = 0x20;
        scale = _s32_div_f(BATTLE_MAP_SCROLL.x[0].part.whole * 1000, BATTLE_MAP_SCROLL.width[0] * 8 - 256);
        BATTLE_MAP_SCROLL.x[1].part.whole = (u32) (scale * (BATTLE_MAP_SCROLL.width[1] * 8 - 256)) / 1000;
        copyWrappedMapLayerWindow(screen->data, buffer, 0, 0, BATTLE_MAP_SCROLL.width[1], BATTLE_MAP_SCROLL.height[1]);
        copy.src  = buffer;
        copy.dest = (void *) G2_GetBG2ScrPtr();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    {
        void *buffer = data_021b2d68;

        memset(buffer, 0, 0x800);
        copy.src  = buffer;
        copy.dest = (void *) G2_GetBG0ScrPtr();
        copy.size = 0x800;
        queueVramTransfer(&copy);
    }
}

/* The overlay 2 data object sections, in mwccarm's section order. */
char data_ov002_02256fe0[] = "/dat/btmap/";
char data_ov002_02256fd4[] = "/dat/btmap/";
char data_ov002_02256fc8[] = "/dat/btmap/";
char data_ov002_02256fbc[] = "/dat/btmap/";
char data_ov002_02256fb0[] = "/dat/btmap/";
char data_ov002_02256fa4[] = "/dat/btmap/";
char data_ov002_02256f98[] = "/dat/btmap/";
char data_ov002_02256f8c[] = "/dat/btmap/";
char data_ov002_02256f80[] = "/dat/btmap/";
char data_ov002_02256fec[] = "/dat/btmap/";
