#define LINK_EXCHANGE_SCREEN_SOURCE
#include "link/exchange_screen.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/window_text.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/window.h"
#include "farm/panel_digimon.h"
#include "farm/panel_pages.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_files.h"
#include "link/exchange_panels.h"
#include "menus/experience/experience_screen.h"
#include "menus/save/save_menu.h"
#include "title/title_menu.h"

/* Steps the exchange's end screen: loads its fonts and window, draws the two
 * Digimon panels' stats and sprites, and tears it down. */
void func_02064714(struct Exchange *exchange, s32 unk) {
    s32 i;

    switch (exchange->subState) {
        case 0:
            func_020a9844(4);
            exchange->subState++;
            exchange->wait = 0;
            break;
        case 1:
            func_02068050(exchange);
            pauseExchangePanelButtons(exchange);
            func_020a9ae0(4, 9, 0xE);
            exchange->subState = 10;
            exchange->wait     = 0;
            break;
        case 10:
            if (exchange->wait++ < 4) {
                return;
            }
            openDigimonPanel(exchange->unk34, 10, 0);
            exchange->subState++;
            exchange->wait = 0;
            break;
        case 11:
            if (exchange->wait++ < 4) {
                return;
            }
            openSecondDigimonPanel(exchange->unk38, 10, 0);
            for (i = 0; i < 8; i++) {
                ((s32 *) exchange->work->unk11C)[i] =
                    createSubSprite(0x3D0, data_0213572c[i * 2], data_0213572c[i * 2 + 1], 0xC, 0);
                if (i == 0) {
                    if (((struct Digimon *) exchange->unk38)->attack > ((struct Digimon *) exchange->unk34)->attack) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 0, -1);
                    } else if (((struct Digimon *) exchange->unk38)->attack < ((struct Digimon *) exchange->unk34)->attack) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 1, -1);
                    } else {
                        addSubSpriteFlags(((s32 *) exchange->work->unk11C)[i], 0x10);
                    }
                } else if (i == 1) {
                    if (((struct Digimon *) exchange->unk38)->defense > ((struct Digimon *) exchange->unk34)->defense) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 0, -1);
                    } else if (((struct Digimon *) exchange->unk38)->defense < ((struct Digimon *) exchange->unk34)->defense) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 1, -1);
                    } else {
                        addSubSpriteFlags(((s32 *) exchange->work->unk11C)[i], 0x10);
                    }
                } else if (i == 2) {
                    if (((struct Digimon *) exchange->unk38)->spirit > ((struct Digimon *) exchange->unk34)->spirit) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 0, -1);
                    } else if (((struct Digimon *) exchange->unk38)->spirit < ((struct Digimon *) exchange->unk34)->spirit) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 1, -1);
                    } else {
                        addSubSpriteFlags(((s32 *) exchange->work->unk11C)[i], 0x10);
                    }
                } else if (i == 3) {
                    if (((struct Digimon *) exchange->unk38)->speed > ((struct Digimon *) exchange->unk34)->speed) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 0, -1);
                    } else if (((struct Digimon *) exchange->unk38)->speed < ((struct Digimon *) exchange->unk34)->speed) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 1, -1);
                    } else {
                        addSubSpriteFlags(((s32 *) exchange->work->unk11C)[i], 0x10);
                    }
                } else if (i == 4) {
                    if (((struct Digimon *) exchange->unk38)->maxLevel > ((struct Digimon *) exchange->unk34)->maxLevel) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 0, -1);
                    } else if (((struct Digimon *) exchange->unk38)->maxLevel <
                               ((struct Digimon *) exchange->unk34)->maxLevel) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 1, -1);
                    } else {
                        addSubSpriteFlags(((s32 *) exchange->work->unk11C)[i], 0x10);
                    }
                } else if (i == 5) {
                    if (((struct Digimon *) exchange->unk38)->maxHp > ((struct Digimon *) exchange->unk34)->maxHp) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 0, -1);
                    } else if (((struct Digimon *) exchange->unk38)->maxHp < ((struct Digimon *) exchange->unk34)->maxHp) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 1, -1);
                    } else {
                        addSubSpriteFlags(((s32 *) exchange->work->unk11C)[i], 0x10);
                    }
                } else if (i == 6) {
                    if (((struct Digimon *) exchange->unk38)->maxMp > ((struct Digimon *) exchange->unk34)->maxMp) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 0, -1);
                    } else if (((struct Digimon *) exchange->unk38)->maxMp < ((struct Digimon *) exchange->unk34)->maxMp) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 1, -1);
                    } else {
                        addSubSpriteFlags(((s32 *) exchange->work->unk11C)[i], 0x10);
                    }
                } else if (i == 7) {
                    if (((struct Digimon *) exchange->unk38)->level > ((struct Digimon *) exchange->unk34)->level) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 0, -1);
                    } else if (((struct Digimon *) exchange->unk38)->level < ((struct Digimon *) exchange->unk34)->level) {
                        setSubSpriteAnim(((s32 *) exchange->work->unk11C)[i], 1, -1);
                    } else {
                        addSubSpriteFlags(((s32 *) exchange->work->unk11C)[i], 0x10);
                    }
                }
            }
            *(s32 *) exchange->unk3C =
                func_020c7ed8((u16) func_020a3224(((struct Digimon *) exchange->unk38)->species), 0x80, 0x24, 1);
            setSubActorPriority(*(s32 *) exchange->unk3C, 0);
            addSubActorFlags(*(s32 *) exchange->unk3C, 0x40000);
            exchange->subState++;
            exchange->wait = 0;
            break;
        case 12:
            if (exchange->wait++ < 4) {
                return;
            }
            resumeExchangePanelButtons(exchange);
            exchange->subState++;
            exchange->wait = 0;
            break;
        case 14:
            func_ov005_0227fd00();
            func_ov005_0227fc64();
            func_020c6fb8(*(s32 *) exchange->unk3C);
            for (i = 0; i < 8; i++) {
                freeSubSprite(((s32 *) exchange->work->unk11C)[i]);
            }
            exchange->subState = 0x14;
            break;
        case 15:
            func_ov005_0227fd00();
            func_ov005_0227fc64();
            exchange->subState = 0x270F;
            break;
        case 20:
            loadExchangeFontSlots(exchange);
            func_020644c0(exchange);
            exchange->subState++;
            break;
        case 21:
            func_020640b0(exchange->windows[0], exchange->windows[1], exchange->unk34);
            func_020640b0(exchange->windows[2], exchange->windows[3], exchange->unk38);
            resumeExchangePanelButtons(exchange);
            exchange->subState++;
            break;
        case 23:
            closeExchangeWindows(exchange);
            freeExchangeFontSlots(exchange);
            exchange->subState = 10;
            break;
        case 24:
            closeExchangeWindows(exchange);
            freeExchangeFontSlots(exchange);
            exchange->subState = 0x270F;
            break;
        case 9999:
            func_020a9844(4);
            exchange->state++;
            break;
    }
}

/* Loads the exchange's four font slots, two with each loader. */
void loadExchangeFontSlots(struct Exchange *exchange) {
    exchange->fonts[0] = func_020aa220(0x60, -1, 7);
    exchange->fonts[1] = func_020aa220(0xC, -1, 8);
    exchange->fonts[2] = func_020aa1a4(0x60, -1, 6);
    exchange->fonts[3] = func_020aa1a4(0xC, -1, 7);
}

/* Frees the exchange's four font slots. */
void freeExchangeFontSlots(struct Exchange *exchange) {
    func_020a9610(exchange->fonts[0]);
    func_020a9610(exchange->fonts[1]);
    func_020a9610(exchange->fonts[2]);
    func_020a9610(exchange->fonts[3]);
}

/* Opens the exchange's four windows. */
void func_020644c0(struct Exchange *exchange) {
    struct WindowParams params;

    params.flags         = 0;
    params.x             = 1;
    params.y             = 2;
    params.gfxSlot       = exchange->fonts[0];
    params.unk8          = 0x2F;
    params.unkA          = 0x14;
    params.width         = 0x11;
    params.height        = 0x12;
    params.unk10         = 0;
    params.unk12         = 0;
    params.unk14         = (s16) (params.width * params.height);
    params.unk16         = 0xFFFF;
    params.unk18         = 0xFFFF;
    params.callback      = NULL;
    exchange->windows[0] = func_020a91c4(&params);

    params.flags         = 0;
    params.x             = 0x13;
    params.y             = 2;
    params.gfxSlot       = exchange->fonts[1];
    params.unk8          = 0;
    params.unkA          = 0;
    params.width         = 0xE;
    params.height        = 0x11;
    params.unk10         = 0;
    params.unk12         = 0;
    params.unk14         = 0x54;
    params.unk16         = 0xFFFF;
    params.unk18         = 0xFFFF;
    params.callback      = NULL;
    exchange->windows[1] = func_020a91c4(&params);

    params.flags         = 1;
    params.x             = 1;
    params.y             = 2;
    params.gfxSlot       = exchange->fonts[2];
    params.unk8          = 0x2F;
    params.unkA          = 0x14;
    params.width         = 0x11;
    params.height        = 0x12;
    params.unk10         = 0;
    params.unk12         = 0;
    params.unk14         = (s16) (params.width * params.height);
    params.unk16         = 0xFFFF;
    params.unk18         = 0xFFFF;
    params.callback      = NULL;
    exchange->windows[2] = func_020a91c4(&params);

    params.flags         = 1;
    params.x             = 0x13;
    params.y             = 2;
    params.gfxSlot       = exchange->fonts[3];
    params.unk8          = 0;
    params.unkA          = 0;
    params.width         = 0xE;
    params.height        = 0x11;
    params.unk10         = 0;
    params.unk12         = 0;
    params.unk14         = 0x54;
    params.unk16         = 0xFFFF;
    params.unk18         = 0xFFFF;
    params.callback      = NULL;
    exchange->windows[3] = func_020a91c4(&params);
}

/* Closes the exchange's open windows. */
void closeExchangeWindows(struct Exchange *exchange) {
    if (exchange->windows[0] != NO_WINDOW) {
        closeWindow(exchange->windows[0]);
        exchange->windows[0] = NO_WINDOW;
    }
    if (exchange->windows[1] != NO_WINDOW) {
        closeWindow(exchange->windows[1]);
        exchange->windows[1] = NO_WINDOW;
    }
    if (exchange->windows[2] != NO_WINDOW) {
        closeWindow(exchange->windows[2]);
        exchange->windows[2] = NO_WINDOW;
    }
    if (exchange->windows[3] == NO_WINDOW) {
        return;
    }
    closeWindow(exchange->windows[3]);
    exchange->windows[3] = NO_WINDOW;
}

/* Draws a Digimon's experience, next level and max level in a window, with
 * its stat sprites on the other window. */
void func_020640b0(u8 windowA, u8 windowB, struct Digimon *digimon) {
    struct Window *windowAView;
    s32 sum;
    s32 i;

    windowAView = getWindow(windowA);
    getWindow(windowB);
    func_0209cfc4(0, digimon->exp[0], 6);
    func_0209cfc4(1, digimon->exp[1], 6);
    func_0209cfc4(2, digimon->exp[2], 6);
    func_0209cfc4(3, digimon->exp[3], 6);
    func_0209cfc4(4, digimon->exp[4], 6);
    func_0209cfc4(5, digimon->exp[5], 6);
    func_0209cfc4(6, digimon->exp[6], 6);
    func_0209cfc4(7, digimon->exp[7], 6);
    func_020a6990(windowA, 3, 1, 0xD, 0x10, func_0209ec68(7), 0, 2, 0x88);
    if ((windowAView->flags & 1) != 0) {
        windowAView->sprites[0] = createLoopingMainSprite(0x3DF, (s16) (windowAView->x * 8 + 0x90),
                                                          (s16) (windowAView->y * 8 + 0x10), 6, 0, 0x80, 2, 0);
        for (i = 0; i < 8; i++) {
            windowAView->sprites[i + 4] = createLoopingMainSprite(0x44A, (s16) (windowAView->x + 0x10),
                                                                  (s16) (windowAView->y * 8 + 0x18 + i * 0x10), 7, 0, 0, 0, i);
        }
    } else {
        windowAView->sprites[0] = createLoopingSubSprite(0x3DF, (s16) (windowAView->x * 8 + 0x90),
                                                         (s16) (windowAView->y * 8 + 0x10), 6, 0, 0x80, 2, 0);
        for (i = 0; i < 8; i++) {
            windowAView->sprites[i + 4] = createLoopingSubSprite(0x44A, (s16) (windowAView->x + 0x10),
                                                                 (s16) (windowAView->y * 8 + 0x18 + i * 0x10), 7, 0, 0, 0, i);
        }
    }
    sum = 0;
    for (i = 0; i < 9; i++) {
        sum += digimon->exp[i];
    }
    func_0209cfc4(0, sum, 6);
    func_020a6990(windowB, 3, 3, 9, 2, func_0209ec68(8), 0, 2, 0x88);
    func_0209cfc4(0, digimon->expToNext, 6);
    func_020a6990(windowB, 3, 9, 9, 2, func_0209ec68(8), 0x12, 2, 0x88);
    func_0209cfc4(0, digimon->maxLevel, 2);
    func_020a6990(windowB, 3, 15, 9, 2, func_0209ec68(9), 0x24, 2, 0x88);
}

/* Opens the save menu's task and sets up its work. */
void openSaveMenu(void) {
    struct SaveMenu *menu;

    func_020878d4();
    func_020a3454(9);
    menu              = createTask(runSaveMenu, 0x11A);
    SAVE_MENU_TASK_ID = getTaskId(menu);
    SAVE_MENU         = menu;
    menu->task.onEnd  = onSaveMenuEnd;
    menu->work        = heapAlloc(sizeof(struct SaveMenuWork), 4);
    func_02030f18(menu->work, 0, sizeof(struct SaveMenuWork));
    menu->choice = heapAlloc(4, 4);
    CLEAR(menu->choice, 4);
    menu->state    = 0;
    menu->buttons  = -1;
    menu->chars[0] = allocMainVram(2, 0x80);
    menu->chars[1] = allocMainVram(2, 0xA);
    menu->chars[2] = allocMainVram(2, 0xE4);
    menu->chars[3] = allocMainVram(2, 0x10);
    menu->chars[4] = allocMainVram(2, 0x80);
    menu->chars[5] = allocMainVram(2, 0x80);
    menu->hours    = 0;
    menu->minutes  = 0;
    menu->seconds  = 0;
    func_020aa308(2, 1);
    func_020aa340(2, 1);
}

/* The save menu's onEnd. */
void onSaveMenuEnd(void) {
    getCurrentTask();
    SAVE_MENU_TASK_ID = -1;
    SAVE_MENU         = NULL;
    func_020878ec();
}
