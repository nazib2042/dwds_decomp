#include "menus/digimon/item_menu.h"
#include "battle/battle_mode/battle_bg.h"
#include "battle/battle_state.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/chr_system.h"
#include "battle/characters/fade_sprite_slot.h"
#include "battle/characters/move_script.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "items/inventory_queries.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digimon_menu.h"
#include "menus/shop/shop.h"
#include "menus/widgets/compare_colors.h"
#include "menus/widgets/icon_display.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/item_menu_panel.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/scroll_bar.h"
#include "menus/widgets/unit_panel_slots.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The bits at 0x14 of an item record (getConsumableItemData) that pick its icons. */
struct ItemRecord {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u8 unkE[6];
    /* 0x14 */ u32 unk14_0 : 24;
    u32 flag0 : 1;
    u32 flag1 : 1;
    u32 flag2 : 1;
    u32 flag3 : 1;
    u32 flag4 : 1;
    u32 unk14_1 : 3;
};

/* The work of the item menu's button groups: the icons' (handleItemIconChoice)
 * and the popups'. */
struct ItemPopupWork {
    /* 0x0 */ struct ItemRecord *item;
    /* 0x4 */ struct ItemSlot *slot;
    /* 0x8 */ u8 flags;
    /* 0x9 */ u8 step;
    /* 0xA */ s16 unkA;
    /* 0xC */ u8 unkC; /* on use: 0 closes the details, else restores the back button */
};

/* Leaves the item menu: frees its text, its fonts, every sprite, its
 * backgrounds, its windows and their frames (/dat/bg/m_win_2), and stops the
 * main screen's background effects. */
void destroyItemMenu(struct ItemMenu *menu) {
    if (menu->graphics->text.width != 0 && menu->graphics->text.height != 0) {
        freeWindowImage(&menu->graphics->text);
        memset(&menu->graphics->text, 0, sizeof(menu->graphics->text));
    }
    unloadItemMenuFonts();
    freeMainSprites();
    freeSubSprites();
    freeItemMenuBgs(menu);
    clearItemMenuScreenBuffers();
    if (menu->windows[0] != 0xFF) {
        closeWindow(menu->windows[0]);
        menu->windows[0] = 0xFF;
    }
    if (menu->windows[1] != 0xFF) {
        closeWindow(menu->windows[1]);
        menu->windows[1] = 0xFF;
    }
    if (menu->windows[2] != 0xFF) {
        closeWindow(menu->windows[2]);
        menu->windows[2] = 0xFF;
    }
    if (menu->windows[3] != 0xFF) {
        closeWindow(menu->windows[3]);
        menu->windows[3] = 0xFF;
    }
    if (menu->windows[4] != 0xFF) {
        closeWindow(menu->windows[4]);
        menu->windows[4] = 0xFF;
    }
    unloadMainWindowFrame();
    unloadSubWindowFrame();
    stopMainBgEffectTask();
}

/* Whether the item menu is gone: its task clears ITEM_MENU when it
 * ends (onItemMenuEnd). */
u8 isItemMenuClosed(void) {
    return ITEM_MENU == NULL;
}

/* Opens the item menu: loads its overlays, makes its task and its blocks, its
 * backgrounds, fonts, window frame, sprites and fade-ins. */
void openItemMenu(void) {
    struct ItemMenu *menu;

    loadOverlay(0);
    loadOverlay(3);
    setupDisplayModeScreens(0xA);
    menu             = (struct ItemMenu *) createTask(tickItemMenu, 0x11A);
    ITEM_MENU        = menu;
    menu->task.onEnd = onItemMenuEnd;
    menu->unk24      = &data_021db5f8;

    menu->list0 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->list0, sizeof(struct ScrollList));
    menu->list1 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->list1, sizeof(struct ScrollList));
    menu->popup = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->popup, sizeof(struct ScrollList));
    menu->unk38 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->unk38, sizeof(struct ScrollList));
    menu->graphics = heapAlloc(sizeof(struct ItemMenuGraphics), 4);
    memset(menu->graphics, 0, sizeof(struct ItemMenuGraphics));

    menu->state         = 0;
    menu->unk20         = 0;
    menu->choice        = 0;
    menu->prevChoice    = 0;
    menu->scrollBar     = -1;
    menu->choiceButtons = -1;
    menu->list0Buttons  = -1;
    menu->arrowButtons  = -1;
    menu->popupButtons  = -1;
    menu->unk50         = -1;
    menu->list1Buttons  = -1;
    menu->windows[0]    = 0xFF;
    menu->windows[1]    = 0xFF;
    menu->windows[2]    = 0xFF;
    menu->windows[3]    = 0xFF;
    menu->windows[4]    = 0xFF;
    menu->itemId        = 0xFFFF;

    loadItemMenuBgs(menu);
    uploadItemMenuBackgrounds(menu);
    setMainWindowBackgrounds(2, 1);
    setSubWindowBackgrounds(2, 1);
    loadItemMenuFonts();
    loadMainWindowFrameInSlot(1, 2);
    loadSubWindowFrameInSlot(0, 2);
    menu->windows[0] = createMenuWindow(10, 1, 0, 0);
    menu->unk5C      = createSubSprite(0x424, 0, 0, 0xF, 0);
    menu->unk58      = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
    menu->unk60      = createMainSprite(0x225, 0xA4, 0xB0, 0xE, 0);
    initBattleUnitPanels();
    initBattleSpriteSlots();
    startMainBgEffectTask();
    startMainFadeIn(0x10);
    startSubFadeIn(0x10);
}

/* The item menu task's destructor. */
void onItemMenuEnd(void) {
    struct ItemMenu *menu = (struct ItemMenu *) getCurrentTask();

    freeBattleUnitPanelTexts();
    heapFree(menu->graphics);
    heapFree(menu->list0);
    heapFree(menu->list1);
    heapFree(menu->popup);
    heapFree(menu->unk38);
    ITEM_MENU = NULL;
}

/* Runs the item menu's task: its state machine. */
void tickItemMenu(void) {
    struct ItemMenu *menu;

    menu = (struct ItemMenu *) getCurrentTask();
    switch (menu->state) {
        case 0:
            menu->windows[1] = createMenuWindow(1, 1, 0x20, 8);
            menu->windows[2] = createMenuWindow(5, 0, -0x1f, 4);
            createMainSpriteAt(0x225, 0xa4, 0xb0, 0xe, 0, menu->unk60);
            menu->state++;
            return;
        case 1: {
            struct WindowSlideParams params;

            params.window = menu->windows[1];
            params.x      = 0x10;
            params.y      = 8;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[2];
            params.x      = 1;
            params.y      = 4;
            params.speed  = 2;
            startWindowSlide(&params);
            menu->state++;
            return;
        }
        case 2: {
            s32 done;
            s32 slideDone;

            done      = isWindowSlideDone(menu->windows[1]);
            slideDone = isWindowSlideDone(menu->windows[2]);
            if (done == 0 || slideDone == 0) {
                return;
            }
            menu->state++;
            menu->choiceSprite = createMainSprite(0x3c4, -0x18, 0, 0xb, 0);
            return;
        }
        case 3:
            createWideTextWindow(0x10, &menu->graphics->text, 2, 0, 2, 1);
            createBackButton((s16 *) &menu->state, 0x2332, 0x10, 0xa8, 0x30, 0x10, 2);
            createItemChoiceButtons(menu);
            menu->state = 0xa;
            return;
        case 0x3f2:
            freeItemChoiceButtons(menu);
            closeBackButton();
            menu->state++;
            return;
        case 0x3f3:
            buildItemList(menu);
            pauseItemList(menu);
            menu->state++;
            return;
        case 0x3f4:
            openItemMenuBagDisplay(menu);
            openItemMenuRecordDisplay(menu);
            menu->state++;
            return;
        case 0x3f5:
            createWideTextWindow(0x11, &menu->graphics->text, 2, 0, 2, 1);
            createBackButton((s16 *) &menu->state, 0x233c, 0x10, 0xa8, 0x30, 0x10, 2);
            resumeItemList(menu);
            menu->state = 0x14;
            return;
        case 0x7da:
            freeItemChoiceButtons(menu);
            closeBackButton();
            menu->state++;
            return;
        case 0x7db:
            buildKeyItemList(menu);
            pauseKeyItemList(menu);
            menu->state++;
            return;
        case 0x7dc:
            openItemMenuKeyItemDisplay(menu);
            openItemMenuNameDisplay(menu);
            menu->state++;
            return;
        case 0x7dd:
            createWideTextWindow(0x11, &menu->graphics->text, 2, 0, 2, 1);
            createBackButton((s16 *) &menu->state, 0x2346, 0x10, 0xa8, 0x30, 0x10, 2);
            resumeKeyItemList(menu);
            menu->state = 0x1e;
            return;
        case 0x3fc:
            pauseItemList(menu);
            closeBackButton();
            menu->state++;
            return;
        case 0x3fd:
            createBackButton((s16 *) &menu->state, 0x235a, 0x10, 0xa8, 0x30, 0x10, 2);
            openItemThreeChoiceMenu(menu);
            createWideTextWindow(0x12, &menu->graphics->text, 2, 0, 2, 1);
            menu->state = 0x32;
            return;
        case 0x233c:
            playSound(3);
            closeItemMenuRecordDisplay();
            closeItemMenuBagDisplay();
            closeItemList(menu);
            menu->state++;
            return;
        case 0x2346:
            playSound(3);
            closeItemMenuNameDisplay();
            closeItemMenuKeyItemDisplay();
            closeKeyItemList(menu);
            menu->state++;
            return;
        case 0x2347:
            menu->state = 3;
            return;
        case 0x41a: {
            struct WindowCloseParams params;

            closeItemThreeChoiceMenu(menu);
            closeItemList(menu);
            closeBackButton();
            closeItemMenuBagDisplay();
            closeItemMenuRecordDisplay();
            freeMainSprite(menu->choiceSprite);
            params.window = menu->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            menu->state++;
            return;
        }
        case 0x41b: {
            s32 done;
            s32 done2;

            done  = isWindowCloseDone(menu->windows[2]);
            done2 = isWindowCloseDone(menu->windows[1]);
            if (done != 0 && done2 != 0) {
                menu->state++;
            }
            return;
        }
        case 0x41c:
            if (menu->windows[2] != 0xff) {
                closeWindow(menu->windows[2]);
                menu->windows[2] = 0xff;
            }
            if (menu->windows[1] != 0xff) {
                closeWindow(menu->windows[1]);
                menu->windows[1] = 0xff;
            }
            menu->state++;
            return;
        case 0x41d:
            menu->state = 0x64;
            return;
        case 0x802:
            closeItemThreeChoiceMenu(menu);
            menu->state++;
            return;
        case 0x803:
            openItemTwoChoiceDialog(menu);
            createBackButton((s16 *) &menu->state, 0xfd2, 0x10, 0xa8, 0x30, 0x10, 2);
            menu->state = 0xbea;
            return;
        case 0xfd2:
            closeBackButton();
            closeItemTwoChoiceDialog(menu);
            menu->state++;
            return;
        case 0xfd3:
            createBackButton((s16 *) &menu->state, 0x233c, 0x10, 0xa8, 0x30, 0x10, 2);
            resumeItemList(menu);
            menu->state = 0x14;
            return;
        case 0x13ba:
            closeItemMenuRecordDisplay();
            closeItemMenuBagDisplay();
            closeItemList(menu);
            closeBackButton();
            closeItemTwoChoiceDialog(menu);
            menu->state++;
            return;
        case 0x13bb:
            buildItemList(menu);
            pauseItemList(menu);
            menu->state++;
            return;
        case 0x13bc:
            openItemMenuBagDisplay(menu);
            openItemMenuRecordDisplay(menu);
            menu->state++;
            return;
        case 0x13bd:
            menu->state++;
            return;
        case 0x13be:
            createWideTextWindow(0x11, &menu->graphics->text, 2, 0, 2, 1);
            createBackButton((s16 *) &menu->state, 0x233c, 0x10, 0xa8, 0x30, 0x10, 2);
            resumeItemList(menu);
            menu->state = 0x14;
            return;
        case 0x235a:
            playSound(3);
            closeItemThreeChoiceMenu(menu);
            closeBackButton();
            menu->state++;
            return;
        case 0x235b:
            createWideTextWindow(0x11, &menu->graphics->text, 2, 0, 2, 1);
            createBackButton((s16 *) &menu->state, 0x233c, 0x10, 0xa8, 0x30, 0x10, 2);
            resumeItemList(menu);
            menu->state = 0x14;
            return;
        case 0x64: {
            struct ItemSlot *slot;
            u16 *text;

            menu->windows[3] = createMenuWindow(0xd, 1, -0x1f, 0xa);
            menu->windows[4] = createMenuWindow(0xc, 0, 2, -5);
            text             = getItemName((s16) menu->itemId);
            slot             = getItemSlot((u16) menu->itemId);
            openIconDisplay(menu->windows[4], 2, 1, 0, 0, 0x3d2, 0xc, text, slot->count);
            menu->state++;
            return;
        }
        case 0x65: {
            struct WindowSlideParams params;

            params.window = menu->windows[3];
            params.x      = 1;
            params.y      = 0xa;
            params.speed  = 2;
            startWindowSlide(&params);
            params.window = menu->windows[4];
            params.x      = 2;
            params.y      = 1;
            params.speed  = 1;
            startWindowSlide(&params);
            menu->state++;
            return;
        }
        case 0x66: {
            s32 done;
            s32 slideDone;

            done      = isWindowSlideDone(menu->windows[3]);
            slideDone = isWindowSlideDone(menu->windows[4]);
            if (done == 0 || slideDone == 0) {
                return;
            }
            createUnitPanelSprites(0x100, 0, 0xb);
            menu->state++;
            menu->timer = 0;
            return;
        }
        case 0x67:
            updateBattleUnitPanels();
            updateBattleSpriteSlots();
            if (menu->timer++ < 8) {
                return;
            }
            moveUnitPanelSprites(0, 0);
            createBackButton((s16 *) &menu->state, 0x2396, 0x10, 0xa8, 0x30, 0x10, 2);
            openItemPopup(menu);
            createWideTextWindow(0x13, &menu->graphics->text, 2, 0, 2, 1);
            menu->state = 0x6e;
            menu->timer = 0;
            return;
        case 0x6e:
            updateBattleUnitPanels();
            updateBattleSpriteSlots();
            return;
        case 0x2396: {
            struct WindowCloseParams params;

            playSound(3);
            params.window = menu->windows[3];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            freeUnitPanels();
            closeItemPopup(menu);
            menu->state++;
            return;
        }
        case 0x2397: {
            s32 done;
            s32 done2;

            done  = isWindowCloseDone(menu->windows[3]);
            done2 = isWindowCloseDone(menu->windows[4]);
            if (done != 0 && done2 != 0) {
                menu->state++;
            }
            return;
        }
        case 0x2398:
            if (menu->windows[3] != 0xff) {
                closeWindow(menu->windows[3]);
                menu->windows[3] = 0xff;
            }
            if (menu->windows[4] != 0xff) {
                closeWindow(menu->windows[4]);
                menu->windows[4] = 0xff;
            }
            menu->state++;
            return;
        case 0x78:
            menu->windows[1] = createMenuWindow(1, 1, 0x20, 8);
            menu->windows[2] = createMenuWindow(5, 0, -0x1f, 4);
            buildItemList(menu);
            pauseItemList(menu);
            menu->state++;
            return;
        case 0x79:
            openItemMenuBagDisplay(menu);
            openItemMenuRecordDisplay(menu);
            menu->state++;
            return;
        case 0x7a: {
            struct WindowSlideParams params;

            params.window = menu->windows[1];
            params.x      = 0x10;
            params.y      = 8;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[2];
            params.x      = 1;
            params.y      = 4;
            params.speed  = 2;
            startWindowSlide(&params);
            menu->state++;
            return;
        }
        case 0x7b: {
            s32 done;
            s32 slideDone;

            done      = isWindowSlideDone(menu->windows[1]);
            slideDone = isWindowSlideDone(menu->windows[2]);
            if (done == 0 || slideDone == 0) {
                return;
            }
            menu->state++;
            menu->choiceSprite = createMainSprite(0x3c4, -0x18, 0, 0xb, 0);
            setMainSpriteAnim(menu->choiceSprite, menu->choice + 1, -1);
            return;
        }
        case 0x7c:
            menu->state++;
            return;
        case 0x7d:
            createWideTextWindow(0x11, &menu->graphics->text, 2, 0, 2, 1);
            resumeItemList(menu);
            createBackButton((s16 *) &menu->state, 0x233c, 0x10, 0xa8, 0x30, 0x10, 2);
            menu->state = 0x14;
            return;
        case 0x2332:
            playSound(3);
            freeItemChoiceButtons(menu);
            menu->state = 0x384;
            return;
        case 0x384:
            destroyItemMenu(menu);
            menu->state++;
            return;
        case 0x385:
            endTask(menu);
            return;
        case 0x233d:
            menu->state = 3;
            return;
        case 0x2399:
            menu->state = 0x78;
            return;
        case 0xa:
        case 0x14:
        case 0x1e:
        case 0x32:
        case 0xbea:
            break;
    }
}

/* Loads the graphics of the item menu's four backgrounds: entries 0xF, 0xF, 4
 * and 0x63 of data_0213537c (/dat/bg/m_bg02 twice, md_flame00, and b_hani01
 * with b_dwaku's palette). */
void loadItemMenuBgs(struct ItemMenu *menu) {
    const char **files;

    files                             = getBgGraphicsFiles(0xF);
    menu->graphics->bg[0].paletteFile = loadPaletteFile(&menu->graphics->bg[0].palette, files[0]);
    menu->graphics->bg[0].charFile    = loadCharFile(&menu->graphics->bg[0].chars, files[1]);
    menu->graphics->bg[0].screenFile  = loadScreenFile(&menu->graphics->bg[0].screen, files[2]);

    files                             = getBgGraphicsFiles(0xF);
    menu->graphics->bg[1].paletteFile = loadPaletteFile(&menu->graphics->bg[1].palette, files[0]);
    menu->graphics->bg[1].charFile    = loadCharFile(&menu->graphics->bg[1].chars, files[1]);
    menu->graphics->bg[1].screenFile  = loadScreenFile(&menu->graphics->bg[1].screen, files[2]);

    files                             = getBgGraphicsFiles(4);
    menu->graphics->bg[2].paletteFile = loadPaletteFile(&menu->graphics->bg[2].palette, files[0]);
    menu->graphics->bg[2].charFile    = loadCharFile(&menu->graphics->bg[2].chars, files[1]);
    menu->graphics->bg[2].screenFile  = loadScreenFile(&menu->graphics->bg[2].screen, files[2]);

    files                             = getBgGraphicsFiles(0x63);
    menu->graphics->bg[3].paletteFile = loadPaletteFile(&menu->graphics->bg[3].palette, files[0]);
    menu->graphics->bg[3].charFile    = loadCharFile(&menu->graphics->bg[3].chars, files[1]);
    menu->graphics->bg[3].screenFile  = loadScreenFile(&menu->graphics->bg[3].screen, files[2]);
}

/* Frees the item menu's backgrounds. */
void freeItemMenuBgs(struct ItemMenu *menu) {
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
    if (menu->graphics->bg[2].paletteFile != NULL) {
        heapFree(menu->graphics->bg[2].paletteFile);
        menu->graphics->bg[2].paletteFile = NULL;
    }
    if (menu->graphics->bg[2].charFile != NULL) {
        heapFree(menu->graphics->bg[2].charFile);
        menu->graphics->bg[2].charFile = NULL;
    }
    if (menu->graphics->bg[2].screenFile != NULL) {
        heapFree(menu->graphics->bg[2].screenFile);
        menu->graphics->bg[2].screenFile = NULL;
    }
    if (menu->graphics->bg[3].paletteFile != NULL) {
        heapFree(menu->graphics->bg[3].paletteFile);
        menu->graphics->bg[3].paletteFile = NULL;
    }
    if (menu->graphics->bg[3].charFile != NULL) {
        heapFree(menu->graphics->bg[3].charFile);
        menu->graphics->bg[3].charFile = NULL;
    }
    if (menu->graphics->bg[3].screenFile != NULL) {
        heapFree(menu->graphics->bg[3].screenFile);
        menu->graphics->bg[3].screenFile = NULL;
    }
}

/* Loads the item menu's backgrounds: copies their characters and screens to
 * VRAM, loads their palettes and starts the palette effects. */
void uploadItemMenuBackgrounds(struct ItemMenu *menu) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    chars     = menu->graphics->bg[0].chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2S_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = menu->graphics->bg[0].palette;
    size    = getPaletteSize((s32) menu->graphics->bg[0].paletteFile, palette);
    loadSubPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    menu->subPaletteEffect = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
    screenData             = menu->graphics->bg[0].screen;
    screen.bg              = 0;
    screen.unk2            = 0;
    screen.unk4            = 0;
    screen.x               = 0;
    screen.y               = 0;
    screen.srcX            = 0;
    screen.srcY            = 0;
    screen.width           = 0x20;
    screen.height          = 0x20;
    screen.src             = screenData->data;
    screen.srcWidth        = 0x20;
    screen.srcHeight       = 0x20;
    copySubBgScreenAndFlush((u8 *) &screen);

    chars     = menu->graphics->bg[1].chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2_GetBG3CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = menu->graphics->bg[1].palette;
    size    = getPaletteSize((s32) menu->graphics->bg[1].paletteFile, palette);
    loadMainPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    menu->mainPaletteEffect = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
    screenData              = menu->graphics->bg[1].screen;
    screen.bg               = 3;
    screen.unk2             = 0;
    screen.unk4             = 0;
    screen.x                = 0;
    screen.y                = 0;
    screen.srcX             = 0;
    screen.srcY             = 0;
    screen.width            = 0x20;
    screen.height           = 0x20;
    screen.src              = screenData->data;
    screen.srcWidth         = 0x20;
    screen.srcHeight        = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);

    chars     = menu->graphics->bg[2].chars;
    copy.src  = chars->data;
    copy.dest = (void *) (G2_GetBG2CharPtr() + 0x7000);
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = menu->graphics->bg[2].palette;
    size    = getPaletteSize((s32) menu->graphics->bg[2].paletteFile, palette);
    /* match depends on the equal-arm ternary: it emits no extra instructions,
     * but puts the main background-offset setup in the ROM's order. */
    loadMainPalette(0x50, (u16) (menu ? (size >> 1) : (size >> 1)), (s32) palette->pRawData);
    screenData       = menu->graphics->bg[2].screen;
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

/* Clears the VRAM of both screens' backgrounds and sprites, their OAM and
 * their blending: the same as clearTamerScreenBuffers. */
void clearItemMenuScreenBuffers(void) {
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

/* Loads the fonts the item menu writes with on both screens: font_dg, font00,
 * font_s and font_s2 (1, 2, 4 and 5 of data_02127184). */
void loadItemMenuFonts(void) {
    loadMainFontEntry(1, 3, 0xF);
    loadMainFontEntry(2, 5, 0xF);
    loadMainFontEntry(4, 0xA, 0x10);
    loadMainFontEntry(5, 0xB, 0x10);
    loadSubFontEntry(1, 2, 0xF);
    loadSubFontEntry(2, 4, 0xF);
    loadSubFontEntry(4, 6, 0xF);
    loadSubFontEntry(5, 8, 0xF);
}

/* Unloads the fonts of loadItemMenuFonts. */
void unloadItemMenuFonts(void) {
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(2);
    releaseMainGfxSlotsWithFile(4);
    releaseMainGfxSlotsWithFile(5);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(4);
    releaseSubGfxSlotsWithFile(5);
}

/* Opens the item record display of the first list's cursor item in window 1. */
void openItemMenuRecordDisplay(struct ItemMenu *menu) {
    struct Params02050ffc params;

    params.window = menu->windows[1];
    params.x      = 1;
    params.y      = 7;
    params.unk6   = 3;
    params.unk8   = 1;
    params.item   = menu->list0Items[menu->list0->scroll + menu->list0->cursor];
    params.unkE   = 0;
    params.unk10  = 1;
    params.unkC   = 2;
    params.unk12  = 2;
    params.unk14  = 0x51;
    params.unk16  = 2;
    params.unk18  = 1;
    openItemRecordDisplay(0, &params);
}

/* Closes the display that openItemMenuRecordDisplay opens. */
void closeItemMenuRecordDisplay(void) {
    freeItemRecordDisplaySprites(0);
    closeItemRecordDisplay(0);
}

/* Opens the bag display in window 2 and remembers its list and the first
 * list's cursor item. */
void openItemMenuBagDisplay(struct ItemMenu *menu) {
    struct {
        u8 window;
        s16 x;
        s16 y;
        s16 unk6;
        s16 unk8;
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        s16 unk12;
        s16 unk14;
        s16 unk16;
        s16 unk18;
        s16 unk1A;
        s16 unk1C;
        s16 unk1E;
    } params;

    params.window = menu->windows[2];
    params.x      = 0;
    params.y      = 0;
    params.unk6   = 2;
    params.unk8   = 3;
    params.unkA   = 4;
    params.unkC   = 5;
    params.unkE   = 6;
    params.unk10  = 7;
    params.unk12  = 8;
    params.unk14  = 9;
    params.unk16  = 2;
    params.unk18  = 1;
    params.unk1A  = 2;
    params.unk1C  = 0;
    params.unk1E  = menu->list0->scroll;
    openBagDisplay(0, &params);
    menu->list0Items = (s16 *) getBagDisplayItems(0);
    menu->itemId     = menu->list0Items[menu->list0->scroll + menu->list0->cursor];
}

/* Closes the displays that openItemMenuBagDisplay opens. */
void closeItemMenuBagDisplay(void) {
    freeBagDisplaySprites(0);
    closeBagDisplay(0);
}

/* Opens the item name display of the second list's cursor item in window 1. */
void openItemMenuNameDisplay(struct ItemMenu *menu) {
    struct {
        u8 window;
        s16 x;
        s16 y;
        s16 item;
        s16 unk8;
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
    } params;

    params.window = menu->windows[1];
    params.x      = 0;
    params.y      = 0;
    params.item   = menu->list1Items[menu->list1->scroll + menu->list1->cursor] + 0x1AD;
    params.unk8   = 0;
    params.unkA   = 2;
    params.unkC   = 0x51;
    params.unkE   = 2;
    params.unk10  = 1;
    openItemNameDisplay(0, &params);
}

/* Closes the display that openItemMenuNameDisplay opens. */
void closeItemMenuNameDisplay(void) {
    freeItemNameDisplaySprite(0);
    closeItemNameDisplay(0);
}

/* Opens the key item display in window 2 and remembers its list and the
 * first list's cursor item as the key item. */
void openItemMenuKeyItemDisplay(struct ItemMenu *menu) {
    struct {
        u8 window;
        s16 x;
        s16 y;
        s16 unk6;
        s16 unk8;
        s16 unkA;
        s16 unkC;
        s16 unkE;
        s16 unk10;
        s16 unk12;
    } params;

    params.window = menu->windows[2];
    params.x      = 0;
    params.y      = 0;
    params.unk6   = 2;
    params.unk8   = 3;
    params.unkA   = 2;
    params.unkC   = 1;
    params.unkE   = 2;
    params.unk10  = 0;
    params.unk12  = menu->list1->scroll;
    openKeyItemDisplay(0, &params);
    menu->list1Items = (s16 *) getKeyItemDisplayList(0);
    menu->unk9A      = menu->list1Items[menu->list0->scroll + menu->list0->cursor] + 0x1AD;
}

/* Closes the displays that openItemMenuKeyItemDisplay opens. */
void closeItemMenuKeyItemDisplay(void) {
    freeKeyItemDisplaySprites(0);
    closeKeyItemDisplay(0);
}

/* Makes the touch buttons of the two choices and shows the cursor on the one
 * chosen. */
void createItemChoiceButtons(struct ItemMenu *menu) {
    s32 i;

    menu->choiceButtons = createButtonGroup(0x30, menu->choice, handleItemChoiceButtons);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229ef88[i * 4], data_ov006_0229ef88[i * 4 + 1], data_ov006_0229ef88[i * 4 + 2],
                      data_ov006_0229ef88[i * 4 + 3], 0, menu->choiceButtons);
    }
    setMainSpriteAnim(menu->choiceSprite, menu->choice + 1, -1);
}

/* Removes the touch buttons of the two choices. */
void freeItemChoiceButtons(struct ItemMenu *menu) {
    if (menu->choiceButtons != -1) {
        closeButtonGroup(menu->choiceButtons);
        menu->choiceButtons = -1;
    }
}

/* The two choices' callback: a touch moves the cursor, and A or a touch
 * released on a button goes on to the list of the choice, the menu's state
 * 0x3F2 for the first and 0x7DA for the second. */
void handleItemChoiceButtons(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    struct ItemMenu *menu = ITEM_MENU;
    s32 id                = getTaskId(group);

    changed = FALSE;
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (menu->choice != button) {
                menu->prevChoice = menu->choice;
                menu->choice     = button;
                changed          = TRUE;
            }
            break;
        case 1:
            if (menu->choice != button) {
                menu->prevChoice = menu->choice;
                menu->choice     = button;
                changed          = TRUE;
            }
            break;
    }
    if ((getPadPressed() & PAD_BUTTON_A) || takeButtonGroupTap(id) != 0) {
        playSound(1);
        switch (menu->choice) {
            case 0:
                changed     = TRUE;
                menu->state = 0x3F2;
                break;
            case 1:
                changed     = TRUE;
                menu->state = 0x7DA;
                break;
        }
    }
    if (changed == TRUE) {
        setMainSpriteAnim(menu->choiceSprite, menu->choice + 1, -1);
    }
}

/* Fills list0 with the items (countItems), makes its scroll bar and its swipe
 * arrows when there are more than 6, and gives it a button for each row. */
void buildItemList(struct ItemMenu *menu) {
    struct {
        s16 value;
        s16 rows;
        s16 count;
        s16 x;
        s16 y;
        s16 width;
        s16 height;
        u32 sprite;
        s16 spriteX;
        s16 spriteY;
    } params;
    s32 i;

    menu->list0->count     = countItems();
    menu->list0->rows      = menu->list0->count;
    menu->list0->maxScroll = 0;
    if (menu->list0->count > 6) {
        menu->list0->rows      = 6;
        menu->list0->maxScroll = menu->list0->count - 6;
        menu->scrollBarSprite  = createMainSprite(0x3A1, 0, 0, 0xC, 0);
        createItemListArrows(menu);
        params.value    = menu->list0->scroll;
        params.rows     = 6;
        params.count    = menu->list0->count;
        params.x        = 0xE8;
        params.y        = 0x28;
        params.width    = 0x10;
        params.height   = 0x60;
        params.sprite   = menu->scrollBarSprite;
        params.spriteX  = 0;
        params.spriteY  = -8;
        menu->scrollBar = createScrollBar(0, &params);
    }
    if (menu->list0->cursor >= menu->list0->count) {
        menu->list0->cursor = menu->list0->count - 1;
    }
    if (menu->list0->scroll > menu->list0->maxScroll) {
        menu->list0->scroll = menu->list0->maxScroll;
    }
    menu->list0Buttons = createButtonGroup(0x30, menu->list0->cursor, handleItemArrowInput);
    for (i = 0; i < menu->list0->rows; i++) {
        addRectButton(data_ov006_0229f020[i * 4], data_ov006_0229f020[i * 4 + 1], data_ov006_0229f020[i * 4 + 2],
                      data_ov006_0229f020[i * 4 + 3], 0, menu->list0Buttons);
    }
    if (menu->list0->count <= 0) {
        return;
    }
    shiftMainPalette((s16) (menu->list0->cursor + 0x31), 1, 8);
}

/* Closes list0: its scroll bar and arrows, the light of its rows (colors 0x31
 * to 0x36), the text of window 2 and two parts of window 1, and its buttons. */
void closeItemList(struct ItemMenu *menu) {
    struct Window *window;

    if (menu->scrollBar != -1) {
        closeScrollBar(menu->scrollBar);
        menu->scrollBar = -1;
        freeMainSprite(menu->scrollBarSprite);
        menu->scrollBarSprite = -1;
        freeItemListArrows(menu);
    }
    shiftMainPalette(0x31, 6, 0);
    window = getWindow(menu->windows[2]);
    fillWindowMap24(menu->windows[2], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[2]);
    fillWindowMap24(menu->windows[1], 3, 1, 9, 2, 0);
    fillWindowMap24(menu->windows[1], 1, 7, 13, 8, 0);
    redrawWindow(menu->windows[1]);
    if (menu->list0Buttons != -1) {
        closeButtonGroup(menu->list0Buttons);
        menu->list0Buttons = -1;
    }
}

/* Pauses list0's buttons, its scroll bar and its arrows. */
void pauseItemList(struct ItemMenu *menu) {
    pauseButtonGroup(menu->list0Buttons);
    if (menu->scrollBar == -1) {
        return;
    }
    pauseScrollBar(menu->scrollBar);
    pauseButtonGroup(menu->arrowButtons);
}

/* Resumes list0's buttons, its scroll bar and its arrows. */
void resumeItemList(struct ItemMenu *menu) {
    resumeButtonGroup(menu->list0Buttons);
    if (menu->scrollBar == -1) {
        return;
    }
    resumeScrollBar(menu->scrollBar);
    resumeButtonGroup(menu->arrowButtons);
}

/* The arrows' callback: scrolls list0 by the d-pad and the scroll bar, follows
 * its cursor and starts the item's use on a tap. */
void handleItemArrowInput(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 id;
    s32 changed;
    struct ItemMenu *menu = ITEM_MENU;

    id      = getTaskId(group);
    changed = 0;
    getTouchX();
    getTouchY();
    if (menu->scrollBar != -1) {
        menu->list0->scroll = getScrollBarPos(menu->scrollBar);
        switch (menu->list0->cursor) {
            case 0:
                if (menu->list0->scroll > 0 && (getPadRepeat() & 0x40) != 0 &&
                    isTouchInRects((s16 *) data_ov006_0229f020, menu->list0->rows) != 1) {
                    menu->list0->scroll--;
                    playSound(changed);
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    changed = 1;
                }
                break;
            case 5:
                if (menu->list0->scroll < menu->list0->maxScroll && (getPadRepeat() & 0x80) != 0 &&
                    isTouchInRects((s16 *) data_ov006_0229f020, menu->list0->rows) != 1) {
                    menu->list0->scroll++;
                    playSound(changed);
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    changed = 1;
                }
                break;
        }
        if (getPadRepeat() & 0x20) {
            if (menu->list0->scroll > 0) {
                menu->list0->scroll -= 5;
                if (menu->list0->scroll <= 0) {
                    menu->list0->scroll = 0;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                changed = 1;
            }
        } else if (getPadRepeat() & 0x10) {
            if (menu->list0->scroll < menu->list0->maxScroll) {
                menu->list0->scroll += 5;
                if (menu->list0->scroll >= menu->list0->maxScroll) {
                    menu->list0->scroll = menu->list0->maxScroll;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                changed = 1;
            }
        }
        if (menu->list0->scroll <= 0) {
            addMainSpriteFlags(menu->upArrow, 0x10);
        } else {
            clearMainSpriteFlags(menu->upArrow, 0x10);
        }
        if (menu->list0->scroll >= menu->list0->maxScroll) {
            addMainSpriteFlags(menu->downArrow, 0x10);
        } else {
            clearMainSpriteFlags(menu->downArrow, 0x10);
        }
    }
    switch (button) {
        case 0:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
        case 1:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
        case 2:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
        case 3:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
        case 4:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
        case 5:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
    }
    if (menu->list0->prevScroll != menu->list0->scroll) {
        relistBagDisplayItems(0, 0, menu->list0->scroll);
        changed                 = 1;
        menu->list0->prevScroll = menu->list0->scroll;
    }
    if (changed == 1) {
        setItemRecordDisplayItem(0, menu->list0Items[menu->list0->scroll + menu->list0->cursor]);
        menu->itemId = menu->list0Items[menu->list0->scroll + menu->list0->cursor];
        shiftMainPalette(0x31, 6, 0);
        shiftMainPalette((s16) (menu->list0->cursor + 0x31), 1, 8);
    }
    if (!(getPadPressed() & 1) && takeButtonGroupTap(id) == 0) {
        return;
    }
    if (menu->list0->count <= 0) {
        return;
    }
    playSound(1);
    menu->state = 0x3FC;
}

/* Makes the arrows that scroll list0, and their touch buttons: hidden until
 * their callback shows them. */
void createItemListArrows(struct ItemMenu *menu) {
    s32 i;
    struct ButtonGroup *group;

    menu->upArrow = createMainSprite(0x3A7, 0x78, 0x20, 0xD, 0);
    addMainSpriteFlags(menu->upArrow, 0x10);
    setMainSpriteUnk1D(menu->upArrow, 0x3F);
    menu->downArrow = createMainSprite(0x3A8, 0x78, 0x88, 0xD, 0);
    addMainSpriteFlags(menu->downArrow, 0x10);
    setMainSpriteUnk1D(menu->downArrow, 0x3F);
    menu->arrowButtons = createButtonGroup(0x30, 0, handleItemHoldArrows);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229efa8[i * 4], data_ov006_0229efa8[i * 4 + 1], data_ov006_0229efa8[i * 4 + 2],
                      data_ov006_0229efa8[i * 4 + 3], 0, menu->arrowButtons);
    }
    group          = findTask(menu->arrowButtons);
    group->work[0] = 32;
    group->work[1] = 32;
}

/* Removes list0's arrows and their buttons. */
void freeItemListArrows(struct ItemMenu *menu) {
    freeMainSprite(menu->upArrow);
    menu->upArrow = -1;
    freeMainSprite(menu->downArrow);
    menu->downArrow = -1;
    if (menu->arrowButtons != -1) {
        closeButtonGroup(menu->arrowButtons);
        menu->arrowButtons = -1;
    }
}

/* The arrows' callback: while one is held, scrolls list0 by an entry after 32
 * frames, then 8 frames sooner each time, down to every 4 frames (the group's
 * work[0] counts the frames, work[1] is the wait). An arrow is hidden while the
 * list can't scroll its way. */
void handleItemHoldArrows(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct ItemMenu *menu = ITEM_MENU;

    if (isTouchInRects((s16 *) data_ov006_0229efa8, 2) == 0) {
        return;
    }
    getTaskId(group);
    getTouchX();
    getTouchY();
    if (button == -1) {
        group->work[0] = 32;
        group->work[1] = 32;
    }
    switch (button) {
        case 0:
            if (menu->list0->scroll > 0) {
                group->work[0]++;
                if (group->work[0] >= group->work[1]) {
                    menu->list0->scroll--;
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    group->work[0] = 0;
                    group->work[1] -= 8;
                    if (group->work[1] < 4) {
                        group->work[1] = 4;
                    }
                }
            }
            break;
        case 1:
            if (menu->list0->scroll < menu->list0->maxScroll) {
                group->work[0]++;
                if (group->work[0] >= group->work[1]) {
                    menu->list0->scroll++;
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    group->work[0] = 0;
                    group->work[1] -= 8;
                    if (group->work[1] < 4) {
                        group->work[1] = 4;
                    }
                }
            }
            break;
    }
    if (menu->list0->scroll <= 0) {
        addMainSpriteFlags(menu->upArrow, 0x10);
    } else {
        clearMainSpriteFlags(menu->upArrow, 0x10);
    }
    if (menu->list0->scroll >= menu->list0->maxScroll) {
        addMainSpriteFlags(menu->downArrow, 0x10);
    } else {
        clearMainSpriteFlags(menu->downArrow, 0x10);
    }
}

/* Opens the menu of three options beside the row of list0's cursor. */
void openItemThreeChoiceMenu(struct ItemMenu *menu) {
    s32 i;

    menu->popupSprite = createMainSprite(0x3CE, 0x30, (s16) ((menu->list0->cursor * 2 + 5) * 8), 0xA, 0);
    setMainSpriteUnk1D(menu->popupSprite, 0x3F);
    menu->popup->cursor = menu->popup->prevCursor = 0;
    menu->popupButtons                            = createButtonGroup(0x10, 0, handleItemThreeChoiceMenu);
    for (i = 0; i < 3; i++) {
        addRectButton((s16) (data_ov006_0229efb8[i * 4] + 0x30),
                      (s16) (data_ov006_0229efb8[i * 4 + 1] + (menu->list0->cursor * 2 + 5) * 8 + 0x10),
                      data_ov006_0229efb8[i * 4 + 2], data_ov006_0229efb8[i * 4 + 3], 0, menu->popupButtons);
    }
}

/* Closes the menu of three options. */
void closeItemThreeChoiceMenu(struct ItemMenu *menu) {
    freeMainSprite(menu->popupSprite);
    menu->popupSprite = -1;
    if (menu->popupButtons != -1) {
        closeButtonGroup(menu->popupButtons);
        menu->popupButtons = -1;
    }
}

/* The menu of three options' callback: a touch moves the cursor, and A or a
 * touch released on a button goes on to the choice, the menu's state 0x41A,
 * 0x802 or 0x235A. */
void handleItemThreeChoiceMenu(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    s32 id;
    struct ItemMenu *menu = ITEM_MENU;

    changed = 0;
    id      = getTaskId(group);
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (menu->popup->cursor != button) {
                menu->popup->prevCursor = menu->popup->cursor;
                changed                 = 1;
                menu->popup->cursor     = button;
            }
            break;
        case 1:
            if (menu->popup->cursor != button) {
                menu->popup->prevCursor = menu->popup->cursor;
                changed                 = 1;
                menu->popup->cursor     = button;
            }
            break;
        case 2:
            if (menu->popup->cursor != button) {
                menu->popup->prevCursor = menu->popup->cursor;
                changed                 = 1;
                menu->popup->cursor     = button;
            }
            break;
    }
    if (changed == 1) {
        setMainSpriteAnim(menu->popupSprite, menu->popup->cursor, -1);
    }
    if (!(getPadPressed() & 1) && takeButtonGroupTap(id) == 0) {
        return;
    }
    switch (menu->popup->cursor) {
        case 0: {
            struct ItemRecord *item = (struct ItemRecord *) getConsumableItemData((u16) menu->itemId);

            if (item == NULL) {
                return;
            }
            if (*(s16 *) ((u8 *) item + 0xA) == 2) {
                return;
            }
            playSound(1);
            menu->state = 0x41A;
            break;
        }
        case 1:
            playSound(1);
            menu->state = 0x802;
            break;
        case 2:
            menu->state = 0x235A;
            break;
    }
}

/* Opens a dialog of two choices, answered through handleItemTwoChoiceDialog. */
void openItemTwoChoiceDialog(struct ItemMenu *menu) {
    s32 i;
    struct ButtonGroup *group;

    menu->dialogSprite = createMainSprite(0x3DE, 0, 0, 0xA, 0);
    setMainSpriteUnk1D(menu->dialogSprite, 0x3F);
    menu->popup->cursor = menu->popup->prevCursor = 0;
    menu->popupButtons                            = createButtonGroup(0x10, 0, handleItemTwoChoiceDialog);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229ef78[i * 4], data_ov006_0229ef78[i * 4 + 1], data_ov006_0229ef78[i * 4 + 2],
                      data_ov006_0229ef78[i * 4 + 3], 0, menu->popupButtons);
    }
    group = findTask(menu->popupButtons);
    /* handleItemTwoChoiceDialog keeps its step in the first byte of the work. */
    *(u8 *) group->work = 0;
}

/* Closes the dialog of two choices. */
void closeItemTwoChoiceDialog(struct ItemMenu *menu) {
    freeMainSprite(menu->dialogSprite);
    menu->dialogSprite = -1;
    if (menu->popupButtons != -1) {
        closeButtonGroup(menu->popupButtons);
        menu->popupButtons = -1;
    }
}

/* The dialog of two choices' callback: moves the cursor, shows it on the
 * dialog sprite, and on A or a tap answers through the choices' step in the
 * group's work: 0xFD2 for the first, 0xA after taking the item for the second,
 * then 0x13BA once the second step is confirmed. */
void handleItemTwoChoiceDialog(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    s32 id;
    u8 *work              = (u8 *) group->work;
    struct ItemMenu *menu = ITEM_MENU;

    changed = 0;
    id      = getTaskId(group);
    getTouchX();
    getTouchY();
    switch (*(u8 *) group->work) {
        case 0:
            switch (button) {
                case 0:
                    if (menu->popup->cursor != button) {
                        menu->popup->prevCursor = menu->popup->cursor;
                        changed                 = 1;
                        menu->popup->cursor     = button;
                    }
                    break;
                case 1:
                    if (menu->popup->cursor != button) {
                        menu->popup->prevCursor = menu->popup->cursor;
                        changed                 = 1;
                        menu->popup->cursor     = button;
                    }
                    break;
            }
            if (changed == 1) {
                setMainSpriteAnim(menu->dialogSprite, menu->popup->cursor, -1);
            }
            if (!(getPadPressed() & 1) && takeButtonGroupTap(id) == 0) {
                return;
            }
            playSound(1);
            switch (menu->popup->cursor) {
                case 0:
                    menu->state = 0xFD2;
                    return;
                case 1:
                    adjustItemStock((u16) menu->itemId, -99);
                    closeBackButton();
                    *work = 0xA;
                    return;
            }
            return;
        case 0xA:
            setMainSpriteAnim(menu->dialogSprite, 2, -1);
            (*work)++;
            return;
        case 0xB:
            if (!(getPadPressed() & 1) && takeButtonGroupTap(id) == 0) {
                return;
            }
            playSound(1);
            menu->state = 0x13BA;
            return;
    }
}

/* Opens the menu of eight options by the item's icons (queueItemIconGraphics),
 * sets the sub screen's blending and the item's icons, and sets up the three
 * item panels from the unit panel slots picked by the item's flags. */
void openItemPopup(struct ItemMenu *menu) {
    struct Params0204e910 params;
    struct ButtonGroup *group;
    struct ItemPopupWork *work;
    u32 panels[3];
    s32 i;

    queueItemIconGraphics();
    menu->unk38->prevCursor = 2;
    menu->unk38->cursor     = menu->unk38->prevCursor;
    menu->unk50             = createButtonGroup(0x30, menu->unk38->cursor, handleItemIconChoice);
    for (i = 0; i < 8; i++) {
        addRectButton(data_ov006_0229f050[i * 4], data_ov006_0229f050[i * 4 + 1], data_ov006_0229f050[i * 4 + 2],
                      data_ov006_0229f050[i * 4 + 3], 0, menu->unk50);
    }
    group       = findTask(menu->unk50);
    work        = (struct ItemPopupWork *) group->work;
    work->step  = 0;
    work->unkA  = 0;
    work->item  = getConsumableItemData((u16) menu->itemId);
    work->slot  = getItemSlot(menu->itemId);
    work->flags = (((struct ItemRecord *) work->item)->flag4 << 4) | (((struct ItemRecord *) work->item)->flag3 << 3) |
                  (((struct ItemRecord *) work->item)->flag2 << 2) | (((struct ItemRecord *) work->item)->flag1 << 1) |
                  ((struct ItemRecord *) work->item)->flag0;
    G2_SetBlendAlpha(1, 0x1E, 0xA, 0xC);
    drawItemMenuIconFlags(work->flags & 0x10, work->flags & 0x8, work->flags & 0x4, work->flags & 0x2, work->flags & 0x1, 0);
    params.window      = menu->windows[3];
    params.y           = 1;
    params.unkC        = 1;
    params.screenFlags = 1;
    params.unk12       = 2;
    params.unkE        = 2;
    params.unk10       = 7;
    collectUnitPanelSlots(panels, work->flags, 0);
    params.digimon = getDigimon(panels[0]);
    params.x       = 1;
    params.unk14   = 0x50;
    openItemMenuPanel(0, &params);
    params.digimon = getDigimon(panels[1]);
    params.x       = 0xB;
    params.unk14   = 0x7C;
    openItemMenuPanel(1, &params);
    params.digimon = getDigimon(panels[2]);
    params.x       = 0x15;
    params.unk14   = 0xA8;
    openItemMenuPanel(2, &params);
}

/* Clears the icons of both sets, closes the three displays of ITEM_MENU_PANELS
 * and the one of ICON_DISPLAY (closeIconDisplay), and removes the unk50
 * buttons. */
void closeItemPopup(struct ItemMenu *menu) {
    drawItemMenuIconFlags(0, 0, 0, 0, 0, 0);
    drawItemMenuIconFlags(0, 0, 0, 0, 0, 1);
    freeItemMenuPanelSprites(0);
    freeItemMenuPanelSprites(1);
    freeItemMenuPanelSprites(2);
    closeItemMenuPanel(0);
    closeItemMenuPanel(1);
    closeItemMenuPanel(2);
    closeIconDisplay();
    if (menu->unk50 != -1) {
        closeButtonGroup(menu->unk50);
        menu->unk50 = -1;
    }
}

/* The item icons' callback: moves the cursor over the eight icon buttons,
 * then, on A or a tap, applies the item to the shown Digimon when any can
 * take it and waits for the move script to finish. */
void handleItemIconChoice(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    s32 taskId;
    s32 count;
    s32 i;
    s32 used[3];
    struct ItemPopupWork *work;
    struct ItemMenu *menu;
    struct Digimon *digimon;
    u16 *text;

    menu    = ITEM_MENU;
    changed = 0;
    setUnitPanelValue(0, 1);
    setUnitPanelValue(1, 1);
    setUnitPanelValue(2, 1);
    setUnitPanelValue(3, 1);
    setUnitPanelValue(4, 1);
    setUnitPanelValue(5, 1);
    taskId = getTaskId(group);
    work   = (struct ItemPopupWork *) group->work;
    getTouchX();
    getTouchY();
    switch (work->step) {
        case 0:
            switch (button) {
                case 0:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        for (count = 0; count < 2; count++) {
                            if ((work->flags & 0x10) != 0) {
                                break;
                            }
                            work->flags <<= 1;
                        }
                        if (count == 2) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else if (count == 1) {
                            setButtonGroupCursor(1, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 1;
                        } else {
                            setButtonGroupCursor(2, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 2;
                        }
                        changed = 1;
                    }
                    break;
                case 1:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        count = 0;
                        if ((work->flags & 0x10) == 0) {
                            work->flags <<= 1;
                            count++;
                        }
                        if (count == 1) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else {
                            setButtonGroupCursor(2, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 2;
                        }
                        changed = 1;
                    }
                    break;
                case 2:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        menu->unk38->prevCursor = menu->unk38->cursor;
                        menu->unk38->cursor     = button;
                        changed                 = 1;
                    }
                    break;
                case 3:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        count = 0;
                        if ((work->flags & 1) == 0) {
                            work->flags >>= 1;
                            count++;
                        }
                        if (count == 1) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else {
                            setButtonGroupCursor(2, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 2;
                        }
                        changed = 1;
                    }
                    break;
                case 4:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        for (count = 0; count < 2; count++) {
                            if ((work->flags & 1) != 0) {
                                break;
                            }
                            work->flags >>= 1;
                        }
                        if (count == 2) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else if (count == 1) {
                            setButtonGroupCursor(3, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 3;
                        } else {
                            setButtonGroupCursor(2, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 2;
                        }
                        changed = 1;
                    }
                    break;
                case 5:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        count = 0;
                        if ((work->flags & 8) == 0) {
                            work->flags <<= 1;
                            count++;
                        }
                        if (count == 1) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else {
                            setButtonGroupCursor(6, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 6;
                        }
                        changed = 1;
                    }
                    break;
                case 6:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        menu->unk38->prevCursor = menu->unk38->cursor;
                        menu->unk38->cursor     = button;
                        changed                 = 1;
                    }
                    break;
                case 7:
                    if (menu->unk38->cursor != button) {
                        work->flags = (work->item->flag4 << 4) | (work->item->flag3 << 3) | (work->item->flag2 << 2) |
                                      (work->item->flag1 << 1) | work->item->flag0;
                        count = 0;
                        if ((work->flags & 2) == 0) {
                            work->flags >>= 1;
                            count++;
                        }
                        if (count == 1) {
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = button;
                        } else {
                            setButtonGroupCursor(6, taskId);
                            menu->unk38->prevCursor = menu->unk38->cursor;
                            menu->unk38->cursor     = 6;
                        }
                        changed = 1;
                    }
                    break;
            }
            if (changed == 1) {
                G2_SetBlendAlpha(1, 0x1E, 0xA, 0xC);
                if (menu->unk38->cursor < 5) {
                    drawItemMenuIconFlags(0, 0, 0, 0, 0, 1);
                    drawItemMenuIconFlags(work->flags & 0x10, work->flags & 0x8, work->flags & 0x4, work->flags & 0x2,
                                          work->flags & 0x1, 0);
                    collectUnitPanelSlots(menu->graphics->panels, work->flags, 0);
                    updateItemMenuPanel(0, getDigimon(menu->graphics->panels[0]));
                    updateItemMenuPanel(1, getDigimon(menu->graphics->panels[1]));
                    updateItemMenuPanel(2, getDigimon(menu->graphics->panels[2]));
                } else {
                    drawItemMenuIconFlags(0, 0, 0, 0, 0, 0);
                    drawItemMenuIconFlags(work->flags & 0x10, work->flags & 0x8, work->flags & 0x4, work->flags & 0x2,
                                          work->flags & 0x1, 1);
                    collectUnitPanelSlots(menu->graphics->panels, work->flags, 1);
                    updateItemMenuPanel(0, getDigimon(menu->graphics->panels[0]));
                    updateItemMenuPanel(1, getDigimon(menu->graphics->panels[1]));
                    updateItemMenuPanel(2, getDigimon(menu->graphics->panels[2]));
                }
                setMainSpriteAnim(menu->popupSprite, menu->unk38->cursor, -1);
            }
            if (!(getPadPressed() & PAD_BUTTON_A) && takeButtonGroupTap(taskId) == 0) {
                return;
            }
            if (work->slot->count <= 0) {
                return;
            }
            if (menu->unk38->cursor < 5) {
                collectUnitPanelSlots(menu->graphics->panels, work->flags, 0);
                for (i = 0; i < 3; i++) {
                    used[i]               = 0;
                    menu->graphics->hp[i] = -1;
                    menu->graphics->mp[i] = -1;
                    if (menu->graphics->panels[i] != 0) {
                        digimon               = getDigimon(menu->graphics->panels[i]);
                        menu->graphics->hp[i] = (s16) digimon->hp;
                        menu->graphics->mp[i] = digimon->mp;
                        used[i]               = applyItemToDigimon(menu->itemId, digimon);
                    }
                }
            } else {
                collectUnitPanelSlots(menu->graphics->panels, work->flags, 1);
                for (i = 0; i < 3; i++) {
                    used[i]               = 0;
                    menu->graphics->hp[i] = -1;
                    menu->graphics->mp[i] = -1;
                    if (menu->graphics->panels[i] != 0) {
                        digimon               = getDigimon(menu->graphics->panels[i]);
                        menu->graphics->hp[i] = (s16) digimon->hp;
                        menu->graphics->mp[i] = digimon->mp;
                        used[i]               = applyItemToDigimon(menu->itemId, digimon);
                    }
                }
            }
            if (used[0] != 0 || used[1] != 0 || used[2] != 0) {
                closeBackButton();
                work->unkC = 1;
                if (adjustItemStock(menu->itemId, -1) == NULL) {
                    work->unkC = 0;
                }
                text = getItemName((s16) menu->itemId);
                if (work->unkC == 1) {
                    setIconDisplayText(text, work->slot->count);
                } else {
                    setIconDisplayText(text, 0);
                }
                drawItemMenuIconFlags(0, 0, 0, 0, 0, 0);
                drawItemMenuIconFlags(0, 0, 0, 0, 0, 1);
                if (menu->unk38->cursor < 5) {
                    setEffectTileOffset((s16) (menu->unk38->cursor * 6 - 0xC), -0xC);
                } else {
                    setEffectTileOffset((s16) ((menu->unk38->cursor - 5) * 6), -6);
                }
                runMoveScript((u16) (work->item->unkC * 2 + 1));
                work->unkA = 0;
                work->step++;
            } else {
                playSound(4);
            }
            return;
        case 1:
            if (menu->unk38->cursor < 5) {
                for (i = 0; i < 3; i++) {
                    if (menu->graphics->panels[i] != 0) {
                        updateItemMenuPanel((s16) i, getDigimon(menu->graphics->panels[i]));
                        setupUnitPanelFromSlot((u16) i, menu->graphics->hp[i], menu->graphics->mp[i]);
                    }
                }
            } else {
                for (i = 0; i < 3; i++) {
                    if (menu->graphics->panels[i] != 0) {
                        updateItemMenuPanel((s16) i, getDigimon(menu->graphics->panels[i]));
                        setupUnitPanelFromSlot((u16) (i + 3), menu->graphics->hp[i], menu->graphics->mp[i]);
                    }
                }
            }
            work->step++;
            return;
        case 2:
            work->unkA++;
            if (work->unkA < 0x3C) {
                return;
            }
            if (isMoveScriptDone() == 0) {
                return;
            }
            work->step = 0;
            setButtonGroupCursor(menu->unk38->cursor, taskId);
            G2_SetBlendAlpha(1, 0x1E, 0xA, 0xC);
            if (menu->unk38->cursor < 5) {
                drawItemMenuIconFlags(work->flags & 0x10, work->flags & 0x8, work->flags & 0x4, work->flags & 0x2,
                                      work->flags & 0x1, 0);
            } else {
                drawItemMenuIconFlags(work->flags & 0x10, work->flags & 0x8, work->flags & 0x4, work->flags & 0x2,
                                      work->flags & 0x1, 1);
            }
            if (work->unkC == 0) {
                menu->state = 0x2396;
                return;
            }
            createBackButton((s16 *) &menu->state, 0x2396, 0x10, 0xA8, 0x30, 0x10, 2);
            return;
    }
}

/* Queues the copy of background 3's characters to background 0's VRAM, past
 * 0x3000, and loads its palette: the same as queueDigimonMenuIconGraphics, for the item
 * menu. */
void queueItemIconGraphics(void) {
    struct ItemMenu *menu = ITEM_MENU;
    struct VramCopy copy  = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;

    chars     = menu->graphics->bg[3].chars;
    copy.src  = chars->data;
    copy.dest = (void *) (G2_GetBG0CharPtr() + 0x3000);
    copy.size = chars->size;
    if (copy.size >= 0x1000) {
        copy.size = 0x1000;
    }
    queueVramTransfer(&copy);
    palette = menu->graphics->bg[3].palette;
    loadMainPalette(0x60, (u16) (getPaletteSize((s32) menu->graphics->bg[3].paletteFile, palette) >> 1),
                    (s32) palette->pRawData);
}

/* Draws, on background 0, the icons of 6 by 8 tiles whose flag is set and
 * clears the others: five of them in mode 0, else only flag1 to flag3 at the
 * three places after those five. The same as drawDigimonMenuIconFlags, for the item
 * menu. */
void drawItemMenuIconFlags(u8 flag0, u8 flag1, u8 flag2, u8 flag3, u8 flag4, u8 mode) {
    u8 flags[5]            = {flag0, flag1, flag2, flag3, flag4};
    struct ItemMenu *menu  = ITEM_MENU;
    struct ScreenCopy copy = {0};
    struct ScreenData *screen;
    s32 i;

    screen         = menu->graphics->bg[3].screen;
    copy.bg        = 0;
    copy.unk2      = 0x180;
    copy.unk4      = 6;
    copy.srcWidth  = 32;
    copy.srcHeight = 32;
    if (mode == 0) {
        for (i = 0; i < 5; i++) {
            copy.srcX   = 0;
            copy.x      = data_ov006_0229efd0[i * 2];
            copy.srcY   = 0;
            copy.width  = 6;
            copy.height = 8;
            copy.y      = data_ov006_0229efd0[i * 2 + 1];
            if (flags[i] != 0) {
                copy.src = screen->data;
            } else {
                copy.src = NULL;
            }
            copyMainBgScreenAndFlush((u8 *) &copy);
        }
    } else {
        for (i = 1; i < 4; i++) {
            copy.srcX   = 0;
            copy.x      = data_ov006_0229efd0[(i - 1) * 2 + 10];
            copy.srcY   = 0;
            copy.width  = 6;
            copy.height = 8;
            copy.y      = data_ov006_0229efd0[(i - 1) * 2 + 11];
            if (flags[i] != 0) {
                copy.src = screen->data;
            } else {
                copy.src = NULL;
            }
            copyMainBgScreenAndFlush((u8 *) &copy);
        }
    }
}

/* Fills list1 with the key items (countKeyItems), makes its scroll bar and its
 * swipe arrows when there are more than 6, and gives it a button for each
 * row. */
void buildKeyItemList(struct ItemMenu *menu) {
    struct {
        s16 value;
        s16 rows;
        s16 count;
        s16 x;
        s16 y;
        s16 width;
        s16 height;
        u32 sprite;
        s16 spriteX;
        s16 spriteY;
    } params;
    s32 i;

    menu->list1->count     = countKeyItems();
    menu->list1->rows      = menu->list1->count;
    menu->list1->maxScroll = 0;
    if (menu->list1->count > 6) {
        menu->list1->rows      = 6;
        menu->list1->maxScroll = menu->list1->count - 6;
        menu->scrollBarSprite  = createMainSprite(0x3A1, 0, 0, 0xC, 0);
        createKeyItemArrows(menu);
        params.value    = menu->list1->scroll;
        params.rows     = 6;
        params.count    = menu->list1->count;
        params.x        = 0xE8;
        params.y        = 0x28;
        params.width    = 0x10;
        params.height   = 0x60;
        params.sprite   = menu->scrollBarSprite;
        params.spriteX  = 0;
        params.spriteY  = -8;
        menu->scrollBar = createScrollBar(0, &params);
    }
    if (menu->list1->cursor >= menu->list1->count) {
        menu->list1->cursor = menu->list1->count - 1;
    }
    if (menu->list1->scroll > menu->list1->maxScroll) {
        menu->list1->scroll = menu->list1->maxScroll;
    }
    menu->list1Buttons = createButtonGroup(0x30, menu->list1->cursor, handleKeyItemArrowInput);
    for (i = 0; i < menu->list1->rows; i++) {
        addRectButton(data_ov006_0229eff0[i * 4], data_ov006_0229eff0[i * 4 + 1], data_ov006_0229eff0[i * 4 + 2],
                      data_ov006_0229eff0[i * 4 + 3], 0, menu->list1Buttons);
    }
    if (menu->list1->count <= 0) {
        return;
    }
    shiftMainPalette((s16) (menu->list1->cursor + 0x31), 1, 8);
}

/* Closes list1: its scroll bar and arrows, the light of its rows (colors 0x31
 * to 0x36), the text of windows 1 and 2, and its buttons. */
void closeKeyItemList(struct ItemMenu *menu) {
    struct Window *window;

    if (menu->scrollBar != -1) {
        closeScrollBar(menu->scrollBar);
        menu->scrollBar = -1;
        freeMainSprite(menu->scrollBarSprite);
        menu->scrollBarSprite = -1;
        freeKeyItemArrows(menu);
    }
    shiftMainPalette(0x31, 6, 0);
    window = getWindow(menu->windows[2]);
    fillWindowMap24(menu->windows[2], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[2]);
    window = getWindow(menu->windows[1]);
    fillWindowMap24(menu->windows[1], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[1]);
    if (menu->list1Buttons != -1) {
        closeButtonGroup(menu->list1Buttons);
        menu->list1Buttons = -1;
    }
}

/* Pauses list1's buttons, its scroll bar and its arrows. */
void pauseKeyItemList(struct ItemMenu *menu) {
    pauseButtonGroup(menu->list1Buttons);
    if (menu->scrollBar == -1) {
        return;
    }
    pauseScrollBar(menu->scrollBar);
    pauseButtonGroup(menu->arrowButtons);
}

/* Resumes list1's buttons, its scroll bar and its arrows. */
void resumeKeyItemList(struct ItemMenu *menu) {
    resumeButtonGroup(menu->list1Buttons);
    if (menu->scrollBar == -1) {
        return;
    }
    resumeScrollBar(menu->scrollBar);
    resumeButtonGroup(menu->arrowButtons);
}

/* The arrows' callback: scrolls list1 by the d-pad and the scroll bar, and
 * follows its cursor. */
void handleKeyItemArrowInput(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 id;
    s32 changed;
    struct ItemMenu *menu = ITEM_MENU;

    id      = getTaskId(group);
    changed = 0;
    getTouchX();
    getTouchY();
    if (menu->scrollBar != -1) {
        menu->list1->scroll = getScrollBarPos(menu->scrollBar);
        switch (menu->list1->cursor) {
            case 0:
                if (menu->list1->scroll > 0 && (getPadRepeat() & 0x40) != 0 &&
                    isTouchInRects((s16 *) data_ov006_0229eff0, menu->list1->rows) != 1) {
                    menu->list1->scroll--;
                    playSound(changed);
                    setScrollBarPos(menu->scrollBar, menu->list1->scroll);
                    changed = 1;
                }
                break;
            case 5:
                if (menu->list1->scroll < menu->list1->maxScroll && (getPadRepeat() & 0x80) != 0 &&
                    isTouchInRects((s16 *) data_ov006_0229eff0, menu->list1->rows) != 1) {
                    menu->list1->scroll++;
                    playSound(changed);
                    setScrollBarPos(menu->scrollBar, menu->list1->scroll);
                    changed = 1;
                }
                break;
        }
        if (getPadRepeat() & 0x20) {
            if (menu->list1->scroll > 0) {
                menu->list1->scroll -= 5;
                if (menu->list1->scroll <= 0) {
                    menu->list1->scroll = 0;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list1->scroll);
                changed = 1;
            }
        } else if (getPadRepeat() & 0x10) {
            if (menu->list1->scroll < menu->list1->maxScroll) {
                menu->list1->scroll += 5;
                if (menu->list1->scroll >= menu->list1->maxScroll) {
                    menu->list1->scroll = menu->list1->maxScroll;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list1->scroll);
                changed = 1;
            }
        }
        if (menu->list1->scroll <= 0) {
            addMainSpriteFlags(menu->upArrow, 0x10);
        } else {
            clearMainSpriteFlags(menu->upArrow, 0x10);
        }
        if (menu->list1->scroll >= menu->list1->maxScroll) {
            addMainSpriteFlags(menu->downArrow, 0x10);
        } else {
            clearMainSpriteFlags(menu->downArrow, 0x10);
        }
    }
    switch (button) {
        case 0:
            if (menu->list1->cursor != button) {
                menu->list1->prevCursor = menu->list1->cursor;
                changed                 = 1;
                menu->list1->cursor     = button;
            }
            break;
        case 1:
            if (menu->list1->cursor != button) {
                menu->list1->prevCursor = menu->list1->cursor;
                changed                 = 1;
                menu->list1->cursor     = button;
            }
            break;
        case 2:
            if (menu->list1->cursor != button) {
                menu->list1->prevCursor = menu->list1->cursor;
                changed                 = 1;
                menu->list1->cursor     = button;
            }
            break;
        case 3:
            if (menu->list1->cursor != button) {
                menu->list1->prevCursor = menu->list1->cursor;
                changed                 = 1;
                menu->list1->cursor     = button;
            }
            break;
        case 4:
            if (menu->list1->cursor != button) {
                menu->list1->prevCursor = menu->list1->cursor;
                changed                 = 1;
                menu->list1->cursor     = button;
            }
            break;
        case 5:
            if (menu->list1->cursor != button) {
                menu->list1->prevCursor = menu->list1->cursor;
                changed                 = 1;
                menu->list1->cursor     = button;
            }
            break;
    }
    if (menu->list1->prevScroll != menu->list1->scroll) {
        refreshKeyItemDisplay(0, 0, menu->list1->scroll);
        changed                 = 1;
        menu->list1->prevScroll = menu->list1->scroll;
    }
    if (changed == 1) {
        setItemNameDisplayItem(0, menu->list1Items[menu->list1->scroll + menu->list1->cursor] + 0x1AD);
        menu->unk9A = menu->list1Items[menu->list1->scroll + menu->list1->cursor] + 0x1AD;
        shiftMainPalette(0x31, 6, 0);
        shiftMainPalette((s16) (menu->list1->cursor + 0x31), 1, 8);
    }
    if (getPadPressed() & 1) {
        return;
    }
    takeButtonGroupTap(id);
}

/* Makes the arrows that scroll list1, and their touch buttons: hidden until
 * their callback shows them. */
void createKeyItemArrows(struct ItemMenu *menu) {
    s32 i;
    struct ButtonGroup *group;

    menu->upArrow = createMainSprite(0x3A7, 0x78, 0x20, 0xD, 0);
    addMainSpriteFlags(menu->upArrow, 0x10);
    setMainSpriteUnk1D(menu->upArrow, 0x3F);
    menu->downArrow = createMainSprite(0x3A8, 0x78, 0x88, 0xD, 0);
    addMainSpriteFlags(menu->downArrow, 0x10);
    setMainSpriteUnk1D(menu->downArrow, 0x3F);
    menu->arrowButtons = createButtonGroup(0x30, 0, handleKeyItemHoldArrows);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229ef98[i * 4], data_ov006_0229ef98[i * 4 + 1], data_ov006_0229ef98[i * 4 + 2],
                      data_ov006_0229ef98[i * 4 + 3], 0, menu->arrowButtons);
    }
    group          = findTask(menu->arrowButtons);
    group->work[0] = 32;
    group->work[1] = 32;
}

/* Removes list1's arrows and their buttons. */
void freeKeyItemArrows(struct ItemMenu *menu) {
    freeMainSprite(menu->upArrow);
    menu->upArrow = -1;
    freeMainSprite(menu->downArrow);
    menu->downArrow = -1;
    if (menu->arrowButtons != -1) {
        closeButtonGroup(menu->arrowButtons);
        menu->arrowButtons = -1;
    }
}

/* The arrows' callback: while one is held, scrolls list1 by an entry after 32
 * frames, then 8 frames sooner each time, down to every 4 frames (the group's
 * work[0] counts the frames, work[1] is the wait). An arrow is hidden while the
 * list can't scroll its way. */
void handleKeyItemHoldArrows(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct ItemMenu *menu = ITEM_MENU;

    if (isTouchInRects((s16 *) data_ov006_0229ef98, 2) == 0) {
        return;
    }
    getTaskId(group);
    getTouchX();
    getTouchY();
    if (button == -1) {
        group->work[0] = 32;
        group->work[1] = 32;
    }
    switch (button) {
        case 0:
            if (menu->list1->scroll > 0) {
                group->work[0]++;
                if (group->work[0] >= group->work[1]) {
                    menu->list1->scroll--;
                    setScrollBarPos(menu->scrollBar, menu->list1->scroll);
                    group->work[0] = 0;
                    group->work[1] -= 8;
                    if (group->work[1] < 4) {
                        group->work[1] = 4;
                    }
                }
            }
            break;
        case 1:
            if (menu->list1->scroll < menu->list1->maxScroll) {
                group->work[0]++;
                if (group->work[0] >= group->work[1]) {
                    menu->list1->scroll++;
                    setScrollBarPos(menu->scrollBar, menu->list1->scroll);
                    group->work[0] = 0;
                    group->work[1] -= 8;
                    if (group->work[1] < 4) {
                        group->work[1] = 4;
                    }
                }
            }
            break;
    }
    if (menu->list1->scroll <= 0) {
        addMainSpriteFlags(menu->upArrow, 0x10);
    } else {
        clearMainSpriteFlags(menu->upArrow, 0x10);
    }
    if (menu->list1->scroll >= menu->list1->maxScroll) {
        addMainSpriteFlags(menu->downArrow, 0x10);
    } else {
        clearMainSpriteFlags(menu->downArrow, 0x10);
    }
}

const s16 data_ov006_0229ef98[8] = {
    0x78, 0x20, 0x10, 0x10, 0x78, 0x88, 0x10, 0x10,
};
const s16 data_ov006_0229efa8[8] = {
    0x78, 0x20, 0x10, 0x10, 0x78, 0x88, 0x10, 0x10,
};
const s16 data_ov006_0229ef88[8] = {
    8, 8, 0x50, 0x10, 0x58, 8, 0x50, 0x10,
};
const s16 data_ov006_0229ef78[8] = {
    0x80, 0x50, 0x40, 0x20, 0x40, 0x50, 0x40, 0x20,
};
const s16 data_ov006_0229efb8[12] = {
    8, 8, 0x40, 0x10, 8, 0x18, 0x40, 0x10, 8, 0x28, 0x40, 0x10,
};
const s16 data_ov006_0229efd0[16] = {
    1, 6, 7, 6, 0xd, 6, 0x13, 6, 0x19, 6, 0xd, 0xc, 0x13, 0xc, 0x19, 0xc,
};
const s16 data_ov006_0229f020[24] = {
    0x10, 0x30, 0xd0, 0x10, 0x10, 0x40, 0xd0, 0x10, 0x10, 0x50, 0xd0, 0x10,
    0x10, 0x60, 0xd0, 0x10, 0x10, 0x70, 0xd0, 0x10, 0x10, 0x80, 0xd0, 0x10,
};
const s16 data_ov006_0229eff0[24] = {
    0x10, 0x30, 0xd0, 0x10, 0x10, 0x40, 0xd0, 0x10, 0x10, 0x50, 0xd0, 0x10,
    0x10, 0x60, 0xd0, 0x10, 0x10, 0x70, 0xd0, 0x10, 0x10, 0x80, 0xd0, 0x10,
};
const s16 data_ov006_0229f050[32] = {
    8,    0x40, 0x30, 0x30, 0x38, 0x40, 0x30, 0x30, 0x68, 0x40, 0x30, 0x30, 0x98, 0x40, 0x30, 0x30,
    0xc8, 0x40, 0x30, 0x30, 0x68, 0x70, 0x30, 0x30, 0x98, 0x70, 0x30, 0x30, 0xc8, 0x70, 0x30, 0x30,
};
struct ItemMenu *ITEM_MENU;
