#include "farm/panel_pick_farm.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/buttons.h"
#include "engine/ui/gauge.h"
#include "farm/data.h"

/* match depends on getFarmDigimonCapacity returning s32: farm_groups.h declares it s8,
 * which drops the s16 conversion its caller does in the binary. */
#define getFarmDigimonCapacity func_020b4c80_header_decl
#include "farm/farm_groups.h"
#undef getFarmDigimonCapacity
s32 getFarmDigimonCapacity(s32 id);
#include "eggs/egg_hatch.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/dial.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/checks.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/goods_placing.h"
#include "farm/panel_digimon.h"
#include "farm/panel_pages.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_files.h"
#include "link/farm_visit.h"
#include "nitro/pad.h"

/* The farm-choice panel's task: shows the farms and the Digimon's status, and returns the chosen
 * farm. */
void tickFarmChoiceTask(void) {
    struct FarmChoice *task;
    struct Digimon *digimon;

    task = (struct FarmChoice *) getCurrentTask();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    if (task->flags & 2) {
        digimon = getPartnerDigimon(task->digimon);
    } else {
        digimon = getDigimon(task->digimon);
    }
    switch (task->state) {
        case 0: {
            struct FarmLayout *layout;
            struct Window *window;
            struct WindowParams params;
            union Fixed16 viewX;
            union Fixed16 viewY;
            s32 bgPriorities[4];
            s32 priority;
            struct Actor *actor;

            getMainBgPriorities(&bgPriorities[0], &bgPriorities[1], &bgPriorities[2], &bgPriorities[3]);
            getSubMapView(&viewX.value, &viewY.value, NULL, NULL);
            if (task->flags & 4) {
                if (task->flags & 2) {
                    task->cursor = getOtherDsFarmPlace(data_ov005_022a1d0c);
                } else {
                    task->cursor = getFarmPlaceById(data_ov005_022a1d0c);
                }
            } else if (task->digimon == 0) {
                task->cursor = 0;
            } else {
                if (task->flags & 2) {
                    task->cursor = findDigimonFarmIndex(task->digimon);
                } else {
                    task->cursor = getDigimonFarmPlace(task->digimon);
                }
                if (task->cursor == -1) {
                    task->cursor = 0;
                }
            }
            if (task->flags & 2) {
                task->unk3A = countOtherDsFarms();
            } else {
                task->unk3A = countFarms();
            }
            task->unk3C       = 9;
            task->gfxSlots[0] = loadMainFontFileSlot(0x3A, -1, 0);
            task->gfxSlots[1] = loadSubFontFileSlot(0x58, -1, task->unk3C);
            if (task->flags & 2) {
                openOtherDsFarmStatus(getOtherDsFarmIdAtPlace((s8) task->cursor), task->gfxSlots[0]);
                task->unk2C = findOtherDsFarmWithDigimon(task->digimon);
                task->farm  = getOtherDsFarmIdAtPlace((s8) task->cursor);
                layout      = (struct FarmLayout *) getOtherDsFarmLayout(task->farm);
            } else {
                openFarmStatusById(getFarmIdAt((s8) task->cursor), task->gfxSlots[0]);
                task->unk2C = getDigimonFarmId(task->digimon);
                task->farm  = getFarmIdAt((s8) task->cursor);
                layout      = getFarmLayoutById(task->farm);
            }
            params.flags   = 1;
            params.x       = 0;
            params.y       = 0;
            params.gfxSlot = task->gfxSlots[1];
            params.unk8    = 0;
            params.unkA    = 0;
            params.width   = 0x20;
            if (task->flags & 1) {
                params.height = 0xE;
            } else {
                params.height = 0x18;
            }
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0x32;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            task->window    = createWindow(&params);
            window          = getWindow(task->window);
            if (!(task->flags & 1)) {
                window->sprites[0] = createLoopingMainSprite(0x1E7, (s16) ((window->x + 0x15) * 8),
                                                             (s16) ((window->y + 0x11) * 8), 0, 0, 0x40, 1, 0);
                task->actor        = createSubActorInFreeSlot((u16) getSpeciesKey(digimon->species),
                                                              (s16) (viewX.part.whole + (window->x + 3) * 8),
                                                              (s16) (viewY.part.whole + (window->y + 0x13) * 8), 0x28);
                actor              = getSubActor(task->actor);
                actor->unk80       = 1;
                actor->unk82       = 0x40;
                window->sprites[5] = createLoopingMainSprite(0x157, (s16) ((window->x + 0xE) * 8),
                                                             (s16) ((window->y + 0x13) * 8), 2, 0, 0x40, 1, digimon->unk1A);
                window->sprites[6] = createLoopingMainSprite(0x1E6, (s16) ((window->x + 0xE) * 8),
                                                             (s16) ((window->y + 0x13) * 8), 3, 0, 0x40, 1, 0);
            }
            if (task->unk3A > 1) {
                createWindowSprite(0x1EF, (s16) ((window->x + 8) * 8), (s16) ((window->y + 7) * 8), 1, 0, 0x40, 1, 0,
                                   task->window, 1);
                createWindowSprite(0x1EF, (s16) ((window->x + 0x16) * 8), (s16) ((window->y + 7) * 8), 1, 0, 0x40, 1, 1,
                                   task->window, 2);
            }
            window->sprites[4] = createLoopingMainSprite(0x1D0, 0, 0xC0, 8, 0, 1, 0, 2);
            priority           = bgPriorities[window->unk3];
            window->sprites[3] =
                createLoopingMainSprite(layout->unk2, (s16) ((window->x + 0xC) * 8), (s16) ((window->y + 5) * 8 + 4), 3, 0,
                                        (s16) (priority << 6), (u16) priority, 0);
            drawFarmChoiceInfo(task->digimon, task->farm, task->window, task->unk3C, task->flags);
            task->state = 0x12C;
            break;
        }
        case 0x12C: {
            s32 keys;
            s32 fast;
            s16 oldCursor;
            struct Window *window;
            s32 farm;

            keys      = getPadPressed();
            fast      = getPadFastRepeat();
            window    = getWindow(task->window);
            oldCursor = task->cursor;
            if (task->unk3A > 1) {
                if ((fast & 0x220) || isSpriteTapped(window->sprites[1])) {
                    task->cursor--;
                    if (task->cursor < 0) {
                        task->cursor = task->unk3A - 1;
                    }
                    goto moved;
                }
            }
            if (task->unk3A > 1) {
                if ((fast & 0x110) || isSpriteTapped(window->sprites[2])) {
                    task->cursor++;
                    if (task->cursor >= task->unk3A) {
                        task->cursor = 0;
                    }
                    goto moved;
                }
            }
            if ((fast & 2) || isSpriteTapped(window->sprites[4])) {
                playSound(3);
                task->state = 0x2710;
                goto moved;
            }
            if ((keys & 1) || isSpriteTapped(window->sprites[3])) {
                if (task->unk3A < 2 && (task->flags & 1)) {
                    playSound(4);
                    return;
                }
                playSound(1);
                if (task->flags & 2) {
                    farm = getOtherDsFarmIdAtPlace((s8) task->cursor);
                } else {
                    farm = getFarmIdAt((s8) task->cursor);
                }
                task->farm = farm;
                if (task->flags & 1) {
                    task->state = 0x384;
                } else {
                    task->state = 0x1F4;
                }
            }
        moved:
            if (oldCursor != task->cursor) {
                if (task->flags & 2) {
                    farm = getOtherDsFarmIdAtPlace((s8) task->cursor);
                    drawFarmChoiceInfo(task->digimon, farm, task->window, task->unk3C, task->flags);
                    drawOtherDsFarmStatus(farm);
                } else {
                    farm = getFarmIdAt((s8) task->cursor);
                    drawFarmChoiceInfo(task->digimon, farm, task->window, task->unk3C, task->flags);
                    drawFarmStatus(farm);
                }
                playSound(0xD);
                task->wait = 4;
            }
            break;
        }
        case 0x1F4: {
            struct Farm *farm;
            s32 textId;
            s32 cursor;
            s16 high;
            s16 low;

            if (task->unk2C == task->farm) {
                task->unk44 = 0x5C;
                task->state = 0x384;
                return;
            }
            farm = getFarmById(task->farm);
            high = getFarmDigimonCapacity(task->farm);
            low  = countFarmDigimon(task->farm);
            if (low < high) {
                task->state = 0x258;
                textId      = 0x3E;
                cursor      = 0;
            } else {
                task->state = 0x2BC;
                cursor      = 1;
                textId      = 0x3F;
            }
            setTextArg(0, (u8 *) farm + 8);
            openFarmMessage(textId, cursor, -1, 0xC, 4, 0);
            break;
        }
        case 0x258:
            switch (getMessageWindowResult()) {
                case -1:
                    break;
                case 0:
                    if (getDigimonPlace(task->digimon) == 1) {
                        showFarmMessageWindowText(0x3B, 0, 0);
                        task->state++;
                    } else {
                        task->state = 0x25A;
                    }
                    break;
                case 1:
                case 0x270F:
                    closeMessageWindow();
                    task->state = 0x2710;
                    break;
            }
            break;
        case 0x259:
            switch (getMessageWindowResult()) {
                case 0:
                    task->state++;
                    break;
                case 1:
                    closeMessageWindow();
                    task->state = 0x2710;
                    break;
            }
            break;
        case 0x25A:
            setTextArg(0, (u8 *) getDigimon(task->digimon) + 8);
            setTextArg(2, (u8 *) getFarmById(task->farm) + 8);
            showFarmMessageWindowText(0x4A, 0, 2);
            task->state++;
            break;
        case 0x25B:
            if (getMessageWindowResult() == -1) {
                break;
            }
            addFarmDigimonById(task->farm, task->digimon);
            closeMessageWindow();
            task->state = 0x2710;
            break;
        case 0x2BC:
            switch (getMessageWindowResult()) {
                case -1:
                    break;
                case 0:
                    closeMessageWindow();
                    freeFarmChoiceView();
                    task->state++;
                    break;
                case 1:
                case 0x270F:
                    closeMessageWindow();
                    task->wait  = 8;
                    task->state = 0x12C;
                    break;
            }
            break;
        case 0x2BD:
            closeFarmStatusWindow();
            openDigimonList(1, (s16) (getFarmPlaceById(task->farm) + 1), 0, 0, 9, 9, 0x10);
            task->wait = 4;
            task->state++;
            break;
        case 0x2BE:
            openFarmDigimonPanelById(getCursorDigimonId(), 9, 0);
            task->state++;
            break;
        case 0x2BF: {
            s32 place;
            struct Farm *farm;
            struct Digimon *chosen;

            task->unk30 = getChosenDigimon();
            if (task->unk30 == 0) {
                return;
            }
            if (task->unk30 == -1) {
                closeDigimonList();
                closeFarmDigimonPanel();
                task->state = 0x2710;
                return;
            }
            place = getDigimonPlace(task->digimon);
            switch (place) {
                case 1:
                    task->unk44 = checkDigimonCanJoinPartyNoLimit(task->unk30);
                    break;
                case 0:
                    task->unk44 = checkDigimonCanMoveToFarm(task->unk30);
                    break;
                case 2:
                    task->unk44 = checkDigimonCanMoveElsewhere(task->unk30);
                    break;
                case 0x63:
                    task->unk44 = 1;
                    break;
            }
            if (task->unk44 == 1) {
                task->unk40 = startEventScript(0x1AA);
                setScriptThreadVar(task->unk40, 0, (s16) findDigimonIndex(task->digimon));
                setScriptThreadVar(task->unk40, 1, (s16) findDigimonIndex(task->unk30));
                setTextArg(0, (u8 *) getDigimon(task->digimon) + 8);
                chosen = getDigimon(task->unk30);
                setTextArg(1, (u8 *) chosen + 8);
                setTextArg(2, (u8 *) getFarmById(task->farm) + 8);
                farm = getFarmById(task->unk2C);
                if (farm != NULL) {
                    setTextArg(3, (u8 *) farm + 8);
                }
                task->state++;
            } else {
                task->state = 0x3E8;
            }
            break;
        }
        case 0x2C0:
            if (isScriptThreadUsed(task->unk40) == 1) {
                return;
            }
            closeDigimonList();
            closeFarmDigimonPanel();
            if (getScriptGlobal(0xFFFF8022) != 0) {
                task->state = 0x320;
            } else {
                task->state = 0x2710;
            }
            break;
        case 0x320: {
            s16 place1;
            s16 place2;
            s16 farmPos1;
            s16 farmPos2;

            place1 = getDigimonPlace(task->digimon);
            place2 = getDigimonPlace(task->unk30);
            switch (place1) {
                case 1:
                    farmPos1 = removeDigimonFromParty(task->digimon);
                    break;
                case 0:
                    removeFarmDigimon(task->digimon);
                    break;
                case 2:
                    break;
            }
            switch (place2) {
                case 1:
                    farmPos2 = removeDigimonFromParty(task->unk30);
                    break;
                case 0:
                    removeFarmDigimon(task->unk30);
                    break;
                case 2:
                    break;
            }
            switch (place1) {
                case 1:
                    setPartySlotDigimon(farmPos1, task->unk30);
                    break;
                case 0:
                    addFarmDigimonById(task->unk2C, task->unk30);
                    break;
                case 2:
                    break;
            }
            switch (place2) {
                case 1:
                    setPartySlotDigimon(farmPos2, task->digimon);
                    break;
                case 0:
                    addFarmDigimonById(task->farm, task->digimon);
                    break;
                case 2:
                    break;
            }
            task->state = 0x2710;
            break;
        }
        case 0x384:
            playSound(4);
            openFarmMessage((u16) task->unk44, 0, -1, 0xD, 4, 2);
            task->state++;
            break;
        case 0x385:
            if (getMessageWindowResult() == -1) {
                break;
            }
            closeMessageWindow();
            task->wait  = 8;
            task->state = 0x12C;
            break;
        case 0x3E8:
            playSound(4);
            setTextArg(0, getDigimonName(task->unk30));
            /* match depends on the cast to a function returning void *:
             * lookupFarmErrorText is declared void, but it leaves getFarmText's
             * pointer in r0. */
            openMessage(((void *(*) (s32)) lookupFarmErrorText)(task->unk44), 0, 0xD, 4, 2);
            task->state++;
            break;
        case 0x3E9:
            if (getMessageWindowResult() == -1) {
                break;
            }
            closeMessageWindow();
            task->wait = 8;
            task->state++;
            break;
        case 0x3EA:
            restartDigimonList();
            task->state = 0x2BF;
            break;
        case 0x2710:
            closeFarmChoice();
            break;
    }
}

/* Draws the farm's name, the Digimon's name and level, and its EXP rate in the panel's window. */
void drawFarmChoiceInfo(s32 digimonId, s32 farmId, u8 window, s8 palette, u16 flags) {
    struct Window *windowPtr;
    struct Digimon *digimon;
    struct Farm *farm;
    struct FarmLayout *layout;
    u16 text[8];
    s32 rates[9];
    s32 bgPriorities[4];
    u16 flags2;
    s32 priority;
    s32 rate;
    s16 x;
    s16 y;

    x         = 0;
    y         = 0;
    windowPtr = (struct Window *) getWindow(window);
    getMainBgPriorities(&bgPriorities[0], &bgPriorities[1], &bgPriorities[2], &bgPriorities[3]);
    if (flags & 2) {
        farm    = getPartnerFarm(farmId);
        layout  = (struct FarmLayout *) getOtherDsFarmLayout(farmId);
        digimon = getPartnerDigimon(digimonId);
    } else {
        farm    = getFarmById(farmId);
        layout  = getFarmLayoutById(farmId);
        digimon = getDigimon(digimonId);
    }
    freeSubSprite(windowPtr->sprites[3]);
    priority              = bgPriorities[windowPtr->unk3];
    x                     = (s16) ((windowPtr->x + 0xC) * 8);
    y                     = (s16) ((windowPtr->y + 5) * 8 + 4);
    windowPtr->sprites[3] = createLoopingMainSprite(layout->unk2, x, y, 3, 0, (s16) (priority << 6), (u16) priority, 0);
    drawWindowTextBg3(window, 0xB, 2, 9, 2, farm->name, 0, (u8) palette, 3, 2, 4);
    if (flags & 1) {
        return;
    }
    drawWindowTextBg3(window, 5, 0x11, 8, 2, digimon->name, 0x12, (u8) (palette + 1), 0xA, 1, 0);
    formatNumber(digimon->level, 2, text, 0);
    drawWindowTextBg3(window, 0x11, 0x12, 2, 1, text, 0x22, (u8) (palette + 1), 0xA, 5, 0);
    computeFarmGrowthRates(rates, farmId);
    rate   = rates[digimon->unk1A];
    flags2 = 8;
    if (rate > 100) {
        flags2 |= 0x4000;
    } else if (rate < 100) {
        flags2 |= 0x8000;
    }
    formatNumber(rate, 3, text, 2);
    drawWindowTextBg3(window, 0x19, 0x11, 4, 2, text, 0x24, (u8) (palette + 2), 0xA, 2, flags2);
}

/* Whether panel 5 is open. */
s32 isFarmChoiceOpen(void) {
    return getUiFlag(FARM_PANEL_PICK_FARM);
}

/* The farm picked in panel 5: -1 if it is not open, 0 until one is picked. */
s32 getChosenFarm(void) {
    s32 farm = 0;

    if (getUiFlag(FARM_PANEL_PICK_FARM) != 0) {
        struct FarmChoice *choice = findTask(data_021e5cc4);

        if (choice->state == 900) {
            farm = choice->farm;
        }
    } else {
        farm = -1;
    }
    return farm;
}

/* Closes panel 5. */
void closeFarmChoice(void) {
    if (getUiFlag(FARM_PANEL_PICK_FARM) == 0) {
        return;
    }
    freeFarmChoiceView();
    endTaskById(data_021e5cc4);
    data_021e5cc4 = 0;
    clearUiFlag(FARM_PANEL_PICK_FARM);
}

/* Frees what panel 5 shows, but leaves its task. */
void freeFarmChoiceView(void) {
    struct FarmChoice *choice;

    if (getUiFlag(FARM_PANEL_PICK_FARM) == 0) {
        return;
    }
    choice = findTask(data_021e5cc4);
    if (!(choice->flags & 1)) {
        endSubActor(choice->actor);
    }
    closeWindowAndClear(&choice->window);
    releaseGfxSlot(choice->gfxSlots[1]);
    releaseGfxSlot(choice->gfxSlots[0]);
    closeFarmStatusWindow();
}

/* Whether panel 8 is open. */
s32 isFarmTabsOpen(void) {
    return getUiFlag(FARM_PANEL_TABS);
}

/* Opens panel 8 on the farm with that index. */
void openFarmTabs(s16 farm) {
    struct FarmTabs *tabs;

    tabs          = createTask(&tickFarmTabsTask, 0x10F);
    data_021e5cb4 = getTaskId(tabs);
    tabs->state   = 0;
    tabs->wait    = 0;
    tabs->farm    = farm;
    setUiFlag(FARM_PANEL_TABS);
}

/* The farm tabs panel's task: shows the farm's tabs and pages, waits for a chosen page or leave,
 * and cleans its sprites up. */
void tickFarmTabsTask(void) {
    struct FarmTabs *task;
    struct Window *window;

    task = (struct FarmTabs *) getCurrentTask();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            task->cursorEffect = -1;
            task->farmId       = getFarmIdAt((s8) task->farm);
            task->page         = 0;
            task->gfxSlot      = loadSubFontFileSlot(0x3A, -1, 9);
            task->tab          = -1;
            task->state        = 0xC8;
            break;
        case 0xC8:
            openFarmStatusBySlotMode1(findFarmSlot(task->farmId), task->gfxSlot);
            window       = (struct Window *) getWindow(data_021e5c84);
            task->sprite = createLoopingMainSprite(0x1F7, 0x10, 0xA8, 8, 0, 0, 0, 0);
            setFarmPage(task->farmId, task->page + 3);
            task->result  = -1;
            task->buttons = createButtonGroup(6, 0, onFarmTabsPanelButton);
            addRectButton((s16) ((window->x + 0xC) * 8), (s16) ((window->y + 7) * 8), 0x98, 0x10, 0, task->buttons);
            addRectButton((s16) ((window->x + 0xC) * 8), (s16) ((window->y + 9) * 8), 0x98, 0x10, 0, task->buttons);
            addRectButton((s16) ((window->x + 0xC) * 8), (s16) ((window->y + 0xB) * 8), 0x98, 0x10, 0, task->buttons);
            addRectButton((s16) ((window->x + 0xC) * 8), (s16) ((window->y + 0xD) * 8), 0x98, 0x10, 0, task->buttons);
            addRectButton((s16) ((window->x + 0xC) * 8), (s16) ((window->y + 0xF) * 8), 0x98, 0x20, 0, task->buttons);
            addSpriteButton(task->sprite, 8, task->buttons);
            addRectButton(0x68, 8, 0x18, 0x10, 8, task->buttons);
            addRectButton(0xC8, 8, 0x18, 0x10, 8, task->buttons);
            task->cursorEffect = startSubPaletteBlink(0xAB, 1, 0x7FFF, 0x50, 1, 2, 0x2710);
            task->state        = 0x12C;
            break;
        case 0x12C:
            if (task->result > -1) {
                task->state = 0x2710;
            }
            break;
        case 0x2710:
            closeButtonGroup(task->buttons);
            if (task->cursorEffect != -1) {
                stopSubPaletteEffects(task->cursorEffect);
            }
            freeSubSprite(task->sprite);
            closeFarmStatusWindow();
            releaseGfxSlot(task->gfxSlot);
            endTaskById(data_021e5cb4);
            data_021e5cb4 = 0;
            clearUiFlag(FARM_PANEL_TABS);
            break;
    }
}

/* The handler of panel 8's touch buttons, called with the touched and the
 * selected button: B or button 5 cancels, L and R or buttons 6 and 7 change the
 * farm, and buttons 0 to 4 are the tabs. */
void onFarmTabsPanelButton(s32 touched, s32 selected, void *buttons) {
    u16 keys;
    struct FarmTabs *tabs;
    s32 count;
    s16 hit;

    keys = getPadPressed();
    if (data_021e5ca4 != -1) {
        return;
    }
    tabs  = findTask(data_021e5cb4);
    count = countFarms();
    hit   = getGroupTappedButton(buttons);
    if ((keys & PAD_BUTTON_B) || hit == 5) {
        playSound(3);
        tabs->result = 0;
        return;
    }
    if ((keys & 0x200) /* L */ || hit == 6) {
        playSound(0xD);
        tabs->farm--;
        if (tabs->farm < 0) {
            tabs->farm = count - 1;
        }
        tabs->farmId = getFarmIdAt(tabs->farm);
        drawFarmStatus(tabs->farmId);
        setFarmPage(tabs->farmId, selected + 3);
        return;
    }
    if ((keys & 0x100) /* R */ || hit == 7) {
        playSound(0xD);
        tabs->farm++;
        if (tabs->farm >= count) {
            tabs->farm = 0;
        }
        tabs->farmId = getFarmIdAt(tabs->farm);
        drawFarmStatus(tabs->farmId);
        setFarmPage(tabs->farmId, selected + 3);
        return;
    }
    if (touched != selected || touched >= 5 || tabs->tab == touched) {
        return;
    }
    if (tabs->cursorEffect != -1) {
        stopSubPaletteEffects(tabs->cursorEffect);
        restoreSubPalette(0xAB, 5);
    }
    tabs->cursorEffect = startSubPaletteBlink((s16) (touched + 0xAB), 1, 0x7FFF, 0x50, 1, 2, 10000);
    setFarmPage(tabs->farmId, selected + 3);
    tabs->tab = touched;
}

/* Opens panel 4 on the page of the farm, or turns to it if it is open. */
void openFarmPages(s32 owner, s16 page, s8 palette) {
    struct FarmPages *pages;

    if (getUiFlag(FARM_PANEL_PAGES) != 0) {
        setFarmPage(owner, page);
        return;
    }
    pages          = createTask(&tickFarmPagesTask, 0x10F);
    data_021e5cb8  = getTaskId(pages);
    pages->state   = 0;
    pages->wait    = 0;
    pages->owner   = owner;
    pages->page    = page;
    pages->palette = palette;
    setUiFlag(FARM_PANEL_PAGES);
}
