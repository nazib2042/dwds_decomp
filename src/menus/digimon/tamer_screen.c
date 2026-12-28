#include "menus/digimon/tamer_screen.h"
#include "eggs/egg_breeding.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/digimon/species_flags.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/save/game_state.h"
#include "engine/save/progress.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/expand_text.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "menus/digimon/data.h"
#include "menus/digimon/guide.h"
#include "menus/digimon/tamer_play_time.h"
#include "menus/widgets/menu_displays.h"
#include "nitro/g2.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "nitro/pad.h"

/* match depends on the void declarations of these two calls: they make the
 * compiler schedule the Tamer screen's window setup in the ROM's order. */
void loadMainBgGraphicsDefault(void *unk0, s32 unk1, s32 unk2, s32 unk3);
void popSubVramToMark();

void playSound(s16 sound);
s16 allocMainVram();
s16 allocSubVram();
s32 popMainVramToMark();
s32 setMainBgOffset();
s32 setSubBgOffset();
void loadSubBgGraphicsDefault(void *unk0, s32 unk1, s32 unk2, s32 unk3);
s32 *allocVramTransferData(s32 size);

/* Leaves the Tamer screen: removes its sprites and buttons, gives back what
 * openTamerScreen took from allocMainVram and allocSubVram, stops drawing
 * the play time and unloads font00 from both screens. */
void closeTamerScreen(struct TamerScreen *screen) {
    freeMainSprite(screen->unk28);
    freeMainSprite(screen->unk2C);
    removeTamerButtons(screen);
    popMainVramToMark(2, screen->unk4A);
    popSubVramToMark(2, screen->unk4C);
    screen->playTimeChar = -1;
    releaseMainGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(2);
}

/* Whether the Tamer screen has closed: its task clears TAMER_SCREEN
 * when it ends. */
u8 isTamerScreenClosed(void) {
    return TAMER_SCREEN == NULL;
}

/* Opens the Tamer screen: makes its task, loads its data and fonts, and sets
 * up its windows, buttons and sprites. */
void openTamerScreen(void) {
    struct TamerScreen *screen;

    setupDisplayModeScreens(9);
    data_ov006_0229f458.paletteFile = NULL;
    data_ov006_0229f458.charFile    = NULL;
    data_ov006_0229f458.screenFile  = NULL;
    data_ov006_0229f488.paletteFile = NULL;
    data_ov006_0229f488.charFile    = NULL;
    data_ov006_0229f488.screenFile  = NULL;
    data_ov006_0229f458.paletteFile = NULL;
    data_ov006_0229f458.charFile    = NULL;
    data_ov006_0229f458.screenFile  = NULL;
    data_ov006_0229f488.paletteFile = NULL;
    data_ov006_0229f488.charFile    = NULL;
    data_ov006_0229f488.screenFile  = NULL;
    screen                          = (struct TamerScreen *) createTask(tickTamerScreen, 0x11A);
    TAMER_SCREEN_TASK_ID            = getTaskId(screen);
    TAMER_SCREEN                    = screen;
    screen->task.onEnd              = NULL;
    screen->state                   = 0;
    screen->buttons                 = -1;
    screen->choice                  = 0;
    screen->unk38                   = _s32_div_f(countListedSpeciesFlags640() * 1000, countGuideSpecies());
    screen->unk3C                   = countSetFlags1C9() * 1000 / 60;
    screen->unk40                   = sumSpeciesSecondCounts();
    recordHighestLevel();
    screen->unk44       = getHighestLevel();
    screen->unk46       = raiseSaveUnk4444(0);
    screen->friendCount = countRosterFriends();
    allocMainVram(2, 0x80);
    screen->unk4A        = allocMainVram(2, 1);
    screen->unk4C        = allocSubVram(2, 1);
    screen->hours        = 0;
    screen->minutes      = 0;
    screen->seconds      = 0;
    screen->playTimeChar = -1;
    loadMainFontEntry(2, 0, 0xF);
    loadSubFontEntry(2, 1, 0xF);
    setupTamerScreenGraphics(screen);
}

/* Runs the Tamer screen's task: its state machine. */
void tickTamerScreen(void) {
    struct TamerScreen *screen;

    screen = (struct TamerScreen *) getCurrentTask();
    switch (screen->state) {
        case 0:
            createTamerButtons(screen);
            screen->state++;
            break;
        case 1:
            screen->unk28 = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
            screen->unk2C = createMainSprite(0x220, 0xA4, 0xB0, 0xE, 0);
            createBackButton((s16 *) &screen->state, 0x384, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0xA;
            break;
        case 0xA:
            break;
        case 0x2BC:
            setupDisplayModeScreens(9);
            allocMainVram(2, 0x80);
            screen->unk4A = allocMainVram(2, 1);
            screen->unk4C = allocSubVram(2, 1);
            loadMainFontEntry(2, 0, 0xF);
            loadSubFontEntry(2, 1, 0xF);
            setupTamerScreenGraphics(screen);
            createTamerButtons(screen);
            screen->state++;
            break;
        case 0x2BD:
            screen->unk28 = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
            screen->unk2C = createMainSprite(0x220, 0xA4, 0xB0, 0xE, 0);
            createBackButton((s16 *) &screen->state, 0x384, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0xA;
            break;
        case 0x708:
            closeBackButton();
            switch (screen->choice) {
                case 0:
                    screen->state = 0xED9;
                    break;
                case 1:
                    screen->state = 0x12C1;
                    break;
                case 2:
                    screen->state = 0xAF1;
                    break;
            }
            break;
        case 0xED9:
            removeTamerButtons(screen);
            drawTamerStatistics(screen);
            createBackButton((s16 *) &screen->state, 0xEDB, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state++;
            break;
        case 0xEDA:
            break;
        case 0xEDB:
            playSound(3);
            createTamerButtons(screen);
            reloadTamerMainBackgrounds();
            createBackButton((s16 *) &screen->state, 0x384, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0xA;
            break;
        case 0x12C1:
            closeTamerScreen(screen);
            freeTamerScreenBgs(screen);
            clearTamerScreenBuffers();
            screen->state++;
            break;
        case 0x12C2:
            screen->state++;
            openEggGallery();
            break;
        case 0x12C3:
            if (isEggGalleryOpen() == 0) {
                screen->state = 0x2BC;
            }
            break;
        case 0xAF1:
            closeTamerScreen(screen);
            freeTamerScreenBgs(screen);
            clearTamerScreenBuffers();
            screen->state++;
            break;
        case 0xAF2:
            openDigimonGuide();
            screen->state++;
            break;
        case 0xAF3:
            if (isDigimonGuideClosed() == 1) {
                screen->state = 0x2BC;
            }
            break;
        case 0x384:
            playSound(3);
            screen->state++;
            break;
        case 0x385:
            closeTamerScreen(screen);
            freeTamerScreenBgs(screen);
            clearTamerScreenBuffers();
            screen->state++;
            break;
        case 0x386:
            endTask(screen);
            TAMER_SCREEN         = NULL;
            TAMER_SCREEN_TASK_ID = -1;
            return;
    }
    drawPlayTime(screen);
}

/* Sets up the Tamer screen's backgrounds, palette effects and windows. */
void setupTamerScreenGraphics(struct TamerScreen *screen) {
    struct TextWindow text;
    u16 *buffer;
    void *format;

    loadSubBgGraphicsDefault(&data_ov006_0229f428, 0xF, 0, 0);
    loadMainBgGraphicsDefault(&data_ov006_0229f4a0, 0xF, 0, 0);
    screen->subPaletteEffect  = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
    screen->mainPaletteEffect = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
    loadSubBgGraphicsDefault(&data_ov006_0229f440, 0x3C, 1, 2);
    loadMainBgGraphicsDefault(&data_ov006_0229f458, 0x3E, 1, 2);
    loadMainBgGraphicsDefault(&data_ov006_0229f488, 0x3F, 2, 2);
    popSubVramToMark(2, screen->unk4C);
    screen->unk4C = allocSubVram(2, 1);
    setTextFlag80();

    text.unk4   = 2;
    text.unkA   = allocSubVram(2, 0xA);
    text.font   = 2;
    text.width  = 5;
    text.height = 2;
    text.unk1C  = allocVramTransferData(0x140);
    text.unk20  = allocVramTransferData(0x14);
    text.flags  = 1;
    initTextCanvas(&text);
    printTextToCanvas(&text, &PLAYER_NAME, 0, 0x270F);
    drawWindowImage(0x17, 7, &text);
    if (text.width != 0 && text.height != 0) {
        freeWindowImage(&text);
        CLEAR(&text, sizeof(text));
    }

    setTextArg(0, getTamerRankName(SAVE->unk3E34));
    setTextArg(1, getAreaNameById(data_021e0bf8.eventScript));
    buffer = (u16 *) allocVramTransferData(0xE);
    formatNumber(SAVE->unk3E38, 6, buffer, 0);
    setTextArg(2, buffer);
    format = getMenuHelpText(0x4A);
    format = expandText(format);

    text.unk4   = 2;
    text.unkA   = allocSubVram(2, 0x130);
    text.font   = 2;
    text.width  = 0x13;
    text.height = 8;
    text.unk1C  = allocVramTransferData(0x1300);
    text.unk20  = allocVramTransferData(0x130);
    text.flags  = 1;
    initTextCanvas(&text);
    printTextToCanvas(&text, format, 0, 0x270F);
    drawWindowImage(0xA, 0xA, &text);
    if (text.width != 0 && text.height != 0) {
        freeWindowImage(&text);
        CLEAR(&text, sizeof(text));
    }
    clearTextFlag80();
    screen->playTimeChar = allocSubVram(2, 0x10);
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Frees the Tamer screen's backgrounds. */
void freeTamerScreenBgs(struct TamerScreen *screen) {
    stopSubPaletteEffectsButFades(screen->subPaletteEffect);
    stopMainPaletteEffectsButFades(screen->mainPaletteEffect);
    freeBgGraphics(&data_ov006_0229f428);
    freeBgGraphics(&data_ov006_0229f4a0);
    freeBgGraphics(&data_ov006_0229f440);
    freeBgGraphics(&data_ov006_0229f458);
    freeBgGraphics(&data_ov006_0229f470);
    freeBgGraphics(&data_ov006_0229f488);
}

/* Clears the VRAM of both screens' backgrounds and sprites, their OAM and
 * their blending: the same as clearItemMenuScreenBuffers. */
void clearTamerScreenBuffers(void) {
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

/* Makes the Tamer screen's three buttons and their sprites. */
void createTamerButtons(struct TamerScreen *screen) {
    s32 i;

    screen->buttons = createButtonGroup(0x20, screen->choice, handleTamerButtonChoice);
    for (i = 0; i < 3; i++) {
        addRectButton(data_ov006_0229ef60[i * 4], data_ov006_0229ef60[i * 4 + 1], data_ov006_0229ef60[i * 4 + 2],
                      data_ov006_0229ef60[i * 4 + 3], 0, screen->buttons);
    }
    createMainSpriteAt(0x3BE, 0x20, 0x38, 0, 0, 0);
    createMainSpriteAt(0x3BE, 0x70, 0x20, 0, 0, 1);
    createMainSpriteAt(0x3BE, 0xA0, 0x38, 0, 0, 2);
    setMainSpriteAnim(0, 0, -1);
    setMainSpriteAnim(1, 2, -1);
    setMainSpriteAnim(2, 4, -1);
    switch (screen->choice) {
        case 0:
            setMainSpriteAnim(0, 1, -1);
            break;
        case 1:
            setMainSpriteAnim(1, 3, -1);
            break;
        case 2:
            setMainSpriteAnim(2, 5, -1);
            break;
    }
}

/* Removes the three buttons and their sprites. */
void removeTamerButtons(struct TamerScreen *screen) {
    if (screen->buttons != -1) {
        closeButtonGroup(screen->buttons);
        screen->buttons = -1;
    }
    freeMainSprite(0);
    freeMainSprite(1);
    freeMainSprite(2);
}

/* The callback of the Tamer screen's three buttons: a touch moves the
 * cursor, A or a tap leaves for state 0x708, and the sprites' animations
 * follow the choice. */
void handleTamerButtonChoice(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    struct TamerScreen *screen;
    s32 taskId;

    screen  = findTask(TAMER_SCREEN_TASK_ID);
    taskId  = getTaskId(group);
    changed = FALSE;
    if ((getPadPressed() & PAD_BUTTON_A) != 0 && getTouchHeld() == 0) {
        playSound(1);
        screen->state = 0x708;
    } else if (takeButtonGroupTap(taskId) != 0) {
        playSound(1);
        screen->state = 0x708;
    }
    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        getTouchX();
        getTouchY();
    }
    switch (button) {
        case 0:
            if (screen->choice != button) {
                screen->choice = button;
                changed        = TRUE;
            }
            break;
        case 1:
            if (screen->choice != button) {
                screen->choice = button;
                changed        = TRUE;
            }
            break;
        case 2:
            if (screen->choice != button) {
                screen->choice = button;
                changed        = TRUE;
            }
            break;
    }
    if (changed == TRUE) {
        setMainSpriteAnim(0, 0, -1);
        setMainSpriteAnim(1, 2, -1);
        setMainSpriteAnim(2, 4, -1);
        switch (screen->choice) {
            case 0:
                setMainSpriteAnim(0, 1, -1);
                break;
            case 1:
                setMainSpriteAnim(1, 3, -1);
                break;
            case 2:
                setMainSpriteAnim(2, 5, -1);
                break;
        }
    }
}

const s16 data_ov006_0229ef60[3 * 4] = {
    0x18, 0x38, 0x32, 0x3c, 0x66, 0x20, 0x20, 0x3c, 0xa0, 0x38, 0x32, 0x3c,
};
s32 TAMER_SCREEN_TASK_ID;
struct TamerScreen *TAMER_SCREEN;
struct BgGraphics data_ov006_0229f428;
struct BgGraphics data_ov006_0229f4a0;
struct BgGraphics data_ov006_0229f440;
struct BgGraphics data_ov006_0229f458;
struct BgGraphics data_ov006_0229f470;
struct BgGraphics data_ov006_0229f488;
