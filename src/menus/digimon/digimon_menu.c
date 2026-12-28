#include "menus/digimon/digimon_menu.h"
#include "battle/ability_bonus.h"
#include "battle/battle_mode/battle_bg.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/chr_system.h"
#include "battle/characters/fade_sprite_slot.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/progress.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "items/equipment.h"
#include "items/inventory.h"
#include "items/inventory_queries.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digivolve_screen.h"
#include "menus/digimon/item_menu.h"
#include "menus/digimon/status_screen.h"
#include "menus/experience/experience_screen.h"
#include "menus/shop/shop.h"
#include "menus/widgets/compare_colors.h"
#include "menus/widgets/digimon_detail.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/scroll_bar.h"
#include "menus/widgets/skill_displays.h"
#include "menus/widgets/status_window.h"
#include "menus/widgets/text_list.h"
#include "menus/widgets/unit_panel_slots.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2.h"
#include "nitro/g2d.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The work of the Digimon menu's unk5C buttons (handleUnk5CButtons). */
struct Ov006Unk5CWork {
    /* 0x0 */ u8 state;
    /* 0x1 */ u8 palettes[5];
    /* 0x6 */ u8 angle;
    /* 0x7 */ u8 radius;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
    /* 0xC */ u8 changed;
};

/* Leaves the Digimon menu: frees its displays, its characters, its text
 * windows, its sprites, backgrounds and fonts, closes its windows and unloads
 * their frames. */
void destroyDigimonMenu(struct DigimonMenu *menu) {
    s32 i;

    closeDigimonMenuDetail();
    closeDigimonMenuThirdWindowStatus();
    closeDigimonMenuFifthWindowStatus();
    closeDigimonMenuIconPopup(menu);
    removeUnk5CButtons(menu);
    freeBattleUnitPanelTexts();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    if (menu->work->helpText.width != 0 && menu->work->helpText.height != 0) {
        freeWindowImage(&menu->work->helpText);
        memset(&menu->work->helpText, 0, sizeof(struct TextWindow));
    }
    if (menu->work->choiceText.width != 0 && menu->work->choiceText.height != 0) {
        freeWindowImage(&menu->work->choiceText);
        memset(&menu->work->choiceText, 0, sizeof(struct TextWindow));
    }
    for (i = 0; i < 6; i++) {
        if (*(s16 *) (menu->work->unk234 + i * 0x28 + 0x12) != 0 && *(s16 *) (menu->work->unk234 + i * 0x28 + 0x14) != 0) {
            freeWindowImage(menu->work->unk234 + i * 0x28);
            memset(menu->work->unk234 + i * 0x28, 0, sizeof(struct TextWindow));
        }
    }
    freeMainSprites();
    freeSubSprites();
    freeDigimonMenuBgs(menu);
    clearDigimonMenuScreenBuffers();
    unloadDigimonMenuFonts();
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
    if (menu->windows[5] != 0xFF) {
        closeWindow(menu->windows[5]);
        menu->windows[5] = 0xFF;
    }
    if (menu->windows[6] != 0xFF) {
        closeWindow(menu->windows[6]);
        menu->windows[6] = 0xFF;
    }
    unloadMainWindowFrame();
    unloadSubWindowFrame();
}

/* Whether the Digimon menu has closed: its task clears DIGIMON_MENU
 * when it ends. */
u8 isDigimonMenuClosed(void) {
    return DIGIMON_MENU == NULL;
}

/* Opens the Digimon menu: loads its overlays, makes its task, its work block
 * and its scroll lists, and shows its backgrounds, fonts, window frame and
 * sprites. */
void openDigimonMenu(void) {
    struct DigimonMenu *menu;
    s32 i;

    clearItemCache();
    loadOverlay(0);
    loadOverlay(3);
    setupDisplayModeScreens(9);
    menu                 = (struct DigimonMenu *) createTask(tickDigimonMenu, 0x11A);
    DIGIMON_MENU_TASK_ID = getTaskId(menu);
    DIGIMON_MENU         = menu;
    menu->task.onEnd     = onDigimonMenuEnd;
    menu->unk20          = &data_021db5f8;

    menu->work = heapAlloc(sizeof(struct DigimonMenuWork), 4);
    memset(menu->work, 0, sizeof(struct DigimonMenuWork));
    for (i = 0; i < 6; i++) {
        menu->work->rowSprites[i] = -1;
    }
    menu->unk28 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->unk28, sizeof(struct ScrollList));
    menu->unk2C = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->unk2C, sizeof(struct ScrollList));
    menu->techniques = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->techniques, sizeof(struct ScrollList));
    menu->traits = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->traits, sizeof(struct ScrollList));
    menu->equipSlots = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->equipSlots, sizeof(struct ScrollList));
    menu->popup = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->popup, sizeof(struct ScrollList));
    menu->tab = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->tab, sizeof(struct ScrollList));
    menu->list0 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->list0, sizeof(struct ScrollList));
    menu->list1 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->list1, sizeof(struct ScrollList));
    menu->list2 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->list2, sizeof(struct ScrollList));
    menu->unk50 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->unk50, sizeof(struct ScrollList));

    initMainBattleChrs(0x100);
    initSubBattleChrs(0x100);

    menu->state            = 0;
    menu->scrollBar        = -1;
    menu->unk58            = -1;
    menu->unk5C            = -1;
    menu->rowButtons       = -1;
    menu->equipSlotButtons = -1;
    menu->popupButtons     = -1;
    menu->tabButtons       = -1;
    menu->list0Buttons     = -1;
    menu->list1Buttons     = -1;
    menu->list2Buttons     = -1;
    menu->windows[0]       = 0xFF;
    menu->windows[1]       = 0xFF;
    menu->windows[2]       = 0xFF;
    menu->windows[3]       = 0xFF;
    menu->windows[4]       = 0xFF;
    menu->windows[5]       = 0xFF;
    menu->windows[6]       = 0xFF;
    menu->redraw           = 0;
    menu->hidden           = 0;

    loadDigimonMenuBgs(menu);
    uploadDigimonMenuBackgrounds(menu);
    setMainWindowBackgrounds(2, 1);
    setSubWindowBackgrounds(2, 1);
    loadDigimonMenuFonts();
    loadMainWindowFrameInSlot(1, 2);
    loadSubWindowFrameInSlot(0, 2);
    menu->windows[0]   = createMenuWindow(10, 1, 0, 0);
    menu->work->unk328 = createSubSprite(0x3A9, 0, 0, 0xF, 0);
    menu->work->unk324 = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
    menu->work->unk32C = createMainSprite(0x21E, 0xA4, 0xB0, 0xE, 0);
    initBattleUnitPanels();
    initBattleSpriteSlots();
}

/* Sets the Digimon menu's screens up again, as openDigimonMenu first did,
 * once a screen its run function opened over them has closed: the battle
 * characters' overlay (ov001), the backgrounds, fonts, window frames and
 * sprites. */
void restoreDigimonMenu(void) {
    struct DigimonMenu *menu;

    loadOverlay(3);
    setupDisplayModeScreens(9);
    initMainBattleChrs(0x100);
    initSubBattleChrs(0x100);
    menu = findTask(DIGIMON_MENU_TASK_ID);
    loadDigimonMenuBgs(menu);
    uploadDigimonMenuBackgrounds(menu);
    setMainWindowBackgrounds(2, 1);
    setSubWindowBackgrounds(2, 1);
    loadDigimonMenuFonts();
    loadMainWindowFrameInSlot(1, 2);
    loadSubWindowFrameInSlot(0, 2);
    menu->windows[0]   = createMenuWindow(10, 1, 0, 0);
    menu->work->unk328 = createSubSprite(0x3A9, 0, 0, 0xF, 0);
    menu->work->unk324 = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
    menu->work->unk32C = createMainSprite(0x21E, 0xA4, 0xB0, 0xE, 0);
    initBattleUnitPanels();
    initBattleSpriteSlots();
}

/* The Digimon menu task's onEnd: frees its blocks and forgets the task. */
void onDigimonMenuEnd(void) {
    struct DigimonMenu *menu = (struct DigimonMenu *) getCurrentTask();

    heapFree(menu->work);
    heapFree(menu->unk28);
    heapFree(menu->unk2C);
    heapFree(menu->techniques);
    heapFree(menu->traits);
    heapFree(menu->equipSlots);
    heapFree(menu->popup);
    heapFree(menu->tab);
    heapFree(menu->list0);
    heapFree(menu->list1);
    heapFree(menu->list2);
    heapFree(menu->unk50);
    DIGIMON_MENU_TASK_ID = -1;
    DIGIMON_MENU         = NULL;
    freeTextBank();
}

void destroyDigimonMenu(struct DigimonMenu *menu);
void openDigimonMenuThirdTabList(struct DigimonMenu *menu);
void openDigimonMenuSecondTabList(struct DigimonMenu *menu);
void openDigimonMenuFirstTabList(struct DigimonMenu *menu);

/* Runs the Digimon menu's task: its state machine, then updates what
 * updateDigimonMenuBattleCharacter draws. */
void tickDigimonMenu(void) {
    struct DigimonMenu *menu;

    menu = (struct DigimonMenu *) getCurrentTask();
    getHeapUsedSize();
    getHeapBlockCount();
    switch (menu->state) {
        case 0x0:
            menu->windows[2] = createMenuWindow(0, 1, -0x10, 8);
            drawDigimonMenuThirdWindowStatus(menu);
            createMainSpriteAt(0x21E, 0xA4, 0xB0, 0xE, 0, menu->work->unk32C);
            menu->state++;
            break;
        case 0x1: {
            struct WindowSlideParams params;

            params.window = menu->windows[2];
            params.x      = 1;
            params.y      = 8;
            params.speed  = 1;
            startWindowSlide(&params);
            menu->state++;
            break;
        }
        case 0x2:
            if (isWindowSlideDone(menu->windows[2]) != 0) {
                menu->state++;
            }
            break;
        case 0x3:
            createUnitPanelSprites(0x100, 0, 0xB);
            createWideTextWindow(0x14, &menu->work->helpText, 2, 0, 2, 1);
            menu->state++;
            menu->timer = 0;
            break;
        case 0x4:
            updateBattleUnitPanels();
            updateBattleSpriteSlots();
            if (menu->timer++ < 8) {
                break;
            }
            moveUnitPanelSprites(0, 0);
            openDigimonMenuIconPopup(menu);
            menu->state = 0xA;
            menu->timer = 0;
            break;
        case 0xA:
            updateBattleUnitPanels();
            updateBattleSpriteSlots();
            break;
        case 0x3F2: {
            struct WindowCloseParams params;

            freeUnitPanels();
            closeDigimonMenuThirdWindowStatus();
            closeBackButton();
            closeDigimonMenuIconPopup(menu);
            params.window = menu->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            menu->state++;
            break;
        }
        case 0x3F3:
            if (isWindowCloseDone(menu->windows[2]) != 0) {
                menu->state++;
            }
            break;
        case 0x3F4:
            if (menu->windows[2] != 0xFF) {
                closeWindow(menu->windows[2]);
                menu->windows[2] = 0xFF;
            }
            removeAllMainBattleChrs();
            removeAllSubBattleChrs();
            menu->state++;
            break;
        case 0x3F5:
            menu->state = 0x64;
            break;
        case 0x2332:
            freeUnitPanels();
            closeDigimonMenuIconPopup(menu);
            closeDigimonMenuThirdWindowStatus();
            removeAllMainBattleChrs();
            removeAllSubBattleChrs();
            menu->state = 0x384;
            break;
        case 0x64:
            createUnk5CButtons(menu);
            menu->windows[1] = createMenuWindow(2, 1, -0x10, 8);
            menu->windows[4] = createMenuWindow(0, 0, -0x1F, 4);
            menu->windows[6] = createMenuWindow(0xB, 0, 0x20, 0xE);
            createMainSpriteAt(0x21E, 0xA4, 0xB0, 0xE, 0, menu->work->unk32C);
            drawDigimonMenuDetail(menu);
            drawDigimonMenuFifthWindowStatus(menu);
            redrawDigimonMenuBattleCharacter();
            menu->state++;
            break;
        case 0x65: {
            struct WindowSlideParams params;

            params.window = menu->windows[1];
            params.x      = 1;
            params.y      = 8;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[4];
            params.x      = 1;
            params.y      = 4;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[6];
            params.x      = 0x11;
            params.y      = 0xE;
            params.speed  = 1;
            startWindowSlide(&params);
            menu->state++;
            break;
        }
        case 0x66: {
            s32 a;
            s32 b;
            s32 c;

            a = isWindowSlideDone(menu->windows[1]);
            b = isWindowSlideDone(menu->windows[4]);
            c = isWindowSlideDone(menu->windows[6]);
            if (a != 0 && b != 0 && c != 0) {
                menu->state++;
                menu->timer = 0;
            }
            break;
        }
        case 0x67:
            if (menu->timer++ < 8) {
                break;
            }
            createWideTextWindow(0x15, &menu->work->helpText, 2, 0, 2, 1);
            menu->state = 0x6E;
            menu->timer = 0;
            break;
        case 0x6E:
            break;
        case 0x456: {
            struct WindowCloseParams params;

            closeBackButton();
            closeDigimonMenuDetail();
            closeDigimonMenuFifthWindowStatus();
            params.window = menu->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[6];
            params.flags  = 2;
            startWindowClose(&params);
            scheduleUnk5CButtonsStep(menu);
            menu->state++;
            break;
        }
        case 0x457: {
            s32 a;
            s32 b;
            s32 c;
            s32 d;

            a = isWindowCloseDone(menu->windows[1]);
            b = isWindowCloseDone(menu->windows[4]);
            c = isWindowCloseDone(menu->windows[6]);
            d = areUnk5CButtonsClosed(menu);
            if (a != 0 && b != 0 && c != 0 && d != 0) {
                menu->state++;
            }
            break;
        }
        case 0x458:
            if (menu->windows[1] != 0xFF) {
                closeWindow(menu->windows[1]);
                menu->windows[1] = 0xFF;
            }
            if (menu->windows[4] != 0xFF) {
                closeWindow(menu->windows[4]);
                menu->windows[4] = 0xFF;
            }
            if (menu->windows[6] != 0xFF) {
                closeWindow(menu->windows[6]);
                menu->windows[6] = 0xFF;
            }
            menu->state++;
            break;
        case 0x459:
            freeTextBank();
            switch (menu->unk2C->cursor) {
                case 0:
                    menu->state = 0xC8;
                    break;
                case 1:
                    menu->state = 0xD2;
                    break;
                case 2:
                    menu->state = 0xDC;
                    break;
                case 3:
                    menu->state = 0xE6;
                    break;
                case 4:
                    menu->state = 0xF0;
                    break;
            }
            break;
        case 0x2396: {
            struct WindowCloseParams params;

            closeDigimonMenuDetail();
            closeDigimonMenuFifthWindowStatus();
            params.window = menu->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[6];
            params.flags  = 2;
            startWindowClose(&params);
            scheduleUnk5CButtonsStep(menu);
            menu->unk2C->cursor = 0;
            freeTextBank();
            menu->state++;
            break;
        }
        case 0x2397: {
            s32 a;
            s32 b;
            s32 c;
            s32 d;

            a = isWindowCloseDone(menu->windows[1]);
            b = isWindowCloseDone(menu->windows[4]);
            c = isWindowCloseDone(menu->windows[6]);
            d = areUnk5CButtonsClosed(menu);
            if (a != 0 && b != 0 && c != 0 && d != 0) {
                menu->state++;
            }
            break;
        }
        case 0x2398:
            if (menu->windows[1] != 0xFF) {
                closeWindow(menu->windows[1]);
                menu->windows[1] = 0xFF;
            }
            if (menu->windows[4] != 0xFF) {
                closeWindow(menu->windows[4]);
                menu->windows[4] = 0xFF;
            }
            if (menu->windows[6] != 0xFF) {
                closeWindow(menu->windows[6]);
                menu->windows[6] = 0xFF;
            }
            removeAllMainBattleChrs();
            removeAllSubBattleChrs();
            menu->state++;
            break;
        case 0x2399:
            menu->state = 0;
            break;
        case 0xC8:
            menu->windows[1] = createMenuWindow(0, 1, -0x11, 7);
            menu->windows[3] = createMenuWindow(4, 0, -0x20, 3);
            menu->windows[2] = createMenuWindow(1, 1, 0x20, 7);
            createWideTextWindow(0xC, &menu->work->helpText, 2, 0, 2, 1);
            openTechniquePageDisplays(menu);
            createMainSpriteAt(0x224, 0xA4, 0xB0, 0xE, 0, menu->work->unk32C);
            hideDigimonMenuBattleCharacter();
            menu->state++;
            break;
        case 0xC9: {
            struct WindowSlideParams params;

            params.window = menu->windows[1];
            params.x      = 1;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[3];
            params.x      = 2;
            params.y      = 3;
            params.speed  = 2;
            startWindowSlide(&params);
            params.window = menu->windows[2];
            params.x      = 0x10;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            menu->state++;
        }
        case 0xCA: {
            s32 a;
            s32 b;
            s32 c;

            a = isWindowSlideDone(menu->windows[1]);
            b = isWindowSlideDone(menu->windows[3]);
            c = isWindowSlideDone(menu->windows[2]);
            if (a != 0 && b != 0 && c != 0) {
                menu->state++;
            }
            break;
        }
        case 0xCB:
            openTechniqueRows(menu);
            menu->state = 0xCD;
            break;
        case 0xCD:
            break;
        case 0x23F0: {
            struct WindowCloseParams params;

            closeTechniqueRows(menu);
            params.window = menu->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[3];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[2];
            params.flags  = 2;
            startWindowClose(&params);
            closeTechniquePageDisplays();
            menu->state++;
            break;
        }
        case 0x23F1: {
            s32 a;
            s32 b;
            s32 c;

            a = isWindowCloseDone(menu->windows[1]);
            b = isWindowCloseDone(menu->windows[3]);
            c = isWindowCloseDone(menu->windows[2]);
            if (a != 0 && b != 0 && c != 0) {
                menu->state++;
            }
            break;
        }
        case 0x23F2:
            if (menu->windows[1] != 0xFF) {
                closeWindow(menu->windows[1]);
                menu->windows[1] = 0xFF;
            }
            if (menu->windows[3] != 0xFF) {
                closeWindow(menu->windows[3]);
                menu->windows[3] = 0xFF;
            }
            if (menu->windows[2] != 0xFF) {
                closeWindow(menu->windows[2]);
                menu->windows[2] = 0xFF;
            }
            showDigimonMenuBattleCharacter();
            menu->state = 0x64;
            freeTextBank();
            break;
        case 0xD2:
            menu->windows[1] = createMenuWindow(0, 1, -0x11, 7);
            menu->windows[3] = createMenuWindow(3, 0, -0x11, 2);
            menu->windows[4] = createMenuWindow(8, 0, 0x20, 4);
            menu->windows[5] = createMenuWindow(0xE, 0, 0x20, 0xF);
            createWideTextWindow(0xD, &menu->work->helpText, 2, 0, 2, 1);
            openTraitPageDisplays(menu);
            createMainSpriteAt(0x223, 0xA4, 0xB0, 0xE, 0, menu->work->unk32C);
            menu->state++;
            break;
        case 0xD3: {
            struct WindowSlideParams params;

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
        case 0xD4: {
            s32 a;
            s32 b;
            s32 c;
            s32 d;

            a = isWindowSlideDone(menu->windows[1]);
            b = isWindowSlideDone(menu->windows[3]);
            c = isWindowSlideDone(menu->windows[4]);
            d = isWindowSlideDone(menu->windows[5]);
            if (a != 0 && b != 0 && c != 0 && d != 0) {
                menu->state++;
            }
            break;
        }
        case 0xD5:
            openTraitRows(menu);
            menu->state = 0xD7;
            break;
        case 0xD7:
            break;
        case 0x23FA: {
            struct WindowCloseParams params;

            closeTraitRows(menu);
            params.window = menu->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[3];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[5];
            params.flags  = 2;
            startWindowClose(&params);
            closeTraitPageDisplays();
            menu->state++;
            break;
        }
        case 0x23FB: {
            s32 a;
            s32 b;
            s32 c;
            s32 d;

            a = isWindowCloseDone(menu->windows[1]);
            b = isWindowCloseDone(menu->windows[3]);
            c = isWindowCloseDone(menu->windows[4]);
            d = isWindowCloseDone(menu->windows[5]);
            if (a != 0 && b != 0 && c != 0 && d != 0) {
                menu->state++;
            }
            break;
        }
        case 0x23FC:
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
            menu->state = 0x64;
            freeTextBank();
            break;
        case 0xDC:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            menu->state++;
            return;
        case 0xDD:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            destroyDigimonMenu(menu);
            menu->state++;
            return;
        case 0xDE:
            openExperienceScreen((s32) menu->work->digimon);
            menu->state++;
            return;
        case 0xDF:
            if (isExperienceScreenOpen() == 0) {
                menu->state++;
            }
            return;
        case 0xE0:
            restoreDigimonMenu();
            menu->state++;
            return;
        case 0xE1:
            redrawDigimonMenuBattleCharacter();
            menu->state = 0x64;
            freeTextBank();
            break;
        case 0xE6:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            menu->state++;
            return;
        case 0xE7:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            destroyDigimonMenu(menu);
            menu->state++;
            return;
        case 0xE8:
            openDigivolveScreen(menu->work->digimon);
            menu->state++;
            return;
        case 0xE9:
            if (isDigivolveScreenClosed() == 1) {
                menu->state++;
            }
            return;
        case 0xEA:
            restoreDigimonMenu();
            menu->state++;
            return;
        case 0xEB:
            redrawDigimonMenuBattleCharacter();
            menu->state = 0x64;
            freeTextBank();
            break;
        case 0xF0:
            menu->windows[1] = createMenuWindow(0, 1, -0x11, 7);
            menu->windows[3] = createMenuWindow(3, 0, -0x11, 2);
            menu->windows[4] = createMenuWindow(9, 0, 0x20, 4);
            createWideTextWindow(0xE, &menu->work->helpText, 2, 0, 2, 1);
            showEquipSlotDisplays(menu);
            createMainSpriteAt(0x226, 0xA4, 0xB0, 0xE, 0, menu->work->unk32C);
            menu->state++;
            break;
        case 0xF1: {
            struct WindowSlideParams params;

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
            menu->state++;
            break;
        }
        case 0xF2: {
            s32 a;
            s32 b;
            s32 c;

            a = isWindowSlideDone(menu->windows[1]);
            b = isWindowSlideDone(menu->windows[3]);
            c = isWindowSlideDone(menu->windows[4]);
            if (a != 0 && b != 0 && c != 0) {
                menu->state++;
            }
            break;
        }
        case 0xF3:
            openEquipSlotRows(menu);
            menu->state = 0xF5;
            break;
        case 0xF5:
            break;
        case 0x4DD:
            openEquipSlotPopup(menu);
            menu->state++;
            break;
        case 0x4DE:
            break;
        case 0x8C5:
            closeEquipSlotPopup(menu);
            resumeEquipSlotRows(menu);
            menu->state = 0x12C;
            freeTextBank();
            break;
        case 0xCAD:
            closeEquipSlotPopup(menu);
            resumeEquipSlotRows(menu);
            menu->state = 0xF5;
            freeTextBank();
            break;
        case 0x1095:
            closeEquipSlotPopup(menu);
            resumeEquipSlotRows(menu);
            menu->state = 0xF5;
            freeTextBank();
            break;
        case 0x2418: {
            struct WindowCloseParams params;

            closeEquipSlotRows(menu);
            params.window = menu->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[3];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            closeEquipSlotDisplays();
            menu->state++;
            break;
        }
        case 0x2419: {
            s32 a;
            s32 b;
            s32 c;

            a = isWindowCloseDone(menu->windows[1]);
            b = isWindowCloseDone(menu->windows[3]);
            c = isWindowCloseDone(menu->windows[4]);
            if (a != 0 && b != 0 && c != 0) {
                menu->state++;
            }
            break;
        }
        case 0x241A:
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
            menu->state = 0x64;
            freeTextBank();
            break;
        case 0x12C: {
            struct WindowCloseParams params;

            closeEquipSlotRows(menu);
            params.window = menu->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            freeEquippedDisplaySprites(0);
            closeEquippedDisplay(0);
            menu->state++;
            break;
        }
        case 0x12D:
            if (isWindowCloseDone(menu->windows[4]) != 0) {
                if (menu->windows[4] != 0xFF) {
                    closeWindow(menu->windows[4]);
                    menu->windows[4] = 0xFF;
                }
                menu->state++;
            }
            break;
        case 0x12E:
            menu->windows[4] = createMenuWindow(7, 0, 0x20, 4);
            menu->state++;
            break;
        case 0x12F: {
            struct WindowSlideParams params;

            params.window = menu->windows[4];
            params.x      = 0x10;
            params.y      = 4;
            params.speed  = 1;
            startWindowSlide(&params);
            menu->state++;
            break;
        }
        case 0x130:
            if (isWindowSlideDone(menu->windows[4]) != 0) {
                menu->state++;
            }
            break;
        case 0x131:
            openDigimonMenuTabs(menu);
            menu->state = 0x137;
            break;
        case 0x136:
            break;
        case 0x137:
            switch (menu->tab->cursor) {
                case 0:
                    pauseDigimonMenuTabs(menu);
                    closeBackButton();
                    menu->state = 0x51E;
                    break;
                case 1:
                    pauseDigimonMenuTabs(menu);
                    closeBackButton();
                    menu->state = 0x906;
                    break;
                case 2:
                    pauseDigimonMenuTabs(menu);
                    closeBackButton();
                    menu->state = 0xCEE;
                    break;
            }
            break;
        case 0x51E:
            openDigimonMenuFirstTabList(menu);
            menu->state++;
            break;
        case 0x51F:
            break;
        case 0x520:
            break;
        case 0x526:
            closeBackButton();
            closeFirstTabList(menu);
            menu->state = 0x245E;
            break;
        case 0x527:
            closeFirstTabList(menu);
            closeBackButton();
            menu->state = 0x245E;
            break;
        case 0x906:
            openDigimonMenuSecondTabList(menu);
            menu->state++;
            break;
        case 0x907:
            break;
        case 0x90E:
            closeBackButton();
            closeSecondTabList(menu);
            menu->state = 0x245E;
            break;
        case 0x90F:
            closeSecondTabList(menu);
            closeBackButton();
            menu->state = 0x245E;
            break;
        case 0xCEE:
            openDigimonMenuThirdTabList(menu);
            menu->state++;
            break;
        case 0xCEF:
            break;
        case 0xCF6:
            closeBackButton();
            closeThirdTabList(menu);
            menu->state = 0x245E;
            break;
        case 0xCF7:
            closeThirdTabList(menu);
            closeBackButton();
            menu->state = 0x245E;
            break;
        case 0x245E: {
            struct WindowCloseParams params;

            closeDigimonMenuTabs(menu);
            params.window = menu->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            menu->state++;
            break;
        }
        case 0x245F:
            if (isWindowCloseDone(menu->windows[4]) != 0) {
                if (menu->windows[4] != 0xFF) {
                    closeWindow(menu->windows[4]);
                    menu->windows[4] = 0xFF;
                }
                menu->state++;
            }
            break;
        case 0x2460:
            freeTextBank();
            menu->windows[4] = createMenuWindow(9, 0, 0x20, 4);
            showEquipSlotEquippedDisplay(menu);
            menu->state++;
            break;
        case 0x2461: {
            struct WindowSlideParams params;

            params.window = menu->windows[4];
            params.x      = 0x10;
            params.y      = 4;
            params.speed  = 1;
            startWindowSlide(&params);
            menu->state++;
            break;
        }
        case 0x2462:
            if (isWindowSlideDone(menu->windows[4]) != 0) {
                menu->state++;
            }
            break;
        case 0x2463:
            openEquipSlotRows(menu);
            menu->state = 0xF5;
            break;
        case 0x140:
            openDigimonMenuRowPopup(menu);
            menu->state++;
            break;
        case 0x141:
            break;
        case 0x528:
            closeDigimonMenuRowPopup(menu);
            switch (menu->tab->cursor) {
                case 0:
                    menu->state = 0x526;
                    break;
                case 1:
                    menu->state = 0x90E;
                    break;
                case 2:
                    menu->state = 0xCF6;
                    break;
            }
            break;
        case 0x910:
            closeDigimonMenuRowPopup(menu);
            openDigimonMenuTwoChoices(menu);
            menu->state++;
            break;
        case 0x911:
            break;
        case 0x912:
            switch (menu->tab->cursor) {
                case 0:
                    resumeFirstTabList(menu);
                    menu->state = 0x51F;
                    break;
                case 1:
                    resumeSecondTabList(menu);
                    menu->state = 0x907;
                    break;
                case 2:
                    resumeThirdTabList(menu);
                    menu->state = 0xCEF;
                    break;
            }
            break;
        case 0x913:
            switch (menu->tab->cursor) {
                case 0:
                    if (menu->work->equipment[menu->list0->cursor + menu->list0->scroll] != NULL) {
                        removeWeapon(menu->work->equipment[menu->list0->cursor + menu->list0->scroll]->id);
                        closeFirstTabList(menu);
                    }
                    break;
                case 1:
                    if (menu->work->equipment[menu->list1->cursor + menu->list1->scroll] != NULL) {
                        removeArmor(menu->work->equipment[menu->list1->cursor + menu->list1->scroll]->id);
                        closeSecondTabList(menu);
                    }
                    break;
                case 2:
                    if (menu->work->equipment[menu->list2->cursor + menu->list2->scroll] != NULL) {
                        removeAccessory(menu->work->equipment[menu->list2->cursor + menu->list2->scroll]->id);
                        closeThirdTabList(menu);
                    }
                    break;
            }
            menu->state++;
            break;
        case 0x914:
            switch (menu->tab->cursor) {
                case 0:
                    menu->state = 0x51E;
                    break;
                case 1:
                    menu->state = 0x906;
                    break;
                case 2:
                    menu->state = 0xCEE;
                    break;
            }
            break;
        case 0xCF8:
            menu->state = 0x2468;
            break;
        case 0x2468:
            closeDigimonMenuRowPopup(menu);
            switch (menu->tab->cursor) {
                case 0:
                    resumeFirstTabList(menu);
                    menu->state = 0x51F;
                    break;
                case 1:
                    resumeSecondTabList(menu);
                    menu->state = 0x907;
                    break;
                case 2:
                    resumeThirdTabList(menu);
                    menu->state = 0xCEF;
                    break;
            }
            break;
        case 0x384:
            destroyDigimonMenu(menu);
            menu->state++;
            return;
        case 0x385:
            endTask(menu);
            return;
    }
    updateDigimonMenuBattleCharacter(menu);
}

/* Loads the graphics of the Digimon menu's four backgrounds: entries 0xF, 0xF,
 * 4 and 0x63 of data_0213537c (/dat/bg/m_bg02 twice, md_flame00, and b_hani01
 * with b_dwaku's palette), as loadItemMenuBgs does for the item menu. */
void loadDigimonMenuBgs(struct DigimonMenu *menu) {
    const char **files;

    files                         = getBgGraphicsFiles(0xF);
    menu->work->bg[0].paletteFile = loadPaletteFile(&menu->work->bg[0].palette, files[0]);
    menu->work->bg[0].charFile    = loadCharFile(&menu->work->bg[0].chars, files[1]);
    menu->work->bg[0].screenFile  = loadScreenFile(&menu->work->bg[0].screen, files[2]);
    files                         = getBgGraphicsFiles(0xF);
    menu->work->bg[1].paletteFile = loadPaletteFile(&menu->work->bg[1].palette, files[0]);
    menu->work->bg[1].charFile    = loadCharFile(&menu->work->bg[1].chars, files[1]);
    menu->work->bg[1].screenFile  = loadScreenFile(&menu->work->bg[1].screen, files[2]);
    files                         = getBgGraphicsFiles(4);
    menu->work->bg[2].paletteFile = loadPaletteFile(&menu->work->bg[2].palette, files[0]);
    menu->work->bg[2].charFile    = loadCharFile(&menu->work->bg[2].chars, files[1]);
    menu->work->bg[2].screenFile  = loadScreenFile(&menu->work->bg[2].screen, files[2]);
    files                         = getBgGraphicsFiles(0x63);
    menu->work->bg[3].paletteFile = loadPaletteFile(&menu->work->bg[3].palette, files[0]);
    menu->work->bg[3].charFile    = loadCharFile(&menu->work->bg[3].chars, files[1]);
    menu->work->bg[3].screenFile  = loadScreenFile(&menu->work->bg[3].screen, files[2]);
}

/* Frees the backgrounds' graphics that uploadDigimonMenuBackgrounds and
 * loadDigimonMenuBgs set up. */
void freeDigimonMenuBgs(struct DigimonMenu *menu) {
    stopSubPaletteEffectsButFades(menu->subPaletteEffect);
    stopMainPaletteEffectsButFades(menu->mainPaletteEffect);
    if (menu->work->bg[0].paletteFile != NULL) {
        heapFree(menu->work->bg[0].paletteFile);
        menu->work->bg[0].paletteFile = NULL;
    }
    if (menu->work->bg[0].charFile != NULL) {
        heapFree(menu->work->bg[0].charFile);
        menu->work->bg[0].charFile = NULL;
    }
    if (menu->work->bg[0].screenFile != NULL) {
        heapFree(menu->work->bg[0].screenFile);
        menu->work->bg[0].screenFile = NULL;
    }
    if (menu->work->bg[1].paletteFile != NULL) {
        heapFree(menu->work->bg[1].paletteFile);
        menu->work->bg[1].paletteFile = NULL;
    }
    if (menu->work->bg[1].charFile != NULL) {
        heapFree(menu->work->bg[1].charFile);
        menu->work->bg[1].charFile = NULL;
    }
    if (menu->work->bg[1].screenFile != NULL) {
        heapFree(menu->work->bg[1].screenFile);
        menu->work->bg[1].screenFile = NULL;
    }
    if (menu->work->bg[2].paletteFile != NULL) {
        heapFree(menu->work->bg[2].paletteFile);
        menu->work->bg[2].paletteFile = NULL;
    }
    if (menu->work->bg[2].charFile != NULL) {
        heapFree(menu->work->bg[2].charFile);
        menu->work->bg[2].charFile = NULL;
    }
    if (menu->work->bg[2].screenFile != NULL) {
        heapFree(menu->work->bg[2].screenFile);
        menu->work->bg[2].screenFile = NULL;
    }
    if (menu->work->bg[3].paletteFile != NULL) {
        heapFree(menu->work->bg[3].paletteFile);
        menu->work->bg[3].paletteFile = NULL;
    }
    if (menu->work->bg[3].charFile != NULL) {
        heapFree(menu->work->bg[3].charFile);
        menu->work->bg[3].charFile = NULL;
    }
    if (menu->work->bg[3].screenFile != NULL) {
        heapFree(menu->work->bg[3].screenFile);
        menu->work->bg[3].screenFile = NULL;
    }
}

/* Loads the Digimon menu's backgrounds: copies their characters and screens
 * to VRAM, loads their palettes and starts the palette effects. */
void uploadDigimonMenuBackgrounds(struct DigimonMenu *menu) {
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;
    struct ScreenData *screenData;
    s32 size;

    chars     = menu->work->bg[0].chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2S_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = menu->work->bg[0].palette;
    size    = getPaletteSize((s32) menu->work->bg[0].paletteFile, palette);
    loadSubPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    menu->subPaletteEffect = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
    screenData             = menu->work->bg[0].screen;
    *(u8 *) &screen.bg     = 0;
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

    chars     = menu->work->bg[1].chars;
    copy.src  = chars->data;
    copy.dest = (void *) G2_GetBG0CharPtr();
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = menu->work->bg[1].palette;
    size    = getPaletteSize((s32) menu->work->bg[1].paletteFile, palette);
    loadMainPalette(0, (u16) (size >> 1), (s32) palette->pRawData);
    menu->mainPaletteEffect = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
    screenData              = menu->work->bg[1].screen;
    *(u8 *) &screen.bg      = 0;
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

    chars     = menu->work->bg[2].chars;
    copy.src  = chars->data;
    copy.dest = (void *) (G2_GetBG2CharPtr() + 0x7000);
    copy.size = chars->size;
    queueVramTransfer(&copy);
    palette = menu->work->bg[2].palette;
    size    = getPaletteSize((s32) menu->work->bg[2].paletteFile, palette);
    /* match depends on the equal-arm ternary: it emits no extra instructions,
     * but puts the main background-offset setup in the ROM's order. */
    loadMainPalette(0x50, (u16) (menu ? (size >> 1) : (size >> 1)), (s32) palette->pRawData);
    screenData       = menu->work->bg[2].screen;
    screen.bg        = 2;
    screen.unk2      = 0x380;
    screen.unk4      = 0x5;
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
 * their blending: the same as clearItemMenuScreenBuffers. */
void clearDigimonMenuScreenBuffers(void) {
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

/* Loads the fonts the Digimon menu writes with (data_02127184's): font_dg,
 * font00, font_s, font_s2 and font_n on the main screen, font_s and font_s2
 * once more with palette 0x10, and the first four on the sub screen. */
void loadDigimonMenuFonts(void) {
    loadMainFontEntry(1, 3, 0xF);
    loadMainFontEntry(2, 5, 0xF);
    loadMainFontEntry(4, 7, 0xF);
    loadMainFontEntry(5, 9, 0xF);
    loadMainFontEntry(3, 0xA, 0xF);
    loadMainFontEntry(4, 0xB, 0x10);
    loadMainFontEntry(5, 0xC, 0x10);
    loadSubFontEntry(1, 2, 0xF);
    loadSubFontEntry(2, 4, 0xF);
    loadSubFontEntry(4, 6, 0xF);
    loadSubFontEntry(5, 8, 0xF);
}

/* Unloads the fonts of loadDigimonMenuFonts. */
void unloadDigimonMenuFonts(void) {
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(2);
    releaseMainGfxSlotsWithFile(4);
    releaseMainGfxSlotsWithFile(3);
    releaseMainGfxSlotsWithFile(5);
    releaseMainGfxSlotsWithFile(4);
    releaseMainGfxSlotsWithFile(5);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(4);
    releaseSubGfxSlotsWithFile(5);
}

/* Shows the Digimon in drawDigimonDetail's display, in the second window. */
void drawDigimonMenuDetail(struct DigimonMenu *menu) {
    struct Params02059d8c params;

    params.digimon  = menu->work->digimon;
    params.window   = menu->windows[1];
    params.x        = 1;
    params.y        = 1;
    params.unkC     = 0;
    params.unkE     = 1;
    params.unk10    = 2;
    params.unk12    = 0xE;
    params.unk14[0] = 0;
    params.unk14[1] = 0;
    params.unk14[2] = 0;
    params.unk14[3] = 0;
    params.unk14[4] = 0;
    params.unk1E    = 2;
    params.unk20    = 2;
    params.unk22    = 0x50;
    params.unk24    = 2;
    params.unk26    = 9;
    drawDigimonDetail(0, &params);
}

/* Closes the display of drawDigimonMenuDetail. */
void closeDigimonMenuDetail(void) {
    freeDigimonDetailSprites(0);
    closeDigimonDetailDisplay(0);
}

/* Shows the Digimon's status in the third window. */
void drawDigimonMenuThirdWindowStatus(struct DigimonMenu *menu) {
    struct StatusParams params;

    MI_CpuFill8(&params, 0, sizeof(params));
    params.digimon = menu->work->digimon;
    params.window  = menu->windows[2];
    params.x       = 1;
    params.y       = 5;
    params.unk6    = 1;
    params.unk8    = 1;
    params.unk10   = 0;
    params.unk12   = 1;
    params.unk14   = 2;
    params.unk16   = 0xE;
    params.unk24   = 2;
    params.unk26   = 0x50;
    params.unk28   = 2;
    params.unk2A   = 1;
    params.unk22   = 2;
    params.unk2C   = 1;
    drawStatusWindow(0, &params);
}

/* Redraws the status of the Digimon menu's Digimon, while the menu is open. */
void redrawDigimonMenuStatus(void) {
    struct DigimonMenu *menu;

    if (DIGIMON_MENU == NULL) {
        return;
    }
    menu = findTask(DIGIMON_MENU_TASK_ID);
    updateStatusWindow(0, menu->work->digimon);
}

/* Closes the status display. */
void closeDigimonMenuThirdWindowStatus(void) {
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
}

/* Shows the Digimon's status in the fifth window. */
void drawDigimonMenuFifthWindowStatus(struct DigimonMenu *menu) {
    struct StatusParams params;

    MI_CpuFill8(&params, 0, sizeof(params));
    params.digimon = menu->work->digimon;
    params.window  = menu->windows[4];
    params.x       = 1;
    params.y       = 5;
    params.unk6    = 1;
    params.unk8    = 1;
    params.unk10   = 2;
    params.unk12   = 3;
    params.unk14   = 4;
    params.unk16   = 0xE;
    params.unk24   = 2;
    params.unk26   = 0x30;
    params.unk28   = 2;
    params.unk2A   = 0;
    params.unk22   = 1;
    params.unk2C   = 1;
    drawStatusWindow(0, &params);
}

/* Closes the status display. */
void closeDigimonMenuFifthWindowStatus(void) {
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
}

/* Shows the Digimon in three displays: openAbilityListDisplay's, openAbilityDisplay's of its
 * first technique once it has its species' level for it, and its status. */
void openTechniquePageDisplays(struct DigimonMenu *menu) {
    struct StatusParams status;
    struct Params02056940 second;
    struct Params02054e00 first;
    struct SpeciesData *species;
    struct Digimon *digimon;

    species        = loadSpeciesData(menu->work->digimon->species);
    first.digimon  = menu->work->digimon;
    first.window   = menu->windows[3];
    first.unk10    = 3;
    first.x        = 1;
    first.y        = 0;
    first.unkC     = 2;
    first.unkE     = 4;
    first.unk12    = 5;
    first.unk14[0] = 6;
    first.unk14[1] = 7;
    first.unk14[2] = 8;
    first.unk14[3] = 9;
    first.unk14[4] = 0xA;
    first.unk14[5] = 0xB;
    first.unk20    = 2;
    first.unk22    = 1;
    first.unk24    = 2;
    first.unk26    = 0;
    openAbilityListDisplay(0, &first);
    digimon = menu->work->digimon;
    if (digimon->level >= species->unk34) {
        second.item = digimon->skills[0];
    } else {
        second.item = 0xFFFF;
    }
    second.window = menu->windows[2];
    second.x      = 0;
    second.y      = 4;
    second.unk6   = 1;
    second.unk8   = 1;
    second.unkC   = 0;
    second.unk10  = 1;
    second.unkE   = 2;
    second.unk12  = 2;
    second.unk14  = 0x50;
    second.unk16  = 2;
    second.unk18  = 1;
    openAbilityDisplay(0, &second);
    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = menu->work->digimon;
    status.window  = menu->windows[1];
    status.x       = 1;
    status.y       = 5;
    status.unk10   = 3;
    status.unk6    = 1;
    status.unk8    = 1;
    status.unk12   = 4;
    status.unk14   = 5;
    status.unk16   = 0xE;
    status.unk24   = 2;
    status.unk26   = 0xDA;
    status.unk28   = 2;
    status.unk2A   = 1;
    status.unk22   = 2;
    status.unk2C   = 1;
    drawStatusWindow(0, &status);
}

/* Closes the displays of openTechniquePageDisplays. */
void closeTechniquePageDisplays(void) {
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
    freeAbilityDisplaySprites(0);
    closeAbilityDisplay(0);
    freeAbilityListDisplaySprites(0);
    closeAbilityListDisplay(0);
}

/* Clears the ability display's area of a window and, for a valid ability,
 * draws its name as text at x, y on the window's background, using tiles as
 * its tile base. */
void drawDigimonMenuAbilityName(s32 ability, u8 window, s16 x, s16 y, u16 tiles, u16 bg, u16 flags) {
    struct TextWindow text;
    void *name;

    memset(&text, -1, sizeof(text));
    getWindow(window);
    fillWindowMap24(window, x, y, 8, 2, 0);
    if (ability == -1) {
        redrawWindow(window);
    }
    if (ability == -1) {
        name = NULL;
    } else {
        name = getAbilityName(ability);
    }
    if (name != NULL) {
        setTextFlag80();
        text.unk4   = bg;
        text.unkA   = tiles + 1;
        text.font   = 2;
        text.width  = 8;
        text.height = 2;
        text.unk1C  = allocVramTransferData(0x200);
        text.unk20  = allocVramTransferData(0x20);
        text.flags  = flags;
        initTextCanvas(&text);
        printTextToCanvas(&text, name, 0, 0x270F);
        drawWindowPictureBg2(&text, x, y, window);
        clearTextFlag80();
    }
    if (text.width == 0 || text.height == 0) {
        return;
    }
    freeWindowImage(&text);
    CLEAR(&text, sizeof(text));
}

/* Shows the Digimon in openMoveListDisplay's display, its first learned trait in
 * openMoveDisplay's, its species' trait in the sixth window and its status. */
void openTraitPageDisplays(struct DigimonMenu *menu) {
    struct Params020539ac second;
    struct Params02053200 first;
    struct StatusParams status;
    struct SpeciesData *species;

    species       = loadSpeciesData(menu->work->digimon->species);
    first.digimon = menu->work->digimon;
    first.window  = menu->windows[4];
    first.x       = 0;
    first.y       = 0;
    first.unkC    = 2;
    first.unkE    = 2;
    first.unk10   = 1;
    first.unk12   = 2;
    first.unk14   = 0;
    openMoveListDisplay(0, &first);
    second.unkA   = menu->work->digimon->abilities[0];
    second.unkC   = menu->work->digimon->unk2C[0];
    second.window = menu->windows[3];
    second.x      = 1;
    second.unk6   = 1;
    second.unk8   = 1;
    second.unk12  = 1;
    second.y      = 4;
    second.unk10  = 3;
    second.unk14  = 2;
    second.unk18  = 2;
    second.unk16  = 0xC1;
    second.unk1A  = 0;
    openMoveDisplay(0, &second);
    drawDigimonMenuAbilityName(species->unk28, menu->windows[5], 1, 1, 0x177, 2, 0);
    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = menu->work->digimon;
    status.window  = menu->windows[1];
    status.x       = 1;
    status.y       = 5;
    status.unk6    = 1;
    status.unk8    = 1;
    status.unk10   = 0;
    status.unk12   = 1;
    status.unk14   = 2;
    status.unk16   = 0xE;
    status.unk24   = 2;
    status.unk26   = 0x50;
    status.unk28   = 2;
    status.unk2A   = 1;
    status.unk22   = 2;
    status.unk2C   = 1;
    drawStatusWindow(0, &status);
}

/* Closes the displays of openTraitPageDisplays. */
void closeTraitPageDisplays(void) {
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
    freeMoveListDisplaySprite(0);
    closeMoveListDisplay(0);
    freeMoveDisplaySprite(0);
    closeMoveDisplay(0);
}

/* Shows the Digimon in openEquippedDisplay's display, in the fifth window. */
void showEquipSlotEquippedDisplay(struct DigimonMenu *menu) {
    struct Params02051edc params;

    params.window  = menu->windows[4];
    params.x       = 0;
    params.y       = 0;
    params.digimon = menu->work->digimon;
    params.unkC    = 5;
    params.unkE    = 6;
    params.unk10   = 2;
    params.unk12   = 0xB9;
    params.unk14   = 2;
    params.unk16   = 0;
    openEquippedDisplay(0, &params);
}

/* Shows the Digimon in setEquippedDisplayDigimon's display. */
void refreshEquipSlotEquippedDisplay(struct DigimonMenu *menu) {
    setEquippedDisplayDigimon(0, (s32) menu->work->digimon);
}

/* Redraws the Digimon's status. */
void redrawEquipSlotStatus(struct DigimonMenu *menu) {
    updateStatusWindow(0, menu->work->digimon);
}

/* Shows the Digimon in openEquippedDisplay's display, the equipment cursor's item
 * in openEquipmentDisplay's display and its status in window 1. */
void showEquipSlotDisplays(struct DigimonMenu *menu) {
    struct Params02052c00 equip;
    struct Params02051edc first;
    struct StatusParams status;

    first.window  = menu->windows[4];
    first.x       = 0;
    first.y       = 0;
    first.digimon = menu->work->digimon;
    first.unkC    = 5;
    first.unkE    = 6;
    first.unk10   = 2;
    first.unk12   = 0xB9;
    first.unk14   = 2;
    first.unk16   = 0;
    openEquippedDisplay(0, &first);
    equip.item   = getEquippedItem(menu->work->digimon->id, (u8) menu->equipSlots->cursor);
    equip.window = menu->windows[3];
    equip.x      = 0;
    equip.y      = 0;
    equip.unk8   = 3;
    equip.unkA   = 4;
    equip.unkC   = 2;
    equip.unkE   = 1;
    equip.unk10  = 2;
    equip.unk12  = 0;
    openEquipmentDisplay(0, &equip);
    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = menu->work->digimon;
    status.window  = menu->windows[1];
    status.x       = 1;
    status.y       = 5;
    status.unk6    = 1;
    status.unk8    = 1;
    status.unk10   = 0;
    status.unk12   = 1;
    status.unk14   = 2;
    status.unk16   = 0xE;
    status.unk24   = 2;
    status.unk26   = 0x50;
    status.unk28   = 2;
    status.unk22   = 2;
    status.unk2A   = 1;
    status.unk2C   = 1;
    drawStatusWindow(0, &status);
}

/* Closes the status display, openEquippedDisplay's and the item display of
 * freeEquipmentDisplaySprites and closeEquipmentDisplay. */
void closeEquipSlotDisplays(void) {
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
    freeEquippedDisplaySprites(0);
    closeEquippedDisplay(0);
    freeEquipmentDisplaySprites(0);
    closeEquipmentDisplay(0);
}

/* Puts the icons' characters and palette in place, makes the eight unk58
 * buttons with the cursor of unk28, blends background 3 over the others and
 * shows the sprite 0x3DC. */
void openDigimonMenuIconPopup(struct DigimonMenu *menu) {
    s32 i;
    struct ButtonGroup *group;
    struct Ov006Unk58Work *work;

    queueDigimonMenuIconGraphics();
    menu->unk58 = createButtonGroup(0x30, menu->unk28->cursor, handleUnk58Buttons);
    for (i = 0; i < 8; i++) {
        addRectButton(data_ov006_0229f1a8[i * 4], data_ov006_0229f1a8[i * 4 + 1], data_ov006_0229f1a8[i * 4 + 2],
                      data_ov006_0229f1a8[i * 4 + 3], 0, menu->unk58);
    }
    group      = findTask(menu->unk58);
    work       = (struct Ov006Unk58Work *) group->work;
    work->unk0 = 0;
    work->unk4 = 0x10;
    work->unk5 = 0;
    work->unk6 = 1;
    work->unk7 = 0;
    work->unk8 = 0;
    work->unk9 = 0;
    work->unkA = 1;
    /* Background 3 over backgrounds 0 to 2 and the sprites. */
    G2_SetBlendAlpha(8, 0x17, 0xA, 0xC);
    menu->work->unk364 = createMainSprite(0x3DC, 0xB8, 0x98, 0xC, 0);
}

/* Removes what openDigimonMenuIconPopup shows and clears the icons of both sets. */
void closeDigimonMenuIconPopup(struct DigimonMenu *menu) {
    freeMainSprite(menu->work->unk364);
    menu->work->unk364 = -1;
    drawDigimonMenuIconFlags(0, 0, 0, 0, 0, 0);
    drawDigimonMenuIconFlags(0, 0, 0, 0, 0, 1);
    if (menu->unk58 != -1) {
        closeButtonGroup(menu->unk58);
        menu->unk58 = -1;
    }
}

/* The unk58 buttons' callback: moves their cursor around the eight buttons,
 * then updates the five icons and the Digimon shown when the cursor changes,
 * and handles starting and leaving the swap mode (unk7 0xA). */
void handleUnk58Buttons(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    struct Ov006Unk58Work *work;
    struct DigimonMenu *menu;
    struct Digimon *digimon;
    s32 i;
    s32 count;
    u32 panels[3];

    menu   = findTask(DIGIMON_MENU_TASK_ID);
    taskId = getTaskId(group);
    work   = (struct Ov006Unk58Work *) group->work;
    if (work->unk6 == 1) {
        button              = menu->unk28->cursor;
        menu->unk28->cursor = -1;
    }
    setUnitPanelValue(0, 1);
    setUnitPanelValue(1, 1);
    setUnitPanelValue(2, 1);
    setUnitPanelValue(3, 1);
    setUnitPanelValue(4, 1);
    setUnitPanelValue(5, 1);
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                for (count = 0; count < 2; count++) {
                    if ((work->unk4 & 0x10) != 0) {
                        break;
                    }
                    work->unk4 <<= 1;
                }
                if (count == 2) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else if (count == 1) {
                    setButtonGroupCursor(1, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 1;
                } else {
                    setButtonGroupCursor(2, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 2;
                }
                work->unk6 = 1;
            }
            break;
        case 1:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                count      = 0;
                if ((work->unk4 & 0x10) == 0) {
                    work->unk4 <<= 1;
                    count++;
                }
                if (count == 1) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else {
                    setButtonGroupCursor(2, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 2;
                }
                work->unk6 = 1;
            }
            break;
        case 2:
            if (menu->unk28->cursor != button) {
                work->unk4              = 4;
                menu->unk28->prevCursor = menu->unk28->cursor;
                menu->unk28->cursor     = button;
                work->unk6              = 1;
            }
            break;
        case 3:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                count      = 0;
                if ((work->unk4 & 1) == 0) {
                    work->unk4 >>= 1;
                    count++;
                }
                if (count == 1) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else {
                    setButtonGroupCursor(2, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 2;
                }
                work->unk6 = 1;
            }
            break;
        case 4:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                for (count = 0; count < 2; count++) {
                    if ((work->unk4 & 1) != 0) {
                        break;
                    }
                    work->unk4 >>= 1;
                }
                if (count == 2) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else if (count == 1) {
                    setButtonGroupCursor(3, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 3;
                } else {
                    setButtonGroupCursor(2, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 2;
                }
                work->unk6 = 1;
            }
            break;
        case 5:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                count      = 0;
                if ((work->unk4 & 8) == 0) {
                    work->unk4 <<= 1;
                    count++;
                }
                if (count == 1) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else {
                    setButtonGroupCursor(6, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 6;
                }
                work->unk6 = 1;
            }
            break;
        case 6:
            if (menu->unk28->cursor != button) {
                work->unk4              = 4;
                menu->unk28->prevCursor = menu->unk28->cursor;
                menu->unk28->cursor     = button;
                work->unk6              = 1;
            }
            break;
        case 7:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                count      = 0;
                if ((work->unk4 & 2) == 0) {
                    work->unk4 >>= 1;
                    count++;
                }
                if (count == 1) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else {
                    setButtonGroupCursor(6, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 6;
                }
                work->unk6 = 1;
            }
            break;
    }
    if (work->unk6 == 1) {
        work->unk6 = 0;
        G2_SetBlendAlpha(8, 0x17, 0xA, 0xC);
        if (menu->unk28->cursor < 5) {
            drawDigimonMenuIconFlags(0, 0, 0, 0, 0, 1);
            drawDigimonMenuIconFlags(work->unk4 & 0x10, work->unk4 & 0x8, work->unk4 & 0x4, work->unk4 & 0x2, work->unk4 & 0x1,
                                     0);
            collectUnitPanelSlots(panels, work->unk4, 0);
            for (i = 0; i < 3; i++) {
                digimon             = getDigimon(panels[i]);
                menu->work->digimon = digimon;
                if (digimon != NULL) {
                    break;
                }
            }
            redrawDigimonMenuStatus();
            redrawDigimonMenuBattleCharacter();
        } else {
            drawDigimonMenuIconFlags(0, 0, 0, 0, 0, 0);
            drawDigimonMenuIconFlags(work->unk4 & 0x10, work->unk4 & 0x8, work->unk4 & 0x4, work->unk4 & 0x2, work->unk4 & 0x1,
                                     1);
            collectUnitPanelSlots(panels, work->unk4, 1);
            for (i = 0; i < 3; i++) {
                digimon             = getDigimon(panels[i]);
                menu->work->digimon = digimon;
                if (digimon != NULL) {
                    break;
                }
            }
            redrawDigimonMenuStatus();
            redrawDigimonMenuBattleCharacter();
        }
        setMainSpriteAnim(menu->work->unk33C, menu->unk28->cursor, -1);
    }
    switch (work->unk7) {
        case 0:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
                if (menu->work->digimon == NULL) {
                    return;
                }
                playSound(1);
                menu->state = 0x3F2;
                return;
            }
            if ((getPadPressed() & PAD_BUTTON_X) != 0 || isSpriteTapped((u16) menu->work->unk364) != 0) {
                if (menu->work->digimon == NULL) {
                    return;
                }
                playSound(1);
                work->unk8 = (u8) menu->unk28->cursor;
                work->unk7 = 0xA;
                return;
            }
            if ((getPadPressed() & PAD_BUTTON_B) != 0 || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
                playSound(3);
                menu->state = 0x2332;
                return;
            }
            return;
        case 0xA:
            work->unk9 = work->unk9 + work->unkA;
            shiftMainPalette((s16) (((getSlotUnitPanel(work->unk8) + 5) * 0x10) + 0x900), 0x10, work->unk9);
            if (work->unk9 >= 0x10 || work->unk9 <= 0) {
                work->unkA *= -1;
            }
            if ((getPadPressed() & PAD_BUTTON_X) != 0 || takeButtonGroupTap(taskId) != 0) {
                if (work->unk8 < 5) {
                    if (menu->unk28->cursor < 5) {
                        playSound(1);
                        shiftMainPalette((s16) (((getSlotUnitPanel(work->unk8) + 5) * 0x10) + 0x900), 0x10, 0);
                        swapUnitPanels(work->unk8, menu->unk28->cursor);
                        swapPartyDigimon(work->unk8, menu->unk28->cursor);
                        work->unk7 = 0;
                        work->unk6 = 1;
                        work->unk9 = 0;
                        work->unkA = 1;
                        return;
                    }
                    if (menu->work->digimon == NULL) {
                        return;
                    }
                    playSound(1);
                    shiftMainPalette((s16) (((getSlotUnitPanel(work->unk8) + 5) * 0x10) + 0x900), 0x10, 0);
                    swapUnitPanels(work->unk8, menu->unk28->cursor);
                    swapPartyDigimon(work->unk8, menu->unk28->cursor);
                    work->unk7 = 0;
                    work->unk6 = 1;
                    work->unk9 = 0;
                    work->unkA = 1;
                    return;
                }
                if (menu->unk28->cursor >= 5) {
                    return;
                }
                if (menu->work->digimon == NULL) {
                    return;
                }
                playSound(1);
                shiftMainPalette((s16) (((getSlotUnitPanel(work->unk8) + 5) * 0x10) + 0x900), 0x10, 0);
                swapUnitPanels(work->unk8, menu->unk28->cursor);
                swapPartyDigimon(work->unk8, menu->unk28->cursor);
                work->unk7 = 0;
                work->unk6 = 1;
                work->unk9 = 0;
                work->unkA = 1;
                return;
            }
            if ((getPadPressed() & PAD_BUTTON_B) != 0 || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
                playSound(3);
                shiftMainPalette((s16) (((getSlotUnitPanel(work->unk8) + 5) * 0x10) + 0x900), 0x10, 0);
                work->unk7 = 0;
                work->unk6 = 1;
                work->unk9 = 0;
                work->unkA = 1;
            }
            return;
    }
}

/* Creates the Digimon menu's five unk340 sprites and its unk5C button group and sets up their work. */
void createUnk5CButtons(struct DigimonMenu *menu) {
    struct Ov006Unk5CWork *work;
    struct ButtonGroup *group;
    s32 i;

    menu->work->unk340[0] = createMainSprite(0x3BF, 0xC4, 0x1C, 5, 0);
    menu->work->unk340[1] = createMainSprite(0x3BF, 0xE4, 0x32, 5, 0);
    menu->work->unk340[2] = createMainSprite(0x3BF, 0xD8, 0x54, 5, 0);
    menu->work->unk340[3] = createMainSprite(0x3BF, 0xB0, 0x54, 5, 0);
    menu->work->unk340[4] = createMainSprite(0x3BF, 0xA4, 0x32, 5, 0);
    for (i = 0; i < 5; i++) {
        addMainSpriteFlags(menu->work->unk340[i], 0x10);
        setMainSpriteBgPriority(menu->work->unk340[i], 0);
    }
    setMainSpriteAnim(menu->work->unk340[0], 0, -1);
    setMainSpriteAnim(menu->work->unk340[1], 6, -1);
    setMainSpriteAnim(menu->work->unk340[2], 0xC, -1);
    setMainSpriteAnim(menu->work->unk340[3], 9, -1);
    setMainSpriteAnim(menu->work->unk340[4], 3, -1);
    menu->unk5C = createButtonGroup(0x38, menu->unk2C->cursor, handleUnk5CButtons);
    for (i = 0; i < 5; i++) {
        addRectButton(data_ov006_0229f0f8[i * 4], data_ov006_0229f0f8[i * 4 + 1], data_ov006_0229f0f8[i * 4 + 2],
                      data_ov006_0229f0f8[i * 4 + 3], 0, menu->unk5C);
    }
    group       = findTask(menu->unk5C);
    work        = (struct Ov006Unk5CWork *) group->work;
    work->state = 0;
    for (i = 0; i < 5; i++) {
        work->palettes[i] = i;
    }
    setMainSpriteUnk1D(menu->work->unk340[0], (u16) (work->palettes[0] + 0x40));
    setMainSpriteUnk1D(menu->work->unk340[1], (u16) (work->palettes[1] + 0x40));
    setMainSpriteUnk1D(menu->work->unk340[2], (u16) (work->palettes[2] + 0x40));
    setMainSpriteUnk1D(menu->work->unk340[3], (u16) (work->palettes[3] + 0x40));
    setMainSpriteUnk1D(menu->work->unk340[4], (u16) (work->palettes[4] + 0x40));
    work->angle   = 0;
    work->radius  = 0;
    work->unk8    = 0;
    work->unkA    = 0;
    work->changed = 1;
}

/* Calls copyMenuBackgroundStrip(2, 0) and puts the callback of the unk5C buttons at
 * its step 20. */
void scheduleUnk5CButtonsStep(struct DigimonMenu *menu) {
    struct ButtonGroup *group;

    copyMenuBackgroundStrip(2, 0);
    group = findTask(menu->unk5C);
    /* Its callback, handleUnk5CButtons, keeps its state in work's first byte. */
    *(u8 *) group->work = 20;
}

/* Removes the five unk340 sprites and the unk5C buttons. */
void removeUnk5CButtons(struct DigimonMenu *menu) {
    s32 i;

    for (i = 0; i < 5; i++) {
        freeMainSprite(menu->work->unk340[i]);
    }
    if (menu->unk5C != -1) {
        closeButtonGroup(menu->unk5C);
        menu->unk5C = -1;
    }
}

/* Whether the buttons of unk5C are gone. */
u8 areUnk5CButtonsClosed(struct DigimonMenu *menu) {
    return menu->unk5C == -1;
}

/* The callback of the unk5C buttons and their five sprites: opens them on a
 * spiral, then handles the selected one, and closes them on the reverse. */
void handleUnk5CButtons(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct Ov006Unk5CWork *work;
    struct DigimonMenu *menu;
    struct Sprite *sprite;
    s32 taskId;
    s32 i;
    s16 angle;
    s32 rank;

    menu   = findTask(DIGIMON_MENU_TASK_ID);
    taskId = getTaskId(group);
    work   = (struct Ov006Unk5CWork *) group->work;
    getTouchX();
    getTouchY();
    switch (work->state) {
        case 0:
            work->angle  = 0x22;
            work->radius = 0xFF;
            work->state++;
            return;
        case 1:
            for (i = 0; i < 5; i++) {
                clearMainSpriteFlags(menu->work->unk340[i], 0x10);
            }
            if ((s16) (work->angle + 4) >= 0xFF) {
                work->angle = 0xFF;
                work->state++;
            } else {
                work->angle += 4;
            }
            work->radius -= 4;
            if (work->radius <= 0x22) {
                work->radius = 0x22;
            }
            angle = work->angle - 0x40;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[0]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[1]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[2]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[3]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[4]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            return;
        case 2:
            switch (menu->unk2C->cursor) {
                case 0:
                    setMainSpriteAnim(menu->work->unk340[0], 1, -1);
                    break;
                case 1:
                    setMainSpriteAnim(menu->work->unk340[1], 7, -1);
                    break;
                case 2:
                    setMainSpriteAnim(menu->work->unk340[2], 13, -1);
                    break;
                case 3:
                    setMainSpriteAnim(menu->work->unk340[3], 10, -1);
                    break;
                case 4:
                    setMainSpriteAnim(menu->work->unk340[4], 4, -1);
                    break;
            }
            createNarrowTextWindow((u16) (menu->unk2C->cursor + 6), &menu->work->choiceText, 2, 0, 2, 0);
            setButtonGroupCursor(menu->unk2C->cursor, menu->unk5C);
            work->state = 0xA;
            return;
        case 0x14:
            work->angle  = 0xFF;
            work->radius = 0x22;
            work->state++;
            return;
        case 0x15:
            work->angle -= 8;
            if (work->angle <= 0x22) {
                work->angle = 0x22;
                work->state++;
            }
            if ((s16) (work->radius + 8) >= 0xFF) {
                work->radius = 0xFF;
            } else {
                work->radius += 8;
            }
            angle = work->angle - 0x40;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[0]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[1]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[2]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[3]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            angle += 0x33;
            if (angle < 0) {
                angle += 0xFF;
            }
            angle %= 0x100;
            sprite    = getMainSprite(menu->work->unk340[4]);
            sprite->x = (COSINE_TABLE[angle] * work->radius) / 256 + 0xC4;
            sprite->y = (SINE_TABLE[angle] * work->radius) / 256 + 0x3C;
            return;
        case 0x16:
            removeUnk5CButtons(menu);
            return;
        case 0xA:
            switch (button) {
                case 0:
                    if (menu->unk2C->cursor != button) {
                        playSound(0);
                        menu->unk2C->cursor = button;
                        work->changed       = 1;
                    }
                    break;
                case 1:
                    if (menu->unk2C->cursor != button) {
                        playSound(0);
                        menu->unk2C->cursor = button;
                        work->changed       = 1;
                    }
                    break;
                case 2:
                    if (menu->unk2C->cursor != button) {
                        playSound(0);
                        menu->unk2C->cursor = button;
                        work->changed       = 1;
                    }
                    break;
                case 3:
                    if (menu->unk2C->cursor != button) {
                        playSound(0);
                        menu->unk2C->cursor = button;
                        work->changed       = 1;
                    }
                    break;
                case 4:
                    if (menu->unk2C->cursor != button) {
                        playSound(0);
                        menu->unk2C->cursor = button;
                        work->changed       = 1;
                    }
                    break;
            }
            if (work->changed == 1) {
                work->changed = 0;
                createNarrowTextWindow((u16) (menu->unk2C->cursor + 6), &menu->work->choiceText, 2, 0, 2, 0);
                setMainSpriteAnim(menu->work->unk340[0], 0, -1);
                setMainSpriteAnim(menu->work->unk340[1], 6, -1);
                setMainSpriteAnim(menu->work->unk340[2], 0xC, -1);
                setMainSpriteAnim(menu->work->unk340[3], 9, -1);
                setMainSpriteAnim(menu->work->unk340[4], 3, -1);
                switch (menu->unk2C->cursor) {
                    case 0:
                        setMainSpriteAnim(menu->work->unk340[0], 1, -1);
                        rank = work->palettes[0];
                        if (work->palettes[1] < rank) {
                            work->palettes[1]++;
                        }
                        if (work->palettes[2] < rank) {
                            work->palettes[2]++;
                        }
                        if (work->palettes[3] < rank) {
                            work->palettes[3]++;
                        }
                        if (work->palettes[4] < rank) {
                            work->palettes[4]++;
                        }
                        work->palettes[0] = 0;
                        break;
                    case 1:
                        setMainSpriteAnim(menu->work->unk340[1], 7, -1);
                        rank = work->palettes[1];
                        if (work->palettes[0] < rank) {
                            work->palettes[0]++;
                        }
                        if (work->palettes[2] < rank) {
                            work->palettes[2]++;
                        }
                        if (work->palettes[3] < rank) {
                            work->palettes[3]++;
                        }
                        if (work->palettes[4] < rank) {
                            work->palettes[4]++;
                        }
                        work->palettes[1] = 0;
                        break;
                    case 2:
                        setMainSpriteAnim(menu->work->unk340[2], 13, -1);
                        rank = work->palettes[2];
                        if (work->palettes[0] < rank) {
                            work->palettes[0]++;
                        }
                        if (work->palettes[1] < rank) {
                            work->palettes[1]++;
                        }
                        if (work->palettes[3] < rank) {
                            work->palettes[3]++;
                        }
                        if (work->palettes[4] < rank) {
                            work->palettes[4]++;
                        }
                        work->palettes[2] = 0;
                        break;
                    case 3:
                        setMainSpriteAnim(menu->work->unk340[3], 10, -1);
                        rank = work->palettes[3];
                        if (work->palettes[0] < rank) {
                            work->palettes[0]++;
                        }
                        if (work->palettes[1] < rank) {
                            work->palettes[1]++;
                        }
                        if (work->palettes[2] < rank) {
                            work->palettes[2]++;
                        }
                        if (work->palettes[4] < rank) {
                            work->palettes[4]++;
                        }
                        work->palettes[3] = 0;
                        break;
                    case 4:
                        setMainSpriteAnim(menu->work->unk340[4], 4, -1);
                        rank = work->palettes[4];
                        if (work->palettes[0] < rank) {
                            work->palettes[0]++;
                        }
                        if (work->palettes[1] < rank) {
                            work->palettes[1]++;
                        }
                        if (work->palettes[2] < rank) {
                            work->palettes[2]++;
                        }
                        if (work->palettes[3] < rank) {
                            work->palettes[3]++;
                        }
                        work->palettes[4] = 0;
                        break;
                }
                /* match depends on setMainSpriteUnk1D being called without sprite_draw.h's u8
                 * prototype, whose truncation would add a mask. */
                setMainSpriteUnk1D(menu->work->unk340[0], (u16) (work->palettes[0] + 0x40));
                setMainSpriteUnk1D(menu->work->unk340[1], (u16) (work->palettes[1] + 0x40));
                setMainSpriteUnk1D(menu->work->unk340[2], (u16) (work->palettes[2] + 0x40));
                setMainSpriteUnk1D(menu->work->unk340[3], (u16) (work->palettes[3] + 0x40));
                setMainSpriteUnk1D(menu->work->unk340[4], (u16) (work->palettes[4] + 0x40));
            }
            if (((getPadPressed() & PAD_BUTTON_A) != 0 && getTouchHeld() == 0) || takeButtonGroupTap(taskId) != 0) {
                playSound(1);
                menu->state = 0x456;
                return;
            }
            if ((getPadPressed() & PAD_BUTTON_B) != 0 || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
                playSound(3);
                menu->state = 0x2396;
            }
            return;
    }
}

/* Makes the touch buttons of the techniques' rows, one for each of the
 * Digimon's skills (which an id from SKILL_COUNT on ends), with the
 * cursor on the first, and lights the row of the cursor. */
void openTechniqueRows(struct DigimonMenu *menu) {
    s32 i;
    s32 count;
    struct Digimon *digimon;

    digimon = menu->work->digimon;
    for (i = 0, count = 0; i < 7; i++, count++) {
        if (digimon->skills[count] >= SKILL_COUNT) {
            break;
        }
    }
    menu->techniques->cursor = 0;
    menu->rowButtons         = createButtonGroup(0x30, menu->techniques->cursor, handleTechniqueRows);
    for (i = 0; i < count; i++) {
        addRectButton(data_ov006_0229f178[i * 4], data_ov006_0229f178[i * 4 + 1], data_ov006_0229f178[i * 4 + 2],
                      data_ov006_0229f178[i * 4 + 3], 0, menu->rowButtons);
    }
    findTask(menu->rowButtons);
    shiftMainPalette((s16) (menu->techniques->cursor + 0x31), 1, 8);
}

/* Removes the buttons of the techniques' rows and their light. */
void closeTechniqueRows(struct DigimonMenu *menu) {
    shiftMainPalette(0x31, 6, 0);
    if (menu->rowButtons != -1) {
        closeButtonGroup(menu->rowButtons);
        menu->rowButtons = -1;
    }
}

/* The callback of the techniques' six rows: a touch moves the cursor and
 * shows the row's technique, the level it needs of the species (for the first
 * four) or whether the Digimon has it. B or the rect at (16, 168) shows the
 * abilities, and A or the rect at (160, 132) goes to state 0x23F0. */
void handleTechniqueRows(s16 button, s16 cursor, struct ButtonGroup *group) {
    /* match depends on: this declaration order gives the menu pointer r4 and
     * the changed flag r5. */
    s32 changed;
    struct DigimonMenu *menu;
    struct SpeciesData *species;

    menu = findTask(DIGIMON_MENU_TASK_ID);
    getTaskId(group);
    changed = FALSE;
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 1:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 2:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 3:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 4:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 5:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
    }
    if (changed == TRUE) {
        shiftMainPalette(0x31, 6, 0);
        shiftMainPalette((s16) (menu->techniques->cursor + 0x31), 1, 8);
        switch (menu->techniques->cursor) {
            case 0:
                if (menu->work->digimon->unk62[0] == 0xFFFF) {
                    species = loadSpeciesData(menu->work->digimon->species);
                    if (menu->work->digimon->level >= species->unk34) {
                        setAbilityDisplayItem(0, menu->work->digimon->skills[0]);
                    } else {
                        setAbilityDisplayItem(0, 0xFFFF);
                    }
                } else if (menu->work->digimon->skills[0] != 0xFFFF) {
                    setAbilityDisplayItem(0, menu->work->digimon->skills[0]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 1:
                if (menu->work->digimon->unk62[1] == 0xFFFF) {
                    species = loadSpeciesData(menu->work->digimon->species);
                    if (menu->work->digimon->level >= species->unk35[0]) {
                        setAbilityDisplayItem(0, menu->work->digimon->skills[1]);
                    } else {
                        setAbilityDisplayItem(0, 0xFFFF);
                    }
                } else if (menu->work->digimon->skills[1] != 0xFFFF) {
                    setAbilityDisplayItem(0, menu->work->digimon->skills[1]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 2:
                if (menu->work->digimon->unk62[2] == 0xFFFF) {
                    species = loadSpeciesData(menu->work->digimon->species);
                    if (menu->work->digimon->level >= species->unk35[1]) {
                        setAbilityDisplayItem(0, menu->work->digimon->skills[2]);
                    } else {
                        setAbilityDisplayItem(0, 0xFFFF);
                    }
                } else if (menu->work->digimon->skills[2] != 0xFFFF) {
                    setAbilityDisplayItem(0, menu->work->digimon->skills[2]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 3:
                if (menu->work->digimon->unk62[3] == 0xFFFF) {
                    species = loadSpeciesData(menu->work->digimon->species);
                    if (menu->work->digimon->level >= species->unk35[2]) {
                        setAbilityDisplayItem(0, menu->work->digimon->skills[3]);
                    } else {
                        setAbilityDisplayItem(0, 0xFFFF);
                    }
                } else if (menu->work->digimon->skills[3] != 0xFFFF) {
                    setAbilityDisplayItem(0, menu->work->digimon->skills[3]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 4:
                if (menu->work->digimon->skills[4] != 0xFFFF) {
                    setAbilityDisplayItem(0, menu->work->digimon->skills[4]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
            case 5:
                if (menu->work->digimon->skills[5] != 0xFFFF) {
                    setAbilityDisplayItem(0, menu->work->digimon->skills[5]);
                } else {
                    setAbilityDisplayItem(0, 0xFFFF);
                }
                break;
        }
    }
    if ((getPadPressed() & 0x4) || isRectTappedInclusive(0xA0, 0x84, 0x4C, 0x10) != 0) {
        playSound(1);
        toggleAbilityListDisplay(0, menu->work->digimon);
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_B) || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x23F0;
    }
}

/* Makes the touch buttons of the traits' five rows with the cursor on the
 * first, lights the row of the cursor and shows the sprite 0x3C8. */
void openTraitRows(struct DigimonMenu *menu) {
    s32 i;

    menu->traits->cursor = 0;
    menu->rowButtons     = createButtonGroup(0x30, menu->traits->cursor, handleTraitRows);
    for (i = 0; i < 5; i++) {
        addRectButton(data_ov006_0229f120[i * 4], data_ov006_0229f120[i * 4 + 1], data_ov006_0229f120[i * 4 + 2],
                      data_ov006_0229f120[i * 4 + 3], 0, menu->rowButtons);
    }
    findTask(menu->rowButtons);
    shiftMainPalette((s16) (menu->traits->cursor + 0x37), 1, 8);
    menu->work->unk368 = createMainSprite(0x3C8, 0xC8, 0x70, 4, 0);
    setMainSpriteAnim(menu->work->unk368, 2, -1);
}

/* Removes the traits' rows: their light, their buttons and the sprite. */
void closeTraitRows(struct DigimonMenu *menu) {
    shiftMainPalette(0x37, 5, 0);
    if (menu->rowButtons != -1) {
        closeButtonGroup(menu->rowButtons);
        menu->rowButtons = -1;
    }
    freeMainSprite(menu->work->unk368);
}

/* The callback of the traits' rows: a touch moves the cursor and shows the
 * row's trait, one of the four the Digimon has learned (abilities) or, last, its
 * species' (unk28). B or a touch of the rect at (16, 168) leaves for state
 * 0x23FA. */
void handleTraitRows(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct DigimonMenu *menu;
    struct Digimon *digimon;
    struct SpeciesData *species;
    s32 changed;

    menu = findTask(DIGIMON_MENU_TASK_ID);
    getTaskId(group);
    changed = FALSE;
    getTouchX();
    getTouchY();
    if (button != -1 && menu->traits->cursor != button) {
        menu->traits->cursor = button;
        changed              = TRUE;
    }
    if (changed == TRUE) {
        shiftMainPalette(0x37, 5, 0);
        shiftMainPalette((s16) (menu->traits->cursor + 0x37), 1, 8);
        switch (menu->traits->cursor) {
            case 0:
                digimon = menu->work->digimon;
                setMoveDisplayMoveAndSpecies(0, digimon->abilities[0], digimon->unk2C[0]);
                break;
            case 1:
                digimon = menu->work->digimon;
                setMoveDisplayMoveAndSpecies(0, digimon->abilities[1], digimon->unk2C[1]);
                break;
            case 2:
                digimon = menu->work->digimon;
                setMoveDisplayMoveAndSpecies(0, digimon->abilities[2], digimon->unk2C[2]);
                break;
            case 3:
                digimon = menu->work->digimon;
                setMoveDisplayMoveAndSpecies(0, digimon->abilities[3], digimon->unk2C[3]);
                break;
            case 4:
                species = loadSpeciesData(menu->work->digimon->species);
                setMoveDisplayMoveAndSpecies(0, species->unk28, -1);
                break;
        }
    }
    if ((getPadPressed() & PAD_BUTTON_B) || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x23FA;
    }
}

/* Makes the touch buttons of the equipment's three rows with the cursor on
 * the first, lights the row of the cursor, shows the equipped piece's name and
 * updates the menu's pages. */
void openEquipSlotRows(struct DigimonMenu *menu) {
    struct EquipSlot *slot;
    s32 i;

    menu->equipSlots->prevCursor = 0;
    menu->equipSlots->cursor     = menu->equipSlots->prevCursor;
    menu->equipSlotButtons       = createButtonGroup(0x30, menu->equipSlots->cursor, handleEquipSlotRows);
    for (i = 0; i < 3; i++) {
        addRectButton(data_ov006_0229f0c0[i * 4], data_ov006_0229f0c0[i * 4 + 1], data_ov006_0229f0c0[i * 4 + 2],
                      data_ov006_0229f0c0[i * 4 + 3], 0, menu->equipSlotButtons);
    }
    shiftMainPalette((s16) (menu->equipSlots->cursor + 0x37), 1, 8);
    switch (menu->equipSlots->cursor) {
        case 0:
            slot = findEquippedWeapon(menu->work->digimon->id);
            if (slot != NULL) {
                setEquipmentDisplayItem(0, slot->item);
            } else {
                setEquipmentDisplayItem(0, 0xFFFF);
            }
            break;
        case 1:
            slot = findEquippedArmor(menu->work->digimon->id);
            if (slot != NULL) {
                setEquipmentDisplayItem(0, slot->item);
            } else {
                setEquipmentDisplayItem(0, 0xFFFF);
            }
            break;
        case 2:
            slot = findEquippedAccessory(menu->work->digimon->id);
            if (slot != NULL) {
                setEquipmentDisplayItem(0, slot->item);
            } else {
                setEquipmentDisplayItem(0, 0xFFFF);
            }
            break;
    }
    redrawEquipSlotStatus(menu);
}

/* Removes the equipment's rows: their light and their buttons. */
void closeEquipSlotRows(struct DigimonMenu *menu) {
    shiftMainPalette(0x37, 4, 0);
    if (menu->equipSlotButtons != -1) {
        closeButtonGroup(menu->equipSlotButtons);
        menu->equipSlotButtons = -1;
    }
}

/* Pauses the buttons of the equipment's rows. */
void pauseEquipSlotRows(struct DigimonMenu *menu) {
    pauseButtonGroup(menu->equipSlotButtons);
}

/* Resumes the buttons of the equipment's rows. */
void resumeEquipSlotRows(struct DigimonMenu *menu) {
    resumeButtonGroup(menu->equipSlotButtons);
}

/* The equipment's rows' callback: moves the cursor to a touched row and
 * shows its item, leaves with A, and returns to the previous state with B. */
void handleEquipSlotRows(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct EquipSlot *slot;
    s32 changed;
    s32 taskId;
    struct DigimonMenu *menu;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    taskId  = getTaskId(group);
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (menu->equipSlots->cursor != button) {
                menu->equipSlots->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 1:
            if (menu->equipSlots->cursor != button) {
                menu->equipSlots->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 2:
            if (menu->equipSlots->cursor != button) {
                menu->equipSlots->cursor = button;
                changed                  = TRUE;
            }
            break;
    }
    if (changed == TRUE) {
        shiftMainPalette(0x37, 4, 0);
        shiftMainPalette((s16) (menu->equipSlots->cursor + 0x37), 1, 8);
        switch (menu->equipSlots->cursor) {
            case 0:
                slot = findEquippedWeapon(menu->work->digimon->id);
                if (slot != NULL) {
                    setEquipmentDisplayItem(0, slot->item);
                } else {
                    setEquipmentDisplayItem(0, 0xFFFF);
                }
                break;
            case 1:
                slot = findEquippedArmor(menu->work->digimon->id);
                if (slot != NULL) {
                    setEquipmentDisplayItem(0, slot->item);
                } else {
                    setEquipmentDisplayItem(0, 0xFFFF);
                }
                break;
            case 2:
                slot = findEquippedAccessory(menu->work->digimon->id);
                if (slot != NULL) {
                    setEquipmentDisplayItem(0, slot->item);
                } else {
                    setEquipmentDisplayItem(0, 0xFFFF);
                }
                break;
        }
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        playSound(1);
        menu->state = 0x4DD;
        closeBackButton();
        pauseEquipSlotRows(menu);
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_B) != 0 || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x2418;
    }
}

/* Opens the menu of three by the equipment's row of the cursor, with the
 * cursor on its first choice. */
void openEquipSlotPopup(struct DigimonMenu *menu) {
    s32 i;
    struct Sprite *sprite;

    menu->work->popupSprite = createMainSprite(0x3CF, data_ov006_0229f0c0[menu->equipSlots->cursor * 4],
                                               data_ov006_0229f0c0[menu->equipSlots->cursor * 4 + 1], 7, 0);
    sprite                  = getMainSprite(menu->work->popupSprite);
    menu->popup->prevCursor = 0;
    menu->popup->cursor     = menu->popup->prevCursor;
    menu->popupButtons      = createButtonGroup(0x30, menu->popup->cursor, handleEquipSlotPopup);
    for (i = 0; i < 3; i++) {
        addRectButton(sprite->x, (s16) (sprite->y + i * 16 + 0x18), 0x50, 0x10, 0, menu->popupButtons);
    }
}

/* Closes the menu of three by a row. */
void closeEquipSlotPopup(struct DigimonMenu *menu) {
    freeMainSprite(menu->work->popupSprite);
    if (menu->popupButtons != -1) {
        closeButtonGroup(menu->popupButtons);
        menu->popupButtons = -1;
    }
}

/* The menu of three by an equipment row's callback: equips or unequips the
 * item of the kind chosen, leaves with A, and returns with B. */
void handleEquipSlotPopup(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct EquipSlot *slot;
    s32 taskId;
    struct DigimonMenu *menu;
    s32 changed;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    taskId  = getTaskId(group);
    getTouchX();
    getTouchY();
    if (button != -1 && menu->popup->cursor != button) {
        menu->popup->cursor = button;
        changed             = TRUE;
    }
    if (changed == TRUE) {
        setMainSpriteAnim(menu->work->popupSprite, menu->popup->cursor, -1);
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        switch (menu->popup->cursor) {
            case 0:
                playSound(1);
                closeBackButton();
                menu->work->unk36C = menu->equipSlots->cursor;
                menu->tab->cursor  = menu->equipSlots->cursor;
                switch (menu->equipSlots->cursor) {
                    case 0:
                        slot               = findEquippedWeapon(menu->work->digimon->id);
                        menu->work->unk370 = (s32) slot;
                        break;
                    case 1:
                        slot               = findEquippedArmor(menu->work->digimon->id);
                        menu->work->unk370 = (s32) slot;
                        break;
                    case 2:
                        slot               = findEquippedAccessory(menu->work->digimon->id);
                        menu->work->unk370 = (s32) slot;
                        break;
                }
                menu->state = 0x8C5;
                return;
            case 1:
                playSound(1);
                closeBackButton();
                switch (menu->equipSlots->cursor) {
                    case 0:
                        unequipWeapon(menu->work->digimon->id);
                        break;
                    case 1:
                        unequipArmor(menu->work->digimon->id);
                        break;
                    case 2:
                        unequipAccessory(menu->work->digimon->id);
                        break;
                }
                refreshEquipSlotEquippedDisplay(menu);
                redrawEquipSlotStatus(menu);
                setEquipmentDisplayItem(0, 0xFFFF);
                menu->state = 0x1095;
                return;
            case 2:
                playSound(3);
                closeBackButton();
                menu->state = 0x1095;
                return;
        }
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_B) != 0 || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x1095;
    }
}

/* Shows the three tabs with the cursor on the one picked, and makes their
 * touch buttons. */
void openDigimonMenuTabs(struct DigimonMenu *menu) {
    s32 i;

    menu->work->tabSprite = createMainSprite(0x3D9, 0, 0, 8, 0);
    menu->tabButtons      = createButtonGroup(0x30, menu->tab->cursor, handleDigimonMenuTabs);
    for (i = 0; i < 3; i++) {
        addRectButton(data_ov006_0229f090[i * 4], data_ov006_0229f090[i * 4 + 1], data_ov006_0229f090[i * 4 + 2],
                      data_ov006_0229f090[i * 4 + 3], 0, menu->tabButtons);
    }
    setMainSpriteAnim(menu->work->tabSprite, menu->tab->cursor, -1);
}

/* Removes the three tabs and their touch buttons. */
void closeDigimonMenuTabs(struct DigimonMenu *menu) {
    freeMainSprite(menu->work->tabSprite);
    if (menu->tabButtons != -1) {
        closeButtonGroup(menu->tabButtons);
        menu->tabButtons = -1;
    }
}

/* Pauses the touch buttons of the three tabs. */
void pauseDigimonMenuTabs(struct DigimonMenu *menu) {
    pauseButtonGroup(menu->tabButtons);
}

/* The three tabs' callback: moves the cursor to a touched tab, shows its
 * sprite, and with A or a tap leaves for the tab's state. */
void handleDigimonMenuTabs(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    struct DigimonMenu *menu;
    s32 changed;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    taskId  = getTaskId(group);
    getTouchX();
    getTouchY();
    if (button != -1 && menu->tab->cursor != button) {
        menu->tab->cursor = button;
        changed           = TRUE;
    }
    if (changed == TRUE) {
        setMainSpriteAnim(menu->work->tabSprite, menu->tab->cursor, -1);
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        playSound(1);
        switch (menu->tab->cursor) {
            case 0:
                pauseDigimonMenuTabs(menu);
                closeBackButton();
                menu->state = 0x51E;
                return;
            case 1:
                pauseDigimonMenuTabs(menu);
                closeBackButton();
                menu->state = 0x906;
                return;
            case 2:
                pauseDigimonMenuTabs(menu);
                closeBackButton();
                menu->state = 0xCEE;
                return;
        }
    }
}

s16 listWeaponSlots(struct EquipSlot **list, struct EquipSlot *slots);
s16 listWeaponIds(u16 *list, struct EquipSlot *slots);

/* Opens the first tab's list of weapons: fills its equipment and name lists,
 * puts the cursor on the equipped piece, and makes its scroll bar, text list,
 * buttons, row sprites and item display. */
void openDigimonMenuFirstTabList(struct DigimonMenu *menu) {
    struct TextListParams params;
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
    } scrollParams;
    struct ScrollList *list;
    struct Window *window;
    struct EquipSlot *slot;
    void **names;
    s32 i;

    list = menu->list0;
    listWeaponSlots(menu->work->equipment, WEAPON_STOCK);
    list->cursor = 0;
    list->scroll = 0;
    if ((*(struct EquipSlot **) (menu->work->unk36E + 2)) != NULL) {
        for (i = 0; i < 0x32; i++) {
            if (menu->work->equipment[i] == (*(struct EquipSlot **) (menu->work->unk36E + 2))) {
                if (i >= 6) {
                    list->cursor = 5;
                    list->scroll = i - 5;
                } else {
                    list->cursor = i;
                    list->scroll = 0;
                }
            }
        }
    }
    listWeaponIds((u16 *) (menu->work->unk36E + 6), WEAPON_STOCK);
    for (i = 0; i < 0x89; i++) {
        ((void **) (menu->work->unk36E + 0xAA))[i] = getItemName((s16) (i + 0x32));
    }
    names           = (void **) (menu->work->unk36E + 0xAA);
    list->count     = countWeapons();
    list->rows      = list->count;
    list->maxScroll = 0;
    if (list->count > 6) {
        menu->work->scrollBarSprite = createMainSprite(0x3A1, 0, 0, 9, 0);
        list->rows                  = 6;
        list->maxScroll             = list->count - 6;
        scrollParams.value          = list->scroll;
        scrollParams.rows           = 6;
        scrollParams.count          = list->count;
        scrollParams.x              = 0xF0;
        scrollParams.y              = 0x28;
        scrollParams.width          = 0x10;
        scrollParams.height         = 0x60;
        scrollParams.sprite         = menu->work->scrollBarSprite;
        scrollParams.spriteX        = 0;
        scrollParams.spriteY        = -8;
        menu->scrollBar             = createScrollBar(0, &scrollParams);
    }
    if (list->cursor >= list->count) {
        list->cursor = list->count - 1;
    }
    if (list->scroll > list->maxScroll) {
        list->scroll = list->maxScroll;
    }
    params.unk0  = names;
    params.unk4  = menu->work->unk36E + 6;
    params.unk8  = 2;
    params.unk9  = 9;
    params.unkA  = 0xB9;
    params.unkC  = 2;
    params.unkE  = -1;
    params.unk10 = list->rows;
    params.unk12 = list->count;
    params.unk14 = data_ov006_0229f0a8;
    params.unk18 = 0;
    params.unk1A = 1;
    params.unk1C = list->scroll;
    params.unk20 = menu->work->unk234;
    params.unk24 = menu->windows[4];
    for (i = 0; i < 8; i++) {
        params.unk25[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        slot = menu->work->equipment[i + menu->list0->scroll];
        if (slot != NULL) {
            if (canEquip(menu->work->digimon->id, slot->id)) {
                params.unk25[i] = 0;
            } else {
                params.unk25[i] = 1;
            }
        }
    }
    menu->unk70        = createTextList(&params);
    menu->list0Buttons = createButtonGroup(0x30, list->cursor, handleDigimonMenuFirstTabList);
    window             = getWindow(menu->windows[4]);
    for (i = 0; i < 6; i++) {
        if (menu->work->rowSprites[i] == -1) {
            menu->work->rowSprites[i] =
                createMainSprite(0x3D1, (s16) (window->x * 8 + 6), (s16) (window->y * 8 + i * 16 + 8), 0xB, 0);
        }
        setMainSpriteAnim(menu->work->rowSprites[i], 0, -1);
        if (((s16 *) (menu->work->unk36E + 6))[list->scroll + i] == -1) {
            addMainSpriteFlags(menu->work->rowSprites[i], 0x10);
        }
    }
    for (i = 0; i < list->rows; i++) {
        addRectButton(data_ov006_0229f148[i * 4], data_ov006_0229f148[i * 4 + 1], data_ov006_0229f148[i * 4 + 2],
                      data_ov006_0229f148[i * 4 + 3], 0, menu->list0Buttons);
    }
    shiftMainPalette((s16) (menu->list0->cursor + 0x31), 1, 8);
    slot = menu->work->equipment[menu->list0->cursor + menu->list0->scroll];
    if (slot != NULL) {
        setEquipmentDisplayItem(0, slot->item);
    } else {
        setEquipmentDisplayItem(0, 0xFFFF);
    }
}

/* Closes the list of the first tab: its rows' sprites, the scroll bar, the
 * buttons, and clears its window. */
void closeFirstTabList(struct DigimonMenu *menu) {
    s32 i;
    struct Window *window;

    for (i = 0; i < 6; i++) {
        if (menu->work->rowSprites[i] != -1) {
            freeMainSprite(menu->work->rowSprites[i]);
            menu->work->rowSprites[i] = -1;
        }
    }
    if (menu->scrollBar != -1) {
        closeScrollBar(menu->scrollBar);
        menu->scrollBar = -1;
        freeMainSprite(menu->work->scrollBarSprite);
        menu->work->scrollBarSprite = -1;
    }
    closeTextList(menu->unk70);
    menu->unk70 = -1;
    if (menu->list0Buttons != -1) {
        closeButtonGroup(menu->list0Buttons);
        menu->list0Buttons = -1;
    }
    shiftMainPalette(0x31, 6, 0);
    window = getWindow(menu->windows[4]);
    fillWindowMap24(menu->windows[4], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[4]);
}

/* Pauses the buttons of the first tab's list. */
void pauseFirstTabList(struct DigimonMenu *menu) {
    pauseButtonGroup(menu->list0Buttons);
}

/* Resumes the buttons of the first tab's list. */
void resumeFirstTabList(struct DigimonMenu *menu) {
    resumeButtonGroup(menu->list0Buttons);
}

/* The callback of the first tab's list: scrolls it with the d-pad, the scroll
 * bar and the row buttons, follows its cursor, shows the cursor's weapon and
 * its row sprites, leaves with A, and returns with B. */
void handleDigimonMenuFirstTabList(s16 button, s16 cursor, struct ButtonGroup *group) {
    /* match depends on: the row loop's own row and slot variables, and this
     * declaration order, give its registers. */
    s32 taskId;
    s32 changed;
    struct DigimonMenu *menu;
    struct EquipSlot *slot;
    struct Sprite *sprite;
    s32 row;
    struct Window *window;
    s32 i;
    struct EquipSlot *s;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    taskId  = getTaskId(group);
    getTouchX();
    getTouchY();
    if (menu->scrollBar != -1) {
        menu->list0->scroll = getScrollBarPos(menu->scrollBar);
        switch (menu->list0->cursor) {
            case 0:
                if (menu->list0->scroll > 0 && (getPadRepeat() & 0x40) != 0 &&
                    isTouchInRects((s16 *) data_ov006_0229f148, menu->list0->rows) != 1) {
                    playSound(changed);
                    menu->list0->scroll--;
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    changed = TRUE;
                }
                break;
            case 5:
                if (menu->list0->scroll < menu->list0->maxScroll && (getPadRepeat() & 0x80) != 0 &&
                    isTouchInRects((s16 *) data_ov006_0229f148, menu->list0->rows) != 1) {
                    playSound(changed);
                    menu->list0->scroll++;
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    changed = TRUE;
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
                changed = TRUE;
            }
        } else if (getPadRepeat() & 0x10) {
            if (menu->list0->scroll < menu->list0->maxScroll) {
                menu->list0->scroll += 5;
                if (menu->list0->scroll >= menu->list0->maxScroll) {
                    menu->list0->scroll = menu->list0->maxScroll;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                changed = TRUE;
            }
        }
    }
    if (button != -1 && menu->list0->cursor != button) {
        menu->list0->cursor = button;
        changed             = TRUE;
    }
    if (menu->list0->prevScroll != menu->list0->scroll) {
        for (i = 0; i < 6; i++) {
            slot = menu->work->equipment[i + menu->list0->scroll];
            if (slot != NULL) {
                if (canEquip(menu->work->digimon->id, slot->id)) {
                    setTextListRowFlag(menu->unk70, (s16) i, 0);
                } else {
                    setTextListRowFlag(menu->unk70, (s16) i, 1);
                }
            }
        }
        setTextListPos(menu->unk70, menu->list0->scroll);
        redrawTextList(menu->unk70);
        changed                 = TRUE;
        menu->list0->prevScroll = menu->list0->scroll;
    }
    if (changed == 1) {
        slot = menu->work->equipment[menu->list0->cursor + menu->list0->scroll];
        if (slot != NULL) {
            setEquipmentDisplayItem(0, slot->item);
        } else {
            setEquipmentDisplayItem(0, 0xFFFF);
        }
        shiftMainPalette(0x31, 6, 0);
        shiftMainPalette((s16) (menu->list0->cursor + 0x31), 1, 8);
    }
    window = getWindow(menu->windows[4]);
    for (row = 0; row < 6; row++) {
        if (menu->work->rowSprites[row] != -1) {
            sprite    = getMainSprite(menu->work->rowSprites[row]);
            s         = menu->work->equipment[row + menu->list0->scroll];
            sprite->x = (s16) (window->x * 8 + 6);
            sprite->y = (s16) (window->y * 8 + row * 16 + 8);
            setMainSpriteAnim(menu->work->rowSprites[row], 0, -1);
            if (s != NULL && s->owner != 0 && s->owner != -1) {
                setMainSpriteAnim(menu->work->rowSprites[row], 3, -1);
            }
        }
    }
    if (menu->list0->count != 0) {
        if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
            playSound(1);
            pauseFirstTabList(menu);
            closeBackButton();
            menu->state = 0x140;
            return;
        }
    }
    if ((getPadPressed() & PAD_BUTTON_B) != 0 || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x527;
    }
}

s16 listArmorSlots(struct EquipSlot **list, struct EquipSlot *slots);
s16 listArmorIds(u16 *list, struct EquipSlot *slots);

/* Opens the second tab's list of armor: fills its equipment and name lists,
 * puts the cursor on the equipped piece, and makes its scroll bar, text list,
 * buttons, row sprites and item display. */
void openDigimonMenuSecondTabList(struct DigimonMenu *menu) {
    struct TextListParams params;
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
    } scrollParams;
    struct ScrollList *list;
    struct Window *window;
    struct EquipSlot *slot;
    void **names;
    s32 i;

    list = menu->list1;
    listArmorSlots(menu->work->equipment, ARMOR_STOCK);
    list->cursor = 0;
    list->scroll = 0;
    if ((*(struct EquipSlot **) (menu->work->unk36E + 2)) != NULL) {
        for (i = 0; i < 0x32; i++) {
            if (menu->work->equipment[i] == (*(struct EquipSlot **) (menu->work->unk36E + 2))) {
                if (i >= 6) {
                    list->cursor = 5;
                    list->scroll = i - 5;
                } else {
                    list->cursor = i;
                    list->scroll = 0;
                }
            }
        }
    }
    listArmorIds((u16 *) (menu->work->unk36E + 6), ARMOR_STOCK);
    for (i = 0; i < 0xA8; i++) {
        ((void **) (menu->work->unk36E + 0xAA))[i] = getItemName((s16) (i + 0xBB));
    }
    names           = (void **) (menu->work->unk36E + 0xAA);
    list->count     = countArmor();
    list->rows      = list->count;
    list->maxScroll = 0;
    if (list->count > 6) {
        menu->work->scrollBarSprite = createMainSprite(0x3A1, 0, 0, 9, 0);
        list->rows                  = 6;
        list->maxScroll             = list->count - 6;
        scrollParams.value          = list->scroll;
        scrollParams.rows           = 6;
        scrollParams.count          = list->count;
        scrollParams.x              = 0xF0;
        scrollParams.y              = 0x28;
        scrollParams.width          = 0x10;
        scrollParams.height         = 0x60;
        scrollParams.sprite         = menu->work->scrollBarSprite;
        scrollParams.spriteX        = 0;
        scrollParams.spriteY        = -8;
        menu->scrollBar             = createScrollBar(0, &scrollParams);
    }
    if (list->cursor >= list->count) {
        list->cursor = list->count - 1;
    }
    if (list->scroll > list->maxScroll) {
        list->scroll = list->maxScroll;
    }
    params.unk0  = names;
    params.unk4  = menu->work->unk36E + 6;
    params.unk8  = 2;
    params.unk9  = 9;
    params.unkA  = 0xB9;
    params.unkC  = 2;
    params.unkE  = -1;
    params.unk10 = list->rows;
    params.unk12 = list->count;
    params.unk14 = data_ov006_0229f0a8;
    params.unk18 = 0;
    params.unk1A = 1;
    params.unk1C = list->scroll;
    params.unk20 = menu->work->unk234;
    params.unk24 = menu->windows[4];
    for (i = 0; i < 8; i++) {
        params.unk25[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        slot = menu->work->equipment[i + menu->list1->scroll];
        if (slot != NULL) {
            if (canEquip(menu->work->digimon->id, slot->id)) {
                params.unk25[i] = 0;
            } else {
                params.unk25[i] = 1;
            }
        }
    }
    menu->unk70        = createTextList(&params);
    menu->list1Buttons = createButtonGroup(0x30, list->cursor, handleDigimonMenuSecondTabList);
    window             = getWindow(menu->windows[4]);
    for (i = 0; i < 6; i++) {
        if (menu->work->rowSprites[i] == -1) {
            menu->work->rowSprites[i] =
                createMainSprite(0x3D1, (s16) (window->x * 8 + 6), (s16) (window->y * 8 + i * 16 + 8), 0xB, 0);
        }
        setMainSpriteAnim(menu->work->rowSprites[i], 1, -1);
        if (((s16 *) (menu->work->unk36E + 6))[list->scroll + i] == -1) {
            addMainSpriteFlags(menu->work->rowSprites[i], 0x10);
        }
    }
    for (i = 0; i < list->rows; i++) {
        addRectButton(data_ov006_0229f148[i * 4], data_ov006_0229f148[i * 4 + 1], data_ov006_0229f148[i * 4 + 2],
                      data_ov006_0229f148[i * 4 + 3], 0, menu->list1Buttons);
    }
    shiftMainPalette((s16) (menu->list1->cursor + 0x31), 1, 8);
    slot = menu->work->equipment[menu->list1->cursor + menu->list1->scroll];
    if (slot != NULL) {
        setEquipmentDisplayItem(0, slot->item);
    } else {
        setEquipmentDisplayItem(0, 0xFFFF);
    }
}

/* Closes the list of the second tab: its rows' sprites, the scroll bar, the
 * buttons, and clears its window. */
void closeSecondTabList(struct DigimonMenu *menu) {
    s32 i;
    struct Window *window;

    for (i = 0; i < 6; i++) {
        if (menu->work->rowSprites[i] != -1) {
            freeMainSprite(menu->work->rowSprites[i]);
            menu->work->rowSprites[i] = -1;
        }
    }
    if (menu->scrollBar != -1) {
        closeScrollBar(menu->scrollBar);
        menu->scrollBar = -1;
        freeMainSprite(menu->work->scrollBarSprite);
        menu->work->scrollBarSprite = -1;
    }
    closeTextList(menu->unk70);
    menu->unk70 = -1;
    if (menu->list1Buttons != -1) {
        closeButtonGroup(menu->list1Buttons);
        menu->list1Buttons = -1;
    }
    shiftMainPalette(0x31, 6, 0);
    window = getWindow(menu->windows[4]);
    fillWindowMap24(menu->windows[4], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[4]);
}

/* Pauses the buttons of the second tab's list. */
void pauseSecondTabList(struct DigimonMenu *menu) {
    pauseButtonGroup(menu->list1Buttons);
}

/* Resumes the buttons of the second tab's list. */
void resumeSecondTabList(struct DigimonMenu *menu) {
    resumeButtonGroup(menu->list1Buttons);
}

/* The callback of the second tab's list: scrolls it with the d-pad, the scroll
 * bar and the row buttons, follows its cursor, shows the cursor's armor and
 * its row sprites, leaves with A, and returns with B. */
void handleDigimonMenuSecondTabList(s16 button, s16 cursor, struct ButtonGroup *group) {
    /* match depends on: the row loop's own row and slot variables, and this
     * declaration order, give its registers. */
    s32 taskId;
    s32 changed;
    struct DigimonMenu *menu;
    struct EquipSlot *slot;
    struct Sprite *sprite;
    s32 row;
    struct Window *window;
    s32 i;
    struct EquipSlot *s;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    taskId  = getTaskId(group);
    getTouchX();
    getTouchY();
    if (menu->scrollBar != -1) {
        menu->list1->scroll = getScrollBarPos(menu->scrollBar);
        switch (menu->list1->cursor) {
            case 0:
                if (menu->list1->scroll > 0 && (getPadRepeat() & 0x40) != 0 &&
                    isTouchInRects((s16 *) data_ov006_0229f148, menu->list1->rows) != 1) {
                    menu->list1->scroll--;
                    playSound(changed);
                    setScrollBarPos(menu->scrollBar, menu->list1->scroll);
                    changed = TRUE;
                }
                break;
            case 5:
                if (menu->list1->scroll < menu->list1->maxScroll && (getPadRepeat() & 0x80) != 0 &&
                    isTouchInRects((s16 *) data_ov006_0229f148, menu->list1->rows) != 1) {
                    menu->list1->scroll++;
                    playSound(changed);
                    setScrollBarPos(menu->scrollBar, menu->list1->scroll);
                    changed = TRUE;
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
                changed = TRUE;
            }
        } else if (getPadRepeat() & 0x10) {
            if (menu->list1->scroll < menu->list1->maxScroll) {
                menu->list1->scroll += 5;
                if (menu->list1->scroll >= menu->list1->maxScroll) {
                    menu->list1->scroll = menu->list1->maxScroll;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list1->scroll);
                changed = TRUE;
            }
        }
    }
    if (button != -1 && menu->list1->cursor != button) {
        menu->list1->cursor = button;
        changed             = TRUE;
    }
    if (menu->list1->prevScroll != menu->list1->scroll) {
        for (i = 0; i < 6; i++) {
            slot = menu->work->equipment[i + menu->list1->scroll];
            if (slot != NULL) {
                if (canEquip(menu->work->digimon->id, slot->id)) {
                    setTextListRowFlag(menu->unk70, (s16) i, 0);
                } else {
                    setTextListRowFlag(menu->unk70, (s16) i, 1);
                }
            }
        }
        setTextListPos(menu->unk70, menu->list1->scroll);
        redrawTextList(menu->unk70);
        changed                 = TRUE;
        menu->list1->prevScroll = menu->list1->scroll;
    }
    if (changed == 1) {
        slot = menu->work->equipment[menu->list1->cursor + menu->list1->scroll];
        if (slot != NULL) {
            setEquipmentDisplayItem(0, slot->item);
        } else {
            setEquipmentDisplayItem(0, 0xFFFF);
        }
        shiftMainPalette(0x31, 6, 0);
        shiftMainPalette((s16) (menu->list1->cursor + 0x31), 1, 8);
    }
    window = getWindow(menu->windows[4]);
    for (row = 0; row < 6; row++) {
        if (menu->work->rowSprites[row] != -1) {
            sprite    = getMainSprite(menu->work->rowSprites[row]);
            s         = menu->work->equipment[row + menu->list1->scroll];
            sprite->x = (s16) (window->x * 8 + 6);
            sprite->y = (s16) (window->y * 8 + row * 16 + 8);
            setMainSpriteAnim(menu->work->rowSprites[row], 1, -1);
            if (s != NULL && s->owner != 0 && s->owner != -1) {
                setMainSpriteAnim(menu->work->rowSprites[row], 3, -1);
            }
        }
    }
    if (menu->list1->count != 0) {
        if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
            playSound(1);
            pauseSecondTabList(menu);
            closeBackButton();
            menu->state = 0x140;
        }
    }
    if ((getPadPressed() & PAD_BUTTON_B) != 0 || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x90F;
    }
}

s16 listAccessoryIds(u16 *list, struct EquipSlot *slots);
s16 listAccessorySlots(struct EquipSlot **list, struct EquipSlot *slots);

/* Opens the third tab's list of accessories: fills its name and equipment
 * lists, puts the cursor on the equipped piece, and makes its scroll bar, text
 * list, buttons, row sprites and item display. */
void openDigimonMenuThirdTabList(struct DigimonMenu *menu) {
    struct TextListParams params;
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
    } scrollParams;
    struct ScrollList *list;
    struct Window *window;
    struct EquipSlot *slot;
    void **names;
    s32 i;

    list = menu->list2;
    listAccessoryIds((u16 *) (menu->work->unk36E + 6), ACCESSORY_STOCK);
    for (i = 0; i < 0x4A; i++) {
        ((void **) (menu->work->unk36E + 0xAA))[i] = getItemName((s16) (i + 0x163));
    }
    names = (void **) (menu->work->unk36E + 0xAA);
    listAccessorySlots(menu->work->equipment, ACCESSORY_STOCK);
    list->cursor = 0;
    list->scroll = 0;
    if ((*(struct EquipSlot **) (menu->work->unk36E + 2)) != NULL) {
        for (i = 0; i < 0x32; i++) {
            if (menu->work->equipment[i] == (*(struct EquipSlot **) (menu->work->unk36E + 2))) {
                if (i >= 6) {
                    list->cursor = 5;
                    list->scroll = i - 5;
                } else {
                    list->cursor = i;
                    list->scroll = 0;
                }
            }
        }
    }
    list->count     = countAccessories();
    list->rows      = list->count;
    list->maxScroll = 0;
    if (list->count > 6) {
        menu->work->scrollBarSprite = createMainSprite(0x3A1, 0, 0, 9, 0);
        list->rows                  = 6;
        list->maxScroll             = list->count - 6;
        scrollParams.value          = list->scroll;
        scrollParams.rows           = 6;
        scrollParams.count          = list->count;
        scrollParams.x              = 0xF0;
        scrollParams.y              = 0x28;
        scrollParams.width          = 0x10;
        scrollParams.height         = 0x60;
        scrollParams.sprite         = menu->work->scrollBarSprite;
        scrollParams.spriteX        = 0;
        scrollParams.spriteY        = -8;
        menu->scrollBar             = createScrollBar(0, &scrollParams);
    }
    if (list->cursor >= list->count) {
        list->cursor = list->count - 1;
    }
    if (list->scroll > list->maxScroll) {
        list->scroll = list->maxScroll;
    }
    params.unk0  = names;
    params.unk4  = menu->work->unk36E + 6;
    params.unk8  = 2;
    params.unk9  = 9;
    params.unkA  = 0xB9;
    params.unkC  = 2;
    params.unkE  = -1;
    params.unk10 = list->rows;
    params.unk12 = list->count;
    params.unk14 = data_ov006_0229f0a8;
    params.unk18 = 0;
    params.unk1A = 1;
    params.unk1C = list->scroll;
    params.unk20 = menu->work->unk234;
    params.unk24 = menu->windows[4];
    for (i = 0; i < 8; i++) {
        params.unk25[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        slot = menu->work->equipment[i + menu->list2->scroll];
        if (slot != NULL) {
            if (canEquip(menu->work->digimon->id, slot->id)) {
                params.unk25[i] = 0;
            } else {
                params.unk25[i] = 1;
            }
        }
    }
    menu->unk70        = createTextList(&params);
    menu->list2Buttons = createButtonGroup(0x30, list->cursor, handleDigimonMenuThirdTabList);
    window             = getWindow(menu->windows[4]);
    for (i = 0; i < 6; i++) {
        if (menu->work->rowSprites[i] == -1) {
            menu->work->rowSprites[i] =
                createMainSprite(0x3D1, (s16) (window->x * 8 + 6), (s16) (window->y * 8 + i * 16 + 8), 0xB, 0);
        }
        setMainSpriteAnim(menu->work->rowSprites[i], 2, -1);
        if (((s16 *) (menu->work->unk36E + 6))[list->scroll + i] == -1) {
            addMainSpriteFlags(menu->work->rowSprites[i], 0x10);
        }
    }
    for (i = 0; i < list->rows; i++) {
        addRectButton(data_ov006_0229f148[i * 4], data_ov006_0229f148[i * 4 + 1], data_ov006_0229f148[i * 4 + 2],
                      data_ov006_0229f148[i * 4 + 3], 0, menu->list2Buttons);
    }
    shiftMainPalette((s16) (menu->list2->cursor + 0x31), 1, 8);
    slot = menu->work->equipment[menu->list2->cursor + menu->list2->scroll];
    if (slot != NULL) {
        setEquipmentDisplayItem(0, slot->item);
    } else {
        setEquipmentDisplayItem(0, 0xFFFF);
    }
}

/* Closes the list of the third tab: its rows' sprites, the scroll bar, the
 * buttons, and clears its window. */
void closeThirdTabList(struct DigimonMenu *menu) {
    s32 i;
    struct Window *window;

    for (i = 0; i < 6; i++) {
        if (menu->work->rowSprites[i] != -1) {
            freeMainSprite(menu->work->rowSprites[i]);
            menu->work->rowSprites[i] = -1;
        }
    }
    if (menu->scrollBar != -1) {
        closeScrollBar(menu->scrollBar);
        menu->scrollBar = -1;
        freeMainSprite(menu->work->scrollBarSprite);
        menu->work->scrollBarSprite = -1;
    }
    closeTextList(menu->unk70);
    menu->unk70 = -1;
    if (menu->list2Buttons != -1) {
        closeButtonGroup(menu->list2Buttons);
        menu->list2Buttons = -1;
    }
    shiftMainPalette(0x31, 6, 0);
    window = getWindow(menu->windows[4]);
    fillWindowMap24(menu->windows[4], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[4]);
}

/* Pauses the buttons of the third tab's list. */
void pauseThirdTabList(struct DigimonMenu *menu) {
    pauseButtonGroup(menu->list2Buttons);
}

/* Resumes the buttons of the third tab's list. */
void resumeThirdTabList(struct DigimonMenu *menu) {
    resumeButtonGroup(menu->list2Buttons);
}

/* The callback of the third tab's list: scrolls it with the d-pad, the scroll
 * bar and the row buttons, follows its cursor, shows the cursor's accessory
 * and its row sprites, leaves with A, and returns with B. */
void handleDigimonMenuThirdTabList(s16 button, s16 cursor, struct ButtonGroup *group) {
    /* match depends on: the row loop's own row and slot variables, and this
     * declaration order, give its registers. */
    s32 taskId;
    s32 changed;
    struct DigimonMenu *menu;
    struct EquipSlot *slot;
    struct Sprite *sprite;
    s32 row;
    struct Window *window;
    s32 i;
    struct EquipSlot *s;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    taskId  = getTaskId(group);
    getTouchX();
    getTouchY();
    if (menu->scrollBar != -1) {
        menu->list2->scroll = getScrollBarPos(menu->scrollBar);
        switch (menu->list2->cursor) {
            case 0:
                if (menu->list2->scroll > 0 && (getPadRepeat() & 0x40) != 0 &&
                    isTouchInRects((s16 *) data_ov006_0229f148, menu->list2->rows) != 1) {
                    menu->list2->scroll--;
                    playSound(changed);
                    setScrollBarPos(menu->scrollBar, menu->list2->scroll);
                    changed = TRUE;
                }
                break;
            case 5:
                if (menu->list2->scroll < menu->list2->maxScroll && (getPadRepeat() & 0x80) != 0 &&
                    isTouchInRects((s16 *) data_ov006_0229f148, menu->list2->rows) != 1) {
                    menu->list2->scroll++;
                    playSound(changed);
                    setScrollBarPos(menu->scrollBar, menu->list2->scroll);
                    changed = TRUE;
                }
                break;
        }
        if (getPadRepeat() & 0x20) {
            if (menu->list2->scroll > 0) {
                menu->list2->scroll -= 5;
                if (menu->list2->scroll <= 0) {
                    menu->list2->scroll = 0;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list2->scroll);
                changed = TRUE;
            }
        } else if (getPadRepeat() & 0x10) {
            if (menu->list2->scroll < menu->list2->maxScroll) {
                menu->list2->scroll += 5;
                if (menu->list2->scroll >= menu->list2->maxScroll) {
                    menu->list2->scroll = menu->list2->maxScroll;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list2->scroll);
                changed = TRUE;
            }
        }
    }
    if (button != -1 && menu->list2->cursor != button) {
        menu->list2->cursor = button;
        changed             = TRUE;
    }
    if (menu->list2->prevScroll != menu->list2->scroll) {
        for (i = 0; i < 6; i++) {
            slot = menu->work->equipment[i + menu->list2->scroll];
            if (slot != NULL) {
                if (canEquip(menu->work->digimon->id, slot->id)) {
                    setTextListRowFlag(menu->unk70, (s16) i, 0);
                } else {
                    setTextListRowFlag(menu->unk70, (s16) i, 1);
                }
            }
        }
        setTextListPos(menu->unk70, menu->list2->scroll);
        redrawTextList(menu->unk70);
        changed                 = TRUE;
        menu->list2->prevScroll = menu->list2->scroll;
    }
    if (changed == 1) {
        slot = menu->work->equipment[menu->list2->cursor + menu->list2->scroll];
        if (slot != NULL) {
            setEquipmentDisplayItem(0, slot->item);
        } else {
            setEquipmentDisplayItem(0, 0xFFFF);
        }
        shiftMainPalette(0x31, 6, 0);
        shiftMainPalette((s16) (menu->list2->cursor + 0x31), 1, 8);
    }
    window = getWindow(menu->windows[4]);
    for (row = 0; row < 6; row++) {
        if (menu->work->rowSprites[row] != -1) {
            sprite    = getMainSprite(menu->work->rowSprites[row]);
            s         = menu->work->equipment[row + menu->list2->scroll];
            sprite->x = (s16) (window->x * 8 + 6);
            sprite->y = (s16) (window->y * 8 + row * 16 + 8);
            setMainSpriteAnim(menu->work->rowSprites[row], 2, -1);
            if (s != NULL && s->owner != 0 && s->owner != -1) {
                setMainSpriteAnim(menu->work->rowSprites[row], 3, -1);
            }
        }
    }
    if (menu->list2->count != 0) {
        if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
            playSound(1);
            pauseThirdTabList(menu);
            closeBackButton();
            menu->state = 0x140;
            return;
        }
    }
    if ((getPadPressed() & PAD_BUTTON_B) != 0 || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0xCF7;
    }
}

/* Shows the menu of three by the row of the cursor in the list of the tab
 * picked, with the cursor on its first choice, and makes their touch buttons. */
void openDigimonMenuRowPopup(struct DigimonMenu *menu) {
    struct ScrollList *list;
    struct Sprite *sprite;
    s32 i;

    switch (menu->tab->cursor) {
        case 0:
            list = menu->list0;
            break;
        case 1:
            list = menu->list1;
            break;
        case 2:
            list = menu->list2;
            break;
    }
    if (list->cursor == 5) {
        menu->work->popupSprite = createMainSprite(0x3D7, data_ov006_0229f148[list->cursor * 4],
                                                   (s16) (data_ov006_0229f148[list->cursor * 4 + 1] + 0x10), 7, 0);
        sprite                  = getMainSprite(menu->work->popupSprite);
        setMainSpriteAnim(menu->work->popupSprite, 3, -1);
    } else {
        menu->work->popupSprite =
            createMainSprite(0x3D7, data_ov006_0229f148[list->cursor * 4], data_ov006_0229f148[list->cursor * 4 + 1], 7, 0);
        sprite = getMainSprite(menu->work->popupSprite);
    }
    menu->popup->prevCursor = 0;
    menu->popup->cursor     = menu->popup->prevCursor;
    menu->popupButtons      = createButtonGroup(0x30, menu->popup->cursor, handleDigimonMenuRowPopupButtons);
    if (list->cursor == 5) {
        for (i = 0; i < 3; i++) {
            addRectButton(sprite->x, (s16) (sprite->y + i * 16 - 0x38), 0x50, 0x10, 0, menu->popupButtons);
        }
    } else {
        for (i = 0; i < 3; i++) {
            addRectButton(sprite->x, (s16) (sprite->y + i * 16 + 0x18), 0x50, 0x10, 0, menu->popupButtons);
        }
    }
}

/* Closes the menu of three by a row. */
void closeDigimonMenuRowPopup(struct DigimonMenu *menu) {
    freeMainSprite(menu->work->popupSprite);
    if (menu->popupButtons != -1) {
        closeButtonGroup(menu->popupButtons);
        menu->popupButtons = -1;
    }
}

/* The callback of the menu of three by a row: a touch moves the cursor and
 * changes the sprite's animation; A or a tap acts on the row and B or the back
 * button returns. */
void handleDigimonMenuRowPopupButtons(s16 button, s16 cursor, struct ButtonGroup *group) {
    /* match depends on: this declaration order gives the menu pointer r4, the
     * list r5, taskId r6 and the changed flag r7. */
    s32 changed;
    s32 taskId;
    struct ScrollList *list;
    struct EquipSlot *slot;
    struct DigimonMenu *menu;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    switch (menu->tab->cursor) {
        case 0:
            list = menu->list0;
            break;
        case 1:
            list = menu->list1;
            break;
        case 2:
            list = menu->list2;
            break;
    }
    taskId = getTaskId(group);
    getTouchX();
    getTouchY();
    if (button != -1 && menu->popup->cursor != button) {
        menu->popup->cursor = button;
        changed             = TRUE;
    }
    if (changed == TRUE) {
        if (list->cursor == 5) {
            setMainSpriteAnim(menu->work->popupSprite, (s16) (menu->popup->cursor + 3), -1);
        } else {
            setMainSpriteAnim(menu->work->popupSprite, menu->popup->cursor, -1);
        }
    }
    if ((getPadPressed() & PAD_BUTTON_A) || takeButtonGroupTap(taskId) != 0) {
        switch (menu->popup->cursor) {
            case 0:
                switch (menu->equipSlots->cursor) {
                    case 0:
                        if (menu->tab->cursor != menu->work->unk36C) {
                            return;
                        }
                        slot = menu->work->equipment[menu->list0->cursor + menu->list0->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (equipStockItem(menu->work->digimon->id, slot->id) == 0) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x528;
                        return;
                    case 1:
                        if (menu->tab->cursor != menu->work->unk36C) {
                            return;
                        }
                        slot = menu->work->equipment[menu->list1->cursor + menu->list1->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (equipStockItem(menu->work->digimon->id, slot->id) == 0) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x528;
                        return;
                    case 2:
                        if (menu->tab->cursor != menu->work->unk36C) {
                            return;
                        }
                        slot = menu->work->equipment[menu->list2->cursor + menu->list2->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (equipStockItem(menu->work->digimon->id, slot->id) == 0) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x528;
                        return;
                }
                return;
            case 1:
                switch (menu->equipSlots->cursor) {
                    case 0:
                        slot = menu->work->equipment[menu->list0->cursor + menu->list0->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (slot->owner != 0 && slot->owner != -1) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x910;
                        return;
                    case 1:
                        slot = menu->work->equipment[menu->list1->cursor + menu->list1->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (slot->owner != 0 && slot->owner != -1) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x910;
                        return;
                    case 2:
                        slot = menu->work->equipment[menu->list2->cursor + menu->list2->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (slot->owner != 0 && slot->owner != -1) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x910;
                        return;
                }
                return;
            case 2:
                playSound(3);
                closeBackButton();
                menu->state = 0xCF8;
                return;
        }
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_B) || isTapInRect(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x2468;
    }
}

/* Shows the two choices of unk50 with the cursor on the first, and makes
 * their touch buttons. */
void openDigimonMenuTwoChoices(struct DigimonMenu *menu) {
    s32 i;

    menu->work->unk360 = createMainSprite(0x3DE, 0, 0, 0xA, 0);
    setMainSpriteUnk1D(menu->work->unk360, 0x3F);
    menu->unk50->cursor = 0;
    menu->unk6C         = createButtonGroup(0x30, menu->unk50->cursor, handleDigimonMenuTwoChoiceButtons);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229f400[i * 4], data_ov006_0229f400[i * 4 + 1], data_ov006_0229f400[i * 4 + 2],
                      data_ov006_0229f400[i * 4 + 3], 0, menu->unk6C);
    }
}

/* Closes the two choices of unk50. */
void closeDigimonMenuTwoChoices(struct DigimonMenu *menu) {
    freeMainSprite(menu->work->unk360);
    if (menu->unk6C != -1) {
        closeButtonGroup(menu->unk6C);
        menu->unk6C = -1;
    }
}

/* The two choices' callback: a touch moves the cursor, and A or a tap goes on
 * to the next state for the first and the one after for the second. */
void handleDigimonMenuTwoChoiceButtons(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 id;
    struct DigimonMenu *menu;
    s32 changed;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    id      = getTaskId(group);
    if (button != -1 && menu->unk50->cursor != button) {
        menu->unk50->cursor = button;
        changed             = TRUE;
    }
    if (changed == TRUE) {
        setMainSpriteAnim(menu->work->unk360, menu->unk50->cursor, -1);
    }
    if ((getPadPressed() & PAD_BUTTON_A) || takeButtonGroupTap(id) != 0) {
        playSound(1);
        switch (menu->unk50->cursor) {
            case 0:
                closeDigimonMenuTwoChoices(menu);
                menu->state += 1;
                break;
            case 1:
                closeDigimonMenuTwoChoices(menu);
                menu->state += 2;
                break;
        }
    }
}

/* Queues the copy of background 3's characters to their VRAM, past 0x3000,
 * and loads its palette. */
void queueDigimonMenuIconGraphics(void) {
    struct DigimonMenu *menu = findTask(DIGIMON_MENU_TASK_ID);
    struct VramCopy copy     = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;

    chars     = menu->work->bg[3].chars;
    copy.src  = chars->data;
    copy.dest = (void *) (G2_GetBG3CharPtr() + 0x3000);
    copy.size = chars->size;
    if (copy.size >= 0x1000) {
        copy.size = 0x1000;
    }
    queueVramTransfer(&copy);
    palette = menu->work->bg[3].palette;
    loadMainPalette(0x60, (u16) (getPaletteSize((s32) menu->work->bg[3].paletteFile, palette) >> 1), (s32) palette->pRawData);
}

/* Draws, on background 3, the icons of 6 by 8 tiles whose flag is set and
 * clears the others: five of them in mode 0, else only flag1 to flag3 at the
 * three places after those five. The same as drawItemMenuIconFlags, for the
 * Digimon menu. */
void drawDigimonMenuIconFlags(u8 flag0, u8 flag1, u8 flag2, u8 flag3, u8 flag4, u8 mode) {
    struct DigimonMenu *menu = findTask(DIGIMON_MENU_TASK_ID);
    u8 flags[5]              = {flag0, flag1, flag2, flag3, flag4};
    struct ScreenCopy copy   = {0};
    struct ScreenData *screen;
    s32 i;

    screen         = menu->work->bg[3].screen;
    copy.bg        = 3;
    copy.unk2      = 0x180;
    copy.unk4      = 6;
    copy.srcWidth  = 32;
    copy.srcHeight = 32;
    if (mode == 0) {
        for (i = 0; i < 5; i++) {
            copy.srcX   = 0;
            copy.x      = data_ov006_0229f0d8[i * 2];
            copy.srcY   = 0;
            copy.width  = 6;
            copy.height = 8;
            copy.y      = data_ov006_0229f0d8[i * 2 + 1];
            if (flags[i] != 0) {
                copy.src = screen->data;
            } else {
                copy.src = NULL;
            }
            copyMainBgScreenAndFlush((u8 *) &copy);
        }
        return;
    }
    for (i = 1; i < 4; i++) {
        copy.srcX   = 0;
        copy.x      = data_ov006_0229f0d8[(i - 1) * 2 + 10];
        copy.srcY   = 0;
        copy.width  = 6;
        copy.height = 8;
        copy.y      = data_ov006_0229f0d8[(i - 1) * 2 + 11];
        if (flags[i] != 0) {
            copy.src = screen->data;
        } else {
            copy.src = NULL;
        }
        copyMainBgScreenAndFlush((u8 *) &copy);
    }
}

/* Draws or hides the cursor Digimon's battle character on the sub screen,
 * and places it afresh when the Digimon menu is redrawn. */
void updateDigimonMenuBattleCharacter(struct DigimonMenu *menu) {
    struct SpriteOffset *offset;
    s32 chr;

    if (menu->hidden != 0) {
        setSubBattleChrFlags(0, 0x10);
        return;
    }
    if (menu->redraw == 1) {
        menu->redraw = 0;
        if (menu->work->digimon != NULL) {
            chr    = getSpeciesFormNumber(menu->work->digimon->species);
            offset = getSpriteOffset(chr);
            placeSubBattleChr(chr, offset->x + 0xB8, offset->y + offset->y / 2 + 0xA8, 0, 0, 0, 0, 0);
            clearSubBattleChrFlags(0, 0x10);
            setSubBattleChrPriority(0, 3);
        }
    }
    if (menu->work->digimon != NULL) {
        clearSubBattleChrFlags(0, 0x10);
    } else {
        setSubBattleChrFlags(0, 0x10);
    }
}

/* Makes the Digimon menu redraw what updateDigimonMenuBattleCharacter draws, if it is
 * open. */
void redrawDigimonMenuBattleCharacter(void) {
    struct DigimonMenu *menu;

    if (DIGIMON_MENU == NULL) {
        return;
    }
    menu         = findTask(DIGIMON_MENU_TASK_ID);
    menu->redraw = TRUE;
}

/* Hides what updateDigimonMenuBattleCharacter draws, if the Digimon menu is open. */
void hideDigimonMenuBattleCharacter(void) {
    struct DigimonMenu *menu;

    if (DIGIMON_MENU == NULL) {
        return;
    }
    menu         = findTask(DIGIMON_MENU_TASK_ID);
    menu->hidden = TRUE;
}

/* Shows again what updateDigimonMenuBattleCharacter draws, if the Digimon menu is open. */
void showDigimonMenuBattleCharacter(void) {
    struct DigimonMenu *menu;

    if (DIGIMON_MENU == NULL) {
        return;
    }
    menu         = findTask(DIGIMON_MENU_TASK_ID);
    menu->hidden = FALSE;
}

const s16 data_ov006_0229f0c0[12] = {
    0x88, 0x28, 0x78, 0x10, 0x88, 0x38, 0x78, 0x10, 0x88, 0x48, 0x78, 0x10,
};
const s16 data_ov006_0229f090[12] = {
    0x88, 8, 0x20, 0x10, 0xa8, 8, 0x20, 0x10, 0xc8, 8, 0x20, 0x10,
};
const s16 data_ov006_0229f0a8[12] = {
    3, 1, 3, 3, 3, 5, 3, 7, 3, 9, 3, 0xb,
};
s16 data_ov006_0229f400[4 * 4] = {
    0x80, 0x50, 0x40, 0x20, 0x40, 0x50, 0x40, 0x20, 0, 0, 0, 0, 0, 0, 0, 0,
};
const s16 data_ov006_0229f120[20] = {
    0x90, 0x28, 0x78, 0x10, 0x90, 0x38, 0x78, 0x10, 0x90, 0x48, 0x78, 0x10, 0x90, 0x58, 0x78, 0x10, 0x90, 0x78, 0x78, 0x10,
};
const s16 data_ov006_0229f0f8[20] = {
    0xb0, 8, 0x28, 0x28, 0xd0, 0x1e, 0x28, 0x28, 0xc4, 0x40, 0x28, 0x28, 0x9c, 0x40, 0x28, 0x28, 0x90, 0x1e, 0x28, 0x28,
};
const s16 data_ov006_0229f148[24] = {
    0x88, 0x20, 0x60, 0x10, 0x88, 0x30, 0x60, 0x10, 0x88, 0x40, 0x60, 0x10,
    0x88, 0x50, 0x60, 0x10, 0x88, 0x60, 0x60, 0x10, 0x88, 0x70, 0x60, 0x10,
};
const s16 data_ov006_0229f178[24] = {
    0x10, 0x20, 0xe0, 0x10, 0x10, 0x30, 0xe0, 0x10, 0x10, 0x40, 0xe0, 0x10,
    0x10, 0x50, 0xe0, 0x10, 0x10, 0x60, 0xe0, 0x10, 0x10, 0x70, 0xe0, 0x10,
};
const s16 data_ov006_0229f1a8[32] = {
    8,    0x40, 0x30, 0x30, 0x38, 0x40, 0x30, 0x30, 0x68, 0x40, 0x30, 0x30, 0x98, 0x40, 0x30, 0x30,
    0xc8, 0x40, 0x30, 0x30, 0x68, 0x70, 0x30, 0x30, 0x98, 0x70, 0x30, 0x30, 0xc8, 0x70, 0x30, 0x30,
};
const s16 data_ov006_0229f0d8[16] = {
    1, 6, 7, 6, 0xd, 6, 0x13, 6, 0x19, 6, 0xd, 0xc, 0x13, 0xc, 0x19, 0xc,
};
struct DigimonMenu *DIGIMON_MENU;
s32 DIGIMON_MENU_TASK_ID;
