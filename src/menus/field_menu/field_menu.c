#include "menus/field_menu/field_menu.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/card_backup.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_object.h"
#include "engine/ui/buttons.h"
#include "farm/farm_groups.h"
#include "link/exchange_screen.h"
#include "menus/digimon/digimon_menu.h"
#include "menus/digimon/item_menu.h"
#include "menus/digimon/tamer_screen.h"
#include "menus/field_menu/panel.h"
#include "menus/field_menu/party_panel.h"
#include "menus/save/save_menu.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/scroll_bar.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"

/* Breaks the field menu down and frees its work and state blocks. */
void destroyFieldMenu(struct FieldMenuTask *task) {
    closePanels();
    unloadFieldMenuWindowGfx();
    if (task->unk28 != 0xFF) {
        closeWindow(task->unk28);
        task->unk28 = 0xFF;
    }
    freeMainSprites();
    freeSubSprites();
    if (task->unk2C != -1) {
        closeButtonGroup(task->unk2C);
        task->unk2C = -1;
    }
    freeFieldMenuBgs(task);
    freeFieldMenuText(task);
    if (task->work->text.width != 0 && task->work->text.height != 0) {
        freeWindowImage(&task->work->text);
        memset(&task->work->text, 0, sizeof(struct TextWindow));
    }
    if (task->work->images[0].width != 0 && task->work->images[0].height != 0) {
        freeWindowImage(&task->work->images[0]);
        memset(&task->work->images[0], 0, sizeof(struct WindowImage));
    }
    if (task->work->images[1].width != 0 && task->work->images[1].height != 0) {
        freeWindowImage(&task->work->images[1]);
        memset(&task->work->images[1], 0, sizeof(struct WindowImage));
    }
    if (task->work->images[2].width != 0 && task->work->images[2].height != 0) {
        freeWindowImage(&task->work->images[2]);
        memset(&task->work->images[2], 0, sizeof(struct WindowImage));
    }
    clearBgAndSpriteVram(task);
    heapFree(task->work);
    heapFree(task->unk20);
    releaseMenuDisplays();
}

/* Breaks the field menu down and clears both screens' VRAM. */
void hideFieldMenu(struct FieldMenuTask *task) {
    closePanels();
    unloadFieldMenuWindowGfx();
    if (task->unk28 != 0xFF) {
        closeWindow(task->unk28);
        task->unk28 = 0xFF;
    }
    freeMainSprites();
    freeSubSprites();
    if (task->unk2C != -1) {
        closeButtonGroup(task->unk2C);
        task->unk2C = -1;
    }
    freeFieldMenuBgs(task);
    freeFieldMenuText(task);
    if (task->work->text.width != 0 && task->work->text.height != 0) {
        freeWindowImage(&task->work->text);
        memset(&task->work->text, 0, sizeof(struct TextWindow));
    }
    if (task->work->images[0].width != 0 && task->work->images[0].height != 0) {
        freeWindowImage(&task->work->images[0]);
        memset(&task->work->images[0], 0, sizeof(struct WindowImage));
    }
    if (task->work->images[1].width != 0 && task->work->images[1].height != 0) {
        freeWindowImage(&task->work->images[1]);
        memset(&task->work->images[1], 0, sizeof(struct WindowImage));
    }
    if (task->work->images[2].width != 0 && task->work->images[2].height != 0) {
        freeWindowImage(&task->work->images[2]);
        memset(&task->work->images[2], 0, sizeof(struct WindowImage));
    }
    clearBgAndSpriteVram(task);
}

/* Fades out both screens' palettes. match depends on this being inlined at both
 * fade-out states, as the original has the six calls in each. */
static inline void fadeOutFieldMenuScreens(void) {
    fadeOutMainPalette(0, 0x100, 0, 0, 4);
    fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
    fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
    fadeOutSubPalette(0, 0x100, 0, 0, 4);
    fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
    fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
}

/* The field menu's task: sets the menu up, waits for an entry or the back
 * button, opens the entry's screen and returns to the menu when it closes. */
void tickFieldMenu(void) {
    struct FieldMenuTask *task;

    task = (struct FieldMenuTask *) getCurrentTask();
    switch (task->state) {
        case 0:
            playBgm(0x19);
            uploadFieldMenuBackgrounds(task);
            task->unk28 = createFieldMenuWindow(0, 1, 0, 0);
            openFieldMenuPanels(task);
            task->work->unk4C = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
            task->work->unk50 = createMainSprite(0x21B, 0xA4, 0xB0, 0xE, 0);
            createFieldMenuEntrySprites(task);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x7FD, 0, 0, 4);
            task->state++;
            break;
        case 1:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            task->unk30 = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
            task->unk34 = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
            task->state++;
            break;
        case 2:
            createFieldMenuEntryButtons(task);
            createBackButton((s16 *) &task->state, 0x2332, 0x10, 0xA8, 0x30, 0x10, 2);
            task->state = 0xA;
            break;
        /* match depends on this empty case: it keeps 0xA in the switch's
         * dispatch. */
        case 0xA:
            break;
        case 0x3F2:
            fadeOutFieldMenuScreens();
            task->state++;
            break;
        case 0x3F3:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            task->state++;
            break;
        case 0x3F4:
            hideFieldMenu(task);
            task->state = 0x14;
            return;
        case 0x2332:
            playSound(3);
            task->state = 0x384;
            return;
        case 0x14:
            switch (((s16 *) task->unk20)[4]) {
                case 0:
                    openDigimonMenu();
                    break;
                case 1:
                    openItemMenu();
                    break;
                case 2:
                    openQuestScreen();
                    break;
                case 3:
                    startFarmMenuScreen();
                    break;
                case 4:
                    openTamerScreen();
                    break;
                case 5:
                    openSaveMenu();
                    break;
            }
            task->state++;
            return;
        case 0x15:
            switch (((s16 *) task->unk20)[4]) {
                case 0:
                    if (isDigimonMenuClosed() == 1) {
                        task->state++;
                    }
                    break;
                case 1:
                    if (isItemMenuClosed() == 1) {
                        task->state++;
                    }
                    break;
                case 2:
                    if (isQuestScreenOpen() == 0) {
                        task->state++;
                    }
                    break;
                case 3:
                    if (isFarmTaskInactive() == 1) {
                        loadOverlay(OVERLAY_MODE_DIGIMON_MENU);
                        task->state++;
                    }
                    break;
                case 4:
                    if (isTamerScreenClosed() == 1) {
                        task->state++;
                    }
                    break;
                case 5:
                    if (isSaveMenuClosed() == 1) {
                        task->state++;
                    }
                    break;
            }
            return;
        case 0x16:
            task->state = 0x1E;
            return;
        case 0x1E:
            reopenFieldMenu();
            break;
        case 0x384:
            fadeOutFieldMenuScreens();
            task->state++;
            break;
        case 0x385:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            task->state++;
            break;
        case 0x386:
            destroyFieldMenu(task);
            task->state++;
            return;
        case 0x387:
            endTask(task);
            FIELD_MENU_TASK = NULL;
            return;
    }
    redrawPartyPanels();
    redrawPanels();
}

/* Loads the menu's two backgrounds, 0xF ("m_bg02") and 4. */
void loadFieldMenuBgs(struct FieldMenuTask *task) {
    const char **paths;
    const char **paths2;

    paths                       = getBgGraphicsFiles(0xF);
    task->work->bg.paletteFile  = loadPaletteFile(&task->work->bg.palette, paths[0]);
    task->work->bg.charFile     = loadCharFile(&task->work->bg.chars, paths[1]);
    task->work->bg.screenFile   = loadScreenFile(&task->work->bg.screen, paths[2]);
    paths2                      = getBgGraphicsFiles(4);
    task->work->bg2.paletteFile = loadPaletteFile(&task->work->bg2.palette, paths2[0]);
    task->work->bg2.charFile    = loadCharFile(&task->work->bg2.chars, paths2[1]);
    task->work->bg2.screenFile  = loadScreenFile(&task->work->bg2.screen, paths2[2]);
}

/* Frees what loadFieldMenuBgs loaded, and unk30 and unk34. */
void freeFieldMenuBgs(struct FieldMenuTask *task) {
    void *file;

    stopSubPaletteEffectsButFades(task->unk30);
    stopMainPaletteEffectsButFades(task->unk34);
    file = task->work->bg.paletteFile;
    if (file != NULL) {
        heapFree(file);
        task->work->bg.paletteFile = NULL;
    }
    file = task->work->bg.charFile;
    if (file != NULL) {
        heapFree(file);
        task->work->bg.charFile = NULL;
    }
    file = task->work->bg.screenFile;
    if (file != NULL) {
        heapFree(file);
        task->work->bg.screenFile = NULL;
    }
    file = task->work->bg2.paletteFile;
    if (file != NULL) {
        heapFree(file);
        task->work->bg2.paletteFile = NULL;
    }
    file = task->work->bg2.charFile;
    if (file != NULL) {
        heapFree(file);
        task->work->bg2.charFile = NULL;
    }
    file = task->work->bg2.screenFile;
    if (file == NULL) {
        return;
    }
    heapFree(file);
    task->work->bg2.screenFile = NULL;
}

/* Puts the menu's two backgrounds on both screens and clears the backgrounds'
 * offsets. */
void uploadFieldMenuBackgrounds(struct FieldMenuTask *task) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    chars     = task->work->bg.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2S_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = task->work->bg.palette;
    size    = getPaletteSize((s32) task->work->bg.paletteFile, palette);
    loadSubPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    screenData       = task->work->bg.screen;
    screen.bg        = 0;
    screen.unk2      = 0;
    screen.unk4      = 0;
    screen.x         = 0;
    screen.y         = 0;
    screen.srcX      = 0;
    screen.srcY      = 0;
    screen.width     = 0x20;
    screen.height    = 0x20;
    screen.src       = screenData->data;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copySubBgScreenAndFlush((u8 *) &screen);

    chars     = task->work->bg.chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = task->work->bg.palette;
    size    = getPaletteSize((s32) task->work->bg.paletteFile, palette);
    loadMainPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    screenData       = task->work->bg.screen;
    screen.bg        = 0;
    screen.unk2      = 0;
    screen.unk4      = 0;
    screen.x         = 0;
    screen.y         = 0;
    screen.srcX      = 0;
    screen.srcY      = 0;
    screen.width     = 0x20;
    screen.height    = 0x20;
    screen.src       = screenData->data;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);

    chars     = task->work->bg2.chars;
    copy.src  = chars->data;
    copy.dest = (void *) (G2_GetBG2CharPtr() + 0x7000);
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = task->work->bg2.palette;
    size    = getPaletteSize((s32) task->work->bg2.paletteFile, palette);
    loadMainPalette(0x50, (u16) (size >> 1), (s32) palette->pRawData);
    screenData       = task->work->bg2.screen;
    screen.bg        = 2;
    screen.unk2      = 0x380;
    screen.unk4      = 5;
    screen.x         = 0;
    screen.y         = 0;
    screen.srcX      = 0;
    screen.srcY      = 0;
    screen.width     = 0x20;
    screen.height    = 0x20;
    screen.src       = screenData->data;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);

    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Clears both screens' background and sprite VRAM and their sprites, takes
 * their VRAM banks away (GX_DisableBankFor*) and turns their blending off. */
void clearBgAndSpriteVram(struct FieldMenuTask *task) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    REG_BLDCNT = 0;
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    REG_DB_BLDCNT = 0;
}

/* Sets up the menu's text slots: 1, 2, 4 and 5 of the main screen and 2 of
 * the sub screen (loadSubFontEntry, loadMainFontEntry). */
void initFieldMenuText(struct FieldMenuTask *task) {
    loadSubFontEntry(1, 2, 0xF);
    loadSubFontEntry(2, 3, 0xF);
    loadSubFontEntry(4, 4, 0xF);
    loadSubFontEntry(5, 5, 0xF);
    loadMainFontEntry(2, 6, 0xF);
}

/* Frees them. */
void freeFieldMenuText(struct FieldMenuTask *task) {
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(4);
    releaseSubGfxSlotsWithFile(5);
    releaseMainGfxSlotsWithFile(2);
}

/* Creates the six entries' sprites, the kind 0x3E7 sprite and the entries'
 * background priority. */
void createFieldMenuEntrySprites(struct FieldMenuTask *task) {
    task->work->sprites[0] = createMainSprite(0x214, 0x30, 0x28, 0, 0);
    task->work->sprites[1] = createMainSprite(0x216, 0x80, 0x28, 0, 0);
    task->work->sprites[2] = createMainSprite(0x218, 0xD0, 0x28, 0, 0);
    task->work->sprites[3] = createMainSprite(0x215, 0x30, 0x60, 0, 0);
    task->work->sprites[4] = createMainSprite(0x219, 0x80, 0x60, 0, 0);
    task->work->sprites[5] = createMainSprite(0x217, 0xD0, 0x60, 0, 0);
    task->work->unk48      = createMainSprite(0x3E7, 0, 0x78, 1, 0);
    setMainSpriteBgPriority(task->work->unk48, 2);
}

/* Makes the entries' touch buttons and shows the selected entry. */
void createFieldMenuEntryButtons(struct FieldMenuTask *task) {
    s32 i;

    task->unk2C = createButtonGroup(6, ((s16 *) task->unk20)[4], handleFieldMenuEntryButtons);
    for (i = 0; i < 6; i++) {
        addSpriteButton((s16) task->work->sprites[i], 0, task->unk2C);
    }
    setMainSpriteAnim(task->work->sprites[((s16 *) task->unk20)[4]], 1, -1);
    drawFieldMenuEntryName(task, 6, 0x10, 2, 1, 4);
}

/* The entries' button callback: moves the selection, redraws the entries'
 * name and, on a tap or A, fades the menu out and opens the entry. */
void handleFieldMenuEntryButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 id;
    struct FieldMenuTask *task = FIELD_MENU_TASK;
    s32 changed                = 0;
    s32 i;

    id = getTaskId(group);
    if (touched != -1) {
        if (touched != ((s16 *) task->unk20)[4]) {
            ((s16 *) task->unk20)[4] = touched;
            changed                  = 1;
        }
    }
    if (changed == 1) {
        for (i = 0; i < 6; i++) {
            setMainSpriteAnim(task->work->sprites[i], 0, -1);
        }
        setMainSpriteAnim(task->work->sprites[((s16 *) task->unk20)[4]], 1, -1);
        drawFieldMenuEntryName(task, 6, 0x10, 2, 1, 4);
    }
    if (takeButtonGroupTap(id) != 0 || (getPadPressed() & 1) != 0) {
        playSound(1);
        closeBackButton();
        task->state = 0x3F2;
    }
}
