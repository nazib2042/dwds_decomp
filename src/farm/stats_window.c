#include "farm/stats_window.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/sprite/sprite.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/goods_panel.h"
#include "farm/results.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/status_window.h"

/* The task of the stats before and after the day: opens its two windows and
 * draws their statuses, puts the arrows on the stats, and moves to the digimon
 * asked for. */
void tickStatsCompareTask(void) {
    struct StatsCompare *compare;
    struct Window *window;
    struct StatusParams status;
    struct WindowParams params;

    compare = (struct StatsCompare *) getCurrentTask();
    switch (compare->state) {
        case 0:
            compare->gfxSlot = loadMainFontFileSlot(0x3A, -1, compare->palette);
            startMenuDisplaysTask();
            compare->state = 0xC8;
            return;
        case 0xC8:
            params.x      = 0;
            params.y      = 5;
            params.unk8   = 0xF;
            params.unkA   = 0x15;
            params.width  = 0x10;
            params.height = 0x12;
            /* match depends on the argument 0 to getStatusWindowTileCount: it lets the
             * call share the x constant's r0 with the field stores. */
            params.unk14          = ((s32(*)(s32)) getStatusWindowTileCount)(0) + 0x40;
            params.flags          = 0;
            params.gfxSlot        = compare->gfxSlot;
            params.unk10          = 0;
            params.unk12          = 0;
            params.unk16          = 0xFFFF;
            params.unk18          = 0xFFFF;
            params.callback       = NULL;
            compare->beforeWindow = createWindow(&params);
            params.x += 0x10;
            params.unk8          = 0x10;
            compare->afterWindow = createWindow(&params);

            window          = getWindow(compare->beforeWindow);
            status.window   = compare->beforeWindow;
            status.x        = 2;
            status.y        = 6;
            status.unk6     = 2;
            status.unk8     = 2;
            status.digimon  = getDigimonBeforeDay(compare->digimon);
            status.unk10    = (u8) compare->unk2D;
            status.unk12    = (u8) compare->unk2D + 1;
            status.unk14    = (u8) compare->unk2D + 2;
            status.unk16    = (u8) compare->palette + 4;
            status.unk22    = 1;
            status.unk18[0] = 0;
            status.unk18[1] = 0;
            status.unk18[2] = 0;
            status.unk18[3] = 0;
            status.unk18[4] = 0;
            status.unk24    = window->unk2;
            status.unk26    = window->unk8;
            status.unk28    = 2;
            status.unk2A    = 0;
            status.unk2C    = 1;
            drawStatusWindow(0, &status);

            window          = getWindow(compare->afterWindow);
            status.window   = compare->afterWindow;
            status.x        = 1;
            status.y        = 6;
            status.unk6     = 2;
            status.unk8     = 2;
            status.digimon  = getDigimon(compare->digimon);
            status.unk10    = (u8) compare->unk2D;
            status.unk12    = (u8) compare->unk2D + 1;
            status.unk14    = (u8) compare->unk2D + 2;
            status.unk16    = (u8) compare->palette + 4;
            status.unk18[0] = 0;
            status.unk18[1] = 0;
            status.unk18[2] = 0;
            status.unk18[3] = 0;
            status.unk18[4] = 0;
            status.unk22    = 1;
            status.unk24    = window->unk2;
            status.unk26    = window->unk8;
            status.unk28    = 2;
            status.unk2A    = 0;
            status.unk2C    = 1;
            drawStatusWindow(1, &status);

            window->sprites[0] =
                createLoopingSubSprite(0x20E, (s16) ((window->x - 1) * 8), (s16) ((window->y + 8) * 8), 9, 0, 0, 0, 0);
            window->sprites[1] =
                createLoopingSubSprite(0x3D0, (s16) ((window->x + 9) * 8), (s16) ((window->y + 6) * 8 + 0xFE), 9, 0, 0, 0, 0);
            window->sprites[2] =
                createLoopingSubSprite(0x3D0, (s16) ((window->x + 9) * 8), (s16) ((window->y + 8) * 8 + 0xFE), 9, 0, 0, 0, 0);
            window->sprites[3] = createLoopingSubSprite(0x3D0, (s16) ((window->x + 9) * 8),
                                                        (s16) ((window->y + 0xA) * 8 + 0xFE), 9, 0, 0, 0, 0);
            window->sprites[4] = createLoopingSubSprite(0x3D0, (s16) ((window->x + 9) * 8),
                                                        (s16) ((window->y + 0xC) * 8 + 0xFE), 9, 0, 0, 0, 0);
            window->sprites[5] = createLoopingSubSprite(0x3D0, (s16) ((window->x + 9) * 8),
                                                        (s16) ((window->y + 0xE) * 8 + 0xFE), 9, 0, 0, 0, 0);
            window->sprites[6] =
                createLoopingSubSprite(0x3D0, (s16) (window->x * 8), (s16) (window->y * 8 + 0x100), 9, 0, 0, 0, 0);
            window->sprites[7] =
                createLoopingSubSprite(0x3D0, (s16) (window->x * 8), (s16) (window->y * 8 + 0x100), 9, 0, 0, 0, 0);
            window->sprites[8] =
                createLoopingSubSprite(0x3D0, (s16) (window->x * 8), (s16) (window->y * 8 + 0x100), 9, 0, 0, 0, 0);
            compare->state++;
            return;
        case 0xC9:
            showStatsCompare(compare->digimon);
            compare->state = 0x12C;
            return;
        case 0x12C:
            return;
        case 0x2710:
            closeStatsCompare();
            return;
    }
}

/* Closes the stats before and after the day. */
void closeStatsCompare(void) {
    struct StatsCompare *compare;

    compare = findTask(data_021e5cb8);
    freeStatusWindowSprites(0);
    closeStatusWindow(0);
    freeStatusWindowSprites(1);
    closeStatusWindow(1);
    releaseMenuDisplays();
    closeWindowAndClear(&compare->beforeWindow);
    closeWindowAndClear(&compare->afterWindow);
    releaseGfxSlot(compare->gfxSlot);
    endTaskById(data_021e5cb8);
    data_021e5cb8 = 0;
    freeTextBank();
    clearUiFlag(FARM_PANEL_STATS);
}

/* Shows the stats of another digimon before and after the day. Sprites 1 to 8
 * of the window of the stats after are the arrows on the stats that went
 * up. */
void showStatsCompare(s32 digimon) {
    struct StatsCompare *compare;
    struct Window *window;
    struct Digimon *after;
    struct Digimon *before;

    compare = findTask(data_021e5cb8);
    window  = getWindow(compare->afterWindow);
    if (getUiFlag(FARM_PANEL_STATS) == 0) {
        return;
    }
    if (digimon == compare->shown) {
        return;
    }
    compare->shown   = digimon;
    compare->digimon = digimon;
    before           = getDigimonBeforeDay(digimon);
    after            = getDigimon(digimon);
    updateStatusWindow(0, before);
    updateStatusWindow(1, after);
    if (before == NULL || after == NULL) {
        fillWindowMap24(compare->afterWindow, -1, -1, -1, -1, 0xFFFF);
        setWindowSpritePosition(compare->afterWindow, 1, 999, 999);
        setWindowSpritePosition(compare->afterWindow, 2, 999, 999);
        setWindowSpritePosition(compare->afterWindow, 3, 999, 999);
        setWindowSpritePosition(compare->afterWindow, 4, 999, 999);
        setWindowSpritePosition(compare->afterWindow, 5, 999, 999);
        setWindowSpritePosition(compare->afterWindow, 6, 999, 999);
        setWindowSpritePosition(compare->afterWindow, 7, 999, 999);
        setWindowSpritePosition(compare->afterWindow, 8, 999, 999);
        return;
    }
    if (after->attack > before->attack) {
        setMainSpritePos(window->sprites[1], (window->x + 10) * 8, (window->y + 6) * 8 - 2);
    } else {
        setMainSpritePos(window->sprites[1], 999, 999);
    }
    if (after->defense > before->defense) {
        setMainSpritePos(window->sprites[2], (window->x + 10) * 8, (window->y + 8) * 8 - 2);
    } else {
        setMainSpritePos(window->sprites[2], 999, 999);
    }
    if (after->spirit > before->spirit) {
        setMainSpritePos(window->sprites[3], (window->x + 10) * 8, (window->y + 10) * 8 - 2);
    } else {
        setMainSpritePos(window->sprites[3], 999, 999);
    }
    if (after->speed > before->speed) {
        setMainSpritePos(window->sprites[4], (window->x + 10) * 8, (window->y + 12) * 8 - 2);
    } else {
        setMainSpritePos(window->sprites[4], 999, 999);
    }
    if (after->maxLevel > before->maxLevel) {
        setMainSpritePos(window->sprites[5], (window->x + 10) * 8, (window->y + 14) * 8 - 2);
    } else {
        setMainSpritePos(window->sprites[5], 999, 999);
    }
    if (after->maxHp > before->maxHp) {
        setMainSpritePos(window->sprites[6], window->x * 8 + 0x34, window->y * 8 + 0x20);
    } else {
        setMainSpritePos(window->sprites[6], 999, 999);
    }
    if (after->maxMp > before->maxMp) {
        setMainSpritePos(window->sprites[7], window->x * 8 + 0x6C, window->y * 8 + 0x20);
    } else {
        setMainSpritePos(window->sprites[7], 999, 999);
    }
    if (after->level > before->level) {
        setMainSpritePos(window->sprites[8], window->x * 8 + 0x73, window->y * 8 + 0x12);
    } else {
        setMainSpritePos(window->sprites[8], 999, 999);
    }
}
