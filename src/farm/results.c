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
void func_ov005_0227dd28(void) {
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
            func_020ac1f8();
            func_020ac1cc();
            lockMainPalettes();
            lockSubPalettes();
            func_020a3454(5);
            func_020aa340(1, 2);
            func_020aa308(1, 2);
            startMainActorTask();
            func_020a9c40(1, -1, 0xF);
            func_020a9c40(2, -1, 0xF);
            func_020a9c40(5, -1, 0xF);
            func_020a9c40(4, -1, 0xF);
            func_020a9ae0(1, -1, 0xF);
            func_020a9ae0(2, -1, 0xF);
            func_020a9ae0(4, -1, 0xF);
            func_020a9ae0(5, -1, 0xF);
            screen->gfxSlots[0] = func_020aa1a4(0x55, -1, 0xB);
            screen->gfxSlots[1] = func_020aa1a4(0x5C, -1, 9);
            func_02086df4(0x5B, (s32 *) &gfx);
            screen->unk2C   = func_02085f34(&gfx, 3, 0xFFFF, 2, 0, 0, 0x20, 0x18, 0, 0);
            screen->unk2E   = func_02085eac(&gfx, 3, 0xFFFF, 2, 0, 0, 0x20, 0x18, 0, 0);
            screen->results = heapAlloc(sizeof(struct Results), 4);
            func_ov005_0227dad4();
            settleFarmFood(screen->results);
            func_ov005_0227dad8(screen->results);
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
            screen->windows[0] = func_020a91c4(&params);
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
            screen->windows[1] = func_020a91c4(&params);
            func_ov005_0227d9e8(screen->windows[0], screen->windows[1], getFarmIdAt((s8) screen->farm));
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
            openStatsCompare(func_020adc68(), 5, 3, 0);
            screen->wait = 0x10;
            screen->state++;
            break;
        case 0x1F6:
            window = getWindow(screen->windows[0]);
            setSubSpritePos(window->sprites[3], 0xB8, 0x90);
            setSubSpritePos(window->sprites[4], 0x88, 0x190);
            farm = screen->farm;
            func_020adc68();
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
                func_ov005_0227d9e8(screen->windows[0], screen->windows[1], farmId);
            }
            break;
        case 0x258:
            window        = getWindow(screen->windows[0]);
            screen->unk28 = func_020aa220(0x3A, -1, 0);
            func_ov005_0227fbb8(getFarmIdAt((s8) screen->farm), 0, 0, 0xB, 9, 0);
            openGoodsPanel(func_ov005_0227ee2c(), 0, 0);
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
                func_ov005_0227eefc();
                func_ov005_0228c7f0();
                releaseGfxSlot(screen->unk28);
                setSubSpritePos(window->sprites[3], 0xB8, 0x190);
                setSubSpritePos(window->sprites[4], 0x88, 0x190);
                screen->wait  = 8;
                screen->state = 0x2BC;
            } else if ((pressed & PAD_BUTTON_B) || isSpriteTapped(window->sprites[4])) {
                playSound(3);
                func_ov005_0227eefc();
                func_ov005_0228c7f0();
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
                func_ov005_0227ef98(farmId, 0, 0);
                setGoodsPanelGoods(func_ov005_0227ee2c());
                func_ov005_0227d9e8(screen->windows[0], screen->windows[1], farmId);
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
                func_ov005_0227d9e8(screen->windows[0], screen->windows[1], farmId);
            }
            break;
        case 0x320:
            window = getWindow(screen->windows[0]);
            setSubSpriteAnim(window->sprites[2], 4, -1);
            farmId = getFarmIdAt((s8) screen->farm);
            func_ov005_0227c1bc(farmId, entries);
            {
                struct DigimonItem *entry = getDigimonItem(entries[0]);
                func_ov005_0227c4c4(entry == NULL ? -1 : entry->item, 3, 0);
            }
            func_ov005_0227c0c4(farmId, 0, 0, 0xB, 9, 0);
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
                func_ov005_0227c140();
                func_ov005_0227b480();
                setSubSpritePos(window->sprites[3], 0xB8, 0x190);
                setSubSpritePos(window->sprites[4], 0x88, 0x190);
                screen->wait  = 8;
                screen->state = 0x258;
            } else if ((pressed & PAD_BUTTON_B) || isSpriteTapped(window->sprites[4])) {
                playSound(3);
                func_ov005_0227c140();
                func_ov005_0227b480();
                setSubSpritePos(window->sprites[3], 0xB8, 0x190);
                setSubSpritePos(window->sprites[4], 0x88, 0x190);
                screen->wait  = 8;
                screen->state = 0x1F4;
            }
            if (farm != screen->farm && screen->state == 0x321) {
                farmId = getFarmIdAt((s8) screen->farm);
                func_ov005_0227c1bc(farmId, entries);
                {
                    struct DigimonItem *entry = getDigimonItem(entries[0]);
                    func_ov005_0227c184(entry == NULL ? -1 : entry->item);
                }
                func_ov005_0227b4e4(farmId, 0, 0);
                func_ov005_0227d9e8(screen->windows[0], screen->windows[1], farmId);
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
            func_020ac1f8();
            func_020ac1cc();
            break;
    }
}

/* Settles the day's food: keeps the food before, what the farms gathered and
 * what their digimon ate in the results, and adds the difference to the food.
 * Flag 0x3EE is set when the food and what was gathered don't cover what was
 * eaten (func_020a0894). */
void settleFarmFood(struct Results *results) {
    if (func_020a0894() == 0) {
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
        farm = (struct Farm *) getGroupInOrder(i);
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
void func_ov005_0227dad8(struct Results *results) {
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
        farm = (struct Farm *) getGroupInOrder(i);
        if (farm == NULL) {
            break;
        }
        func_ov005_02287df0(rates, farm->id);
        for (j = 0; j < FARM_SLOT_COUNT && farm->digimon[j] != 0; j++) {
            stress                    = 0;
            friendship                = 0;
            digimon                   = getDigimon(farm->digimon[j]);
            results->digimon[count++] = *digimon;
            giveFarmGoodsEffects(farm->id, farm->digimon[j]);
            func_ov005_02288b30(exp, farm->id, farm->digimon[j], rates);
            before = digimon->level;
            digimon->level += gainExp(digimon, exp);
            recordHighestLevel();
            func_0207f9b8(before, digimon->level);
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
            func_020a09c0(farm->digimon[j], (s16) stress);
            func_020a0908(farm->digimon[j], (s16) friendship);
        }
    }
    clearGameFlag(0x3EE);
    results->count = count;
}

/* Does nothing; the results screen calls it twice. */
void func_ov005_0227dad4(void) {}

/* Writes the farm's name and the day in the windows of the results screen. */
void func_ov005_0227d9e8(u8 window, u8 window2, s32 owner) {
    struct Farm *farm;
    struct GfxSlot *gfxSlot;
    u16 text[16];

    farm    = getGroupById(owner);
    gfxSlot = getGfxSlot(((struct Window *) getWindow(window))->gfxSlot);
    func_020a6808(window, 0x12, 1, 9, 2, farm->name, 0, (u8) gfxSlot->palette, 3, 2, 5);
    gfxSlot = getGfxSlot(((struct Window *) getWindow(window2))->gfxSlot);
    formatNumber(func_020a0754(), 3, text, 0);
    func_020a6808(window2, 9, 1, 3, 2, text, 0, (u8) gfxSlot->palette, 3, 2, 9);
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
void func_ov005_0227d914(void) {
    struct Results results;

    func_ov005_0227dad4();
    settleFarmFood(&results);
    func_ov005_0227dad8(&results);
    ageFarmGoods(&results);
}

/* Closes the results screen: frees its backgrounds, windows and graphics, and
 * the results. */
void closeResults(void) {
    struct Results *results;
    struct ResultsScreen *screen;

    screen = findTask(RESULTS_TASK_ID);
    func_0208577c(3, screen->unk2C);
    func_02085710(3, screen->unk2E);
    closeWindowAndClear(&screen->windows[0]);
    closeWindowAndClear(&screen->windows[1]);
    releaseGfxSlot(screen->gfxSlots[0]);
    releaseGfxSlot(screen->gfxSlots[1]);
    func_020a98a8(1);
    func_020a98a8(2);
    func_020a98a8(4);
    func_020a98a8(5);
    func_020a9844(1);
    func_020a9844(2);
    func_020a9844(4);
    func_020a9844(5);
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
