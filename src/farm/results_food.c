#include "farm/results_food.h"
#include "engine/data.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/goods_list.h"
#include "farm/goods_panel.h"
#include "farm/results.h"
#include "farm/stats_window.h"

/* The task of the "Food Information" windows: sets up its graphics and
 * windows, draws the farm's food information, and closes on state 10000. */
void tickFarmFoodInfo(void) {
    struct FarmFoodInfo *balance;
    struct WindowParams params;
    struct Rect rect;

    balance = (struct FarmFoodInfo *) getCurrentTask();
    if (balance->wait > 0) {
        balance->wait--;
        return;
    }
    switch (balance->state) {
        case 0:
            loadMainFontEntry(2, -1, 0xF);
            balance->gfxSlot = loadMainFontFileSlot(0x3A, -1, 0xB);
            balance->state++;
            return;
        case 1:
            params.flags            = 0;
            params.x                = 4;
            params.y                = 1;
            params.gfxSlot          = balance->gfxSlot;
            params.unk8             = 0;
            params.unkA             = 0x27;
            params.width            = 0x18;
            params.height           = 3;
            params.unk10            = 0;
            params.unk12            = 0;
            params.unk14            = 0x48;
            params.unk16            = 0xFFFF;
            params.unk18            = 0xFFFF;
            params.callback         = NULL;
            balance->window         = createWindow(&params);
            params.flags            = 0;
            params.x                = 7;
            params.y                = 4;
            params.gfxSlot          = balance->gfxSlot;
            params.unk8             = 0xE;
            params.unkA             = 0x2A;
            params.width            = 0x12;
            params.height           = 0x14;
            params.unk10            = 0;
            params.unk12            = 0;
            params.unk14            = 0x168;
            params.unk16            = 0xFFFF;
            params.unk18            = 0xFFFF;
            params.callback         = NULL;
            balance->consumedWindow = createWindow(&params);
            rect.x                  = 0x20;
            rect.y                  = 0x3D;
            rect.width              = 0x12;
            rect.height             = 2;
            drawWindowFrame20(balance->consumedWindow, balance->gfxSlot, rect, 0, 5);
            drawFarmFoodInfo(balance->window, balance->consumedWindow, balance->owner);
            balance->state = 0x12C;
            return;
        case 0x12C:
            return;
        case 10000:
            closeFarmFoodInfo();
            return;
    }
}

/* Draws a farm's "Food Information": the farm's name, the food it gathers a
 * day, and by stage how many digimon it has, what they eat and the food each
 * stage takes from the farm. */
void drawFarmFoodInfo(u8 window, u8 consumedWindow, s32 owner) {
    s32 counts[6];
    u16 text[0x40];
    s32 amount;
    s32 i;

    setTextArg(0, ((struct Farm *) getFarmById(owner))->name);
    drawWindowText(window, 3, 0, 0x13, 2, getFarmText(0xCC), 0, 2, 4);
    formatSignedNumberText(getFarmFoodProduced(owner), 6, text);
    setTextArg(0, text);
    drawWindowText(consumedWindow, 2, 3, 0xE, 2, getFarmText(0x2A), 0, 2, 0);
    drawWindowText(consumedWindow, 2, 6, 0xE, 2, getFarmText(0xCE), 0x1C, 2, 0);
    countFarmDigimonByStage(owner, counts, 0);
    for (i = 0; i < 5; i++) {
        amount = counts[i] * FOOD_PER_STAGE[i];
        formatNumber(counts[i], 1, text, 0);
        setTextArg(0, text);
        formatSignedNumberText(-amount, 6, text);
        setTextArg(1, text);
        drawWindowText(consumedWindow, 2, i * 2 + 8, 8, 2, getFarmText((s16) (i + 0x2C)), i * 0x20 + 0x38, 2, 0);
        text[0] = 0xFFF1;
        text[1] = 0xFFFF;
        drawWindowText(consumedWindow, 0xB, i * 2 + 8, 6, 2, text, i * 0x20 + 0x48, 2, 8);
    }
}

/* Closes the "Food Information" windows. */
void closeFarmFoodInfo(void) {
    struct FarmFoodInfo *balance;

    balance = findTask(data_ov005_022a1d18);
    closeWindowAndClear(&balance->window);
    closeWindowAndClear(&balance->consumedWindow);
    releaseGfxSlot(balance->gfxSlot);
    releaseMainGfxSlotsWithFile(2);
    endTaskById(data_ov005_022a1d18);
    freeTextBank();
    data_ov005_022a1d18 = 0;
}

/* Turns the "Food Information" windows to the farm with the id owner. */
void setFarmFoodInfoFarm(s32 owner) {
    struct FarmFoodInfo *balance;

    balance        = findTask(data_ov005_022a1d18);
    balance->owner = owner;
    drawFarmFoodInfo(balance->window, balance->consumedWindow, balance->owner);
}

/* Opens the window of the food of the results. */
void openFoodWindow(s8 unk24, s16 unk26, struct Results *results) {
    struct FoodWindow *foodWindow;

    foodWindow          = createTask(&tickFoodWindowTask, 0x10E);
    data_ov005_022a1d30 = getTaskId(foodWindow);
    foodWindow->state   = 0;
    foodWindow->wait    = 0;
    foodWindow->unk24   = unk24;
    foodWindow->unk26   = unk26;
    foodWindow->results = results;
}

/* The task of the window of the food of the results: sets up its graphics,
 * window, food icon and texts, and closes on state 10000. */
void tickFoodWindowTask(void) {
    struct FoodWindow *foodWindow;
    struct Window *window;
    struct WindowParams params;

    foodWindow = (struct FoodWindow *) getCurrentTask();
    if (foodWindow->wait > 0) {
        foodWindow->wait--;
        return;
    }
    switch (foodWindow->state) {
        case 0:
            loadSubFontEntry(2, -1, 0xF);
            foodWindow->gfxSlot = loadSubFontFileSlot(0x55, -1, 0xB);
            foodWindow->state++;
            return;
        case 1:
            params.flags       = 1;
            params.x           = 2;
            params.y           = 4;
            params.gfxSlot     = foodWindow->gfxSlot;
            params.unk8        = 0;
            params.unkA        = 0x1B;
            params.width       = 0x1C;
            params.height      = 0xE;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0x1A4;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            foodWindow->window = createWindow(&params);
            window             = getWindow(foodWindow->window);
            window->sprites[0] =
                createLoopingMainSprite(0x1F1, (s16) ((window->x + 3) * 8), (s16) ((window->y + 0xB) * 8), 0, 0, 0, 0, 3);
            drawFoodWindow(foodWindow->window, foodWindow->results);
            foodWindow->state = 0x12C;
            return;
        case 0x12C:
            return;
        case 10000:
            closeFarmFoodInfo();
            return;
    }
}

/* Writes FARM_TEXTS 0xCD in the window: the food before, what the farms
 * gathered, what their digimon ate and the food after, which stays within 0
 * and 999999 as the food does. */
void drawFoodWindow(u8 window, struct Results *results) {
    u16 text[0x40];
    s32 after;
    s32 consumed;
    s32 produced;
    s32 food;

    food     = results->food;
    produced = results->produced;
    consumed = results->consumed;
    after    = food + produced - consumed;
    if (after < 0) {
        after = 0;
    }
    if (after > 999999) {
        after = 999999;
    }
    formatNumber(food, 6, text, 0);
    setTextArg(0, text);
    formatSignedNumberText(produced, 6, text);
    setTextArg(1, text);
    formatSignedNumberText(-consumed, 6, text);
    setTextArg(2, text);
    formatNumber(after, 6, text, 0);
    setTextArg(3, text);
    drawWindowText(window, 3, 1, 0x1C, 0xF, getFarmText(0xCD), 0, 2, 1);
}

/* Closes the window of the food of the results. */
void closeFoodWindow(void) {
    struct FoodWindow *foodWindow;

    foodWindow = findTask(data_ov005_022a1d30);
    closeWindowAndClear(&foodWindow->window);
    releaseGfxSlot(foodWindow->gfxSlot);
    releaseSubGfxSlotsWithFile(2);
    endTaskById(data_ov005_022a1d30);
    freeTextBank();
    data_ov005_022a1d30 = 0;
}

/* Opens the stats of a digimon before and after the results, or shows the
 * given digimon's if they are open. */
void openStatsCompare(s32 digimon, s8 palette, s8 unk2D, s16 unk2E) {
    struct StatsCompare *compare;

    if (getUiFlag(FARM_PANEL_STATS) != 0) {
        showStatsCompare(digimon);
        return;
    }
    compare          = createTask(&tickStatsCompareTask, 0x10F);
    data_021e5cb8    = getTaskId(compare);
    compare->state   = 0;
    compare->wait    = 0;
    compare->digimon = digimon;
    compare->shown   = 0;
    compare->palette = palette;
    compare->unk2D   = unk2D;
    compare->unk2E   = unk2E;
    setUiFlag(FARM_PANEL_STATS);
}
