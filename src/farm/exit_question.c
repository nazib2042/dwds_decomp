#include "farm/exit_question.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "farm/data.h"
#include "farm/farm_commands.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farm_task.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/goods_placing.h"
#include "farm/panel_digimon.h"
#include "farm/panel_pages.h"
#include "farm/panel_pick_farm.h"
#include "field/actors/actor_tasks.h"
#include "field/map/map.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

struct FarmPickTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ u8 unk20[0x30];
    /* 0x50 */ s32 farm;
};

struct FarmScreenTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s16 wait;
    /* 0x22 */ u16 unk22;
    /* 0x24 */ s8 mainEffect;
    /* 0x25 */ s8 subEffect;
    /* 0x26 */ s8 cursorEffects[4];
    /* 0x2A */ s16 page;
    /* 0x2C */ s16 choice;
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 window;
    /* 0x30 */ u16 bg;
    /* 0x32 */ u16 bg2;
    /* 0x34 */ u16 bg3;
    /* 0x36 */ u16 sprite;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ s8 gfxSlot;
    /* 0x3A */ u8 unk3A[10];
    /* 0x44 */ s32 farm;
};

/* The farm screen's task: sets up the farm's map, pages and tabs, runs its menus, and cleans up
 * when it leaves. */
void tickFarmMenuScreenTask(void) {
    struct FarmScreenTask *task;
    struct FarmCommandTask *commandTask;
    struct Task0228e23c *listTask;
    s32 i;

    task = (struct FarmScreenTask *) getCurrentTask();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            task->farm = 0;
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            lockMainPalettes();
            lockSubPalettes();
            setupDisplayModeScreens(5);
            setSubBgPriorities(1, 2, 0, 3);
            setMainWindowBackgrounds(1, 2);
            setSubWindowBackgrounds(0, 1);
            initFarmScreenFonts();
            startMainActorTask();
            /* match depends on this assignment order: it gives the literal pool
             * entries their original order. */
            data_021e5c80 = -1;
            data_021e5c98 = -1;
            data_021e5ca4 = -1;
            data_021e5c8c = 0xFF;
            data_021e5c90 = 0xFF;
            data_021e5c88 = 0xFF;
            data_021e5c94 = 0xFF;
            data_021e5cac = 0;
            data_021e5cc0 = 0;
            data_021e5cb4 = 0;
            data_021e5cc4 = 0;
            data_021e5cb8 = 0;
            data_021e5cb0 = 0;
            task->state++;
            break;
        case 1:
            loadFarmMenuBackdrop((struct Task02292f48 *) task);
            loadFarmMenuBackgrounds((struct Task02292f48 *) task);
            openFarmPages(0, 0, 0);
            task->state = 0xC8;
        case 0xC8: {
            struct WindowParams params;
            struct Window *window;

            task->gfxSlot      = loadSubFontFileSlot(0x65, -1, 3);
            params.flags       = 3;
            params.x           = 0;
            params.y           = 0;
            params.gfxSlot     = task->gfxSlot;
            params.unk8        = 0;
            params.unkA        = 0;
            params.width       = 0x20;
            params.height      = 0x18;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0xFFFF;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            task->window       = createWindow(&params);
            window             = (struct Window *) getWindow(task->window);
            window->sprites[0] = createLoopingMainSprite(0x1D1, 0, 0x140, 9, 0, 0x40, 1, 1);
            window->sprites[1] = createLoopingMainSprite(0x1D2, 0, 0x140, 0xA, 0, 0x40, 1, 1);
            window->sprites[2] = createLoopingMainSprite(0x1D3, 0, 0x140, 0xB, 0, 0x40, 1, 1);
            window->sprites[3] = createLoopingMainSprite(0x1EC, 0, 0x140, 3, 0, 0x3F, 1, 0);
            window->sprites[4] = createLoopingMainSprite(0x1ED, 0, 0x140, 3, 0, 0x3F, 1, 0);
            window->sprites[5] = createLoopingMainSprite(0x1EE, 0, 0x140, 3, 0, 0x3F, 1, 0);
            window->sprites[6] = createLoopingMainSprite(0x1F7, 0x10, 0xA8, 8, 0, -2, 0, 0);
            task->state++;
            break;
        }
        case 0xC9:
            if (!(task->unk22 & 1)) {
                getWindow(task->window);
                unlockMainPalettes();
                unlockSubPalettes();
                fadeInMainPalette(0, 0x100, 0, 0, 4);
                fadeInMainPalette(0x900, 0x100, 0, 0, 4);
                fadeInMainPalette(0xA00, 0x300, 0, 0, 4);
                fadeInSubPalette(0, 0x100, 0, 0, 4);
                fadeInSubPalette(0x900, 0x100, 0, 0, 4);
                fadeInSubPalette(0xA00, 0x300, 0, 0, 4);
                data_021e5cc0 = createButtonGroup(0x50, task->page, onFarmPageTabButton);
                addRectButton(0, 0, 0xD0, 0x48, 0, data_021e5cc0);
                addRectButton(0x38, 0x40, 0xC8, 0x38, 0, data_021e5cc0);
                addRectButton(0, 0x50, 0xD0, 0x58, 0, data_021e5cc0);
            }
            task->state++;
            break;
        case 0xCA:
            if (isMainPaletteEffectRunning(-1) != 0) {
                break;
            }
            if (isSubPaletteEffectRunning(-1) != 0) {
                break;
            }
            task->cursorEffects[0] = startSubPaletteBlink(0x99F, 1, 0x7FFF, 0x64, 1, 1, 0x2710);
            task->cursorEffects[1] = startSubPaletteBlink(0x9AF, 1, 0x7FFF, 0x64, 1, 1, 0x2710);
            task->cursorEffects[2] = startSubPaletteBlink(0x9BF, 1, 0x7FFF, 0x64, 1, 1, 0x2710);
            task->cursorEffects[3] = startSubPaletteBlink(0x935, 1, 0x7FFF, 0x64, 1, 1, 0x2710);
            if (!(task->unk22 & 1)) {
                task->mainEffect = startMainPaletteFlash(0x22, 0xE, 6, 1, 0x2710);
                task->subEffect  = startSubPaletteFlash(2, 0xE, 6, 1, 0x2710);
                task->unk22 &= ~1;
            } else {
                setFarmPage(task->farm, task->page);
            }
            data_021e5ca4 = -1;
            task->choice  = -1;
            task->state   = 0x12C;
            break;
        case 0x12C:
            switch (task->choice) {
                case -1:
                    break;
                case 0:
                    for (i = 0; i < 4; i++) {
                        stopSubPaletteEffects(task->cursorEffects[i]);
                    }
                    pauseButtonGroup(data_021e5cc0);
                    task->state = 0x1F4;
                    break;
                case 1:
                    for (i = 0; i < 4; i++) {
                        stopSubPaletteEffects(task->cursorEffects[i]);
                    }
                    pauseButtonGroup(data_021e5cc0);
                    task->state = 0x258;
                    break;
                case 2:
                    for (i = 0; i < 4; i++) {
                        stopSubPaletteEffects(task->cursorEffects[i]);
                    }
                    pauseButtonGroup(data_021e5cc0);
                    task->state = 0x2BC;
                    break;
                case 0x270F:
                    task->state = 0x2710;
                    break;
            }
            break;
        case 0x1F4:
            closeWindowAndClear(&task->window);
            releaseGfxSlot(task->gfxSlot);
            openFarmTabs(0);
            task->state++;
            break;
        case 0x1F5:
            if (isFarmTabsOpen() != 0) {
                break;
            }
            data_021e5ca4 = 0;
            resumeButtonGroup(data_021e5cc0);
            task->unk22 |= 1;
            task->state = 0xC8;
            break;
        case 0x258:
            closeWindowAndClear(&task->window);
            releaseGfxSlot(task->gfxSlot);
            closeFarmPages();
            commandTask         = (struct FarmCommandTask *) createTask(tickFarmCommandTask, 0x10F);
            data_021e5cb4       = getTaskId(commandTask);
            data_021e5ca4       = -1;
            commandTask->state  = 0;
            commandTask->wait   = 0;
            commandTask->flags  = 1;
            commandTask->sort   = 0;
            commandTask->page   = 0;
            commandTask->scroll = 0;
            commandTask->cursor = 0;
            task->state++;
            break;
        case 0x259:
            if (data_021e5ca4 == -1) {
                break;
            }
            resumeButtonGroup(data_021e5cc0);
            task->unk22 |= 1;
            task->state = 0xC8;
            break;
        case 0x2BC:
            closeWindowAndClear(&task->window);
            releaseGfxSlot(task->gfxSlot);
            closeFarmPages();
            listTask        = (struct Task0228e23c *) createTask(tickFarmGoodsListTask, 0x10F);
            listTask->state = 0;
            listTask->wait  = 0;
            listTask->slot  = SAVE->farmOrder[0];
            listTask->unk50 = 1;
            data_021e5cb4   = getTaskId(listTask);
            data_021e5ca4   = -1;
            task->state++;
            break;
        case 0x2BD:
            if (data_021e5ca4 == -1) {
                break;
            }
            resumeButtonGroup(data_021e5cc0);
            task->unk22 |= 1;
            task->state = 0xC8;
            break;
        case 0x2710:
            stopMainPaletteEffects(task->mainEffect);
            stopSubPaletteEffects(task->subEffect);
            for (i = 0; i < 4; i++) {
                stopSubPaletteEffects(task->cursorEffects[i]);
            }
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
            task->state++;
            break;
        case 0x2711:
            if (isMainPaletteEffectRunning(-1) != 0) {
                break;
            }
            if (isSubPaletteEffectRunning(-1) != 0) {
                break;
            }
            if (data_021e5cc0 != 0) {
                closeButtonGroup(data_021e5cc0);
                data_021e5cc0 = 0;
            }
            data_021e5ca0 |= 0x8000;
            closeFarmPages();
            freeTextBank();
            closeAllWindows();
            releaseFarmScreenGraphics();
            freeAllGfxSlotBuffers();
            freeMainSprites();
            freeSubSprites();
            endMainActorTask();
            popMainVramToMark(3, task->bg);
            popSubVramToMark(2, task->bg2);
            popSubVramToMark(3, task->bg3);
            task->state++;
            break;
        case 0x2712:
            endTask(task);
            FARM_TASK_ID = 0;
            clearAllDigimonFlags(0x380);
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            break;
    }
}

/* The farm tabs' button callback: moves the cursor over the three tabs, sets the chosen page, or
 * sets 9999 on B. */
void onFarmPageTabButton(s16 touched, s16 selected, struct ButtonGroup *group) {
    struct FarmScreenTask *task;
    struct Window *window;
    u16 pressed;
    s16 chosen;
    s16 i;

    task    = (struct FarmScreenTask *) findTask(FARM_TASK_ID);
    window  = (struct Window *) getWindow(task->window);
    pressed = getPadPressed();
    if (window == NULL) {
        return;
    }
    chosen = touched;
    if ((pressed & PAD_BUTTON_B) || isSpriteTapped(window->sprites[6])) {
        task->choice = 9999;
        playSound(3);
    } else if ((pressed & PAD_BUTTON_A) || takeButtonGroupTap(data_021e5cc0)) {
        if (pressed & PAD_BUTTON_A) {
            chosen = selected;
        }
        if (chosen == 0 && countFarms() < 1) {
            chosen = -1;
            playSound(4);
        } else {
            playSound(1);
        }
        task->choice = chosen;
    }
    for (i = 0; i < 3; i++) {
        if (i == selected) {
            setSubSpritePos(window->sprites[i], 0, 0x40);
            setSubSpritePos(window->sprites[i + 3], 0, 0x40);
        } else {
            setSubSpritePos(window->sprites[i], 0, 0x140);
            setSubSpritePos(window->sprites[i + 3], 0, 0x140);
        }
    }
    if (task->page == selected) {
        return;
    }
    setFarmPage(task->farm, selected);
    task->page = selected;
}

/* Writes text of getFarmText in the window. */
void drawFarmTextInWindow(u8 window, s32 text) {
    drawWindowText(window, 1, 2, 0xB, 0xA, getFarmText(text), 0, 2, 0x100);
}

/* Loads the background of entry 100 of data_0213537c. */
void loadFarmMenuBackdrop(struct Task02292f48 *task) {
    struct BgGraphics gfx;

    loadBgGraphicsEntry(100, (s32 *) &gfx);
    task->bg = loadMainBgLayer(&gfx, 3, 0xFFFF, 2, 0, 0, 0x20, 0x18, 0, 0);
}

/* Loads the farm screen's two background graphics and creates its sprite. */
void loadFarmMenuBackgrounds(struct Task02292f48 *taskArg) {
    struct FarmScreenTask *task = (struct FarmScreenTask *) taskArg;
    struct BgGraphics gfx;

    loadBgGraphicsEntry(0x64, (s32 *) &gfx);
    task->bg3 = loadSubBgLayer(&gfx, 3, 0xFFFF, 0, 0, 0, 0x20, 0x18, 0, 0);
    loadBgGraphicsEntry(0xC, (s32 *) &gfx);
    task->bg2    = loadSubBgLayer(&gfx, 2, 0xFFFF, 2, 0, 0, 0x20, 0x18, 0, 0);
    task->sprite = createLoopingMainSprite(0x221, 0xA8, 0xB0, 8, 0, 0, 0, 0);
}

/* Asks FARM_TEXTS 0x5D, "Exit DigiFarm?", leaving 1 in data_021e5ca4 for yes
 * and 0 for no. */
void askExitFarm(void) {
    struct Task02292b48 *task;

    findTask(FARM_TASK_ID);
    task = (struct Task02292b48 *) getCurrentTask();
    switch (task->state) {
        case 0:
            task->answer = -1;
            openFarmMessage(0x5D, 1, -1, 0xD, 8, 0);
            task->state = 500;
            break;
        case 500:
            task->answer = getMessageWindowResult();
            if (task->answer != -1) {
                task->state = 10000;
            }
            break;
        case 10000:
            if (task->answer == 0) {
                data_021e5ca4 = 1;
            } else {
                data_021e5ca4 = 0;
            }
            closeMessageWindow();
            endTask(task);
            break;
    }
}

/* The task that opens the current farm's pages and tabs and then returns to its status panel. */
void tickFarmPagesReturnTask(void) {
    struct FarmTaskState *farm;
    struct FarmPickTask *task;

    farm = (struct FarmTaskState *) findTask(FARM_TASK_ID);
    task = (struct FarmPickTask *) getCurrentTask();
    switch (task->state) {
        case 0:
            closeFarmStatusWindow();
            openFarmPages(data_ov005_022a1d0c, 3, 0);
            task->state++;
            break;
        case 1:
            openFarmTabs(getFarmPlaceById(data_ov005_022a1d0c));
            task->state = 500;
            break;
        case 500:
            if (isFarmTabsOpen() == 0) {
                task->state = 10000;
            }
            break;
        case 10000:
            closeFarmPages();
            task->state++;
            break;
        case 10001:
            openFarmStatusBySlot((s8) farm->slot, farm->gfxSlot);
            data_021e5ca4 = 0;
            endTask(task);
            break;
    }
}

/* The farm pick task that asks for a farm, fades out, loads the chosen farm's map and actors and
 * fades back in. */
void tickFarmPickTask(void) {
    struct FarmTaskState *farm;
    struct FarmPickTask *task;
    struct FarmLayout *layout;

    farm = (struct FarmTaskState *) findTask(FARM_TASK_ID);
    task = (struct FarmPickTask *) getCurrentTask();
    switch (task->state) {
        case 0:
            openFarmChoice(0, 5);
            task->farm  = 0;
            task->state = 0x1F4;
            break;
        case 0x1F4:
            task->farm = getChosenFarm();
            if (task->farm == 0) {
                break;
            }
            closeFarmChoice();
            if (task->farm == -1) {
                task->state = 10000;
                break;
            }
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
            playSound(0x10);
            task->state++;
            break;
        case 0x1F5:
            if (isSubPaletteEffectRunning(-1) == 1) {
                break;
            }
            lockSubPalettes();
            freeFarmDigimonSubActors();
            freeGoodsSubActors();
            endSubActorTask();
            stopSubMapTask();
            freeSubSprites();
            task->state++;
            break;
        case 0x1F6:
            farm->iconX = 0x80;
            farm->iconY = 0x60;
            farm->slot  = findFarmSlot(task->farm);
            layout      = getFarmLayoutById(task->farm);
            farm->unk28 = layout->unk44[0] - 0x80;
            farm->unk2A = layout->unk44[1] - 0x60;
            startSubMap();
            startSubActorTask();
            setupSubFarmMap(farm->slot, farm->unk28, farm->unk2A);
            createGoodsSubActors((s8) farm->slot);
            createFarmDigimonSubActors((s8) farm->slot);
            task->state++;
            break;
        case 0x1F7:
            unlockSubPalettes();
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x300, 0, 0, 4);
            task->state++;
            break;
        case 0x1F8:
            if (isSubPaletteEffectRunning(-1) != 1) {
                task->state = 10000;
            }
            break;
        case 10000:
            data_021e5ca4 = 0;
            endTask(task);
            break;
    }
}
