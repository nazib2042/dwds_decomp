#include "menus/digimon/digimon_menu.h"
#include "battle/battle_mode/battle_bg.h"
#include "battle/characters/chr.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/progress.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/window/window.h"
#include "items/inventory.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digimon_menu_open.h"
#include "menus/digimon/digimon_menu_pages.h"
#include "menus/digimon/digimon_menu_status.h"
#include "menus/digimon/digimon_menu_tabs.h"
#include "menus/digimon/digivolve_screen_open.h"
#include "menus/digimon/equip_rows.h"
#include "menus/digimon/item_menu_open.h"
#include "menus/digimon/digimon_menu_popups.h"
#include "menus/digimon/digimon_menu_icons.h"
#include "menus/digimon/tab_list1.h"
#include "menus/digimon/tab_list2.h"
#include "menus/digimon/tab_list3.h"
#include "menus/digimon/technique_rows.h"
#include "menus/experience/experience_screen.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/unit_panel_slots.h"
#include "menus/widgets/window_anim.h"

void func_ov006_0228b218(struct DigimonMenu *menu);
void func_ov006_02282e04(struct DigimonMenu *menu);
void func_ov006_02283854(struct DigimonMenu *menu);
void func_ov006_022842a8(struct DigimonMenu *menu);

/* Runs the Digimon menu's task: its state machine, then updates what
 * func_ov006_02281cd8 draws. */
void tickDigimonMenu(void) {
    struct DigimonMenu *menu;

    menu = (struct DigimonMenu *) getCurrentTask();
    getHeapUsedSize();
    getHeapBlockCount();
    switch (menu->state) {
        case 0x0:
            menu->windows[2] = createMenuWindow(0, 1, -0x10, 8);
            func_ov006_02287dc4(menu);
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
            func_0204cd98(0x100, 0, 0xB);
            func_0205b76c(0x14, &menu->work->helpText, 2, 0, 2, 1);
            menu->state++;
            menu->timer = 0;
            break;
        case 0x4:
            func_ov002_0224b818();
            func_ov002_0224b830();
            if (menu->timer++ < 8) {
                break;
            }
            func_0204c8e8(0, 0);
            func_ov006_02287458(menu);
            menu->state = 0xA;
            menu->timer = 0;
            break;
        case 0xA:
            func_ov002_0224b818();
            func_ov002_0224b830();
            break;
        case 0x3F2: {
            struct WindowCloseParams params;

            freeUnitPanels();
            func_ov006_02287d5c();
            closeBackButton();
            func_ov006_022873d0(menu);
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
            func_ov006_022873d0(menu);
            func_ov006_02287d5c();
            removeAllMainBattleChrs();
            removeAllSubBattleChrs();
            menu->state = 0x384;
            break;
        case 0x64:
            func_ov006_02286704(menu);
            menu->windows[1] = createMenuWindow(2, 1, -0x10, 8);
            menu->windows[4] = createMenuWindow(0, 0, -0x1F, 4);
            menu->windows[6] = createMenuWindow(0xB, 0, 0x20, 0xE);
            createMainSpriteAt(0x21E, 0xA4, 0xB0, 0xE, 0, menu->work->unk32C);
            func_ov006_02287e74(menu);
            func_ov006_02287cc4(menu);
            func_ov006_02281c98();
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
            func_0205b76c(0x15, &menu->work->helpText, 2, 0, 2, 1);
            menu->state = 0x6E;
            menu->timer = 0;
            break;
        case 0x6E:
            break;
        case 0x456: {
            struct WindowCloseParams params;

            closeBackButton();
            func_ov006_02287e54();
            func_ov006_02287ca4();
            params.window = menu->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[6];
            params.flags  = 2;
            startWindowClose(&params);
            func_ov006_022866dc(menu);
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
            d = func_ov006_0228666c(menu);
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

            func_ov006_02287e54();
            func_ov006_02287ca4();
            params.window = menu->windows[1];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[4];
            params.flags  = 2;
            startWindowClose(&params);
            params.window = menu->windows[6];
            params.flags  = 2;
            startWindowClose(&params);
            func_ov006_022866dc(menu);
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
            d = func_ov006_0228666c(menu);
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
            func_0205b76c(0xC, &menu->work->helpText, 2, 0, 2, 1);
            func_ov006_02287af4(menu);
            createMainSpriteAt(0x224, 0xA4, 0xB0, 0xE, 0, menu->work->unk32C);
            func_ov006_02281c58();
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
            func_ov006_02287ab4();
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
            func_ov006_02281c18();
            menu->state = 0x64;
            freeTextBank();
            break;
        case 0xD2:
            menu->windows[1] = createMenuWindow(0, 1, -0x11, 7);
            menu->windows[3] = createMenuWindow(3, 0, -0x11, 2);
            menu->windows[4] = createMenuWindow(8, 0, 0x20, 4);
            menu->windows[5] = createMenuWindow(0xE, 0, 0x20, 0xF);
            func_0205b76c(0xD, &menu->work->helpText, 2, 0, 2, 1);
            func_ov006_022877cc(menu);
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
            func_ov006_0228778c();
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
            func_ov006_0228b218(menu);
            menu->state++;
            return;
        case 0xDE:
            func_0209f980((s32) menu->work->digimon);
            menu->state++;
            return;
        case 0xDF:
            if (func_0209ed64() == 0) {
                menu->state++;
            }
            return;
        case 0xE0:
            restoreDigimonMenu();
            menu->state++;
            return;
        case 0xE1:
            func_ov006_02281c98();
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
            func_ov006_0228b218(menu);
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
            func_ov006_02281c98();
            menu->state = 0x64;
            freeTextBank();
            break;
        case 0xF0:
            menu->windows[1] = createMenuWindow(0, 1, -0x11, 7);
            menu->windows[3] = createMenuWindow(3, 0, -0x11, 2);
            menu->windows[4] = createMenuWindow(9, 0, 0x20, 4);
            func_0205b76c(0xE, &menu->work->helpText, 2, 0, 2, 1);
            func_ov006_022875b4(menu);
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
            func_ov006_02287574();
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
            func_ov006_022842a8(menu);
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
            func_ov006_02283854(menu);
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
            func_ov006_02282e04(menu);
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
            func_ov006_02287728(menu);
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
            func_ov006_02282654(menu);
            menu->state++;
            break;
        case 0x141:
            break;
        case 0x528:
            func_ov006_02282620(menu);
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
            func_ov006_02282620(menu);
            func_ov006_02282140(menu);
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
            func_ov006_02282620(menu);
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
            func_ov006_0228b218(menu);
            menu->state++;
            return;
        case 0x385:
            endTask(menu);
            return;
    }
    func_ov006_02281cd8(menu);
}

/* Loads the graphics of the Digimon menu's four backgrounds: entries 0xF, 0xF,
 * 4 and 0x63 of data_0213537c (/dat/bg/m_bg02 twice, md_flame00, and b_hani01
 * with b_dwaku's palette), as loadItemMenuBgs does for the item menu. */
void loadDigimonMenuBgs(struct DigimonMenu *menu) {
    const char **files;

    files                         = func_0204871c(0xF);
    menu->work->bg[0].paletteFile = loadPaletteFile(&menu->work->bg[0].palette, files[0]);
    menu->work->bg[0].charFile    = loadCharFile(&menu->work->bg[0].chars, files[1]);
    menu->work->bg[0].screenFile  = loadScreenFile(&menu->work->bg[0].screen, files[2]);
    files                         = func_0204871c(0xF);
    menu->work->bg[1].paletteFile = loadPaletteFile(&menu->work->bg[1].palette, files[0]);
    menu->work->bg[1].charFile    = loadCharFile(&menu->work->bg[1].chars, files[1]);
    menu->work->bg[1].screenFile  = loadScreenFile(&menu->work->bg[1].screen, files[2]);
    files                         = func_0204871c(4);
    menu->work->bg[2].paletteFile = loadPaletteFile(&menu->work->bg[2].palette, files[0]);
    menu->work->bg[2].charFile    = loadCharFile(&menu->work->bg[2].chars, files[1]);
    menu->work->bg[2].screenFile  = loadScreenFile(&menu->work->bg[2].screen, files[2]);
    files                         = func_0204871c(0x63);
    menu->work->bg[3].paletteFile = loadPaletteFile(&menu->work->bg[3].palette, files[0]);
    menu->work->bg[3].charFile    = loadCharFile(&menu->work->bg[3].chars, files[1]);
    menu->work->bg[3].screenFile  = loadScreenFile(&menu->work->bg[3].screen, files[2]);
}
