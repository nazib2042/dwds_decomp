#include "menus/digimon/item_menu.h"
#include "battle/battle_mode/battle_bg.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/window/window.h"
#include "items/inventory_queries.h"
#include "menus/digimon/data.h"
#include "menus/digimon/item_first_list.h"
#include "menus/digimon/item_menu_choices.h"
#include "menus/digimon/item_menu_open.h"
#include "menus/digimon/item_menu_popups.h"
#include "menus/digimon/item_second_list.h"
#include "menus/widgets/icon_display.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/unit_panel_slots.h"
#include "menus/widgets/window_anim.h"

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
            func_0205b76c(0x10, &menu->graphics->text, 2, 0, 2, 1);
            createBackButton((s16 *) &menu->state, 0x2332, 0x10, 0xa8, 0x30, 0x10, 2);
            func_ov006_0227f904(menu);
            menu->state = 0xa;
            return;
        case 0x3f2:
            func_ov006_0227f8dc(menu);
            closeBackButton();
            menu->state++;
            return;
        case 0x3f3:
            func_ov006_0227f604(menu);
            func_ov006_0227f4d8(menu);
            menu->state++;
            return;
        case 0x3f4:
            func_ov006_0227fb2c(menu);
            func_ov006_0227fc08(menu);
            menu->state++;
            return;
        case 0x3f5:
            func_0205b76c(0x11, &menu->graphics->text, 2, 0, 2, 1);
            createBackButton((s16 *) &menu->state, 0x233c, 0x10, 0xa8, 0x30, 0x10, 2);
            func_ov006_0227f4a8(menu);
            menu->state = 0x14;
            return;
        case 0x7da:
            func_ov006_0227f8dc(menu);
            closeBackButton();
            menu->state++;
            return;
        case 0x7db:
            func_ov006_0227d420(menu);
            func_ov006_0227d314(menu);
            menu->state++;
            return;
        case 0x7dc:
            func_ov006_0227f9d8(menu);
            func_ov006_0227fa90(menu);
            menu->state++;
            return;
        case 0x7dd:
            func_0205b76c(0x11, &menu->graphics->text, 2, 0, 2, 1);
            createBackButton((s16 *) &menu->state, 0x2346, 0x10, 0xa8, 0x30, 0x10, 2);
            func_ov006_0227d2e4(menu);
            menu->state = 0x1e;
            return;
        case 0x3fc:
            func_ov006_0227f4d8(menu);
            closeBackButton();
            menu->state++;
            return;
        case 0x3fd:
            createBackButton((s16 *) &menu->state, 0x235a, 0x10, 0xa8, 0x30, 0x10, 2);
            func_ov006_0227ec68(menu);
            func_0205b76c(0x12, &menu->graphics->text, 2, 0, 2, 1);
            menu->state = 0x32;
            return;
        case 0x233c:
            playSound(3);
            func_ov006_0227fbe8();
            func_ov006_0227fb0c();
            func_ov006_0227f508(menu);
            menu->state++;
            return;
        case 0x2346:
            playSound(3);
            func_ov006_0227fa70();
            func_ov006_0227f9b8();
            func_ov006_0227d344(menu);
            menu->state++;
            return;
        case 0x2347:
            menu->state = 3;
            return;
        case 0x41a: {
            struct WindowCloseParams params;

            func_ov006_0227ec34(menu);
            func_ov006_0227f508(menu);
            closeBackButton();
            func_ov006_0227fb0c();
            func_ov006_0227fbe8();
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
            func_ov006_0227ec34(menu);
            menu->state++;
            return;
        case 0x803:
            func_ov006_0227e9dc(menu);
            createBackButton((s16 *) &menu->state, 0xfd2, 0x10, 0xa8, 0x30, 0x10, 2);
            menu->state = 0xbea;
            return;
        case 0xfd2:
            closeBackButton();
            func_ov006_0227e9a8(menu);
            menu->state++;
            return;
        case 0xfd3:
            createBackButton((s16 *) &menu->state, 0x233c, 0x10, 0xa8, 0x30, 0x10, 2);
            func_ov006_0227f4a8(menu);
            menu->state = 0x14;
            return;
        case 0x13ba:
            func_ov006_0227fbe8();
            func_ov006_0227fb0c();
            func_ov006_0227f508(menu);
            closeBackButton();
            func_ov006_0227e9a8(menu);
            menu->state++;
            return;
        case 0x13bb:
            func_ov006_0227f604(menu);
            func_ov006_0227f4d8(menu);
            menu->state++;
            return;
        case 0x13bc:
            func_ov006_0227fb2c(menu);
            func_ov006_0227fc08(menu);
            menu->state++;
            return;
        case 0x13bd:
            menu->state++;
            return;
        case 0x13be:
            func_0205b76c(0x11, &menu->graphics->text, 2, 0, 2, 1);
            createBackButton((s16 *) &menu->state, 0x233c, 0x10, 0xa8, 0x30, 0x10, 2);
            func_ov006_0227f4a8(menu);
            menu->state = 0x14;
            return;
        case 0x235a:
            playSound(3);
            func_ov006_0227ec34(menu);
            closeBackButton();
            menu->state++;
            return;
        case 0x235b:
            func_0205b76c(0x11, &menu->graphics->text, 2, 0, 2, 1);
            createBackButton((s16 *) &menu->state, 0x233c, 0x10, 0xa8, 0x30, 0x10, 2);
            func_ov006_0227f4a8(menu);
            menu->state = 0x14;
            return;
        case 0x64: {
            struct ItemSlot *slot;
            u16 *text;

            menu->windows[3] = createMenuWindow(0xd, 1, -0x1f, 0xa);
            menu->windows[4] = createMenuWindow(0xc, 0, 2, -5);
            text             = func_0209d5f4((s16) menu->itemId);
            slot             = getItemSlot((u16) menu->itemId);
            func_0204dd84(menu->windows[4], 2, 1, 0, 0, 0x3d2, 0xc, text, slot->count);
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
            func_0204cd98(0x100, 0, 0xb);
            menu->state++;
            menu->timer = 0;
            return;
        }
        case 0x67:
            func_ov002_0224b818();
            func_ov002_0224b830();
            if (menu->timer++ < 8) {
                return;
            }
            func_0204c8e8(0, 0);
            createBackButton((s16 *) &menu->state, 0x2396, 0x10, 0xa8, 0x30, 0x10, 2);
            func_ov006_0227e5c4(menu);
            func_0205b76c(0x13, &menu->graphics->text, 2, 0, 2, 1);
            menu->state = 0x6e;
            menu->timer = 0;
            return;
        case 0x6e:
            func_ov002_0224b818();
            func_ov002_0224b830();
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
            func_ov006_0227e520(menu);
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
            func_ov006_0227f604(menu);
            func_ov006_0227f4d8(menu);
            menu->state++;
            return;
        case 0x79:
            func_ov006_0227fb2c(menu);
            func_ov006_0227fc08(menu);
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
            func_0205b76c(0x11, &menu->graphics->text, 2, 0, 2, 1);
            func_ov006_0227f4a8(menu);
            createBackButton((s16 *) &menu->state, 0x233c, 0x10, 0xa8, 0x30, 0x10, 2);
            menu->state = 0x14;
            return;
        case 0x2332:
            playSound(3);
            func_ov006_0227f8dc(menu);
            menu->state = 0x384;
            return;
        case 0x384:
            func_ov006_02281b38(menu);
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

    files                             = func_0204871c(0xF);
    menu->graphics->bg[0].paletteFile = loadPaletteFile(&menu->graphics->bg[0].palette, files[0]);
    menu->graphics->bg[0].charFile    = loadCharFile(&menu->graphics->bg[0].chars, files[1]);
    menu->graphics->bg[0].screenFile  = loadScreenFile(&menu->graphics->bg[0].screen, files[2]);

    files                             = func_0204871c(0xF);
    menu->graphics->bg[1].paletteFile = loadPaletteFile(&menu->graphics->bg[1].palette, files[0]);
    menu->graphics->bg[1].charFile    = loadCharFile(&menu->graphics->bg[1].chars, files[1]);
    menu->graphics->bg[1].screenFile  = loadScreenFile(&menu->graphics->bg[1].screen, files[2]);

    files                             = func_0204871c(4);
    menu->graphics->bg[2].paletteFile = loadPaletteFile(&menu->graphics->bg[2].palette, files[0]);
    menu->graphics->bg[2].charFile    = loadCharFile(&menu->graphics->bg[2].chars, files[1]);
    menu->graphics->bg[2].screenFile  = loadScreenFile(&menu->graphics->bg[2].screen, files[2]);

    files                             = func_0204871c(0x63);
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
