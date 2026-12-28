#include "farm/results.h"
#include "battle/exp_level_up.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/game_state.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farms.h"
#include "farm/goods_list.h"
#include "farm/goods_panel.h"
#include "farm/goods_placing.h"
#include "farm/item_info.h"
#include "farm/open_results.h"
#include "farm/panel_digimon.h"
#include "farm/results_food.h"
#include "farm/stats_window.h"
#include "field/actors/actor_tasks.h"
#include "nitro/pad.h"

/* The results screen's task: sets up its background, windows and sprites, and
 * steps through the Digimon, goods, food and item pages of the farms. */
void tickResultsScreenTask(void) {
    struct ResultsScreen *screen;
    struct BgGraphics gfx;
    struct WindowParams params;
    struct Window *window;
    u16 pressed;
    s16 farm;
    s8 entries[8];
    s32 farmId;

    screen  = (struct ResultsScreen *) getCurrentTask();
    pressed = getPadPressed();
    if (screen->wait > 0) {
        screen->wait--;
        return;
    }
    switch (screen->state) {
        case 0:
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            lockMainPalettes();
            lockSubPalettes();
            setupDisplayModeScreens(5);
            setMainWindowBackgrounds(1, 2);
            setSubWindowBackgrounds(1, 2);
            startMainActorTask();
            loadMainFontEntry(1, -1, 0xF);
            loadMainFontEntry(2, -1, 0xF);
            loadMainFontEntry(5, -1, 0xF);
            loadMainFontEntry(4, -1, 0xF);
            loadSubFontEntry(1, -1, 0xF);
            loadSubFontEntry(2, -1, 0xF);
            loadSubFontEntry(4, -1, 0xF);
            loadSubFontEntry(5, -1, 0xF);
            screen->gfxSlots[0] = loadSubFontFileSlot(0x55, -1, 0xB);
            screen->gfxSlots[1] = loadSubFontFileSlot(0x5C, -1, 9);
            loadBgGraphicsEntry(0x5B, (s32 *) &gfx);
            screen->unk2C   = loadMainBgLayer(&gfx, 3, 0xFFFF, 2, 0, 0, 0x20, 0x18, 0, 0);
            screen->unk2E   = loadSubBgLayer(&gfx, 3, 0xFFFF, 2, 0, 0, 0x20, 0x18, 0, 0);
            screen->results = heapAlloc(sizeof(struct Results), 4);
            doNothingOnResults();
            settleFarmFood(screen->results);
            processFarmDigimonDay(screen->results);
            ageFarmGoods(screen->results);
            screen->state++;
            break;
        case 1:
            screen->farm       = 0;
            screen->farmCount  = countFarms();
            params.flags       = 3;
            params.x           = 0;
            params.y           = 0;
            params.gfxSlot     = screen->gfxSlots[0];
            params.unk8        = 0;
            params.unkA        = 0x16;
            params.width       = 0x20;
            params.height      = 4;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0xFFFF;
            params.unk16       = 0x12;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            screen->windows[0] = createWindow(&params);
            window             = getWindow(screen->windows[0]);
            window->sprites[0] =
                createLoopingMainSprite(0x1E9, (s16) (window->x + 0x78), (s16) (window->y + 8), 2, 0, 0, 0, 0);
            window->sprites[1] =
                createLoopingMainSprite(0x1E9, (s16) (window->x + 0xD8), (s16) (window->y + 8), 2, 0, 0, 0, 1);
            window->sprites[2] =
                createLoopingMainSprite(0x1F1, (s16) ((window->x + 2) * 8), (s16) ((window->y + 1) * 8), 0, 0, 0, 0, 0);
            window->sprites[3] = createLoopingMainSprite(0x1F0, (s16) ((window->x + 0x16) * 8),
                                                         (s16) ((window->y + 0x12) * 8 + 0x100), 1, 0, 0, 0, 0);
            window->sprites[4] = createLoopingMainSprite(0x1F0, (s16) ((window->x + 0x14) * 8),
                                                         (s16) ((window->y + 0x12) * 8 + 0x100), 1, 0, 0, 0, 1);
            params.flags       = 3;
            params.x           = 0;
            params.y           = 0x12;
            params.gfxSlot     = screen->gfxSlots[1];
            params.unk8        = 0;
            params.unkA        = 0;
            params.width       = 0x20;
            params.height      = 6;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0xFFFF;
            params.unk16       = 6;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            screen->windows[1] = createWindow(&params);
            drawResultsHeader(screen->windows[0], screen->windows[1], getFarmIdAt((s8) screen->farm));
            screen->state++;
            break;
        case 2:
            unlockMainPalettes();
            unlockSubPalettes();
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x300, 0, 0, 4);
            screen->state++;
            break;
        case 3:
            if (isMainPaletteEffectRunning(-1) != 0) {
                return;
            }
            if (isSubPaletteEffectRunning(-1) == 0) {
                screen->state = 0x1F4;
            }
            break;
        case 0x1F4:
            window = getWindow(screen->windows[0]);
            openDigimonList(1, (s16) (screen->farm + 1), 0, 0, 0xB, 2, 0xF0);
            screen->unk34 = 0;
            setSubSpriteAnim(window->sprites[2], 0, -1);
            screen->state++;
            break;
        case 0x1F5:
            getWindow(screen->windows[0]);
            openStatsCompare(getCursorDigimonId(), 5, 3, 0);
            screen->wait = 0x10;
            screen->state++;
            break;
        case 0x1F6:
            window = getWindow(screen->windows[0]);
            setSubSpritePos(window->sprites[3], 0xB8, 0x90);
            setSubSpritePos(window->sprites[4], 0x88, 0x190);
            farm = screen->farm;
            getCursorDigimonId();
            if ((pressed & PAD_BUTTON_A) || isSpriteTapped(window->sprites[3])) {
                playSound(1);
                closeDigimonList();
                closeStatsCompare();
                setSubSpritePos(window->sprites[3], 0xB8, 0x190);
                setSubSpritePos(window->sprites[4], 0x88, 0x190);
                screen->wait  = 8;
                screen->state = 0x320;
            } else if ((pressed & 0x200) || isSpriteTapped(window->sprites[0])) {
                playSound(0xD);
                screen->farm--;
                if (screen->farm < 0) {
                    screen->farm = screen->farmCount - 1;
                }
            } else if ((pressed & 0x100) || isSpriteTapped(window->sprites[1])) {
                playSound(0xD);
                screen->farm++;
                if (screen->farm >= screen->farmCount) {
                    screen->farm = 0;
                }
            }
            if (farm != screen->farm && screen->state == 0x1F6) {
                farmId = getFarmIdAt((s8) screen->farm);
                setDigimonListPage((s16) (screen->farm + 1));
                drawResultsHeader(screen->windows[0], screen->windows[1], farmId);
            }
            break;
        case 0x258:
            window        = getWindow(screen->windows[0]);
            screen->unk28 = loadMainFontFileSlot(0x3A, -1, 0);
            openResultsGoodsList(getFarmIdAt((s8) screen->farm), 0, 0, 0xB, 9, 0);
            openGoodsPanel(getResultsGoodsSelection(), 0, 0);
            setSubSpriteAnim(window->sprites[2], 1, -1);
            screen->wait = 0x10;
            screen->state++;
            break;
        case 0x259:
            window = getWindow(screen->windows[0]);
            setSubSpritePos(window->sprites[3], 0xB8, 0x90);
            setSubSpritePos(window->sprites[4], 0x88, 0x90);
            farm = screen->farm;
            if ((pressed & PAD_BUTTON_A) || isSpriteTapped(window->sprites[3])) {
                playSound(1);
                closeResultsGoodsList();
                closeGoodsPanel();
                releaseGfxSlot(screen->unk28);
                setSubSpritePos(window->sprites[3], 0xB8, 0x190);
                setSubSpritePos(window->sprites[4], 0x88, 0x190);
                screen->wait  = 8;
                screen->state = 0x2BC;
            } else if ((pressed & PAD_BUTTON_B) || isSpriteTapped(window->sprites[4])) {
                playSound(3);
                closeResultsGoodsList();
                closeGoodsPanel();
                releaseGfxSlot(screen->unk28);
                setSubSpritePos(window->sprites[3], 0xB8, 0x190);
                setSubSpritePos(window->sprites[4], 0x88, 0x190);
                screen->wait  = 8;
                screen->state = 0x320;
            } else if ((pressed & 0x200) || isSpriteTapped(window->sprites[0])) {
                playSound(0xD);
                screen->farm--;
                if (screen->farm < 0) {
                    screen->farm = screen->farmCount - 1;
                }
            } else if ((pressed & 0x100) || isSpriteTapped(window->sprites[1])) {
                playSound(0xD);
                screen->farm++;
                if (screen->farm >= screen->farmCount) {
                    screen->farm = 0;
                }
            }
            if (farm != screen->farm && screen->state == 0x259) {
                farmId = getFarmIdAt((s8) screen->farm);
                showResultsGoodsList(farmId, 0, 0);
                setGoodsPanelGoods(getResultsGoodsSelection());
                drawResultsHeader(screen->windows[0], screen->windows[1], farmId);
                screen->wait = 4;
            }
            break;
        case 0x2BC:
            window = getWindow(screen->windows[0]);
            setSubSpriteAnim(window->sprites[2], 2, -1);
            openFarmFoodInfo(getFarmIdAt((s8) screen->farm), 3, 0);
            openFoodWindow(0xB, 0, screen->results);
            screen->wait = 0x10;
            screen->state++;
            break;
        case 0x2BD:
            window = getWindow(screen->windows[0]);
            setSubSpritePos(window->sprites[3], 0xB8, 0x90);
            setSubSpritePos(window->sprites[4], 0x88, 0x90);
            farm = screen->farm;
            if ((pressed & 0x200) || isSpriteTapped(window->sprites[0])) {
                playSound(0xD);
                screen->farm--;
                if (screen->farm < 0) {
                    screen->farm = screen->farmCount - 1;
                }
            } else if ((pressed & 0x100) || isSpriteTapped(window->sprites[1])) {
                playSound(0xD);
                screen->farm++;
                if (screen->farm >= screen->farmCount) {
                    screen->farm = 0;
                }
            }
            if ((pressed & PAD_BUTTON_A) || isSpriteTapped(window->sprites[3])) {
                playSound(1);
                closeFarmFoodInfo();
                closeFoodWindow();
                setSubSpritePos(window->sprites[3], 0xB8, 0x190);
                setSubSpritePos(window->sprites[4], 0x88, 0x190);
                screen->wait  = 8;
                screen->state = 10000;
            } else if ((pressed & PAD_BUTTON_B) || isSpriteTapped(window->sprites[4])) {
                playSound(3);
                closeFarmFoodInfo();
                closeFoodWindow();
                setSubSpritePos(window->sprites[3], 0xB8, 0x190);
                setSubSpritePos(window->sprites[4], 0x88, 0x190);
                screen->wait  = 8;
                screen->state = 0x258;
            }
            if (farm != screen->farm && screen->state == 0x2BD) {
                farmId = getFarmIdAt((s8) screen->farm);
                setFarmFoodInfoFarm(farmId);
                drawResultsHeader(screen->windows[0], screen->windows[1], farmId);
            }
            break;
        case 0x320:
            window = getWindow(screen->windows[0]);
            setSubSpriteAnim(window->sprites[2], 4, -1);
            farmId = getFarmIdAt((s8) screen->farm);
            collectFarmItemEntries(farmId, entries);
            {
                struct DigimonItem *entry = getDigimonItem(entries[0]);
                openItemInfo(entry == NULL ? -1 : entry->item, 3, 0);
            }
            openItemList(farmId, 0, 0, 0xB, 9, 0);
            screen->wait = 0x10;
            screen->state++;
            break;
        case 0x321:
            window = getWindow(screen->windows[0]);
            setSubSpritePos(window->sprites[3], 0xB8, 0x90);
            setSubSpritePos(window->sprites[4], 0x88, 0x90);
            farm = screen->farm;
            if ((pressed & 0x200) || isSpriteTapped(window->sprites[0])) {
                playSound(0xD);
                screen->farm--;
                if (screen->farm < 0) {
                    screen->farm = screen->farmCount - 1;
                }
            } else if ((pressed & 0x100) || isSpriteTapped(window->sprites[1])) {
                playSound(0xD);
                screen->farm++;
                if (screen->farm >= screen->farmCount) {
                    screen->farm = 0;
                }
            }
            if ((pressed & PAD_BUTTON_A) || isSpriteTapped(window->sprites[3])) {
                playSound(1);
                closeItemInfo();
                closeFarmItemList();
                setSubSpritePos(window->sprites[3], 0xB8, 0x190);
                setSubSpritePos(window->sprites[4], 0x88, 0x190);
                screen->wait  = 8;
                screen->state = 0x258;
            } else if ((pressed & PAD_BUTTON_B) || isSpriteTapped(window->sprites[4])) {
                playSound(3);
                closeItemInfo();
                closeFarmItemList();
                setSubSpritePos(window->sprites[3], 0xB8, 0x190);
                setSubSpritePos(window->sprites[4], 0x88, 0x190);
                screen->wait  = 8;
                screen->state = 0x1F4;
            }
            if (farm != screen->farm && screen->state == 0x321) {
                farmId = getFarmIdAt((s8) screen->farm);
                collectFarmItemEntries(farmId, entries);
                {
                    struct DigimonItem *entry = getDigimonItem(entries[0]);
                    updateItemDescription(entry == NULL ? -1 : entry->item);
                }
                showItemList(farmId, 0, 0);
                drawResultsHeader(screen->windows[0], screen->windows[1], farmId);
            }
            break;
        case 10000:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
            screen->state++;
            break;
        case 10001:
            if (isMainPaletteEffectRunning(-1) != 0) {
                return;
            }
            if (isSubPaletteEffectRunning(-1) != 0) {
                return;
            }
            freeTextBank();
            closeResults();
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            break;
    }
}

/* Settles the day's food: keeps the food before, what the farms gathered and
 * what their digimon ate in the results, and adds the difference to the food.
 * Flag 0x3EE is set when the food and what was gathered don't cover what was
 * eaten (isFoodSufficient). */
void settleFarmFood(struct Results *results) {
    if (isFoodSufficient() == 0) {
        setGameFlag(0x3EE);
    } else {
        clearGameFlag(0x3EE);
    }
    results->food     = addFood(0);
    results->consumed = getFoodConsumed();
    results->produced = getFoodProduced();
    addFood(results->produced - results->consumed);
}

/* Ages the goods of every farm by a day: counts their unkE up to 99 and grows
 * them toward their next stage. */
void ageFarmGoods(struct Results *results) {
    s32 i;
    s32 j;
    struct Farm *farm;
    struct FarmGoods *goods;

    for (i = 0; i < FARM_COUNT; i++) {
        farm = (struct Farm *) getFarmInOrder(i);
        if (farm == NULL) {
            return;
        }
        for (j = 0; j < FARM_SLOT_COUNT && farm->goods[j] != 0; j++) {
            goods = findFarmGoods(farm->goods[j]);
            goods->unkE++;
            if (goods->unkE > 99) {
                goods->unkE = 99;
            }
            growFarmGoods(farm->goods[j]);
        }
    }
}

/* Records the farms' digimon as they were before the day, gives them their
 * goods' effects and daily EXP, and changes their stress and friendship. */
void processFarmDigimonDay(struct Results *results) {
    s32 i;
    s32 j;
    s32 count;
    s32 stress;
    s32 friendship;
    struct Digimon *digimon;
    struct Farm *farm;
    s32 exp[9];
    s32 rates[9];
    s16 before;

    count = 0;
    for (i = 0; i < FARM_COUNT; i++) {
        farm = (struct Farm *) getFarmInOrder(i);
        if (farm == NULL) {
            break;
        }
        computeFarmGrowthRates(rates, farm->id);
        for (j = 0; j < FARM_SLOT_COUNT && farm->digimon[j] != 0; j++) {
            stress                    = 0;
            friendship                = 0;
            digimon                   = getDigimon(farm->digimon[j]);
            results->digimon[count++] = *digimon;
            giveFarmGoodsEffects(farm->id, farm->digimon[j]);
            applyFarmGrowthRatesToExp(exp, farm->id, farm->digimon[j], rates);
            before = digimon->level;
            digimon->level += gainExp(digimon, exp);
            recordHighestLevel();
            addLevelUpScore(before, digimon->level);
            stress -= 30;
            if (getGameFlag(0x3EE) != 0) {
                stress += 30;
                friendship -= 10;
            }
            if ((digimon->flags & 0xC00) == 0) {
                digimon->flags += 0x4000;
                if ((digimon->flags & 0xC000) == 0) {
                    friendship -= 2;
                }
            }
            addDigimonUnk72(farm->digimon[j], (s16) stress);
            addDigimonUnk70(farm->digimon[j], (s16) friendship);
        }
    }
    clearGameFlag(0x3EE);
    results->count = count;
}

/* Does nothing; the results screen calls it twice. */
void doNothingOnResults(void) {}

/* Writes the farm's name and the day in the windows of the results screen. */
void drawResultsHeader(u8 window, u8 window2, s32 owner) {
    struct Farm *farm;
    struct GfxSlot *gfxSlot;
    u16 text[16];

    farm    = getFarmById(owner);
    gfxSlot = getGfxSlot(((struct Window *) getWindow(window))->gfxSlot);
    drawWindowTextBg3(window, 0x12, 1, 9, 2, farm->name, 0, (u8) gfxSlot->palette, 3, 2, 5);
    gfxSlot = getGfxSlot(((struct Window *) getWindow(window2))->gfxSlot);
    formatNumber(getDay(), 3, text, 0);
    drawWindowTextBg3(window2, 9, 1, 3, 2, text, 0, (u8) gfxSlot->palette, 3, 2, 9);
}

/* Whether the results are on screen. */
s32 isResultsOpen(void) {
    if (RESULTS_TASK_ID != 0xFFFF) {
        return 1;
    }
    return 0;
}

/* The results of the results screen. */
struct Results *getResults(void) {
    struct ResultsScreen *screen = findTask(RESULTS_TASK_ID);

    return screen->results;
}

/* The digimon as it was before the day ended, or NULL if it is in no farm. */
struct Digimon *getDigimonBeforeDay(s32 digimon) {
    s32 i;
    struct Results *results;

    results = getResults();
    for (i = 0; i < results->count; i++) {
        if (digimon == results->digimon[i].id) {
            break;
        }
    }
    if (i == results->count) {
        return NULL;
    }
    return &results->digimon[i];
}

/* Runs the farm day's results: settles the food, records the digimon and ages
 * the goods. */
void runFarmDayResults(void) {
    struct Results results;

    doNothingOnResults();
    settleFarmFood(&results);
    processFarmDigimonDay(&results);
    ageFarmGoods(&results);
}

/* Closes the results screen: frees its backgrounds, windows and graphics, and
 * the results. */
void closeResults(void) {
    struct Results *results;
    struct ResultsScreen *screen;

    screen = findTask(RESULTS_TASK_ID);
    popMainVramToMark(3, screen->unk2C);
    popSubVramToMark(3, screen->unk2E);
    closeWindowAndClear(&screen->windows[0]);
    closeWindowAndClear(&screen->windows[1]);
    releaseGfxSlot(screen->gfxSlots[0]);
    releaseGfxSlot(screen->gfxSlots[1]);
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(2);
    releaseMainGfxSlotsWithFile(4);
    releaseMainGfxSlotsWithFile(5);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(4);
    releaseSubGfxSlotsWithFile(5);
    endMainActorTask();
    results = screen->results;
    heapFree(results);
    freeTextBank();
    endTaskById(RESULTS_TASK_ID);
    RESULTS_TASK_ID = 0xFFFF;
}

/* Opens the "Food Information" windows of the farm with the id owner. */
void openFarmFoodInfo(s32 owner, s8 unk28, s16 unk2A) {
    struct FarmFoodInfo *balance;

    balance             = createTask(&tickFarmFoodInfo, 0x10F);
    data_ov005_022a1d18 = getTaskId(balance);
    balance->state      = 0;
    balance->wait       = 0;
    balance->owner      = owner;
    balance->unk28      = unk28;
    balance->unk2A      = unk2A;
}
