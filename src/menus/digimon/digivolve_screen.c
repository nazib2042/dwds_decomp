#include "menus/digimon/digivolve_screen.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/chr_system.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/debug/debug_print.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/digivolution.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_labels.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "items/inventory.h"
#include "menus/digimon/data.h"
#include "menus/digimon/menu_digivolve.h"
#include "menus/digimon/status_screen.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/skill_displays.h"
#include "menus/widgets/status_window.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2.h"
#include "nitro/gx.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The first 0x10 bytes of a Digimon's name; the copy of it gives the game's
 * two-byte loop. */
struct ShortName {
    u8 bytes[0x10];
};

/* What showDigivolvePanel sets a status panel up from. */
struct DigivolvePanelParams {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x08 */ struct Digimon *digimon;
    /* 0x0C */ u16 modes[5]; /* how each of the five stats compares */
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 bg;
    /* 0x1C */ s16 tile;
    /* 0x1E */ u16 textFlags;
};

/* A digivolve condition in a species' record (loadDigivolutionData). */
struct DigivolveCondition {
    /* 0x0 */ s32 type;
    /* 0x4 */ s16 value;
    /* 0x6 */ s16 unk6;
};

/* A species' digivolution record (loadDigivolutionData): the three next forms and
 * three conditions for each. */
struct DigivolutionRecord {
    /* 0x0 */ s32 nextSpecies[3];
    /* 0xC */ struct DigivolveCondition conditions[3][3];
};

/* Opens the digivolution screen for digimon. */
void openDigivolveScreen(struct Digimon *digimon) {
    struct DigivolveScreen *screen;
    s32 i;

    loadOverlay(3);
    closeDebugPrint();
    stopDebugPrint();
    resetDigivolveWindowFrames();
    setupDisplayModeScreens(7);
    startMainActorTaskWithVram(0x180);
    startSubActorTaskWithVram(0x180);
    screen                    = (struct DigivolveScreen *) createTask(tickDigivolveScreen, 0x11B);
    DIGIVOLVE_SCREEN          = screen;
    screen->task.onEnd        = onDigivolveScreenEnd;
    screen->digimon           = digimon;
    screen->state             = 0;
    screen->species           = digimon->species;
    screen->selected          = 0xFFFF;
    screen->chosen            = 0xFFFF;
    screen->subPaletteEffect  = -1;
    screen->mainPaletteEffect = -1;

    screen->work = heapAlloc(sizeof(struct DigivolveWork), 4);
    memset(screen->work, 0, sizeof(struct DigivolveWork));
    for (i = 0; i < 5; i++) {
        screen->work->historyActors[i] = 0xFFFF;
    }
    for (i = 0; i < 15; i++) {
        screen->work->nextActors[i] = 0xFFFF;
    }
    for (i = 0; i < 5; i++) {
        screen->work->nextFrom[i] = 0xFFFF;
    }
    screen->work->nameLabel      = -1;
    screen->work->nameLabelState = 0;
    screen->scroll               = heapAlloc(sizeof(struct TreeScroll), 4);
    CLEAR(screen->scroll, sizeof(struct TreeScroll));
    screen->scroll->actor = -1;
    screen->tree          = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(screen->tree, sizeof(struct ScrollList));
    screen->menu = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(screen->menu, sizeof(struct ScrollList));
    screen->treeButtons   = -1;
    screen->menuButtons   = -1;
    screen->statusWindow  = 0xFF;
    screen->previewWindow = 0xFF;
    screen->unk56         = 0xFF;
    screen->menuWindow    = 0xFF;
    screen->unk58         = 0xFF;
    loadDigivolveScreenBgs(screen);
    loadDigivolveScreenFonts();
}

/* Sets up the digivolution screen again after a screen opened over it has
 * closed. */
void restoreDigivolveScreen(void) {
    struct DigivolveScreen *screen;
    s32 i;

    resetDigivolveWindowFrames();
    closeDebugPrint();
    stopDebugPrint();
    setupDisplayModeScreens(7);
    startMainActorTaskWithVram(0x180);
    startSubActorTaskWithVram(0x180);
    screen             = DIGIVOLVE_SCREEN;
    screen->task.onEnd = onDigivolveScreenEnd;
    screen->state      = 0;
    screen->species    = screen->digimon->species;
    screen->selected   = 0xFFFF;
    screen->chosen     = 0xFFFF;
    screen->work       = heapAlloc(sizeof(struct DigivolveWork), 4);
    memset(screen->work, 0, sizeof(struct DigivolveWork));
    for (i = 0; i < 5; i++) {
        screen->work->historyActors[i] = 0xFFFF;
    }
    for (i = 0; i < 15; i++) {
        screen->work->nextActors[i] = 0xFFFF;
    }
    for (i = 0; i < 5; i++) {
        screen->work->nextFrom[i] = 0xFFFF;
    }
    screen->work->nameLabel      = -1;
    screen->work->nameLabelState = 0;
    screen->scroll               = heapAlloc(sizeof(struct TreeScroll), 4);
    CLEAR(screen->scroll, sizeof(struct TreeScroll));
    screen->scroll->actor = -1;
    screen->tree          = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(screen->tree, sizeof(struct ScrollList));
    screen->menu = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(screen->menu, sizeof(struct ScrollList));
    screen->treeButtons   = -1;
    screen->menuButtons   = -1;
    screen->statusWindow  = 0xFF;
    screen->previewWindow = 0xFF;
    screen->unk56         = 0xFF;
    screen->menuWindow    = 0xFF;
    screen->unk58         = 0xFF;
    loadDigivolveScreenBgs(screen);
    loadDigivolveScreenFonts();
}

/* Tears the digivolution screen down. Its four blocks are freed without
 * clearing the fields: the task ends with them. */
void closeDigivolveScreen(struct DigivolveScreen *screen) {
    void *block;

    closeBackButton();
    clearDigivolvePreviewText(screen);
    hideDigivolveSelectedName(screen);
    freeMainSprites();
    freeSubSprites();
    deleteMainActors();
    deleteSubActors();
    endMainActorTask();
    endSubActorTask();
    freeDigivolveScreenBgs(screen);
    unloadDigivolveScreenFonts();
    if (screen->treeButtons != -1) {
        closeButtonGroup(screen->treeButtons);
        screen->treeButtons = -1;
    }
    if (screen->menuButtons != -1) {
        closeButtonGroup(screen->menuButtons);
        screen->menuButtons = -1;
    }
    if (screen->statusWindow != 0xFF) {
        closeWindow(screen->statusWindow);
        screen->statusWindow = 0xFF;
    }
    if (screen->previewWindow != 0xFF) {
        closeWindow(screen->previewWindow);
        screen->previewWindow = 0xFF;
    }
    if (screen->unk56 != 0xFF) {
        closeWindow(screen->unk56);
        screen->unk56 = 0xFF;
    }
    if (screen->menuWindow != 0xFF) {
        closeWindow(screen->menuWindow);
        screen->menuWindow = 0xFF;
    }
    if (screen->unk58 != 0xFF) {
        closeWindow(screen->unk58);
        screen->unk58 = 0xFF;
    }
    block = screen->work;
    heapFree(block);
    block = screen->scroll;
    heapFree(block);
    block = screen->tree;
    heapFree(block);
    block = screen->menu;
    heapFree(block);
    clearDigivolveScreens();
    freeTextBank();
}

/* The lighter teardown of closeDigivolveScreen, which keeps the tree. */
void freeDigivolveScreenKeepingTree(struct DigivolveScreen *screen) {
    closeBackButton();
    freeMainSprites();
    deleteMainActors();
    freeDigivolveMainBgs(screen);
    if (screen->treeButtons != -1) {
        closeButtonGroup(screen->treeButtons);
        screen->treeButtons = -1;
    }
    if (screen->menuButtons != -1) {
        closeButtonGroup(screen->menuButtons);
        screen->menuButtons = -1;
    }
    if (screen->menuWindow != 0xFF) {
        closeWindow(screen->menuWindow);
        screen->menuWindow = 0xFF;
    }
    if (screen->unk58 != 0xFF) {
        closeWindow(screen->unk58);
        screen->unk58 = 0xFF;
    }
    clearDigivolveMainScreen();
    freeTextBank();
}

/* Whether the digivolution screen has ended. */
u8 isDigivolveScreenClosed(void) {
    return DIGIVOLVE_SCREEN == NULL;
}

/* The digivolution screen's onEnd: closeDigivolveScreen frees it instead. */
void onDigivolveScreenEnd(void) {}

/* Loads the graphics of the screen's three backgrounds, entries 3, 3 and 4 of
 * data_0213537c (/dat/bg/m_bg01 twice and md_flame00), and the m_win00 window
 * frames. */
void loadDigivolveScreenBgs(struct DigivolveScreen *screen) {
    const char **files;

    files                           = getBgGraphicsFiles(3);
    screen->work->bg[0].paletteFile = loadPaletteFile(&screen->work->bg[0].palette, files[0]);
    screen->work->bg[0].charFile    = loadCharFile(&screen->work->bg[0].chars, files[1]);
    screen->work->bg[0].screenFile  = loadScreenFile(&screen->work->bg[0].screen, files[2]);
    screen->work->bg[1].paletteFile = loadPaletteFile(&screen->work->bg[1].palette, files[0]);
    screen->work->bg[1].charFile    = loadCharFile(&screen->work->bg[1].chars, files[1]);
    screen->work->bg[1].screenFile  = loadScreenFile(&screen->work->bg[1].screen, files[2]);
    files                           = getBgGraphicsFiles(4);
    screen->work->bg[2].paletteFile = loadPaletteFile(&screen->work->bg[2].palette, files[0]);
    screen->work->bg[2].charFile    = loadCharFile(&screen->work->bg[2].chars, files[1]);
    screen->work->bg[2].screenFile  = loadScreenFile(&screen->work->bg[2].screen, files[2]);
    setSubWindowBackgrounds(0, 1);
    setMainWindowBackgrounds(0, 1);
    loadSubWindowFrame00InSlot(1, 2);
    loadMainWindowFrame00InSlot(0, 2);
}

/* Stops the screen's palette effects, frees the backgrounds' graphics and the
 * window frames, and puts the main screen back on the top LCD. */
void freeDigivolveScreenBgs(struct DigivolveScreen *screen) {
    void *file;

    if (screen->subPaletteEffect != -1) {
        stopSubPaletteEffectsButFades(screen->subPaletteEffect);
    }
    if (screen->mainPaletteEffect != -1) {
        stopMainPaletteEffectsButFades(screen->mainPaletteEffect);
    }
    screen->subPaletteEffect  = -1;
    screen->mainPaletteEffect = -1;
    file                      = screen->work->bg[0].paletteFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[0].paletteFile = NULL;
    }
    file = screen->work->bg[0].charFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[0].charFile = NULL;
    }
    file = screen->work->bg[0].screenFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[0].screenFile = NULL;
    }
    file = screen->work->bg[1].paletteFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[1].paletteFile = NULL;
    }
    file = screen->work->bg[1].charFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[1].charFile = NULL;
    }
    file = screen->work->bg[1].screenFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[1].screenFile = NULL;
    }
    file = screen->work->bg[2].paletteFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[2].paletteFile = NULL;
    }
    file = screen->work->bg[2].charFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[2].charFile = NULL;
    }
    file = screen->work->bg[2].screenFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[2].screenFile = NULL;
    }
    unloadSubWindowFrame00();
    unloadMainWindowFrame00();
    GX_SetDispSelect(GX_DISP_SELECT_MAIN_SUB);
}

/* The part of freeDigivolveScreenBgs that freeDigivolveScreenKeepingTree needs: the main
 * screen's palette effect, backgrounds 0 and 2 and the main window frame. */
void freeDigivolveMainBgs(struct DigivolveScreen *screen) {
    void *file;

    if (screen->mainPaletteEffect != -1) {
        stopMainPaletteEffectsButFades(screen->mainPaletteEffect);
    }
    screen->mainPaletteEffect = -1;
    file                      = screen->work->bg[0].paletteFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[0].paletteFile = NULL;
    }
    file = screen->work->bg[0].charFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[0].charFile = NULL;
    }
    file = screen->work->bg[0].screenFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[0].screenFile = NULL;
    }
    file = screen->work->bg[2].paletteFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[2].paletteFile = NULL;
    }
    file = screen->work->bg[2].charFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[2].charFile = NULL;
    }
    file = screen->work->bg[2].screenFile;
    if (file != NULL) {
        heapFree(file);
        screen->work->bg[2].screenFile = NULL;
    }
    unloadMainWindowFrame00();
}

/* Loads the fonts the screen writes with (data_02127184's): font_dg, font00,
 * font_dg with palette 24 and font_b01 on the main screen, font_dg, font00,
 * font_s2, font_n and font_s on the sub screen. */
void loadDigivolveScreenFonts(void) {
    loadMainFontEntry(1, 2, 15);
    loadMainFontEntry(2, 3, 15);
    loadMainFontEntry(1, 9, 24);
    loadMainFontEntry(6, 10, 25);
    loadSubFontEntry(1, 4, 15);
    loadSubFontEntry(2, 5, 15);
    loadSubFontEntry(5, 6, 15);
    loadSubFontEntry(3, 7, 15);
    loadSubFontEntry(4, 8, 15);
}

/* Unloads the fonts of loadDigivolveScreenFonts. */
void unloadDigivolveScreenFonts(void) {
    releaseMainGfxSlotsWithFile(2);
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(6);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(5);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(3);
    releaseSubGfxSlotsWithFile(4);
}

/* Clears both screens' backgrounds and sprites and switches their blending
 * off, as clearScreens does with the blending in another order. */
void clearDigivolveScreens(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    G2_BlendNone();
    G2S_BlendNone();
}

/* The main screen's half of clearDigivolveScreens. */
void clearDigivolveMainScreen(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    G2_BlendNone();
}

/* Puts the backgrounds' graphics on the screens, starts a palette effect on
 * each screen and sets every background's offset to 0. */
void uploadDigivolveBackgrounds(struct DigivolveScreen *screen) {
    putMainBgGraphics(&screen->work->bg[0], 3, 0, 0, 0, 0, 0, 32, 32, 32, 32);
    screen->mainPaletteEffect = startMainPaletteFlash(6, 10, 4, 1, 10000);
    putSubBgGraphics(&screen->work->bg[0], 3, 0, 0, 0, 0, 0, 32, 32, 32, 32);
    screen->subPaletteEffect = startSubPaletteFlash(6, 10, 4, 1, 10000);
    putMainBgGraphicsWithSlot(&screen->work->bg[2], 0, 5, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Runs the digivolution screen's task: its state machine, the tree and the
 * preview windows, and the menu of four choices. */
void tickDigivolveScreen(void) {
    struct DigivolveScreen *screen;
    struct WindowSlideParams slide;
    struct ScreenCopy copy;
    struct ScreenCopy copy2;
    struct WindowCloseParams close;
    struct Window *window;
    struct Sprite *sprite;
    u8 added;
    s32 statusDone;
    s32 previewDone;
    s32 unkDone;
    s32 i;

    screen = (struct DigivolveScreen *) getCurrentTask();
    switch (screen->state) {
        case 0:
            uploadDigivolveBackgrounds(screen);
            screen->unk56              = createDigivolveScreenWindow(0, 1, 0, 0);
            screen->statusWindow       = createDigivolveScreenWindow(2, 1, 1, 8);
            screen->previewWindow      = createDigivolveScreenWindow(2, 1, 0x10, 8);
            screen->work->unk134       = createSubSprite(0x3A9, 0, 0, 0xF, 0);
            screen->work->cursorSprite = createMainSprite(0x201, 0, 0, 0xD, 0);
            addMainSpriteFlags(screen->work->cursorSprite, SPRITE_HIDDEN);
            setMainSpriteBgPriority(screen->work->cursorSprite, 1);
            screen->work->unk12C     = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
            screen->work->menuSprite = createMainSprite(0x1F8, 0x14, 0x88, 0xF, 0);
            setMainSpriteBgPriority(screen->work->menuSprite, 1);
            screen->work->unk138 = createMainSprite(0x21F, 0xA4, 0xB0, 0xE, 0);
            for (i = 0; i < 5; i++) {
                screen->work->unk108[i] = createMainSprite(data_ov006_0229f248[i], 0, 0, 0xC, 0);
                addMainSpriteFlags(screen->work->unk108[i], SPRITE_HIDDEN);
                setMainSpriteBgPriority(screen->work->unk108[i], 3);
            }
            copyDigivolveHistoryForms(screen);
            showDigivolveNextColumnForms(screen);
            createDigivolveHistoryLinks(screen);
            createDigivolveNextSprites(screen);
            createDigivolveStageSprites(screen);
            createDigivolveNextIconSprites(screen);
            layoutDigivolveHistoryForms(screen, 0);
            layoutDigivolveNextColumn(screen);
            setupDigivolveStatusViews(screen);
            drawDigivolveConditions(screen);
            redrawDigivolveSelectedName(screen);
            rebuildDigivolveTreeButtons(screen);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            screen->state++;
            break;
        case 1:
            if (isMainPaletteEffectRunning(-1) == 1) {
                break;
            }
            drawDigivolveHeaderText();
            createBackButton((s16 *) &screen->state, 0x2332, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0xA;
            break;
        case 0x3F2:
            updateDigivolveNextForms(screen);
            closeDigivolveTreeButtons(screen);
            layoutDigivolveNextColumn(screen);
            screen->state++;
            break;
        case 0x3F3:
            rebuildDigivolveTreeButtons(screen);
            screen->state = 0xA;
            break;
        case 0x7DA:
            playSound(1);
            drawDigivolveHeaderText();
            pauseDigivolveTreeButtons(screen);
            screen->menuWindow = createDigivolveScreenWindow(1, 0, -7, 3);
            createDigivolveMenuSprites(screen);
            screen->state++;
            break;
        case 0x7DB:
            slide.window = screen->menuWindow;
            slide.x      = 1;
            slide.y      = 3;
            slide.speed  = 1;
            startWindowSlide(&slide);
            screen->state++;
            break;
        case 0x7DC:
            if (isWindowSlideDone(screen->menuWindow) != 0) {
                screen->state++;
            }
            break;
        case 0x7DD:
            rebuildDigivolveMenuButtons(screen);
            createBackButton((s16 *) &screen->state, 0x238C, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0x64;
            break;
        case 0x2332:
            playSound(3);
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            screen->state++;
            break;
        case 0x2333:
            if (isMainPaletteEffectRunning(-1) != 1) {
                screen->state++;
            }
            break;
        case 0x2334:
            closeDigivolveTreeButtons(screen);
            closeBackButton();
            screen->state++;
            break;
        case 0x2335:
            closeDigivolveScreen(screen);
            endTask(getCurrentTask());
            DIGIVOLVE_SCREEN = NULL;
            return;
        case 0x44C:
            closeBackButton();
            freeDigivolveMenuSprites(screen);
            closeDigivolveMenuButtons(screen);
            close.window = screen->menuWindow;
            close.flags  = 2;
            startWindowClose(&close);
            screen->state++;
            break;
        case 0x44D:
            if (isWindowCloseDone(screen->menuWindow) != 0) {
                screen->state++;
            }
            break;
        case 0x44E:
            if (screen->menuWindow != 0xFF) {
                closeWindow(screen->menuWindow);
                screen->menuWindow = 0xFF;
            }
            screen->state++;
            break;
        case 0x44F:
            switch (screen->menu->cursor) {
                case 0:
                    screen->state = 0x78;
                    break;
                case 1:
                    screen->state = 0x96;
                    break;
                case 2:
                    screen->state = 0xC8;
                    break;
                case 3:
                    screen->state = 0x238C;
                    break;
            }
            break;
        case 0x238C:
            playSound(3);
            closeBackButton();
            freeDigivolveMenuSprites(screen);
            closeDigivolveMenuButtons(screen);
            close.window = screen->menuWindow;
            close.flags  = 2;
            startWindowClose(&close);
            screen->state++;
            break;
        case 0x238D:
            if (isWindowCloseDone(screen->menuWindow) != 0) {
                screen->state++;
            }
            break;
        case 0x238E:
            if (screen->menuWindow != 0xFF) {
                closeWindow(screen->menuWindow);
                screen->menuWindow = 0xFF;
            }
            screen->state++;
            break;
        case 0x238F:
            resumeDigivolveTreeButtons(screen);
            createBackButton((s16 *) &screen->state, 0x2332, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0xA;
            break;
        case 0x78:
            closeDigivolveScreen(screen);
            screen->state++;
            return;
        case 0x79:
            openStatusScreen(screen->species);
            screen->state++;
            return;
        case 0x7A:
            if (isStatusScreenClosed() != 0) {
                screen->state++;
            }
            return;
        case 0x7B:
            restoreDigivolveScreen();
            return;
        case 0x96:
            slide.window = screen->statusWindow;
            slide.x      = 1;
            slide.y      = 3;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->previewWindow;
            slide.x      = 0x10;
            slide.y      = 3;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->unk56;
            slide.x      = 0;
            slide.y      = -8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            addMainSpriteFlags(screen->work->unk12C, SPRITE_HIDDEN);
            addMainSpriteFlags(screen->work->menuSprite, SPRITE_HIDDEN);
            addMainSpriteFlags(screen->work->unk138, SPRITE_HIDDEN);
            copy.bg        = 0;
            copy.unk2      = 0;
            copy.unk4      = 5;
            copy.x         = 0;
            copy.y         = 0x14;
            copy.srcX      = 0;
            copy.srcY      = 0x14;
            copy.width     = 0x20;
            copy.height    = 4;
            copy.src       = NULL;
            copy.srcWidth  = 0x20;
            copy.srcHeight = 4;
            copyMainBgScreenAndFlush((u8 *) &copy);
            screen->state++;
            break;
        case 0x97:
            statusDone  = isWindowSlideDone(screen->statusWindow);
            previewDone = isWindowSlideDone(screen->previewWindow);
            unkDone     = isWindowSlideDone(screen->unk56);
            window      = getWindow(screen->unk56);
            sprite      = getSubSprite(screen->work->unk134);
            sprite->x   = window->x * 8;
            sprite->y   = window->y * 8;
            if (statusDone == 0 || previewDone == 0 || unkDone == 0) {
                break;
            }
            screen->state++;
            break;
        case 0x98:
            askDigivolve(screen);
            clearDigivolvePreviewText(screen);
            showDigivolveComparisonPanels(screen, 0);
            screen->state = 0x9B;
            break;
        case 0x9B:
            handleDigivolveAnswer(screen);
            break;
        case 0x47E:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            screen->state++;
            break;
        case 0x47F:
            if (isMainPaletteEffectRunning(-1) != 1) {
                closeDigivolveTreeButtons(screen);
                screen->state++;
            }
            break;
        case 0x480:
            freeDigivolveScreenKeepingTree(screen);
            screen->state++;
            return;
        case 0x481:
            startMenuDigivolve(screen->digimon->species, screen->species);
            screen->state++;
            return;
        case 0x482:
            if (isMenuDigivolveDone() != 0) {
                screen->state = 0x866;
            }
            return;
        case 0x866:
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            screen->state++;
            return;
        case 0x867:
            if (isSubPaletteEffectRunning(-1) == 1) {
                break;
            }
            added = digivolveDigimon(screen->digimon, screen->species, (s16 *) &screen->unk30);
            unequipWeapon(screen->digimon->id);
            unequipArmor(screen->digimon->id);
            unequipAccessory(screen->digimon->id);
            setSpeciesFlags640And7D0(screen->species);
            closeDigivolveScreen(screen);
            if (added != 0) {
                screen->state = 0x190;
            } else {
                screen->state = 0x12C;
            }
            return;
        case 0x868:
            restoreDigivolveScreen();
            return;
        case 0x23BE:
            freeDigivolvePanelSprite(0);
            freeDigivolvePanelSprite(1);
            redrawDigivolvePanelWindow(0);
            redrawDigivolvePanelWindow(1);
            screen->state++;
            break;
        case 0x23BF:
            slide.window = screen->statusWindow;
            slide.x      = 1;
            slide.y      = 8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->previewWindow;
            slide.x      = 0x10;
            slide.y      = 8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->unk56;
            slide.x      = 0;
            slide.y      = 0;
            slide.speed  = 1;
            startWindowSlide(&slide);
            clearMainSpriteFlags(screen->work->unk12C, SPRITE_HIDDEN);
            clearMainSpriteFlags(screen->work->menuSprite, SPRITE_HIDDEN);
            clearMainSpriteFlags(screen->work->unk138, SPRITE_HIDDEN);
            putMainBgGraphicsWithSlot(&screen->work->bg[2], 0, 5, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
            screen->state++;
            break;
        case 0x23C0:
            statusDone  = isWindowSlideDone(screen->statusWindow);
            previewDone = isWindowSlideDone(screen->previewWindow);
            unkDone     = isWindowSlideDone(screen->unk56);
            window      = getWindow(screen->unk56);
            sprite      = getSubSprite(screen->work->unk134);
            sprite->x   = window->x * 8;
            sprite->y   = window->y * 8;
            if (statusDone == 0 || previewDone == 0 || unkDone == 0) {
                break;
            }
            screen->state++;
            break;
        case 0x23C1:
            drawDigivolveConditions(screen);
            screen->state = 0x7DA;
            break;
        case 0xC8:
            slide.window = screen->statusWindow;
            slide.x      = 1;
            slide.y      = 3;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->previewWindow;
            slide.x      = 0x10;
            slide.y      = 3;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->unk56;
            slide.x      = 0;
            slide.y      = -8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            addMainSpriteFlags(screen->work->unk12C, SPRITE_HIDDEN);
            addMainSpriteFlags(screen->work->menuSprite, SPRITE_HIDDEN);
            addMainSpriteFlags(screen->work->unk138, SPRITE_HIDDEN);
            copy2.bg        = 0;
            copy2.unk2      = 0;
            copy2.unk4      = 5;
            copy2.x         = 0;
            copy2.y         = 0x14;
            copy2.srcX      = 0;
            copy2.srcY      = 0x14;
            copy2.width     = 0x20;
            copy2.height    = 4;
            copy2.src       = NULL;
            copy2.srcWidth  = 0x20;
            copy2.srcHeight = 4;
            copyMainBgScreenAndFlush((u8 *) &copy2);
            screen->state++;
            break;
        case 0xC9:
            statusDone  = isWindowSlideDone(screen->statusWindow);
            previewDone = isWindowSlideDone(screen->previewWindow);
            unkDone     = isWindowSlideDone(screen->unk56);
            window      = getWindow(screen->unk56);
            sprite      = getSubSprite(screen->work->unk134);
            sprite->x   = window->x * 8;
            sprite->y   = window->y * 8;
            if (statusDone == 0 || previewDone == 0 || unkDone == 0) {
                break;
            }
            screen->state++;
            break;
        case 0xCA:
            askDegenerate(screen);
            clearDigivolvePreviewText(screen);
            showDigivolveComparisonPanels(screen, 1);
            screen->state = 0xCD;
            break;
        case 0xCD:
            handleDegenerateAnswer(screen);
            break;
        case 0x4B0:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            screen->state++;
            break;
        case 0x4B1:
            if (isMainPaletteEffectRunning(-1) != 1) {
                closeDigivolveTreeButtons(screen);
                screen->state++;
            }
            break;
        case 0x4B2:
            freeDigivolveScreenKeepingTree(screen);
            screen->state++;
            return;
        case 0x4B3:
            startMenuDigivolveWithUnk50(screen->digimon->species, screen->species);
            screen->state++;
            return;
        case 0x4B4:
            if (isMenuDigivolveDone() != 0) {
                screen->state = 0x898;
            }
            return;
        case 0x898:
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            screen->state++;
            return;
        case 0x899:
            if (isSubPaletteEffectRunning(-1) == 1) {
                break;
            }
            added = convertDigimonSpecies(screen->digimon, screen->species, (s16 *) &screen->unk30);
            unequipWeapon(screen->digimon->id);
            unequipArmor(screen->digimon->id);
            unequipAccessory(screen->digimon->id);
            setSpeciesFlags640And7D0(screen->species);
            closeDigivolveScreen(screen);
            if (added != 0) {
                screen->state = 0x190;
            } else {
                screen->state = 0x12C;
            }
            return;
        case 0x89A:
            restoreDigivolveScreen();
            return;
        case 0x23F0:
            freeDigivolvePanelSprite(0);
            freeDigivolvePanelSprite(1);
            redrawDigivolvePanelWindow(0);
            redrawDigivolvePanelWindow(1);
            screen->state++;
            break;
        case 0x23F1:
            slide.window = screen->statusWindow;
            slide.x      = 1;
            slide.y      = 8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->previewWindow;
            slide.x      = 0x10;
            slide.y      = 8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->unk56;
            slide.x      = 0;
            slide.y      = 0;
            slide.speed  = 1;
            startWindowSlide(&slide);
            clearMainSpriteFlags(screen->work->unk12C, SPRITE_HIDDEN);
            clearMainSpriteFlags(screen->work->menuSprite, SPRITE_HIDDEN);
            clearMainSpriteFlags(screen->work->unk138, SPRITE_HIDDEN);
            putMainBgGraphicsWithSlot(&screen->work->bg[2], 0, 5, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
            screen->state++;
            break;
        case 0x23F2:
            statusDone  = isWindowSlideDone(screen->statusWindow);
            previewDone = isWindowSlideDone(screen->previewWindow);
            unkDone     = isWindowSlideDone(screen->unk56);
            window      = getWindow(screen->unk56);
            sprite      = getSubSprite(screen->work->unk134);
            sprite->x   = window->x * 8;
            sprite->y   = window->y * 8;
            if (statusDone == 0 || previewDone == 0 || unkDone == 0) {
                break;
            }
            screen->state++;
            break;
        case 0x23F3:
            drawDigivolveConditions(screen);
            screen->state = 0x7DA;
            break;
        case 0x12C:
            /* match depends on the cast: the header's s16 prototype
             * sign-extends unk30, where the menu stores it as s16 and ignores
             * the high bits. */
            ((void (*)(struct Digimon *, u16)) openLearnTraitMenu)(screen->digimon, screen->unk30);
            screen->state++;
            return;
        case 0x12D:
            if (isLearnTraitMenuClosed() != 0) {
                screen->state++;
            }
            return;
        case 0x12E:
            screen->state = 0x190;
            return;
        case 0x190:
            startBgScreenTask(screen->digimon);
            screen->state++;
            return;
        case 0x191:
            if (isBgScreenDone() != 0) {
                screen->state++;
            }
            return;
        case 0x192:
            restoreDigivolveScreen();
            return;
        /* The idle states fall through to the screen's common update. */
        case 2:
        case 0xA:
        case 0x64:
            break;
    }
    layoutDigivolveMenuChoices(screen);
    scrollDigivolveTreeToSelection(screen);
    layoutDigivolveTree(screen);
    updateDigivolveStatViews();
    drawDigivolveStatPanels();
    updateDigivolvePanelAttachments(screen);
}

/* Rebuilds the tree's button group over the actors it shows and picks the
 * actor of the cursor's button. */
void rebuildDigivolveTreeButtons(struct DigivolveScreen *screen) {
    struct ButtonGroup *group;
    struct Button *button;
    struct Actor *actor;
    s32 i;
    s32 j;

    if (screen->treeButtons != -1) {
        closeButtonGroup(screen->treeButtons);
        screen->treeButtons = -1;
    }
    screen->treeButtons = createButtonGroup(0x32, screen->tree->cursor, handleDigivolveTreeButtons);
    for (i = 0; i < 5; i++) {
        if (screen->work->historyActors[i] != 0xFFFF) {
            addObjectButton((s16) screen->work->historyActors[i], 0x40, screen->treeButtons);
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            if (screen->work->nextActors[i * 3 + j] != 0xFFFF) {
                addObjectButton((s16) screen->work->nextActors[i * 3 + j], 0x40, screen->treeButtons);
            }
        }
    }
    group               = (struct ButtonGroup *) findTask(screen->treeButtons);
    *(u8 *) group->work = 0;
    button              = getButton(screen->tree->cursor, screen->treeButtons);
    actor               = getMainActor(button->sprite);
    screen->species     = findSpeciesByKey(actor->kind);
    screen->selected    = button->sprite;
    screen->chosen      = button->sprite;
    fixMainActorFacing(button->sprite);
    setActorAnimation(actor, 0x11);
}

/* Closes the tree's button group. */
void closeDigivolveTreeButtons(struct DigivolveScreen *screen) {
    if (screen->treeButtons != -1) {
        closeButtonGroup(screen->treeButtons);
        screen->treeButtons = -1;
    }
}

/* Pauses the tree's buttons. */
void pauseDigivolveTreeButtons(struct DigivolveScreen *screen) {
    pauseButtonGroup(screen->treeButtons);
}

/* Resumes the tree's buttons. */
void resumeDigivolveTreeButtons(struct DigivolveScreen *screen) {
    resumeButtonGroup(screen->treeButtons);
}

/* Whether the form selected can be picked. */
u8 canPickDigivolveForm(struct DigivolveScreen *screen) {
    struct DigimonHistory *history;
    s32 stage;

    stage   = getSpeciesEffectiveStage(getSpeciesStage(screen->species));
    history = getDigivolveHistoryRecord(screen);
    if (stage >= 3) {
        return history->unk0 == 0;
    }
    return (history->unk0 & (1 << (stage + 1))) == 0;
}

/* The tree's button callback: moves the cursor, updates the actors and
 * starts the menu or leaves the screen. */
void handleDigivolveTreeButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct DigivolveScreen *screen;
    struct Button *button;
    struct Actor *oldActor;
    struct Actor *newActor;
    u8 *work;
    s32 taskId;
    s32 changed;

    screen  = DIGIVOLVE_SCREEN;
    work    = (u8 *) group->work;
    taskId  = getTaskId(group);
    changed = 0;
    switch (work[0]) {
        case 0:
            work[0]++;
            return;
        case 1:
            break;
        default:
            return;
    }
    if (screen->state != 0xA) {
        return;
    }
    if (touched != -1) {
        if (touched != screen->tree->cursor) {
            screen->tree->cursor = touched;
            changed              = 1;
        }
    }
    if (changed == 1) {
        button = getButton(screen->tree->cursor, taskId);
        if (button != NULL) {
            newActor         = getMainActor(button->sprite);
            oldActor         = getMainActor(screen->selected);
            screen->species  = findSpeciesByKey(newActor->kind);
            screen->selected = button->sprite;
            fixMainActorFacing(screen->selected);
            setActorAnimation(oldActor, 7);
            fixMainActorFacing(button->sprite);
            setActorAnimation(newActor, 0x11);
            showDigivolveSelectedForm(screen);
            redrawDigivolveSelectedName(screen);
        }
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        if (canPickDigivolveForm(screen) != 0) {
            screen->chosen = screen->selected;
            screen->state  = 0x3F2;
        }
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_X) != 0 || isSpriteTapped((u16) screen->work->menuSprite) != 0) {
        screen->menu->cursor = 0;
        screen->state        = 0x7DA;
    }
}

/* Makes the menu's four choice sprites and sets each one's look. */
void createDigivolveMenuSprites(struct DigivolveScreen *screen) {
    /* match depends on the struct copy: it emits the four halfword loads
     * before the stores. */
    struct DigivolveMenuKinds kinds = data_ov006_0229f240;
    s32 i;

    for (i = 0; i < 4; i++) {
        screen->work->menuSprites[i] = createMainSprite(kinds.kinds[i], 0, 0, 7, 0);
        if (i == 0) {
            if (screen->currentActor != screen->selected) {
                setMainSpriteAnim(screen->work->menuSprites[i], 0, -1);
            } else {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
        if (i == 1) {
            if (canDigivolveToSelectedForm(screen) != 0 && meetsAllDigivolveConditions(screen) != 0) {
                setMainSpriteAnim(screen->work->menuSprites[i], 0, -1);
            } else {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
        if (i == 2) {
            if (canDigivolveBack(screen) != 0) {
                setMainSpriteAnim(screen->work->menuSprites[i], 0, -1);
            } else {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
    }
}

/* Frees the sprites of the menu's four choices. */
void freeDigivolveMenuSprites(struct DigivolveScreen *screen) {
    s32 i;

    for (i = 0; i < 4; i++) {
        freeMainSprite(screen->work->menuSprites[i]);
    }
}

/* Lines the menu's four choices up in the menu window, two tiles in and a
 * row of 16 pixels each. */
void layoutDigivolveMenuChoices(struct DigivolveScreen *screen) {
    struct Window *window;
    s32 i;
    struct Sprite *sprite;

    if (screen->menuWindow == 0xFF) {
        return;
    }
    window = getWindow(screen->menuWindow);
    for (i = 0; i < 4; i++) {
        sprite = getMainSprite(screen->work->menuSprites[i]);
        if (sprite != NULL) {
            sprite->x = (window->x + 2) * 8;
            sprite->y = i * 16 + (window->y + 1) * 8;
        }
    }
}

/* Rebuilds the menu's button group and its choice sprites' looks. */
void rebuildDigivolveMenuButtons(struct DigivolveScreen *screen) {
    s32 i;

    screen->menuButtons = createButtonGroup(0x34, screen->menu->cursor, handleDigivolveMenuButtons);
    for (i = 0; i < 4; i++) {
        addSpriteButton((s16) screen->work->menuSprites[i], 0, screen->menuButtons);
    }
    for (i = 0; i < 4; i++) {
        setMainSpriteAnim(screen->work->menuSprites[i], 0, -1);
        if (i == 0) {
            if (screen->currentActor == screen->selected) {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
        if (i == 1) {
            if (canDigivolveToSelectedForm(screen) == 0 || meetsAllDigivolveConditions(screen) == 0) {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
        if (i == 2) {
            if (canDigivolveBack(screen) == 0) {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
    }
    setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 1, -1);
    if (screen->menu->cursor == 0) {
        if (screen->currentActor == screen->selected) {
            setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
        }
    }
    if (screen->menu->cursor == 1) {
        if (canDigivolveToSelectedForm(screen) == 0 || meetsAllDigivolveConditions(screen) == 0) {
            setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
        }
    }
    if (screen->menu->cursor == 2) {
        if (canDigivolveBack(screen) == 0) {
            setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
        }
    }
}

/* Closes the menu's button group. */
void closeDigivolveMenuButtons(struct DigivolveScreen *screen) {
    if (screen->menuButtons != -1) {
        closeButtonGroup(screen->menuButtons);
        screen->menuButtons = -1;
    }
}

/* The menu's button callback: updates the choice cursor and picks the choice
 * when A or its buttons are used. */
void handleDigivolveMenuButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    /* match depends on the declaration order: it gives the original's
     * registers. */
    s32 taskId;
    s32 i;
    struct DigivolveScreen *screen;
    s32 changed;

    screen  = DIGIVOLVE_SCREEN;
    taskId  = getTaskId(group);
    changed = 0;
    if (touched != -1) {
        if (touched != screen->menu->cursor) {
            screen->menu->cursor = touched;
            changed              = 1;
        }
    }
    if (changed == 1) {
        for (i = 0; i < 4; i++) {
            setMainSpriteAnim(screen->work->menuSprites[i], 0, -1);
            if (i == 0) {
                if (screen->currentActor == screen->selected) {
                    setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
                }
            }
            if (i == 1) {
                if (canDigivolveToSelectedForm(screen) == 0 || meetsAllDigivolveConditions(screen) == 0) {
                    setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
                }
            }
            if (i == 2) {
                if (canDigivolveBack(screen) == 0) {
                    setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
                }
            }
        }
        setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 1, -1);
        if (screen->menu->cursor == 0) {
            if (screen->currentActor == screen->selected) {
                setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
            }
        }
        if (screen->menu->cursor == 1) {
            if (canDigivolveToSelectedForm(screen) == 0 || meetsAllDigivolveConditions(screen) == 0) {
                setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
            }
        }
        if (screen->menu->cursor == 2) {
            if (canDigivolveBack(screen) == 0) {
                setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
            }
        }
    }
    if ((getPadPressed() & PAD_BUTTON_A) == 0 && takeButtonGroupTap(taskId) == 0) {
        return;
    }
    switch (screen->menu->cursor) {
        case 0:
            if (screen->currentActor != screen->selected) {
                playSound(1);
                changed = 0xFF;
            }
            break;
        case 1:
            /* match depends on the guarded branch: it keeps the second
             * changed = 0xFF block out of line. */
            if (getGameFlag(0x384) == 0) {
                if (canDigivolveToSelectedForm(screen) == 0 || meetsAllDigivolveConditions(screen) == 0) {
                    break;
                }
                playSound(1);
                changed = 0xFF;
                break;
            }
            changed = 0xFF;
            break;
        case 2:
            /* match depends on the guarded branch: it keeps the second
             * changed = 0xFF block out of line. */
            if (getGameFlag(0x384) == 0) {
                if (canDigivolveBack(screen) == 0) {
                    break;
                }
                playSound(1);
                changed = 0xFF;
                break;
            }
            changed = 0xFF;
            break;
        case 3:
            screen->state = 0x238C;
            changed       = 0;
            closeBackButton();
            break;
    }
    if (changed == 0xFF) {
        screen->state = 0x44C;
    }
}

/* Asks FARM_TEXTS's 0x72, "Digivolve <digimon's form> into <form
 * selected>?". */
void askDigivolve(struct DigivolveScreen *screen) {
    setTextArg(0, getSpeciesShortName(screen->digimon->species));
    setTextArg(1, getSpeciesShortName(screen->species));
    openFarmMessage(0x72, 1, 11, 12, 6, 4);
}

/* Waits for the answer to 0x72, and goes on to the state for
 * the first answer or for the second. */
void handleDigivolveAnswer(struct DigivolveScreen *screen) {
    switch (getMessageWindowResult()) {
        case 0:
            closeMessageWindow();
            screen->state = 0x47E;
            return;
        case 1:
            closeMessageWindow();
            screen->state = 0x23BE;
            return;
    }
}

/* Asks 0x73, "Degenerate <digimon's form> into <form selected>?". */
void askDegenerate(struct DigivolveScreen *screen) {
    setTextArg(0, getSpeciesShortName(screen->digimon->species));
    setTextArg(1, getSpeciesShortName(screen->species));
    openFarmMessage(0x73, 1, 11, 12, 6, 4);
}

/* Waits for the answer to 0x73, and goes on to the state for
 * the first answer or for the second. */
void handleDegenerateAnswer(struct DigivolveScreen *screen) {
    switch (getMessageWindowResult()) {
        case 0:
            closeMessageWindow();
            screen->state = 0x4B0;
            return;
        case 1:
            closeMessageWindow();
            screen->state = 0x23F0;
            return;
    }
}

/* Copies the three forms the species can take next into next. */
void copyDigivolveNextForms(s32 *next, s32 species) {
    s32 *forms;
    s32 i;

    /* The record starts with the three forms the species can take next. */
    forms = (s32 *) loadDigivolutionData(species);
    for (i = 0; i < 3; i++) {
        next[i] = forms[i];
    }
}

/* Copies the forms the digimon has had, from its record, into the tree. */
void copyDigivolveHistoryForms(struct DigivolveScreen *screen) {
    struct DigimonHistory *history;
    s32 i;

    history = getDigivolveHistoryRecord(screen);
    for (i = 0; i < 5; i++) {
        screen->work->history[i] = history->forms[i];
    }
}

/* Shows only the next forms of the form selected, in the column after its
 * stage. */
void showDigivolveNextColumnForms(struct DigivolveScreen *screen) {
    s32 stage;
    s32 column;

    stage = getSpeciesEffectiveStage(getSpeciesStage(screen->species));
    memset(screen->work->next, -1, sizeof(screen->work->next));
    column = stage + 1;
    if (column >= 5) {
        return;
    }
    copyDigivolveNextForms(&screen->work->next[column * 3], screen->species);
}

/* Shows the next forms of the form selected in the tree, and hides those
 * that no longer hang from it. */
void updateDigivolveNextForms(struct DigivolveScreen *screen) {
    /* match depends on the declaration order: it gives the original's
     * registers. */
    s32 i;
    s32 found;
    s32 relation;
    s32 j;
    s32 stage;
    s32 ownStage;

    relation = getDigivolveSelectedActorGroup(screen);
    stage    = getSpeciesEffectiveStage(getSpeciesStage(screen->species));
    ownStage = getSpeciesEffectiveStage(getSpeciesStage(screen->digimon->species));
    if (relation == 0) {
        memset(screen->work->next, -1, sizeof(screen->work->next));
    } else if (relation == 1) {
        for (i = stage + 1; i < 5; i++) {
            for (j = 0; j < 3; j++) {
                if (screen->work->next[i * 3 + j] != 0xFFFF) {
                    screen->work->next[i * 3 + j] = -1;
                }
            }
        }
    }
    /* match depends on the s32 casts: they make the increment update the
     * register in place and the final base be computed again. */
    stage = (s32) stage + 1;
    if (stage >= 5) {
        return;
    }
    copyDigivolveNextForms(&screen->work->next[stage * 3], screen->species);
    if (relation != 0) {
        return;
    }
    if (stage > ownStage) {
        return;
    }
    found = 0;
    for (i = 0; i < 3; i++) {
        if (screen->work->history[stage] == screen->work->next[stage * 3 + i]) {
            found = 1;
            break;
        }
    }
    if (found && i == 0) {
        screen->work->next[stage * 3 + i] = -1;
        return;
    }
    if (found) {
        screen->work->next[(s32) stage * 3 + i] = screen->work->next[(s32) stage * 3];
        screen->work->next[(s32) stage * 3]     = -1;
    }
}

/* The digimon's record of the forms it has had. */
struct DigimonHistory *getDigivolveHistoryRecord(struct DigivolveScreen *screen) {
    return &screen->digimon->history;
}

/* Makes the links drawn between each form the digimon has had and the one
 * before, hidden. */
void createDigivolveHistoryLinks(struct DigivolveScreen *screen) {
    s32 i;

    for (i = 1; i < 5; i++) {
        screen->work->historyLinks[i] = createMainSprite(0x1FE, 0, 0, 10, 0);
        addMainSpriteFlags(screen->work->historyLinks[i], SPRITE_HIDDEN);
    }
}

/* Makes the tree's next-form sprites of one look: 0x1FF in the selected
 * form's column and 0x200 in the columns after. */
void createDigivolveNextSprites(struct DigivolveScreen *screen) {
    s32 i;

    for (i = 1; i < 5; i++) {
        screen->work->unk74[i * 3] = createMainSprite(0x1FF, 0, 0, 0xA, 0);
        addMainSpriteFlags(screen->work->unk74[i * 3], SPRITE_HIDDEN);
        screen->work->unk74[i * 3 + 1] = createMainSprite(0x200, 0, 0, 0xA, 0);
        addMainSpriteFlags(screen->work->unk74[i * 3 + 1], SPRITE_HIDDEN);
        screen->work->unk74[i * 3 + 2] = createMainSprite(0x200, 0, 0, 0xA, 0);
        addMainSpriteFlags(screen->work->unk74[i * 3 + 2], SPRITE_HIDDEN);
    }
}

/* Makes the tree's stage sprites, one for each column: the look of 0x1FA for
 * the digimon's own stage, that of 0x1FB for the others. */
void createDigivolveStageSprites(struct DigivolveScreen *screen) {
    s32 i;
    s32 stage;

    stage = getSpeciesEffectiveStage(getSpeciesStage(screen->digimon->species));
    for (i = 0; i < 5; i++) {
        if (stage == i) {
            screen->work->stageSprites[i] = createMainSprite(0x1FA, 0, 0, 11, 0);
            addMainSpriteFlags(screen->work->stageSprites[i], SPRITE_HIDDEN);
        } else {
            screen->work->stageSprites[i] = createMainSprite(0x1FB, 0, 0, 11, 0);
            addMainSpriteFlags(screen->work->stageSprites[i], SPRITE_HIDDEN);
        }
    }
}

/* Makes the tree's next-form icon sprites, one for each form the selected
 * one can take next. */
void createDigivolveNextIconSprites(struct DigivolveScreen *screen) {
    s32 i;

    for (i = 1; i < 5; i++) {
        screen->work->unkC4[i * 3] = createMainSprite(0x1F9, 0, 0, 0xB, 0);
        addMainSpriteFlags(screen->work->unkC4[i * 3], SPRITE_HIDDEN);
        screen->work->unkC4[i * 3 + 1] = createMainSprite(0x1F9, 0, 0, 0xB, 0);
        addMainSpriteFlags(screen->work->unkC4[i * 3 + 1], SPRITE_HIDDEN);
        screen->work->unkC4[i * 3 + 2] = createMainSprite(0x1F9, 0, 0, 0xB, 0);
        addMainSpriteFlags(screen->work->unkC4[i * 3 + 2], SPRITE_HIDDEN);
    }
}

/* Lays out the digimon's forms: makes their actors, hidden their links from
 * the second form on, and shows the icons of the forms it has had. */
void layoutDigivolveHistoryForms(struct DigivolveScreen *screen, s32 resetSelection) {
    /* match depends on the declaration order: it gives the original's
     * registers. */
    struct DigivolveOffsets offsets = data_ov006_0229f274;
    s32 i;
    s16 cursor;
    u16 kind;
    s16 x;
    s16 y;

    cursor = 0;
    for (i = 0; i < 5; i++) {
        screen->work->historyX[i] = offsets.values[i * 2];
        screen->work->historyY[i] = offsets.values[i * 2 + 1];
        if (screen->work->history[i] != -1) {
            kind                           = (u16) getSpeciesKey(screen->work->history[i]);
            x                              = screen->work->scrollX + screen->work->historyX[i];
            y                              = screen->work->scrollY + screen->work->historyY[i];
            screen->work->historyActors[i] = createMainActorInFreeSlot(kind, x, y, (u16) i);
            if (i > 0) {
                clearMainSpriteFlags(screen->work->historyLinks[i], SPRITE_HIDDEN);
            }
            clearMainSpriteFlags(screen->work->stageSprites[i], SPRITE_HIDDEN);
            if (resetSelection == 0) {
                screen->currentActor = screen->work->historyActors[i];
                screen->selected     = screen->work->historyActors[i];
                screen->species      = screen->work->history[i];
                screen->tree->cursor = cursor;
                cursor++;
            }
        } else {
            screen->work->historyActors[i] = 0xFFFF;
        }
    }
}

/* Lays out the forms selected's column can take next: removes the old actors
 * and shows the new ones. */
void layoutDigivolveNextColumn(struct DigivolveScreen *screen) {
    /* match depends on the declaration order: it gives the original's
     * registers. */
    struct DigivolveNextOffsets offsets = data_ov006_0229f254;
    s32 column;
    struct Actor *actor;
    s32 relation;
    s32 stage;
    s32 base;
    s32 i;
    s32 index;
    s32 kind;

    stage    = screen->species;
    relation = getDigivolveSelectedActorGroup(screen);
    stage    = getSpeciesStage(stage);
    column   = getSpeciesEffectiveStage(stage) + 1;
    if (column >= 5) {
        return;
    }
    if (relation == 0) {
        removeAllDigivolveNextActors(screen);
    } else if (relation == 1) {
        removeDigivolveNextActorsAfterStage(screen, stage);
    }
    actor = getMainActor(screen->selected);
    base  = column * 3;
    index = base;
    for (i = 0; i < 3; i++) {
        if (screen->work->next[index] != -1) {
            kind                       = getSpeciesKey(screen->work->next[index]);
            screen->work->nextX[index] = actor->x - screen->work->scrollX + offsets.values[i * 2];
            screen->work->nextY[index] = actor->y - screen->work->scrollY + offsets.values[i * 2 + 1];
            /* The game passes nextX for the actor's y as well. */
            screen->work->nextActors[index] =
                createMainActorInFreeSlot((u16) kind, (s16) (screen->work->scrollX + screen->work->nextX[index]),
                                          (s16) (screen->work->scrollY + screen->work->nextX[index]), (u16) (index + 5));
            screen->work->nextFrom[column] = screen->selected;
            if (column > 0) {
                clearMainSpriteFlags(screen->work->unk74[index], SPRITE_HIDDEN);
                clearMainSpriteFlags(screen->work->unkC4[index], SPRITE_HIDDEN);
            }
        } else {
            screen->work->nextActors[index] = 0xFFFF;
        }
        index++;
    }
    if (screen->work->nextActors[base] == 0xFFFF && screen->work->nextActors[base + 1] == 0xFFFF &&
        screen->work->nextActors[base + 2] == 0xFFFF) {
        screen->work->nextFrom[column] = 0xFFFF;
    }
}

/* Takes down every next form's actor and hides its sprites. */
void removeAllDigivolveNextActors(struct DigivolveScreen *screen) {
    s32 i;
    s32 j;
    s32 index;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            index = i * 3 + j;
            if (screen->work->nextActors[index] != 0xFFFF) {
                endMainActor(screen->work->nextActors[index]);
                screen->work->nextActors[index] = 0xFFFF;
                addMainSpriteFlags(screen->work->unk74[index], SPRITE_HIDDEN);
                addMainSpriteFlags(screen->work->unkC4[index], SPRITE_HIDDEN);
            }
        }
        screen->work->nextFrom[i] = 0xFFFF;
    }
}

/* Takes down the next form actors from the column after stage down and hides
 * their sprites. */
void removeDigivolveNextActorsAfterStage(struct DigivolveScreen *screen, s32 stage) {
    s16 first;
    s32 i;
    s32 j;
    s32 index;

    first = getSpeciesEffectiveStage(stage) + 1;
    for (i = first; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            index = i * 3 + j;
            if (screen->work->nextActors[index] != 0xFFFF) {
                endMainActor(screen->work->nextActors[index]);
                screen->work->nextActors[index] = 0xFFFF;
                addMainSpriteFlags(screen->work->unk74[index], SPRITE_HIDDEN);
                addMainSpriteFlags(screen->work->unkC4[index], SPRITE_HIDDEN);
            }
        }
        screen->work->nextFrom[i] = 0xFFFF;
    }
}

/* Lays out the tree's actors and sprites: the forms the digimon has had along
 * the left, the three next forms of each along the right, the cursor on the
 * form selected and the five icons of the first status window. */
void layoutDigivolveTree(struct DigivolveScreen *screen) {
    struct DigivolveWork *work;
    struct Sprite *sprite;
    struct Actor *actor;
    struct DigivolveOffsets offsets = data_ov006_0229f260;
    union Fixed16 x;
    union Fixed16 y;
    s32 i;
    s32 j;
    s32 index;

    x.value = 0;
    y.value = 0;

    for (i = 0; i < 5; i++) {
        if (screen->work->historyActors[i] != -1) {
            actor = getMainActor(screen->work->historyActors[i]);
            if (actor != NULL) {
                sprite = getMainSprite(screen->work->historyLinks[i]);
                if (sprite != NULL) {
                    sprite->x = screen->work->scrollX + screen->work->historyX[i] - 0x38;
                    sprite->y = screen->work->scrollY + screen->work->historyY[i];
                    setMainSpriteBgPriority(screen->work->historyLinks[i], 2);
                    setMainSpriteUnk1D(screen->work->historyLinks[i], 0x43);
                }
                sprite = getMainSprite(screen->work->stageSprites[i]);
                if (sprite != NULL) {
                    sprite->x = screen->work->scrollX + screen->work->historyX[i] - 0x10;
                    sprite->y = screen->work->scrollY + screen->work->historyY[i] - 8;
                    setMainSpriteBgPriority(screen->work->stageSprites[i], 2);
                    setMainSpriteUnk1D(screen->work->stageSprites[i], 0x43);
                }
                actor->x     = screen->work->scrollX + screen->work->historyX[i];
                actor->y     = screen->work->scrollY + screen->work->historyY[i];
                actor->unk80 = 2;
                actor->unk82 = 0x40;
            }
        }
        for (j = 0; j < 3; j++) {
            index = i * 3 + j;
            if (screen->work->nextActors[index] != -1) {
                actor = getMainActor(screen->work->nextActors[index]);
                if (actor != NULL) {
                    sprite = getMainSprite(screen->work->unk74[index]);
                    if (sprite != NULL) {
                        sprite->x = screen->work->scrollX + screen->work->nextX[index] - 0x10;
                        sprite->y = screen->work->scrollY + screen->work->nextY[index] + 8;
                        setMainSpriteBgPriority(screen->work->unk74[index], 2);
                        setMainSpriteUnk1D(screen->work->unk74[index], 0x43);
                    }
                    sprite = getMainSprite(screen->work->unkC4[index]);
                    if (sprite != NULL) {
                        sprite->x = screen->work->scrollX + screen->work->nextX[index] - 0x10;
                        sprite->y = screen->work->scrollY + screen->work->nextY[index] - 8;
                        setMainSpriteBgPriority(screen->work->unkC4[index], 2);
                        setMainSpriteUnk1D(screen->work->unkC4[index], 0x43);
                    }
                    actor->x     = screen->work->scrollX + screen->work->nextX[index];
                    actor->y     = screen->work->scrollY + screen->work->nextY[index];
                    actor->unk80 = 2;
                    actor->unk82 = 0x40;
                }
            }
        }
    }

    sprite = getMainSprite(screen->work->cursorSprite);
    if (sprite != NULL) {
        actor = getMainActor(screen->selected);
        if (actor != NULL) {
            sprite->x = actor->x + 0x10;
            sprite->y = actor->y - 0x20;
            clearMainSpriteFlags(screen->work->cursorSprite, 0x10);
            drawDigivolveSelectedName(screen);
            if (screen->work->nameLabel != -1) {
                x.part.whole = sprite->x + 8;
                y.part.whole = sprite->y;
                setSpriteTextPosition(screen->work->nameLabel, x, y);
            }
        }
    }

    for (i = 0; i < 5; i++) {
        sprite = getMainSprite(screen->work->unk108[i]);
        if (sprite != NULL) {
            sprite->x = screen->work->bgX + offsets.values[i * 2];
            sprite->y = screen->work->bgY + offsets.values[i * 2 + 1];
            clearMainSpriteFlags(screen->work->unk108[i], 0x10);
        }
    }
}

/* Has the name of the form selected drawn again, unless it is being drawn. */
void redrawDigivolveSelectedName(struct DigivolveScreen *screen) {
    struct DigivolveWork *work = screen->work;

    if (work->nameLabelState == 0) {
        work->nameLabelState = 10;
    }
}

/* Takes the name of the form selected down, if it is up. */
void hideDigivolveSelectedName(struct DigivolveScreen *screen) {
    s32 label = screen->work->nameLabel;

    if (label == -1) {
        return;
    }
    freeMainSpriteText(label);
    screen->work->nameLabel = -1;
}

/* Draws the name of the form selected next to the cursor, a frame after
 * taking the old one down. */
void drawDigivolveSelectedName(struct DigivolveScreen *screen) {
    void *name;
    struct Sprite *cursor;
    struct DigivolveWork *work;

    switch (screen->work->nameLabelState) {
        case 0:
            return;
        case 10:
            hideDigivolveSelectedName(screen);
            work = screen->work;
            work->nameLabelState++;
            return;
        case 11:
            name   = getSpeciesShortName(screen->species);
            cursor = getMainSprite(screen->work->cursorSprite);
            if (cursor == NULL) {
                screen->work->nameLabelState = 0;
                return;
            }
            screen->work->nameLabel =
                startMainSpriteTextTask(name, cursor->x + 8, cursor->y, 8, cursor->unk1D - 1, cursor->unk1C, 1, 0);
            screen->work->nameLabelState = 0;
            return;
    }
}

/* Where the actor selected is in the tree: 0 among the forms the digimon has
 * had, 1 among the next forms, -1 neither. */
s32 getDigivolveSelectedActorGroup(struct DigivolveScreen *screen) {
    s32 i;
    s32 j;
    s32 actor;

    actor = screen->selected;
    if (actor == 0xFFFF) {
        return -1;
    }
    for (i = 0; i < 5; i++) {
        if (actor == screen->work->historyActors[i]) {
            return 0;
        }
        for (j = 0; j < 3; j++) {
            if (actor == screen->work->nextActors[i * 3 + j]) {
                return 1;
            }
        }
    }
    return -1;
}

/* Scrolls the tree toward the actor selected, until it is in the middle of
 * the screen or the tree's edge is reached. */
void scrollDigivolveTreeToSelection(struct DigivolveScreen *screen) {
    struct Actor *actor;
    s32 doneX;
    s32 doneY;

    doneX = 0;
    doneY = 0;
    switch (screen->scroll->state) {
        case 0:
            if (screen->scroll->actor != screen->selected) {
                screen->scroll->actor = screen->selected;
                screen->scroll->state++;
            }
            break;
        case 1:
            actor                = getMainActor(screen->scroll->actor);
            screen->scroll->endX = screen->work->scrollX - (actor->x - 128);
            screen->scroll->endY = screen->work->scrollY - (actor->y - 96);
            if (screen->work->scrollX >= screen->scroll->endX) {
                screen->scroll->stepX = -6;
            } else {
                screen->scroll->stepX = 6;
            }
            if (screen->work->scrollY >= screen->scroll->endY) {
                screen->scroll->stepY = -4;
            } else {
                screen->scroll->stepY = 4;
            }
            screen->scroll->state = 10;
            break;
        case 10:
            screen->work->scrollX += screen->scroll->stepX;
            screen->work->scrollY += screen->scroll->stepY;
            if (screen->scroll->stepX < 0 &&
                (screen->work->scrollX <= screen->scroll->endX || screen->work->scrollX <= -0x100)) {
                if (screen->work->scrollX <= -0x100) {
                    screen->work->scrollX = -0x100;
                } else {
                    screen->work->scrollX = screen->scroll->endX;
                }
                doneX = 1;
            } else if (screen->scroll->stepX > 0 &&
                       (screen->work->scrollX >= screen->scroll->endX || screen->work->scrollX >= 0)) {
                if (screen->work->scrollX >= 0) {
                    screen->work->scrollX = 0;
                } else {
                    screen->work->scrollX = screen->scroll->endX;
                }
                doneX = 1;
            }
            if (screen->scroll->stepY < 0 && screen->work->scrollY <= screen->scroll->endY) {
                screen->work->scrollY = screen->scroll->endY;
                doneY                 = 1;
            } else if (screen->scroll->stepY > 0 &&
                       (screen->work->scrollY >= screen->scroll->endY || screen->work->scrollY >= 0)) {
                if (screen->work->scrollY >= 0) {
                    screen->work->scrollY = 0;
                } else {
                    screen->work->scrollY = screen->scroll->endY;
                }
                doneY = 1;
            }
            if (doneX != 0 && doneY != 0) {
                screen->scroll->state = 0;
            }
            break;
    }
    screen->work->bgX = screen->work->scrollX;
    screen->work->bgY = 0;
}

/* Whether the form selected is one the digimon itself can take next: a stage
 * up, in the column that hangs from the digimon's form. */
u8 canDigivolveToSelectedForm(struct DigivolveScreen *screen) {
    s32 stage;
    s32 targetStage;

    stage       = getSpeciesEffectiveStage(getSpeciesStage(screen->digimon->species));
    targetStage = getSpeciesEffectiveStage(getSpeciesStage(screen->species));
    /* Allocated and never used. */
    allocVramTransferData(12);
    if (stage != targetStage - 1) {
        return 0;
    }
    return screen->currentActor == screen->work->nextFrom[targetStage];
}

/* Whether the digimon meets all three conditions of the form selected. */
s32 meetsAllDigivolveConditions(struct DigivolveScreen *screen) {
    u8 met[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        met[i] = meetsDigivolveCondition(screen, i);
    }
    if (met[0] != 0 && met[1] != 0 && met[2] != 0) {
        return 1;
    }
    return 0;
}

/* Whether the digimon meets condition index (0 to 2) of digivolving into the
 * form selected: canDigivolveToSpecies reads the three conditions after each next
 * form in the record of loadDigivolutionData for the digimon's species. */
s32 meetsDigivolveCondition(struct DigivolveScreen *screen, s16 index) {
    return canDigivolveToSpecies(screen->digimon, screen->species, index);
}

/* Whether the digimon can go back to the form selected: one of the forms it
 * has had, a stage below its own, once game flag 0x84 is set. */
s32 canDigivolveBack(struct DigivolveScreen *screen) {
    s32 stage;
    s32 i;

    if (getGameFlag(0x84) == 0) {
        return 0;
    }
    stage = getSpeciesEffectiveStage(getSpeciesStage(screen->digimon->species));
    if (stage <= getSpeciesEffectiveStage(getSpeciesStage(screen->species))) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (screen->selected == screen->work->historyActors[i]) {
            return 1;
        }
    }
    return 0;
}

/* Sets up the status views of the digimon and of the form selected, and the
 * sprites and actors kept on their windows. */
void setupDigivolveStatusViews(struct DigivolveScreen *screen) {
    struct DigivolveStatViewParams params;
    u16 unk30;

    params.window  = screen->statusWindow;
    params.x       = 1;
    params.y       = 3;
    params.digimon = screen->digimon;
    params.unkC    = 0xD;
    params.unkE    = 0xE;
    params.unk10   = 5;
    params.unk12   = 1;
    params.unk14   = 0;
    params.unk16   = 0;
    params.unk18   = 1;
    setupDigivolveStatView(0, &params);
    params.window = screen->previewWindow;
    params.x      = 1;
    params.y      = 3;
    if (screen->currentActor == screen->selected) {
        params.digimon = screen->digimon;
    } else if (canDigivolveToSelectedForm(screen)) {
        memcpy(&screen->work->preview, screen->digimon, 0x180);
        digivolveDigimon(&screen->work->preview, screen->species, (s16 *) &unk30);
        params.digimon                             = &screen->work->preview;
        *(struct ShortName *) params.digimon->name = *(struct ShortName *) getSpeciesShortName(screen->species);
    } else if (canDigivolveBack(screen)) {
        memcpy(&screen->work->preview, screen->digimon, 0x180);
        convertDigimonSpecies(&screen->work->preview, screen->species, (s16 *) &unk30);
        params.digimon                             = &screen->work->preview;
        *(struct ShortName *) params.digimon->name = *(struct ShortName *) getSpeciesShortName(screen->species);
    } else {
        buildDigimonRecord(screen->species, &screen->work->preview);
        screen->work->preview.expCurve = 0xFF;
        screen->work->preview.unk1D    = 0xFF;
        params.digimon                 = &screen->work->preview;
    }
    params.unkC  = 0xD;
    params.unkE  = 0xE;
    params.unk10 = 5;
    params.unk12 = 1;
    params.unk14 = 0;
    params.unk16 = 0x29;
    params.unk18 = 1;
    setupDigivolveStatView(1, &params);
    screen->work->unk13C = createSubSprite(0x209, 0, 0, 0xC, 0);
    screen->work->unk140 = createSubSprite(0x20A, 0, 0, 0xC, 0);
    screen->work->unk144 = createSubSprite(0x20C, 0, 0, 0xC, 0);
    addSubSpriteFlags(screen->work->unk144, SPRITE_HIDDEN);
    screen->work->unk148      = createSubSprite(0x20B, 0, 0, 0xC, 0);
    screen->work->actor       = createSubActorInFreeSlot((u16) getSpeciesKey(screen->digimon->species), 0, 0, 0);
    screen->work->targetActor = createSubActorInFreeSlot((u16) getSpeciesKey(screen->species), 0, 0, 1);
    screen->work->unk154      = createSubSprite(0x1FC, 0, 0, 0xA, 0);
    addSubSpriteFlags(screen->work->unk154, SPRITE_HIDDEN);
    screen->work->unk158 = createSubSprite(0x1FD, 0, 0, 0xA, 0);
    addSubSpriteFlags(screen->work->unk158, SPRITE_HIDDEN);
}

/* Shows the form selected: its status view's numbers, its actor and its text,
 * and the two marks of whether it can be reached from the digimon. */
void showDigivolveSelectedForm(struct DigivolveScreen *screen) {
    struct Digimon *digimon;
    u16 unk30;

    if (screen->currentActor == screen->selected) {
        digimon = screen->digimon;
    } else if (canDigivolveToSelectedForm(screen)) {
        memcpy(&screen->work->preview, screen->digimon, 0x180);
        digivolveDigimon(&screen->work->preview, screen->species, (s16 *) &unk30);
        digimon                             = &screen->work->preview;
        *(struct ShortName *) digimon->name = *(struct ShortName *) getSpeciesShortName(screen->species);
    } else if (canDigivolveBack(screen)) {
        memcpy(&screen->work->preview, screen->digimon, 0x180);
        convertDigimonSpecies(&screen->work->preview, screen->species, (s16 *) &unk30);
        digimon                             = &screen->work->preview;
        *(struct ShortName *) digimon->name = *(struct ShortName *) getSpeciesShortName(screen->species);
    } else {
        buildDigimonRecord(screen->species, &screen->work->preview);
        screen->work->preview.expCurve = 0xFF;
        screen->work->preview.unk1D    = 0xFF;
        digimon                        = &screen->work->preview;
    }
    updateDigivolveStatNumbers(1, digimon);
    createSubActor((u16) getSpeciesKey(screen->species), 0, 0, 1, screen->work->targetActor);
    drawDigivolveConditions(screen);
    if (canDigivolveToSelectedForm(screen)) {
        if (meetsAllDigivolveConditions(screen)) {
            clearSubSpriteFlags(screen->work->unk154, SPRITE_HIDDEN);
            addSubSpriteFlags(screen->work->unk158, SPRITE_HIDDEN);
            return;
        }
        addSubSpriteFlags(screen->work->unk154, SPRITE_HIDDEN);
        clearSubSpriteFlags(screen->work->unk158, SPRITE_HIDDEN);
        return;
    }
    addSubSpriteFlags(screen->work->unk154, SPRITE_HIDDEN);
    addSubSpriteFlags(screen->work->unk158, SPRITE_HIDDEN);
}

/* Keeps the sprites and the actors of the status windows on the windows. */
void updateDigivolvePanelAttachments(struct DigivolveScreen *screen) {
    struct Window *status;
    struct Window *preview;
    struct Sprite *sprite;
    struct Actor *actor;

    if (screen->statusWindow == 0xFF || screen->previewWindow == 0xFF) {
        return;
    }
    status  = getWindow(screen->statusWindow);
    preview = getWindow(screen->previewWindow);

    sprite = getSubSprite(screen->work->unk13C);
    if (sprite != NULL) {
        sprite->x = (status->x + 5) * 8;
        sprite->y = (status->y + 1) * 8;
    }
    actor = getSubActor(screen->work->actor);
    if (actor != NULL) {
        actor->x     = (status->x + 3) * 8;
        actor->y     = (status->y + 3) * 8;
        actor->unk80 = 1;
    }

    sprite = getSubSprite(screen->work->unk140);
    if (sprite != NULL) {
        sprite->x = (preview->x + 1) * 8;
        sprite->y = (preview->y + 1) * 8;
    }
    sprite = getSubSprite(screen->work->unk144);
    if (sprite != NULL) {
        sprite->x = (preview->x + 1) * 8;
        sprite->y = (preview->y + 1) * 8;
    }
    sprite = getSubSprite(screen->work->unk148);
    if (sprite != NULL) {
        sprite->x = (preview->x + 1) * 8;
        sprite->y = (preview->y + 7) * 8;
    }
    actor = getSubActor(screen->work->targetActor);
    if (actor != NULL) {
        actor->x     = (preview->x + 12) * 8;
        actor->y     = (preview->y + 3) * 8;
        actor->unk80 = 1;
    }
    sprite = getSubSprite(screen->work->unk154);
    if (sprite != NULL) {
        sprite->x = (preview->x + 10) * 8;
        sprite->y = (preview->y + 7) * 8;
    }
    sprite = getSubSprite(screen->work->unk158);
    if (sprite != NULL) {
        sprite->x = (preview->x + 10) * 8;
        sprite->y = (preview->y + 7) * 8;
    }
}

/* Shows the two status panels comparing the digimon with the form selected;
 * degenerate is 1 when that form is below the digimon in its tree. */
void showDigivolveComparisonPanels(struct DigivolveScreen *screen, s32 degenerate) {
    struct DigivolvePanelParams params;
    u16 unk30;

    params.window    = screen->statusWindow;
    params.x         = 1;
    params.y         = 8;
    params.digimon   = screen->digimon;
    params.unk16     = 0xB;
    params.modes[0]  = 0;
    params.modes[1]  = 0;
    params.modes[2]  = 0;
    params.modes[3]  = 0;
    params.modes[4]  = 0;
    params.unk18     = 1;
    params.bg        = 0;
    params.tile      = 0x52;
    params.textFlags = 9;
    showDigivolvePanel(0, &params);
    params.window = screen->previewWindow;
    params.x      = 1;
    params.y      = 8;
    if (screen->currentActor == screen->selected) {
        params.digimon = screen->digimon;
    } else {
        memcpy(&screen->work->preview, screen->digimon, 0x180);
        if (degenerate != 0) {
            convertDigimonSpecies(&screen->work->preview, screen->species, (s16 *) &unk30);
            *(struct ShortName *) screen->work->preview.name = *(struct ShortName *) getSpeciesShortName(screen->species);
        } else {
            digivolveDigimon(&screen->work->preview, screen->species, (s16 *) &unk30);
            *(struct ShortName *) screen->work->preview.name = *(struct ShortName *) getSpeciesShortName(screen->species);
        }
        params.digimon = &screen->work->preview;
    }
    params.unk16 = 0xB;
    if (params.digimon->attack > screen->digimon->attack) {
        params.modes[0] = 1;
    } else if (params.digimon->attack < screen->digimon->attack) {
        params.modes[0] = 2;
    } else {
        params.modes[0] = 0;
    }
    if (params.digimon->defense > screen->digimon->defense) {
        params.modes[1] = 1;
    } else if (params.digimon->defense < screen->digimon->defense) {
        params.modes[1] = 2;
    } else {
        params.modes[1] = 0;
    }
    if (params.digimon->spirit > screen->digimon->spirit) {
        params.modes[2] = 1;
    } else if (params.digimon->spirit < screen->digimon->spirit) {
        params.modes[2] = 2;
    } else {
        params.modes[2] = 0;
    }
    if (params.digimon->speed > screen->digimon->speed) {
        params.modes[3] = 1;
    } else if (params.digimon->speed < screen->digimon->speed) {
        params.modes[3] = 2;
    } else {
        params.modes[3] = 0;
    }
    if (params.digimon->maxLevel > screen->digimon->maxLevel) {
        params.modes[4] = 1;
    } else if (params.digimon->maxLevel < screen->digimon->maxLevel) {
        params.modes[4] = 2;
    } else {
        params.modes[4] = 0;
    }
    params.unk18     = 1;
    params.bg        = 0;
    params.tile      = 0x70;
    params.textFlags = 9;
    showDigivolvePanel(1, &params);
    clearSubSpriteFlags(screen->work->unk13C, SPRITE_HIDDEN);
    if (degenerate == 0) {
        addSubSpriteFlags(screen->work->unk140, SPRITE_HIDDEN);
        clearSubSpriteFlags(screen->work->unk144, SPRITE_HIDDEN);
    }
    addSubSpriteFlags(screen->work->unk148, SPRITE_HIDDEN);
}

/* Draws the texts of the three digivolution conditions of the form selected
 * in the preview window, freeing their old text windows first. */
void drawDigivolveConditions(struct DigivolveScreen *screen) {
    struct TextWindow *window;
    u16 *text;
    s32 total;
    s32 lines;
    s32 prevLines;

    fillWindowMap24(screen->previewWindow, 1, 9, 0xD, 6, 0);
    redrawWindow(screen->previewWindow);
    if (screen->work->texts[0].width != 0 && screen->work->texts[0].height != 0) {
        freeWindowImage(&screen->work->texts[0]);
        memset(&screen->work->texts[0], 0, sizeof(struct TextWindow));
    }
    if (screen->work->texts[1].width != 0 && screen->work->texts[1].height != 0) {
        freeWindowImage(&screen->work->texts[1]);
        memset(&screen->work->texts[1], 0, sizeof(struct TextWindow));
    }
    if (screen->work->texts[2].width != 0 && screen->work->texts[2].height != 0) {
        freeWindowImage(&screen->work->texts[2]);
        memset(&screen->work->texts[2], 0, sizeof(struct TextWindow));
    }
    total  = 0;
    window = &screen->work->texts[0];
    if (meetsDigivolveCondition(screen, 0)) {
        setTextFlag80();
    } else {
        setTextFlag40();
    }
    text = formatDigivolveConditionText(screen, 0);
    if (text != NULL && text[0] != 0xFFFF) {
        lines          = countTextLines(text);
        window->unk4   = 0;
        window->unkA   = 0x53;
        window->font   = 2;
        window->width  = 0xD;
        window->height = lines * 2;
        window->unk1C  = allocVramTransferData(lines * 0x340);
        window->unk20  = allocVramTransferData(lines * 0x34);
        window->flags  = 1;
        initTextCanvas(window);
        printTextToCanvas(window, text, 0, 0x270F);
        drawWindowPictureBg2(window, 1, 9, screen->previewWindow);
        total += lines;
    }
    if (meetsDigivolveCondition(screen, 0)) {
        clearTextFlag80();
    } else {
        clearTextFlag40();
    }
    window = &screen->work->texts[1];
    if (meetsDigivolveCondition(screen, 1)) {
        setTextFlag80();
    } else {
        setTextFlag40();
    }
    text = formatDigivolveConditionText(screen, 1);
    if (text != NULL && text[0] != 0xFFFF) {
        prevLines      = countTextLines(text);
        window->unk4   = 0;
        window->unkA   = 0x53 + total * 0x1A;
        window->font   = 2;
        window->width  = 0xD;
        window->height = prevLines * 2;
        window->unk1C  = allocVramTransferData(prevLines * 0x340);
        window->unk20  = allocVramTransferData(prevLines * 0x34);
        window->flags  = 1;
        initTextCanvas(window);
        printTextToCanvas(window, text, 0, 0x270F);
        drawWindowPictureBg2(window, 1, 9 + total * 2, screen->previewWindow);
        total += prevLines;
    }
    if (meetsDigivolveCondition(screen, 1)) {
        clearTextFlag80();
    } else {
        clearTextFlag40();
    }
    window = &screen->work->texts[2];
    if (meetsDigivolveCondition(screen, 2)) {
        setTextFlag80();
    } else {
        setTextFlag40();
    }
    text = formatDigivolveConditionText(screen, 2);
    if (text != NULL && text[0] != 0xFFFF) {
        lines         = countTextLines(text);
        window->unk4  = 0;
        window->unkA  = 0x53 + total * 0x1A;
        window->font  = 2;
        window->width = 0xD;
        /* The game uses the second text's line count for this text's height. */
        window->height = prevLines * 2;
        window->unk1C  = allocVramTransferData(lines * 0x340);
        window->unk20  = allocVramTransferData(lines * 0x34);
        window->flags  = 1;
        initTextCanvas(window);
        printTextToCanvas(window, text, 0, 0x270F);
        drawWindowPictureBg2(window, 1, 9 + total * 2, screen->previewWindow);
    }
    if (meetsDigivolveCondition(screen, 2)) {
        clearTextFlag80();
    } else {
        clearTextFlag40();
    }
    clearSubSpriteFlags(screen->work->unk13C, SPRITE_HIDDEN);
    clearSubSpriteFlags(screen->work->unk140, SPRITE_HIDDEN);
    addSubSpriteFlags(screen->work->unk144, SPRITE_HIDDEN);
    clearSubSpriteFlags(screen->work->unk148, SPRITE_HIDDEN);
}

/* The text of condition index (0 to 2) for digivolving into the form the
 * selected actor is next from: one of snk_hlp.sdb's 24 conditions with its
 * value formatted. */
u16 *formatDigivolveConditionText(struct DigivolveScreen *screen, s32 index) {
    struct DigivolutionRecord *record;
    struct DigivolveCondition *condition;
    struct Actor *actor;
    void *buffer;
    void *name;
    s32 i;
    s32 stage;
    s32 species;

    stage = getSpeciesEffectiveStage(getSpeciesStage(screen->species));
    actor = getMainActor(screen->work->nextFrom[stage]);
    if (actor == NULL) {
        return NULL;
    }
    species   = findSpeciesByKey(actor->kind);
    record    = (struct DigivolutionRecord *) loadDigivolutionData(species);
    condition = NULL;
    for (i = 0; i < 3; i++) {
        if (record->nextSpecies[i] == screen->species) {
            condition = &record->conditions[i][index];
            break;
        }
    }
    if (condition == NULL) {
        return NULL;
    }
    switch (condition->type) {
        case 0:
            return getFormattedSkillHelpText((s16) condition->type, NULL, NULL, NULL);
        case 1:
            buffer = allocVramTransferData(6);
            formatNumber(condition->value, 2, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 2:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 3:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 4:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 5:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 6:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 7:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 8:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 9:
            buffer = allocVramTransferData(0xC);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 10:
            buffer = allocVramTransferData(0xE);
            formatNumber(condition->value * 10, 5, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 11:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 12:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 13:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 14:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 15:
        case 16:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 17:
        case 18:
            buffer = allocVramTransferData(8);
            formatNumber(condition->value, 3, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
        case 19:
            name = getItemName(condition->value);
            return getFormattedSkillHelpText((s16) condition->type, name, NULL, NULL);
        case 20:
            name = getSpeciesShortName(condition->value);
            return getFormattedSkillHelpText((s16) condition->type, name, NULL, NULL);
        case 21:
            name = getSpeciesShortName(condition->value);
            return getFormattedSkillHelpText((s16) condition->type, name, NULL, NULL);
        case 22:
            return NULL;
        case 23:
            buffer = allocVramTransferData(6);
            formatNumber(condition->value, 2, buffer, 0);
            return getFormattedSkillHelpText((s16) condition->type, buffer, NULL, NULL);
    }
    return NULL;
}

/* Frees the screen's text windows, those allocated, and clears a rectangle of
 * 13 by 6 tiles of the preview window (fillWindowMap24). */
void clearDigivolvePreviewText(struct DigivolveScreen *screen) {
    if (screen->work->texts[0].width != 0 && screen->work->texts[0].height != 0) {
        freeWindowImage(&screen->work->texts[0]);
        memset(&screen->work->texts[0], 0, sizeof(struct TextWindow));
    }
    if (screen->work->texts[1].width != 0 && screen->work->texts[1].height != 0) {
        freeWindowImage(&screen->work->texts[1]);
        memset(&screen->work->texts[1], 0, sizeof(struct TextWindow));
    }
    if (screen->work->texts[2].width != 0 && screen->work->texts[2].height != 0) {
        freeWindowImage(&screen->work->texts[2]);
        memset(&screen->work->texts[2], 0, sizeof(struct TextWindow));
    }
    fillWindowMap24(screen->previewWindow, 1, 9, 0xD, 6, 0);
    redrawWindow(screen->previewWindow);
}

/* Draws text 0xF in a text window of 20 by 4 tiles at tile (9, 2), then frees
 * the window. */
void drawDigivolveHeaderText(void) {
    struct TextWindow window;
    void *text;

    text = getMenuHelpText(0xF);
    setTextFlag80();
    window.width  = 20;
    window.height = 4;
    window.unk4   = 0;
    window.unkA   = 0x380;
    window.font   = 2;
    window.unk1C  = allocVramTransferData(window.width * window.height * 32);
    window.unk20  = allocVramTransferData(window.width * window.height * 2);
    window.flags  = 1;
    initTextCanvas(&window);
    printTextToCanvas(&window, text, 0, 9999);
    drawWindowImage(9, 2, &window);
    if (window.width != 0 && window.height != 0) {
        freeWindowImage(&window);
        CLEAR(&window, sizeof(window));
    }
    clearTextFlag80();
}

/* Sets up one of the screen's two stat views (index 0 the digimon's, 1 the
 * form selected's): its window, sprites, number sprites and text windows. */
void setupDigivolveStatView(s32 index, struct DigivolveStatViewParams *params) {
    struct DigivolveStatView *view;
    struct Window *window;
    struct NumberSprite *number;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    view = &DIGIVOLVE_SCREEN->work->views[index];
    if (view->flags & 1) {
        return;
    }
    view->window      = params->window;
    view->flags       = 3;
    view->x           = params->x;
    view->y           = params->y;
    view->digimon     = params->digimon;
    view->unk10       = params->unkC;
    view->unk18       = params->unkE;
    view->unk1A       = params->unk10;
    view->unk1C       = params->unk12;
    view->unk1E       = params->unk14;
    view->unk20       = params->unk16;
    view->screenFlags = params->unk18;
    view->unk24       = 0x29;
    memset(&view->texts[0], 0, sizeof(struct TextWindow));
    memset(&view->texts[1], 0, sizeof(struct TextWindow));
    memset(&view->texts[2], 0, sizeof(struct TextWindow));
    memset(&view->texts[3], 0, sizeof(struct TextWindow));
    window = getWindow(view->window);
    if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
        view->sprite =
            createSubSprite(0x3C9, (s16) ((window->x + view->x) * 8), (s16) ((window->y + (view->y + 1)) * 8), view->unk10, 0);
        setSubSpriteBgPriority(view->sprite, view->unk1C);
        addSubSpriteFlags(view->sprite, SPRITE_HIDDEN);
        view->sprite2 = createSubDigimonIconSprite(0, (s16) ((window->x + view->x) * 8),
                                                   (s16) ((window->y + (view->y + 6)) * 8), view->unk18, 0xFFFF);
        setSubSpriteBgPriority(view->sprite2, view->unk1C);
        addSubSpriteFlags(view->sprite2, SPRITE_HIDDEN);
    } else {
        view->sprite = createMainSprite(0x3C9, (s16) ((window->x + view->x) * 8), (s16) ((window->y + (view->y + 1)) * 8),
                                        view->unk10, 0);
        setMainSpriteBgPriority(view->sprite, view->unk1C);
        addMainSpriteFlags(view->sprite, SPRITE_HIDDEN);
        view->sprite2 = createMainDigimonIconSprite(0, (s16) ((window->x + view->x) * 8),
                                                    (s16) ((window->y + (view->y + 6)) * 8), view->unk18, 0xFFFF);
        setMainSpriteBgPriority(view->sprite2, view->unk1C);
        addMainSpriteFlags(view->sprite2, SPRITE_HIDDEN);
    }
    number          = &view->numbers[0];
    number->unk00   = 0;
    number->unk01   = (u8) view->unk1E;
    number->unk02   = view->unk20 + 0x1B;
    number->palette = (u8) view->unk1A;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = view->digimon != NULL ? view->digimon->hp : 0;
    number->unk0C   = 0;
    number->unk10   = view->digimon != NULL ? view->digimon->maxHp : 0;
    if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
        initNumberSpriteAlt(number);
    } else {
        initNumberSprite(number);
    }
    number          = &view->numbers[1];
    number->unk00   = 1;
    number->unk01   = (u8) view->unk1E;
    number->unk02   = view->unk20 + 0x26;
    number->palette = (u8) view->unk1A;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = view->digimon != NULL ? view->digimon->mp : 0;
    number->unk0C   = 0;
    number->unk10   = view->digimon != NULL ? view->digimon->maxMp : 0;
    if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
        initNumberSpriteAlt(number);
    } else {
        initNumberSprite(number);
    }
}

/* Updates the number sprites of a stat view from a digimon's HP and MP. */
void updateDigivolveStatNumbers(s16 index, struct Digimon *digimon) {
    struct DigivolveStatView *view;
    struct NumberSprite *number;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    view = &DIGIVOLVE_SCREEN->work->views[index];
    if (!(view->flags & 1)) {
        return;
    }
    view->flags |= 2;
    view->digimon   = digimon;
    number          = &view->numbers[0];
    number->unk00   = 0;
    number->unk01   = (u8) view->unk1E;
    number->unk02   = view->unk20 + 0x1B;
    number->palette = (u8) view->unk1A;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = view->digimon != NULL ? view->digimon->hp : 0;
    number->unk0C   = 0;
    number->unk10   = view->digimon != NULL ? view->digimon->maxHp : 0;
    number          = &view->numbers[1];
    number->unk00   = 1;
    number->unk01   = (u8) view->unk1E;
    number->unk02   = view->unk20 + 0x26;
    number->palette = (u8) view->unk1A;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = view->digimon != NULL ? view->digimon->mp : 0;
    number->unk0C   = 0;
    number->unk10   = view->digimon != NULL ? view->digimon->maxMp : 0;
}

/* Updates the digivolution screen's two stat views: places their sprites and
 * redraws the labels and numbers of the views marked changed. */
void updateDigivolveStatViews(void) {
    struct DigivolveStatView *view;
    struct Window *window;
    struct Sprite *sprite;
    struct TextWindow *text;
    u16 *buffer;
    u8 *name;
    s32 i;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        view = &DIGIVOLVE_SCREEN->work->views[i];
        if (!(view->flags & 1)) {
            continue;
        }
        if (view->digimon == NULL) {
            if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
                addSubSpriteFlags(view->sprite, SPRITE_HIDDEN);
                addSubSpriteFlags(view->sprite2, SPRITE_HIDDEN);
            } else {
                addMainSpriteFlags(view->sprite, SPRITE_HIDDEN);
                addMainSpriteFlags(view->sprite2, SPRITE_HIDDEN);
            }
        } else if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
            clearSubSpriteFlags(view->sprite, SPRITE_HIDDEN);
            clearSubSpriteFlags(view->sprite2, SPRITE_HIDDEN);
        } else {
            clearMainSpriteFlags(view->sprite, SPRITE_HIDDEN);
            clearMainSpriteFlags(view->sprite2, SPRITE_HIDDEN);
        }
        if (view->window == 0xFF) {
            if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(view->sprite);
            } else {
                sprite = getMainSprite(view->sprite);
            }
            if (sprite != NULL) {
                sprite->x = view->x * TILE_SIZE;
                sprite->y = (view->y - 1) * TILE_SIZE;
            }
            if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(view->sprite2);
            } else {
                sprite = getMainSprite(view->sprite2);
            }
            if (sprite != NULL) {
                sprite->x = (view->x + 9) * TILE_SIZE;
                sprite->y = (view->y + 2) * TILE_SIZE;
            }
        } else {
            window = getWindow(view->window);
            if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(view->sprite);
            } else {
                sprite = getMainSprite(view->sprite);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + view->x) * TILE_SIZE;
                sprite->y = (window->y + (view->y - 1)) * TILE_SIZE;
            }
            if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(view->sprite2);
            } else {
                sprite = getMainSprite(view->sprite2);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + (view->x + 9)) * TILE_SIZE;
                sprite->y = (window->y + (view->y + 2)) * TILE_SIZE;
            }
        }
        if (!(view->flags & 2)) {
            continue;
        }
        view->flags &= ~2;
        fillWindowMap24(view->window, view->x, view->y, 0xD, 4, 0);
        if (view->digimon == NULL) {
            redrawWindow(view->window);
            return;
        }
        if (view->screenFlags & PANEL_ON_SUB_SCREEN) {
            setSubDigimonIconAnim(view->digimon->unk1A, (u16) view->sprite2);
        } else {
            setMainDigimonIconAnim(view->digimon->unk1A, (u16) view->sprite2);
        }
        drawNumberInWindow(&view->numbers[0], (s16) (view->x + 2), (s16) (view->y + 2), view->window);
        drawNumberInWindow(&view->numbers[1], (s16) (view->x + 9), (s16) (view->y + 2), view->window);
        if (view->texts[1].width != 0 && view->texts[1].height != 0) {
            freeWindowImage(&view->texts[1]);
            memset(&view->texts[1], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(6);
        formatNumber(view->digimon->level, 2, buffer, 0);
        text         = &view->texts[1];
        text->unk4   = (u16) view->unk1E;
        text->unkA   = (u16) (view->unk20 + 1);
        text->font   = 5;
        text->width  = 3;
        text->height = 1;
        text->unk1C  = allocVramTransferData(0x60);
        text->unk20  = allocVramTransferData(6);
        text->flags  = view->screenFlags;
        initTextCanvas(text);
        printTextToCanvas(text, buffer, 0, 0x270F);
        drawWindowPictureBg2(text, (s16) (view->x + 0xC), (s16) (view->y + 1), view->window);
        if (view->texts[1].width != 0 && view->texts[1].height != 0) {
            freeWindowImage(&view->texts[1]);
            memset(&view->texts[1], 0, sizeof(struct TextWindow));
        }
        name         = view->digimon->name;
        text         = &view->texts[1];
        text->unk4   = (u16) view->unk1E;
        text->unkA   = (u16) (view->unk20 + 4);
        text->font   = 1;
        text->width  = 8;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0x200);
        text->unk20  = allocVramTransferData(0x20);
        text->flags  = view->screenFlags;
        initTextCanvas(text);
        printTextToCanvas(text, name, 0, 0x270F);
        drawWindowPictureBg2(text, view->x, view->y, view->window);
        if (view->texts[2].width != 0 && view->texts[2].height != 0) {
            freeWindowImage(&view->texts[2]);
            memset(&view->texts[2], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(0xE);
        formatNumber(view->digimon->hp, 4, buffer, 0);
        buffer[4] = 0xB;
        formatNumber(view->digimon->maxHp, 4, buffer + 5, 0);
        text         = &view->texts[2];
        text->unk4   = (u16) view->unk1E;
        text->unkA   = (u16) (view->unk20 + 0x14);
        text->font   = 4;
        text->width  = 7;
        text->height = 1;
        text->unk1C  = allocVramTransferData(0xE0);
        text->unk20  = allocVramTransferData(0xE);
        text->flags  = view->screenFlags;
        initTextCanvas(text);
        printTextToCanvas(text, buffer, 0, 0x270F);
        drawWindowPictureBg2(text, view->x, (s16) (view->y + 3), view->window);
        if (view->texts[3].width != 0 && view->texts[3].height != 0) {
            freeWindowImage(&view->texts[3]);
            memset(&view->texts[3], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(0xE);
        formatNumber(view->digimon->mp, 4, buffer, 0);
        buffer[4] = 0xB;
        formatNumber(view->digimon->maxMp, 4, buffer + 5, 0);
        text         = &view->texts[3];
        text->unk4   = (u16) view->unk1E;
        text->unkA   = (u16) (view->unk20 + 0x1F);
        text->font   = 4;
        text->width  = 7;
        text->height = 1;
        text->unk1C  = allocVramTransferData(0xE0);
        text->unk20  = allocVramTransferData(0xE);
        text->flags  = view->screenFlags;
        initTextCanvas(text);
        printTextToCanvas(text, buffer, 0, 0x270F);
        drawWindowPictureBg2(text, (s16) (view->x + 7), (s16) (view->y + 3), view->window);
    }
}

/* Shows one of the digivolution screen's status panels from params. */
void showDigivolvePanel(s32 index, struct DigivolvePanelParams *params) {
    struct DigivolvePanel *panel;
    struct Window *window;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    panel = &DIGIVOLVE_SCREEN->work->panels[index];
    if (panel->flags & 1) {
        return;
    }
    panel->window              = params->window;
    panel->flags               = 3;
    panel->x                   = params->x;
    panel->y                   = params->y;
    panel->digimon             = params->digimon;
    panel->modes[0]            = params->modes[0];
    panel->modes[1]            = params->modes[1];
    panel->modes[2]            = params->modes[2];
    panel->modes[3]            = params->modes[3];
    panel->modes[4]            = params->modes[4];
    ((u16 *) &panel->unk1C)[0] = params->unk16;
    ((u16 *) &panel->unk1C)[1] = params->unk18;
    panel->bg                  = params->bg;
    panel->tile                = params->tile;
    panel->textFlags           = params->textFlags;
    *(s16 *) panel->unk26      = 0x29;
    memset(&panel->texts[0], 0, sizeof(struct TextWindow));
    memset(&panel->texts[1], 0, sizeof(struct TextWindow));
    memset(&panel->texts[2], 0, sizeof(struct TextWindow));
    memset(&panel->texts[3], 0, sizeof(struct TextWindow));
    memset(&panel->texts[4], 0, sizeof(struct TextWindow));
    window = getWindow(panel->window);
    if (panel->textFlags & 1) {
        panel->sprite = createSubSprite(0x3C0, (s16) ((window->x + panel->x) * 8), (s16) ((window->y + panel->y) * 8),
                                        ((u16 *) &panel->unk1C)[0], 0);
        setSubSpriteBgPriority(panel->sprite, ((u16 *) &panel->unk1C)[1]);
        addSubSpriteFlags(panel->sprite, 0x10);
        return;
    }
    panel->sprite = createMainSprite(0x3C0, (s16) ((window->x + panel->x) * 8), (s16) ((window->y + panel->y) * 8),
                                     ((u16 *) &panel->unk1C)[0], 0);
    setMainSpriteBgPriority(panel->sprite, ((u16 *) &panel->unk1C)[1]);
    addMainSpriteFlags(panel->sprite, 0x10);
}

/* Redraws the window of one of the digivolution screen's status panels. */
void redrawDigivolvePanelWindow(s16 index) {
    struct DigivolvePanel *panel;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    panel = &DIGIVOLVE_SCREEN->work->panels[index];
    if (!(panel->flags & 1)) {
        return;
    }
    fillWindowMap24(panel->window, panel->x, panel->y, 9, 0xA, 0);
    redrawWindow(panel->window);
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        freeWindowImage(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(struct TextWindow));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        freeWindowImage(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(struct TextWindow));
    }
    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        freeWindowImage(&panel->texts[2]);
        memset(&panel->texts[2], 0, sizeof(struct TextWindow));
    }
    if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
        freeWindowImage(&panel->texts[3]);
        memset(&panel->texts[3], 0, sizeof(struct TextWindow));
    }
    if (panel->texts[4].width != 0 && panel->texts[4].height != 0) {
        freeWindowImage(&panel->texts[4]);
        memset(&panel->texts[4], 0, sizeof(struct TextWindow));
    }
    memset(panel, 0, sizeof(struct DigivolvePanel));
}

/* Frees the sprite of one of the digivolution screen's two status panels. */
void freeDigivolvePanelSprite(s16 index) {
    struct DigivolvePanel *panel;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    panel = &DIGIVOLVE_SCREEN->work->panels[index];
    if (!(panel->flags & 1)) {
        return;
    }
    if (panel->textFlags & 1) {
        freeSubSprite(panel->sprite);
    } else {
        freeMainSprite(panel->sprite);
    }
}

/* Draws the two stat panels of the digivolution screen: each panel's sprite on
 * its window and, when the panel is marked for redrawing, its Digimon's five
 * stats as text windows. */
void drawDigivolveStatPanels(void) {
    struct DigivolvePanel *panel;
    struct Window *window;
    struct Sprite *sprite;
    struct TextWindow *text;
    u16 *buffer;
    s32 i;

    if (DIGIVOLVE_SCREEN == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        panel = &DIGIVOLVE_SCREEN->work->panels[i];
        if ((panel->flags & 1) == 0) {
            continue;
        }
        if (panel->digimon == NULL) {
            if ((panel->textFlags & 1) != 0) {
                addSubSpriteFlags(panel->sprite, 0x10);
            } else {
                addMainSpriteFlags(panel->sprite, 0x10);
            }
        } else if ((panel->textFlags & 1) != 0) {
            clearSubSpriteFlags(panel->sprite, 0x10);
        } else {
            clearMainSpriteFlags(panel->sprite, 0x10);
        }
        if (panel->window == 0xFF) {
            if ((panel->textFlags & 1) != 0) {
                sprite = getSubSprite(panel->sprite);
            } else {
                sprite = getMainSprite(panel->sprite);
            }
            if (sprite != NULL) {
                sprite->x = panel->x * 8;
                sprite->y = panel->y * 8;
            }
        } else {
            window = getWindow(panel->window);
            if ((panel->textFlags & 1) != 0) {
                sprite = getSubSprite(panel->sprite);
            } else {
                sprite = getMainSprite(panel->sprite);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + panel->x) * 8;
                sprite->y = (window->y + panel->y) * 8;
            }
        }
        if ((panel->flags & 2) == 0) {
            continue;
        }
        panel->flags &= ~2;
        fillWindowMap24(panel->window, panel->x, panel->y, 9, 10, 0);
        if (panel->digimon == NULL) {
            redrawWindow(panel->window);
            return;
        }
        setDigivolveTextModeFlag(panel->modes[0]);
        if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
            freeWindowImage(&panel->texts[0]);
            memset(&panel->texts[0], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(8);
        formatNumber(panel->digimon->attack, 3, buffer, 0);
        text         = &panel->texts[0];
        text->unk4   = panel->bg;
        text->unkA   = panel->tile + 1;
        text->font   = 2;
        text->width  = 3;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0xC0);
        text->unk20  = allocVramTransferData(0xC);
        text->flags  = panel->textFlags;
        initTextCanvas(text);
        printTextToCanvas(text, buffer, 0, 9999);
        drawWindowPictureBg2(text, (s16) (panel->x + 5), panel->y, panel->window);
        clearDigivolveTextModeFlag(panel->modes[0]);
        setDigivolveTextModeFlag(panel->modes[1]);
        if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
            freeWindowImage(&panel->texts[1]);
            memset(&panel->texts[1], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(8);
        formatNumber(panel->digimon->defense, 3, buffer, 0);
        text         = &panel->texts[1];
        text->unk4   = panel->bg;
        text->unkA   = panel->tile + 7;
        text->font   = 2;
        text->width  = 3;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0xC0);
        text->unk20  = allocVramTransferData(0xC);
        text->flags  = panel->textFlags;
        initTextCanvas(text);
        printTextToCanvas(text, buffer, 0, 9999);
        drawWindowPictureBg2(text, (s16) (panel->x + 5), (s16) (panel->y + 2), panel->window);
        clearDigivolveTextModeFlag(panel->modes[1]);
        setDigivolveTextModeFlag(panel->modes[2]);
        if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
            freeWindowImage(&panel->texts[2]);
            memset(&panel->texts[2], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(8);
        formatNumber(panel->digimon->spirit, 3, buffer, 0);
        text         = &panel->texts[2];
        text->unk4   = panel->bg;
        text->unkA   = panel->tile + 13;
        text->font   = 2;
        text->width  = 3;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0xC0);
        text->unk20  = allocVramTransferData(0xC);
        text->flags  = panel->textFlags;
        initTextCanvas(text);
        printTextToCanvas(text, buffer, 0, 9999);
        drawWindowPictureBg2(text, (s16) (panel->x + 5), (s16) (panel->y + 4), panel->window);
        clearDigivolveTextModeFlag(panel->modes[2]);
        setDigivolveTextModeFlag(panel->modes[3]);
        if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
            freeWindowImage(&panel->texts[3]);
            memset(&panel->texts[3], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(8);
        formatNumber(panel->digimon->speed, 3, buffer, 0);
        text         = &panel->texts[3];
        text->unk4   = panel->bg;
        text->unkA   = panel->tile + 19;
        text->font   = 2;
        text->width  = 3;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0xC0);
        text->unk20  = allocVramTransferData(0xC);
        text->flags  = panel->textFlags;
        initTextCanvas(text);
        printTextToCanvas(text, buffer, 0, 9999);
        drawWindowPictureBg2(text, (s16) (panel->x + 5), (s16) (panel->y + 6), panel->window);
        clearDigivolveTextModeFlag(panel->modes[3]);
        setDigivolveTextModeFlag(panel->modes[4]);
        if (panel->texts[4].width != 0 && panel->texts[4].height != 0) {
            freeWindowImage(&panel->texts[4]);
            memset(&panel->texts[4], 0, sizeof(struct TextWindow));
        }
        buffer = (u16 *) allocVramTransferData(8);
        formatNumber(panel->digimon->maxLevel, 3, buffer, 0);
        text         = &panel->texts[4];
        text->unk4   = panel->bg;
        text->unkA   = panel->tile + 25;
        text->font   = 2;
        text->width  = 3;
        text->height = 2;
        text->unk1C  = allocVramTransferData(0xC0);
        text->unk20  = allocVramTransferData(0xC);
        text->flags  = panel->textFlags;
        initTextCanvas(text);
        printTextToCanvas(text, buffer, 0, 9999);
        drawWindowPictureBg2(text, (s16) (panel->x + 5), (s16) (panel->y + 8), panel->window);
        clearDigivolveTextModeFlag(panel->modes[4]);
    }
}

/* Marks both screens' m_win00 window frames as not loaded. */
void resetDigivolveWindowFrames(void) {
    MAIN_WINDOW_FRAME00_SLOT = -1;
    SUB_WINDOW_FRAME00_SLOT  = -1;
}

/* Loads the window frame of /dat/bg/m_win00 (entry 6 of data_0213537c) into
 * the given graphics slot of the main screen, unloading the one loaded
 * before, as main's loadMainWindowFrameInSlot loads m_win (entry 0x60). */
s32 loadMainWindowFrame00InSlot(s8 slot, s32 palette) {
    s32 *files = getBgGraphicsFiles(6);

    if (MAIN_WINDOW_FRAME00_SLOT != -1) {
        unloadMainWindowFrame00();
    }
    MAIN_WINDOW_FRAME00_SLOT = slot;
    return loadMainGfxFileOnCurrentBg(files, slot, -1, palette);
}

/* The same for the sub screen, as main's loadSubWindowFrameInSlot. */
s32 loadSubWindowFrame00InSlot(s8 slot, s32 palette) {
    s32 *files = getBgGraphicsFiles(6);

    if (SUB_WINDOW_FRAME00_SLOT != -1) {
        unloadSubWindowFrame00();
    }
    SUB_WINDOW_FRAME00_SLOT = slot;
    return loadSubGfxFileOnCurrentBg(files, slot, -1, palette);
}

/* Unloads the main screen's m_win00 window frame, if one is loaded. */
void unloadMainWindowFrame00(void) {
    if (MAIN_WINDOW_FRAME00_SLOT == -1) {
        return;
    }
    releaseFontSlot(MAIN_WINDOW_FRAME00_SLOT);
    MAIN_WINDOW_FRAME00_SLOT = -1;
}

/* Unloads the sub screen's m_win00 window frame, if one is loaded. */
void unloadSubWindowFrame00(void) {
    if (SUB_WINDOW_FRAME00_SLOT == -1) {
        return;
    }
    releaseFontSlot(SUB_WINDOW_FRAME00_SLOT);
    SUB_WINDOW_FRAME00_SLOT = -1;
}

/* Makes one of the digivolution screen's windows from data_ov006_0229f288's
 * entry index, on the sub screen when flags has bit 0 set, at (x, y); returns
 * the window, or 0xFF when the screen's m_win00 frame is not loaded. */
u8 createDigivolveScreenWindow(s32 index, s32 flags, s16 x, s16 y) {
    struct WindowParams params;

    if ((flags & 1) != 0) {
        if (SUB_WINDOW_FRAME00_SLOT == -1) {
            return 0xFF;
        }
    } else if (MAIN_WINDOW_FRAME00_SLOT == -1) {
        return 0xFF;
    }
    params.flags    = (u16) flags;
    params.x        = x;
    params.y        = y;
    params.gfxSlot  = (flags & 1) != 0 ? SUB_WINDOW_FRAME00_SLOT : MAIN_WINDOW_FRAME00_SLOT;
    params.unk8     = data_ov006_0229f288[index * 4 + 0];
    params.unkA     = data_ov006_0229f288[index * 4 + 1];
    params.width    = data_ov006_0229f288[index * 4 + 2];
    params.height   = data_ov006_0229f288[index * 4 + 3];
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    return createWindow(&params);
}

/* Sets the text drawing flag of a mode in data_021e33cc: 0x80 for 0 and any
 * other, 0x20 for 1, 0x400 for 2. clearDigivolveTextModeFlag clears it. */
void setDigivolveTextModeFlag(s32 mode) {
    switch (mode) {
        case 0:
            setTextFlag80();
            break;
        case 1:
            setTextFlag20();
            break;
        case 2:
            setTextFlag400();
            break;
        default:
            setTextFlag80();
            break;
    }
}

/* Clears the flag setDigivolveTextModeFlag sets for the mode. */
void clearDigivolveTextModeFlag(s32 mode) {
    switch (mode) {
        case 0:
            clearTextFlag80();
            break;
        case 1:
            clearTextFlag20();
            break;
        case 2:
            clearTextFlag400();
            break;
        default:
            clearTextFlag80();
            break;
    }
}

/* Opens the menu where the Digimon learns trait id in place of one of the
 * four of its abilities, or gives it up. */
void openLearnTraitMenu(struct Digimon *digimon, s16 id) {
    struct LearnTraitMenu *menu;

    setupDisplayModeScreens(9);
    initSubBattleChrs(0x200);
    menu             = createTask(tickLearnTraitMenu, 0x11A);
    LEARN_TRAIT_MENU = menu;
    menu->task.onEnd = onLearnTraitMenuEnd;
    menu->digimon    = digimon;
    menu->id         = id;
    menu->state      = 0;

    menu->graphics = heapAlloc(sizeof(struct LearnTraitGraphics), 4);
    memset(menu->graphics, 0, sizeof(struct LearnTraitGraphics));
    menu->list = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->list, sizeof(struct ScrollList));

    menu->windows[0] = 0xFF;
    menu->windows[1] = 0xFF;
    menu->windows[2] = 0xFF;
    menu->windows[3] = 0xFF;
    menu->windows[4] = 0xFF;
    menu->windows[5] = 0xFF;
    menu->unk40      = 0;
    loadLearnTraitMenuBgs(menu);
    loadLearnTraitMenuFonts();
}

/* The trait learning menu's onEnd: closeLearnTraitMenu frees it instead. */
void onLearnTraitMenuEnd(void) {}

/* Closes the trait learning menu, once its task is done. */
void closeLearnTraitMenu(struct LearnTraitMenu *menu) {
    closeBackButton();
    closeLearnTraitChoiceDisplays(menu);
    closeLearnTraitSlotButtons(menu);
    removeAllSubBattleChrs();
    endBattleChrs();
    freeMainSprites();
    freeSubSprites();
    if (menu->windows[0] != 0xFF) {
        closeWindow(menu->windows[0]);
        menu->windows[0] = 0xFF;
    }
    if (menu->windows[1] != 0xFF) {
        closeWindow(menu->windows[1]);
        menu->windows[1] = 0xFF;
    }
    if (menu->windows[3] != 0xFF) {
        closeWindow(menu->windows[3]);
        menu->windows[3] = 0xFF;
    }
    if (menu->windows[4] != 0xFF) {
        closeWindow(menu->windows[4]);
        menu->windows[4] = 0xFF;
    }
    if (menu->windows[5] != 0xFF) {
        closeWindow(menu->windows[5]);
        menu->windows[5] = 0xFF;
    }
    freeLearnTraitMenuBgs(menu);
    unloadLearnTraitMenuFonts();
    heapFree(menu->graphics);
    heapFree(menu->list);
    clearLearnTraitScreenBuffers();
    freeTextBank();
}

/* Whether the trait learning menu has closed. */
u8 isLearnTraitMenuClosed(void) {
    return LEARN_TRAIT_MENU == NULL;
}

/* Runs the trait learning menu's task: opens its windows, backgrounds and
 * sprites, asks the questions about learning the trait in place of the slot
 * picked, applies it and closes the menu. */
void tickLearnTraitMenu(void) {
    struct LearnTraitMenu *menu;
    struct WindowSlideParams params;
    struct ScreenCopy copy;

    menu = (struct LearnTraitMenu *) getCurrentTask();
    switch (menu->state) {
        case 0: {
            struct SpriteOffset *offset;
            s32 chr;

            uploadLearnTraitBackgrounds(menu);
            menu->windows[1] = createMenuWindow(0, 1, -0x11, 7);
            menu->windows[3] = createMenuWindow(3, 0, -0x11, 2);
            menu->windows[4] = createMenuWindow(8, 0, 0x20, 4);
            menu->windows[5] = createMenuWindow(0xE, 0, 0x20, 0xF);
            menu->windows[0] = createMenuWindow(0xA, 1, 0, 0);
            showLearnTraitChoiceDisplays(menu);
            *(u32 *) &menu->graphics->unk30[4] = createSubSprite(0x3A9, 0, 0, 5, 0);
            *(u32 *) &menu->graphics->unk30[0] = createMainSprite(0x1F7, 0x10, 0xA8, 0xE, 0);
            *(u32 *) &menu->graphics->unk30[8] = createMainSprite(0x223, 0xA4, 0xB0, 0xF, 0);
            chr                                = getSpeciesFormNumber(menu->digimon->species);
            offset                             = getSpriteOffset(chr);
            placeSubBattleChr(chr, offset->x + 0xB8, offset->y + offset->y / 2 + 0xA8, 0, 0, 0, 0, 0);
            clearSubBattleChrFlags(0, 0x10);
            setSubBattleChrPriority(0, 3);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x7FD, 0, 0, 4);
            menu->state++;
            break;
        }
        case 1: {
            if (isMainPaletteEffectRunning(-1) == 1) {
                break;
            }
            params.window = menu->windows[1];
            params.x      = 1;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[3];
            params.x      = 1;
            params.y      = 2;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[4];
            params.x      = 0x10;
            params.y      = 4;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[5];
            params.x      = 0x10;
            params.y      = 0xF;
            params.speed  = 1;
            startWindowSlide(&params);
            menu->state++;
            break;
        }
        case 2: {
            s32 window1Done;
            s32 window3Done;
            s32 window4Done;
            s32 window5Done;

            window1Done = isWindowSlideDone(menu->windows[1]);
            window3Done = isWindowSlideDone(menu->windows[3]);
            window4Done = isWindowSlideDone(menu->windows[4]);
            window5Done = isWindowSlideDone(menu->windows[5]);
            if (window1Done != 0 && window3Done != 0 && window4Done != 0 && window5Done != 0) {
                menu->state++;
            }
            break;
        }
        case 3:
            openLearnTraitSlotButtons(menu);
            pauseLearnTraitChoiceForMessage(menu);
            menu->state = 0xA;
            break;
        case 0xA: {
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            CLEAR(&copy, sizeof(copy));
            copy.bg        = 2;
            copy.unk2      = 0;
            copy.unk4      = 0xE;
            copy.x         = 0;
            copy.y         = 0x14;
            copy.srcX      = 0;
            copy.srcY      = 0x14;
            copy.width     = 0x20;
            copy.height    = 4;
            copy.src       = NULL;
            copy.srcWidth  = 0x20;
            copy.srcHeight = 4;
            copyMainBgScreenAndFlush((u8 *) &copy);
            askDeleteTraitWhenFull();
            menu->state++;
            break;
        }
        case 0xB:
            finishLearnTraitMessage(menu, 0x3F2, 0x7DA);
            break;
        case 0x3F2:
            resumeLearnTraitChoice(menu);
            createBackButton((s16 *) &menu->state, 0x238C, 0x10, 0xA8, 0x30, 0x10, 2);
            menu->state = 0x64;
            break;
        case 0x64:
            break;
        case 0x7DA:
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            putMainBgGraphicsWithSlot(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
            menu->state = 0x14;
            break;
        case 0x14: {
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            CLEAR(&copy, sizeof(copy));
            copy.bg        = 2;
            copy.unk2      = 0;
            copy.unk4      = 0xE;
            copy.x         = 0;
            copy.y         = 0x14;
            copy.srcX      = 0;
            copy.srcY      = 0x14;
            copy.width     = 0x20;
            copy.height    = 4;
            copy.src       = NULL;
            copy.srcWidth  = 0x20;
            copy.srcHeight = 4;
            copyMainBgScreenAndFlush((u8 *) &copy);
            askUnableLearnTrait(menu);
            menu->state++;
            break;
        }
        case 0x15:
            finishLearnTraitMessage(menu, 0x3FC, 0x7E4);
            break;
        case 0x3FC:
            menu->state = 0x2332;
            break;
        case 0x7E4:
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            putMainBgGraphicsWithSlot(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
            menu->state = 0xA;
            break;
        case 0x1E: {
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            CLEAR(&copy, sizeof(copy));
            copy.bg        = 2;
            copy.unk2      = 0;
            copy.unk4      = 0xE;
            copy.x         = 0;
            copy.y         = 0x14;
            copy.srcX      = 0;
            copy.srcY      = 0x14;
            copy.width     = 0x20;
            copy.height    = 4;
            copy.src       = NULL;
            copy.srcWidth  = 0x20;
            copy.srcHeight = 4;
            copyMainBgScreenAndFlush((u8 *) &copy);
            askReplaceTraitForLearn(menu);
            menu->state++;
            break;
        }
        case 0x1F:
            finishLearnTraitMessage(menu, 0x406, 0x7EE);
            break;
        case 0x406:
            menu->state = 0xC8;
            createBackButton((s16 *) &menu->state, 0x238C, 0x10, 0xA8, 0x30, 0x10, 2);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            putMainBgGraphicsWithSlot(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
            break;
        /* match depends on the two no-answer cases (0x7EE and 0x7F8) each
         * having their own copy of this body, as the ROM has. */
        case 0x7EE:
            resumeLearnTraitChoice(menu);
            createBackButton((s16 *) &menu->state, 0x238C, 0x10, 0xA8, 0x30, 0x10, 2);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            putMainBgGraphicsWithSlot(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
            menu->state = 0x64;
            break;
        case 0x28: {
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            CLEAR(&copy, sizeof(copy));
            copy.bg        = 2;
            copy.unk2      = 0;
            copy.unk4      = 0xE;
            copy.x         = 0;
            copy.y         = 0x14;
            copy.srcX      = 0;
            copy.srcY      = 0x14;
            copy.width     = 0x20;
            copy.height    = 4;
            copy.src       = NULL;
            copy.srcWidth  = 0x20;
            copy.srcHeight = 4;
            copyMainBgScreenAndFlush((u8 *) &copy);
            askCancelLearnTrait(menu);
            menu->state++;
            break;
        }
        case 0x29:
            finishLearnTraitMessage(menu, 0x410, 0x7F8);
            break;
        case 0x410:
            menu->state = 0x2332;
            break;
        case 0x7F8:
            resumeLearnTraitChoice(menu);
            createBackButton((s16 *) &menu->state, 0x238C, 0x10, 0xA8, 0x30, 0x10, 2);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            putMainBgGraphicsWithSlot(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
            menu->state = 0x64;
            break;
        case 0x44C:
            closeBackButton();
            menu->state = 0x1E;
            break;
        case 0x238C:
            pauseLearnTraitChoiceForMessage(menu);
            closeBackButton();
            menu->state = 0x28;
            break;
        case 0xC8:
            /* match depends on reading the trait id as unsigned: the ROM
             * loads it with ldrh. */
            menu->digimon->abilities[menu->list->cursor] = *(u16 *) &menu->id;
            menu->digimon->unk2C[menu->list->cursor]     = menu->digimon->species;
            closeBackButton();
            menu->state = 0x384;
            break;
        case 0x2332:
            closeBackButton();
            menu->state = 0x384;
            break;
        case 0x384:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            menu->state++;
            break;
        case 0x385:
            if (isMainPaletteEffectRunning(-1) == 1) {
                break;
            }
            closeLearnTraitMenu(menu);
            menu->state++;
            break;
        case 0x386:
            endTask(getCurrentTask());
            LEARN_TRAIT_MENU = NULL;
            break;
        default:
            break;
    }
}

/* Loads the graphics of the menu's two backgrounds, entries 0xF and 4 of
 * data_0213537c (/dat/bg/m_bg02 and md_flame00), and the window frames. */
void loadLearnTraitMenuBgs(struct LearnTraitMenu *menu) {
    const char **files;

    files                             = getBgGraphicsFiles(0xF);
    menu->graphics->bg[0].paletteFile = loadPaletteFile(&menu->graphics->bg[0].palette, files[0]);
    menu->graphics->bg[0].charFile    = loadCharFile(&menu->graphics->bg[0].chars, files[1]);
    menu->graphics->bg[0].screenFile  = loadScreenFile(&menu->graphics->bg[0].screen, files[2]);

    files                             = getBgGraphicsFiles(4);
    menu->graphics->bg[1].paletteFile = loadPaletteFile(&menu->graphics->bg[1].palette, files[0]);
    menu->graphics->bg[1].charFile    = loadCharFile(&menu->graphics->bg[1].chars, files[1]);
    menu->graphics->bg[1].screenFile  = loadScreenFile(&menu->graphics->bg[1].screen, files[2]);

    setMainWindowBackgrounds(2, 1);
    setSubWindowBackgrounds(2, 1);
    loadMainWindowFrameInSlot(0, 2);
    loadSubWindowFrameInSlot(1, 2);
}

/* Frees what loadLearnTraitMenuBgs loads. */
void freeLearnTraitMenuBgs(struct LearnTraitMenu *menu) {
    stopSubPaletteEffectsButFades(menu->subPaletteEffect);
    stopMainPaletteEffectsButFades(menu->mainPaletteEffect);
    if (menu->graphics->bg[0].paletteFile != NULL) {
        heapFree(menu->graphics->bg[0].paletteFile);
        menu->graphics->bg[0].paletteFile = NULL;
    }
    if (menu->graphics->bg[0].charFile != NULL) {
        heapFree(menu->graphics->bg[0].charFile);
        menu->graphics->bg[0].charFile = NULL;
    }
    if (menu->graphics->bg[0].screenFile != NULL) {
        heapFree(menu->graphics->bg[0].screenFile);
        menu->graphics->bg[0].screenFile = NULL;
    }
    if (menu->graphics->bg[1].paletteFile != NULL) {
        heapFree(menu->graphics->bg[1].paletteFile);
        menu->graphics->bg[1].paletteFile = NULL;
    }
    if (menu->graphics->bg[1].charFile != NULL) {
        heapFree(menu->graphics->bg[1].charFile);
        menu->graphics->bg[1].charFile = NULL;
    }
    if (menu->graphics->bg[1].screenFile != NULL) {
        heapFree(menu->graphics->bg[1].screenFile);
        menu->graphics->bg[1].screenFile = NULL;
    }
    unloadMainWindowFrame();
    unloadSubWindowFrame();
}

/* Loads the fonts the menu writes with (data_02127184's): font_dg and font00
 * on the main screen, those and font_s and font_s2 on the sub screen. */
void loadLearnTraitMenuFonts(void) {
    loadMainFontEntry(1, 2, 0xF);
    loadMainFontEntry(2, 3, 0xF);
    loadSubFontEntry(1, 4, 0xF);
    loadSubFontEntry(2, 5, 0xF);
    loadSubFontEntry(4, 6, 0xF);
    loadSubFontEntry(5, 7, 0xF);
}

/* Unloads the fonts of loadLearnTraitMenuFonts. */
void unloadLearnTraitMenuFonts(void) {
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(4);
    releaseSubGfxSlotsWithFile(5);
}

/* Puts both backgrounds' graphics on their screens, starts a palette effect on
 * each screen, puts background 2 on the main screen and resets every
 * background's offset. */
void uploadLearnTraitBackgrounds(struct LearnTraitMenu *menu) {
    /* match depends on the original's two zero-initialized locals: mwcc keeps
     * the stores that clear them and the calls below put the backgrounds on
     * the screens themselves. */
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};

    putSubBgGraphics(&menu->graphics->bg[0], 0, 0, 0, 0, 0, 0, 32, 32, 32, 32);
    menu->subPaletteEffect = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
    putMainBgGraphics(&menu->graphics->bg[0], 0, 0, 0, 0, 0, 0, 32, 32, 32, 32);
    menu->mainPaletteEffect = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
    putMainBgGraphicsWithSlot(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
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
void clearLearnTraitScreenBuffers(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    G2_BlendNone();
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    G2S_BlendNone();
}

/* Shows the Digimon in openMoveListDisplay's display in window 4, its first trait in
 * openMoveDisplay's in window 3, its status in window 1 and the trait offered's
 * name in window 5. */
void showLearnTraitChoiceDisplays(struct LearnTraitMenu *menu) {
    struct Params020539ac ability;
    struct Params02053200 params;
    struct StatusParams status;

    params.digimon = menu->digimon;
    params.window  = menu->windows[4];
    params.x       = 0;
    params.y       = 0;
    params.unkC    = 0;
    params.unkE    = 2;
    params.unk10   = 0x338;
    params.unk12   = 2;
    params.unk14   = 0;
    openMoveListDisplay(0, &params);

    ability.unkA   = menu->digimon->abilities[0];
    ability.unkC   = menu->digimon->unk2C[0];
    ability.window = menu->windows[3];
    ability.x      = 1;
    ability.y      = 4;
    ability.unk6   = 1;
    ability.unk8   = 1;
    ability.unk10  = 1;
    ability.unk12  = 2;
    ability.unk14  = 2;
    ability.unk16  = 0x26C;
    ability.unk18  = 2;
    ability.unk1A  = 0;
    openMoveDisplay(0, &ability);

    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = menu->digimon;
    status.window  = menu->windows[1];
    status.x       = 1;
    status.y       = 5;
    status.unk6    = 1;
    status.unk8    = 1;
    status.unk10   = 2;
    status.unk12   = 3;
    status.unk14   = 4;
    status.unk16   = 0xD;
    status.unk24   = 2;
    status.unk26   = 1;
    status.unk28   = 2;
    status.unk2A   = 1;
    status.unk22   = 2;
    status.unk2C   = 0;
    drawStatusWindow(0, &status);

    drawStatusAbilityName(&menu->graphics->text, menu->id, menu->windows[5], 1, 1, 0x25C, 2, 0);
}

/* Frees the status and technique displays, clears the trait name's window and
 * its text window. */
void closeLearnTraitChoiceDisplays(struct LearnTraitMenu *menu) {
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
    freeMoveListDisplaySprite(0);
    closeMoveListDisplay(0);
    freeMoveDisplaySprite(0);
    closeMoveDisplay(0);
    if (menu->graphics->text.width != 0 && menu->graphics->text.height != 0) {
        freeWindowImage(&menu->graphics->text);
        memset(&menu->graphics->text, 0, sizeof(struct TextWindow));
    }
    fillWindowMap24(menu->windows[5], 1, 1, 8, 2, 0);
    redrawWindow(menu->windows[5]);
}

/* Starts the five trait-slot buttons with the list's cursor on the first slot
 * and lights the slot picked. */
void openLearnTraitSlotButtons(struct LearnTraitMenu *menu) {
    s32 i;

    menu->list->cursor = 0;
    menu->buttons      = createButtonGroup(0x30, menu->list->cursor, handleLearnTraitSlotButtons);
    for (i = 0; i < 5; i++) {
        addRectButton(data_ov006_0229f2a0[i * 4], data_ov006_0229f2a0[i * 4 + 1], data_ov006_0229f2a0[i * 4 + 2],
                      data_ov006_0229f2a0[i * 4 + 3], 0, menu->buttons);
    }
    findTask(menu->buttons);
    shiftMainPalette((s16) (menu->list->cursor + 0x37), 1, 8);
}

/* Closes the buttons and gives back the five colors that show the cursor. */
void closeLearnTraitSlotButtons(struct LearnTraitMenu *menu) {
    shiftMainPalette(0x37, 5, 0);
    if (menu->buttons == -1) {
        return;
    }
    closeButtonGroup(menu->buttons);
    menu->buttons = -1;
}

/* Leaves the choice for a message: clears windows 3 (but for its first four
 * rows of tiles), 4 and 5, gives back the cursor's color and pauses the
 * buttons. */
void pauseLearnTraitChoiceForMessage(struct LearnTraitMenu *menu) {
    struct Window *window;

    window = getWindow(menu->windows[3]);
    fillWindowMap24(menu->windows[3], 0, 4, window->width, (s16) (window->height - 4), 0);
    redrawWindow(menu->windows[3]);
    window = getWindow(menu->windows[4]);
    fillWindowMap24(menu->windows[4], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[4]);
    window = getWindow(menu->windows[5]);
    fillWindowMap24(menu->windows[5], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[5]);
    shiftMainPalette(0x37, 5, 0);
    pauseButtonGroup(menu->buttons);
}

/* Goes back to the choice: shows the trait of the slot the cursor is on, or
 * the one offered for the fifth button, brightens the cursor's color and
 * resumes the buttons. */
void resumeLearnTraitChoice(struct LearnTraitMenu *menu) {
    s16 slot = menu->list->cursor;

    if (slot < 4) {
        setMoveDisplayMoveAndSpecies(0, menu->digimon->abilities[slot], menu->digimon->unk2C[slot]);
    } else {
        setMoveDisplayMoveAndSpecies(0, menu->id, -1);
    }
    fillMoveListDisplay(0, menu->digimon);
    drawStatusAbilityName(&menu->graphics->text, menu->id, menu->windows[5], 1, 1, 0x25C, 2, 0);
    shiftMainPalette((s16) (menu->list->cursor + 0x37), 1, 8);
    resumeButtonGroup(menu->buttons);
}

const struct DigivolveMenuKinds data_ov006_0229f240 = {{
    0x20f,
    0x211,
    0x213,
    0x212,
}};
const u16 data_ov006_0229f248[5]                    = {
    0x202, 0x203, 0x204, 0x206, 0x207,
};
const struct DigivolveNextOffsets data_ov006_0229f254 = {{
    0x50,
    0,
    0x68,
    0x30,
    0x80,
    0x60,
}};
const struct DigivolveOffsets data_ov006_0229f274     = {{
    0x30,
    0x30,
    0x80,
    0x30,
    0xd0,
    0x30,
    0x120,
    0x30,
    0x170,
    0x30,
}};
const struct DigivolveOffsets data_ov006_0229f260     = {{
    0x10,
    4,
    0x60,
    4,
    0xb0,
    4,
    0x100,
    4,
    0x150,
    4,
}};
const s16 data_ov006_0229f288[3 * 4]                  = {
    0, 0x18, 0x20, 7, 0, 8, 0xa, 0xe, 0x20, 0, 0xf, 0x15,
};
const s16 data_ov006_0229f2a0[5 * 4] = {
    0x90, 0x28, 0x78, 0x10, 0x90, 0x38, 0x78, 0x10, 0x90, 0x48, 0x78, 0x10, 0x90, 0x58, 0x78, 0x10, 0x90, 0x78, 0x78, 0x10,
};
s8 MAIN_WINDOW_FRAME00_SLOT;
s8 SUB_WINDOW_FRAME00_SLOT;
struct DigivolveScreen *DIGIVOLVE_SCREEN;
struct LearnTraitMenu *LEARN_TRAIT_MENU;
