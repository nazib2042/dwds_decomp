#include "farm/farm_commands.h"
#include "eggs/egg_hatch.h"
#include "eggs/family_tree.h"
#include "eggs/family_tree_sprites.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/game_state.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "farm/checks.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farm_screen.h"
#include "farm/farm_task.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/goods_placing.h"
#include "farm/open_pick_farm.h"
#include "farm/panel_digimon.h"
#include "farm/panel_pages.h"
#include "farm/panel_pick_farm.h"
#include "field/actors/actor_tasks.h"
#include "field/map/map.h"
#include "link/farm_visit.h"
#include "menus/farm_stats/stats_open.h"
#include "nitro/gx.h"
#include "title/title_menu.h"

/* The task that picks a Digimon for the farm, checks it, runs the menu of
 * what to do with it and opens the screen of what was picked. */
void tickFarmCommandTask(void) {
    struct FarmCommandTask *task;

    task = (struct FarmCommandTask *) getCurrentTask();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            task->scroll = 0;
            task->cursor = 0;
            task->state  = 100;
            /* fallthrough */
        case 100:
            setSubWindowBackgrounds(0, 1);
            openDigimonList(task->sort, task->page, task->scroll, task->cursor, 9, 9, (task->flags & 1) ? 0x41 : 0);
            task->state++;
            break;
        case 101:
            openFarmDigimonPanelById(getCursorDigimonId(), 9, 0);
            task->state = 300;
            break;
        case 300: {
            struct Digimon *digimon;
            u16 status;
            s32 menu;

            task->digimon = getChosenDigimon();
            task->sort    = getDigimonListSort();
            task->page    = getDigimonListTabPage();
            task->scroll  = getDigimonListScroll();
            task->cursor  = getDigimonListCursor();
            if (task->digimon == 0) {
                return;
            }
            /* match depends on switching on the digimon for its -1 case: as
             * an if, the compiler if-converts the state and wait stores. */
            switch (task->digimon) {
                case -1:
                    task->state = 10000;
                    task->wait  = 2;
                    return;
                default:
                    digimon = (struct Digimon *) getDigimon(task->digimon);
                    status  = getDigimonStatusBits(digimon);
                    if (task->flags & 2) {
                        if (status & 6) {
                            menu = 9;
                        } else {
                            menu = 7;
                        }
                    } else {
                        if (status & 6) {
                            menu = 8;
                        } else {
                            menu = 0;
                        }
                    }
                    /* match depends on the u16 cast: the binary zero-extends
                     * the menu index. */
                    openMenu((u16) menu, 0, 0xE, 8, 0);
                    task->state = 500;
                    break;
            }
            break;
        }
        case 500: {
            s32 result;

            result = getMenuResult();
            if (result > -1 && result < 9999 && (task->flags & 2) != 0 && result == 0) {
                result = 4;
            }
            switch (result) {
                case 0:
                    setMenuChoices(1, 0);
                    task->state = 600;
                    break;
                case 1:
                    task->state = 700;
                    break;
                case 2:
                    task->state = 800;
                    break;
                case 3:
                case 9999:
                    closeMenu();
                    restartDigimonList();
                    task->state = 300;
                    break;
                case 4:
                    task->state = 1400;
                    break;
            }
            break;
        }
        case 600: {
            s32 result;

            result = getMenuResult();
            switch (result) {
                case 0:
                    task->check = checkDigimonCanJoinParty(task->digimon);
                    if (task->check == 1) {
                        task->state = 900;
                    } else {
                        task->state = 1300;
                    }
                    break;
                case 1:
                    task->check = checkDigimonCanMoveToFarm(task->digimon);
                    if (task->check == 1) {
                        task->state = 1000;
                    } else {
                        task->state = 1300;
                    }
                    break;
                case 2:
                    task->check = checkDigimonCanMoveElsewhere(task->digimon);
                    if (task->check == 1) {
                        task->state = 1100;
                    } else {
                        task->state = 1300;
                    }
                    break;
                case 3:
                case 9999:
                    setMenuChoices(0, 0);
                    task->state = 500;
                    break;
            }
            break;
        }
        case 700:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
            task->state++;
            break;
        case 701:
            if (isMainPaletteEffectRunning(-1) != 0) {
                break;
            }
            if (isSubPaletteEffectRunning(-1) != 0) {
                break;
            }
            closeMenu();
            closeDigimonList();
            closeFarmDigimonPanel();
            if (task->flags & 2) {
                freeFarmVisitScreen();
            } else {
                releaseFarmScreenGraphics();
            }
            freeTextBank();
            endMainActorTask();
            endSubActorTask();
            stopSubMapTask();
            freeFarmMapBackground();
            task->state++;
            break;
        case 702:
            loadOverlay(3);
            loadOverlay(5);
            openStatsScreen(getDigimon(task->digimon));
            task->state++;
            break;
        case 703:
            if (isStatsScreenClosed() != 1) {
                break;
            }
            loadOverlay(2);
            loadOverlay(4);
            REG_POWCNT1 |= REG_POWCNT1_DSEL_MASK;
            setupDisplayModeScreens(4);
            setupDisplayModeScreens(2);
            if (task->flags & 2) {
                initFamilyTreeGfx();
            } else {
                initFarmScreenFonts();
            }
            startMainActorTask();
            startSubMap();
            startSubActorTask();
            setMainWindowBackgrounds(1, 2);
            setSubWindowBackgrounds(0, 1);
            task->state++;
            break;
        case 704: {
            struct FarmVisitTask *visit;
            struct FarmTaskState *parent;

            if (task->flags & 2) {
                visit = (struct FarmVisitTask *) findTask(data_021da408);
                loadFarmMapBackground();
                visit->gfxSlot = loadMainFontFileSlot(0x3A, -1, 0);
                placeOtherDsFarmOnSubScreen(visit->farmId, visit->x, visit->y);
                createVisitFarmGoodsActors(visit->farmId);
            } else {
                parent = (struct FarmTaskState *) findTask(FARM_TASK_ID);
                loadFarmMapBackground();
                setupSubFarmMap(parent->slot, parent->unk28, parent->unk2A);
                createGoodsSubActors((s8) parent->slot);
            }
            playBgm(0x15);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x300, 0, 0, 4);
            task->state++;
            break;
        }
        case 705:
            if (isMainPaletteEffectRunning(-1) != 0) {
                break;
            }
            if (isSubPaletteEffectRunning(-1) != 0) {
                break;
            }
            if (task->flags & 2) {
                createVisitFarmDigimonActors(((struct FarmVisitTask *) findTask(data_021da408))->farmId);
            } else {
                createFarmDigimonSubActors((s8) ((struct FarmTaskState *) findTask(FARM_TASK_ID))->slot);
            }
            task->state = 100;
            break;
        case 800: {
            u16 status;

            closeMenu();
            status = getDigimonStatusBitsById(task->digimon);
            if (status & 0x10) {
                task->choice = 2;
            } else if (status & 6) {
                task->choice = 1;
            } else {
                task->choice = 0;
            }
            task->wait = 8;
            task->state++;
            break;
        }
        case 801:
            task->check = checkDigimonCanDelete(task->digimon);
            if (task->check != 1) {
                task->state = 1300;
                break;
            }
            setTextArg(0, getDigimonName(task->digimon));
            /* match depends on the u16 cast: the binary zero-extends the
             * choice's first text id for openFarmMessage. */
            openFarmMessage((u16) data_02137864[task->choice][0], 1, -1, 0xD, 8, 0);
            task->state++;
            break;
        case 802:
            switch (getMessageWindowResult()) {
                case 0:
                    task->state++;
                    break;
                case 1:
                    task->state = 850;
                    break;
            }
            break;
        case 803:
            setTextArg(0, getDigimonName(task->digimon));
            showFarmMessageWindowText(data_02137864[task->choice][1], 1, 0);
            task->state++;
            break;
        case 804:
            switch (getMessageWindowResult()) {
                case 0:
                    task->state++;
                    break;
                case 1:
                    task->state = 850;
                    break;
            }
            break;
        case 805:
            setTextArg(0, getDigimonName(task->digimon));
            showFarmMessageWindowText(data_02137864[task->choice][2], 1, 0);
            task->state++;
            break;
        case 806:
            switch (getMessageWindowResult()) {
                case 0:
                    task->wait = 0x40;
                    playSound(0x26);
                    task->state++;
                    break;
                case 1:
                    task->state = 850;
                    break;
            }
            break;
        case 807: {
            struct Digimon *digimon;
            u16 status;

            setTextArg(0, getDigimonName(task->digimon));
            showFarmMessageWindowText(data_02137864[task->choice][3], 1, 2);
            digimon = (struct Digimon *) getDigimon(task->digimon);
            status  = getDigimonStatusBits(digimon);
            if ((status & 0x16) == 0) {
                addSpeciesThirdCount(digimon->species, 0x64);
            }
            if (status & 6) {
                freeDigimonRecord(findDigimonIdWithStatusMask(2));
                clearDigimonStatusBits(NULL, 4);
            } else {
                freeDigimonRecord(task->digimon);
            }
            task->state++;
            break;
        }
        case 808: {
            s32 result;

            result = getMessageWindowResult();
            if (result > -1) {
                closeMessageWindow();
                task->state++;
            }
            break;
        }
        case 809:
            resumeDigimonListPage();
            if ((task->flags & 2) == 0) {
                rebuildFarmDigimonActors();
            }
            task->state = 300;
            break;
        case 840: {
            s32 result;

            result = getMessageWindowResult();
            if (result > -1) {
                task->state = 850;
            }
            break;
        }
        case 850:
            closeMessageWindow();
            restartDigimonList();
            task->state = 300;
            break;
        case 900:
            closeMenu();
            task->wait = 8;
            task->state++;
            break;
        case 901:
            setTextArg(0, getDigimonName(task->digimon));
            openFarmMessage(0x4E, 0, -1, 0xD, 8, 0);
            task->state++;
            break;
        case 902: {
            s32 result;

            result = getMessageWindowResult();
            if (result == -1) {
                break;
            }
            switch (result) {
                case 0:
                    closeMessageWindow();
                    closeDigimonList();
                    removeFarmDigimon(task->digimon);
                    addDigimonToParty(task->digimon);
                    rebuildFarmDigimonActors();
                    task->state = 0;
                    break;
                case 1:
                    closeMessageWindow();
                    restartDigimonList();
                    task->state = 300;
                    break;
            }
            break;
        }
        case 1000:
            closeMenu();
            closeDigimonList();
            closeFarmDigimonPanel();
            task->state++;
            break;
        case 1001:
            openFarmChoice(task->digimon, 4);
            task->state++;
            break;
        case 1002:
            if (isFarmChoiceOpen() != 0) {
                break;
            }
            rebuildFarmDigimonActors();
            task->state = 0;
            break;
        case 1100:
            closeMenu();
            task->wait = 8;
            task->state++;
            break;
        case 1101:
            setTextArg(0, getDigimonName(task->digimon));
            openFarmMessage(0x42, 0, -1, 0xD, 8, 0);
            task->state++;
            break;
        case 1102:
            switch (getMessageWindowResult()) {
                case 0:
                    if (getDigimonPartySlot(task->digimon) != -1) {
                        task->state = 1110;
                    } else {
                        task->state = 1120;
                    }
                    break;
                case 1:
                    task->state = 1150;
                    break;
            }
            break;
        case 1110:
            showFarmMessageWindowText(0x3B, 0, 0);
            task->state++;
            break;
        case 1111:
            switch (getMessageWindowResult()) {
                case 0:
                    removeDigimonFromPartyWithReserve(task->digimon);
                    removeFarmDigimon(task->digimon);
                    task->state = 1130;
                    break;
                case 1:
                    task->state = 1150;
                    break;
            }
            break;
        case 1120:
            removeDigimonFromPartyWithReserve(task->digimon);
            removeFarmDigimon(task->digimon);
            task->state = 1130;
            break;
        case 1130:
            refreshDigimonList();
            setTextArg(0, getDigimonName(task->digimon));
            showFarmMessageWindowText(0x3D, 0, 2);
            task->state++;
            break;
        case 1131:
            if (getMessageWindowResult() <= -1) {
                break;
            }
            closeMessageWindow();
            closeDigimonList();
            rebuildFarmDigimonActors();
            task->state = 0;
            break;
        case 1150:
            closeMessageWindow();
            restartDigimonList();
            task->state = 300;
            break;
        case 1300:
            closeMenu();
            task->state++;
            break;
        case 1301:
            playSound(4);
            setTextArg(0, getDigimonName(task->digimon));
            /* match depends on the cast to a function returning void *:
             * lookupFarmErrorText is declared void, but it leaves getFarmText's
             * pointer in r0. */
            openMessage(((void *(*) (s32)) lookupFarmErrorText)(task->check), 0, 0xD, 8, 2);
            task->state++;
            break;
        case 1302: {
            s32 result;

            result = getMessageWindowResult();
            if (result == -1) {
                break;
            }
            closeMessageWindow();
            task->state++;
            break;
        }
        case 1303:
            restartDigimonList();
            task->state = 300;
            break;
        case 1400:
            closeMenu();
            closeDigimonList();
            closeFarmDigimonPanel();
            freeFarmVisitGoodsSprites();
            task->state++;
            break;
        case 1401:
            openFamilyTree(getDigimon(task->digimon), 5, 9, 0, 0, 1);
            task->state++;
            break;
        case 1402:
            if (isFamilyTreeActive() == 1) {
                break;
            }
            createVisitFarmDigimonActors(((struct FarmVisitTask *) findTask(data_021da408))->farmId);
            task->state++;
            break;
        case 1403:
            task->state = 100;
            break;
        case 10000:
            closeFarmDigimonPanel();
            closeDigimonList();
            task->state++;
            break;
        case 10001:
            if (task->flags & 1) {
                openFarmPages(0, 1, 0);
            }
            endTask(task);
            data_021e5cb4 = 0;
            data_021e5ca4 = 0;
            break;
    }
}

/* The id of the first record whose getDigimonStatusBits bits have any of mask's. */
s32 findDigimonIdWithStatusMask(s32 mask) {
    s32 i;
    struct Digimon *digimon;

    for (i = 0; i < 40; i++) {
        digimon = getDigimonAt(i);
        if (digimon->id != 0 && (mask & getDigimonStatusBits(digimon))) {
            return digimon->id;
        }
    }
    return 0;
}

/* Starts the farm's main task (tickFarmTask) on the farm in the slot;
 * cmdRestoreBgm starts it on the first farm in the order. */
void startFarmTask(s16 slot) {
    struct FarmTask *task = createTask(tickFarmTask, 0x10F);

    FARM_TASK_ID = getTaskId(task);
    task->state  = 0;
    task->slot   = slot;
}
