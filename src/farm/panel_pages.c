#include "farm/panel_pages.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/sprite/sprite.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/exit_question.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/panel_digimon.h"
#include "farm/panel_status.h"

/* Panel 4's task: sets up its windows and footer icon, and draws the page of
 * the farm's digimon, goods, food, items, EXP or growth rates. */
void tickFarmPagesTask(void) {
    struct FarmPages *pages;
    struct Window *window;
    struct Farm *farm;
    struct FarmKind *kind;
    struct FarmGoods *goods;
    struct Digimon *digimon;
    struct WindowParams params;
    u16 text[16];
    s32 exp[9];
    s32 rates[9];
    s32 counts[6];
    struct WindowImage image;
    s32 i;
    s32 total;

    pages = (struct FarmPages *) getCurrentTask();
    if (pages->wait > 0) {
        pages->wait--;
        return;
    }
    switch (pages->state) {
        case 0: {

            loadMainFontEntry(2, -1, 0xF);
            pages->gfxSlot     = loadMainFontFileSlot(0x3A, -1, pages->palette);
            pages->unk26       = 0;
            pages->windows[0]  = 0xFF;
            pages->windows[1]  = 0xFF;
            pages->windows[2]  = 0xFF;
            pages->image.flags = 0;
            pages->unk60       = 3;
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                pages->unk62[i] = 0xFFFF;
                pages->unk72[i] = 0xFFFF;
            }
            pages->state++;
            break;
        }
        case 1:
            params.flags      = 0;
            params.x          = 1;
            params.y          = 2;
            params.gfxSlot    = pages->gfxSlot;
            params.unk8       = 0;
            params.unkA       = 0x2A;
            params.width      = 0xD;
            params.height     = 0xF;
            params.unk10      = 0;
            params.unk12      = 0;
            params.unk14      = 0x6E;
            params.unk16      = 0xFFFF;
            params.unk18      = 0xFFFF;
            params.callback   = NULL;
            pages->windows[0] = createWindow(&params);
            createWindowSprite(0x1F6, 0x50, 0xC0, 3, 0, 0, 0, 0, pages->windows[0], 0);
            pages->state++;
            break;
        case 2: {

            params.flags       = 0;
            params.x           = 0x2E;
            params.y           = 1;
            params.gfxSlot     = pages->gfxSlot;
            params.unk8        = 0xE;
            params.unkA        = 0x2A;
            params.width       = 0x12;
            params.height      = 0x14;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0x100;
            params.unk16       = 0xFFFF;
            params.unk18       = 7;
            params.callback    = onFarmPagesWindowMove;
            pages->windows[1]  = createWindow(&params);
            window             = getWindow(pages->windows[1]);
            window->sprites[0] = (u8) createLoopingSubSprite(0x1EA, 0x178, 0x40, 1, 0, 0, 0, 0);
            window->sprites[1] = (u8) createLoopingSubSprite(0x1D8, 0x3E7, 0x3E7, 3, 0, 0, 0, 0);
            window->sprites[2] = (u8) createLoopingSubSprite(0x157, 0x3E7, 0x3E7, 3, 0, 0, 0, 0);
            params.flags       = 0;
            params.x           = 0x2E;
            params.y           = 0x15;
            params.gfxSlot     = pages->gfxSlot;
            params.unk8        = 0xE;
            params.unkA        = 0x3E;
            params.width       = 0x12;
            params.height      = 2;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0x14;
            params.unk16       = 0xFFFF;
            params.unk18       = 8;
            params.callback    = NULL;
            pages->windows[2]  = createWindow(&params);
            pages->state       = FARM_PAGE_STATES[pages->page];
            break;
        }
        case 0x1F4: {

            if (pages->image.flags != 0) {
                freeWindowImage(&pages->image);
            }
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                freeMainSpriteSlot(&pages->unk62[i]);
                freeMainSpriteSlot(&pages->unk72[i]);
            }
            window = getWindow(pages->windows[1]);
            drawFarmTextInWindow(pages->windows[0], 0x6A);
            setWindowRedrawRect(pages->windows[1], 0x2E, 0x17);
            setWindowRedrawRect(pages->windows[2], 0x2E, 0x17);
            setMainSpritePos(window->sprites[0], 0x178, 0x40);
            pages->state = 0x12C;
            break;
        }
        case 0x258: {

            if (pages->image.flags != 0) {
                freeWindowImage(&pages->image);
            }
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                freeMainSpriteSlot(&pages->unk62[i]);
                freeMainSpriteSlot(&pages->unk72[i]);
            }
            window = getWindow(pages->windows[1]);
            drawFarmTextInWindow(pages->windows[0], 0x6B);
            setWindowRedrawRect(pages->windows[1], 0x2E, 1);
            setWindowRedrawRect(pages->windows[2], 0x2E, 0x17);
            setMainSpritePos(window->sprites[0], 0x178, 0x40);
            pages->state = 0x12C;
            break;
        }
        case 0x2BC: {

            if (pages->image.flags != 0) {
                freeWindowImage(&pages->image);
            }
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                freeMainSpriteSlot(&pages->unk62[i]);
                freeMainSpriteSlot(&pages->unk72[i]);
            }
            window = getWindow(pages->windows[1]);
            drawFarmTextInWindow(pages->windows[0], 0x6C);
            setWindowRedrawRect(pages->windows[1], 0x2E, 1);
            setWindowRedrawRect(pages->windows[2], 0x2E, 0x17);
            setMainSpritePos(window->sprites[0], 0x178, 0x40);
            pages->state = 0x12C;
            break;
        }
        case 0x12C:
            break;
        case 0x320: {

            if (pages->image.flags != 0) {
                freeWindowImage(&pages->image);
            }
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                freeMainSpriteSlot(&pages->unk62[i]);
                freeMainSpriteSlot(&pages->unk72[i]);
            }
            farm   = (struct Farm *) getFarmById(pages->owner);
            kind   = getFarmKind(farm->kind);
            window = getWindow(pages->windows[1]);
            setTextArg(0, farm->name);
            drawFarmTextInWindow(pages->windows[0], 0x6D);
            setWindowRedrawRect(pages->windows[1], 0xE, 1);
            setWindowRedrawRect(pages->windows[2], 0x2E, 0x17);
            setMainSpritePos(window->sprites[0], 0x78, 0x40);
            setMainSpriteAnim(window->sprites[0], 0, -1);
            fillWindowMap24(pages->windows[1], 0, 0, window->width, window->height, window->unk4);
            for (i = 0; i < kind->capacity[farm->capacityLevel - 1]; i++) {
                if (farm->digimon[i] == 0) {
                    image.bg     = window->unk2;
                    image.tiles  = window->unk8 + i * 0x20;
                    image.file   = 2;
                    image.width  = 0x10;
                    image.height = 2;
                    image.pixels = (void *) -1;
                    image.map    = (void *) -1;
                    image.flags  = 1;
                    initTextCanvas(&image);
                    printExpandedText(&image, getFarmText(0x28));
                    drawWindowPictureBg2(&image, 2, (s16) (i * 2 + 3), pages->windows[1]);
                    freeWindowImage(&image);
                } else {
                    digimon = getDigimon(farm->digimon[i]);

                    image.bg     = window->unk2;
                    image.tiles  = window->unk8 + i * 0x20;
                    image.file   = 1;
                    image.width  = 8;
                    image.height = 2;
                    image.pixels = (void *) -1;
                    image.map    = (void *) -1;
                    image.flags  = 1;
                    initTextCanvas(&image);
                    printExpandedText(&image, digimon->name);
                    drawWindowPictureBg2(&image, 2, (s16) (i * 2 + 3), pages->windows[1]);
                    freeWindowImage(&image);
                    pages->unk62[i] = createLoopingSubSprite(0x157, (s16) ((window->unk16 + 0xB) * 8),
                                                             (s16) ((window->unk18 + 5 + i * 2) * 8), pages->unk60, 0, 1, 0x40,
                                                             digimon->unk1A);
                    pages->unk72[i] =
                        createLoopingSubSprite(0x1E6, (s16) ((window->unk16 + 0xB) * 8),
                                               (s16) ((window->unk18 + 5 + i * 2) * 8), pages->unk60, 0, 1, 0x40, 0);
                    image.bg     = window->unk2;
                    image.tiles  = window->unk8 + (i * 0x10 + 8) * 2;
                    image.file   = 5;
                    image.width  = 2;
                    image.height = 2;
                    image.pixels = (void *) -1;
                    image.map    = (void *) -1;
                    image.flags  = 3;
                    initTextCanvas(&image);
                    formatNumber(digimon->level, 2, text, 0);
                    printExpandedText(&image, text);
                    drawWindowPictureBg2(&image, 0xE, (s16) (i * 2 + 4), pages->windows[1]);
                    freeWindowImage(&image);
                }
            }
            pages->imageX       = 0xE8;
            pages->imageY       = 0xA8;
            pages->image.flags  = 2;
            pages->image.bg     = 4;
            pages->image.tiles  = window->unkC;
            pages->image.file   = 4;
            pages->image.width  = 7;
            pages->image.height = 1;
            pages->image.pixels = (void *) -1;
            pages->image.map    = (void *) -1;
            /* match depends on storing unk24 and unk26 separately: the binary
             * writes it with two strh. */
            pages->image.unk24 = 0;
            pages->image.unk26 = 0;
            initTextCanvas(&pages->image);
            formatNumber(countFarmDigimon(pages->owner), 1, text, 0);
            text[1] = 0;
            text[2] = 0xB;
            text[3] = 0;
            formatNumber(kind->capacity[farm->capacityLevel - 1], 1, text + 4, 0);
            printExpandedText(&pages->image, text);
            drawTextCanvasSprites(&pages->image, pages->imageX, pages->imageY);
            pages->state = 0x12C;
            break;
        }
        case 0x384: {

            if (pages->image.flags != 0) {
                freeWindowImage(&pages->image);
            }
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                freeMainSpriteSlot(&pages->unk62[i]);
                freeMainSpriteSlot(&pages->unk72[i]);
            }
            farm   = (struct Farm *) getFarmById(pages->owner);
            kind   = getFarmKind(farm->kind);
            window = getWindow(pages->windows[1]);
            setTextArg(0, farm->name);
            drawFarmTextInWindow(pages->windows[0], 0x6E);
            setWindowRedrawRect(pages->windows[1], 0xE, 1);
            setWindowRedrawRect(pages->windows[2], 0x2E, 0x17);
            setMainSpritePos(window->sprites[0], 0x78, 0x40);
            setMainSpriteAnim(window->sprites[0], 1, -1);
            fillWindowMap24(pages->windows[1], 0, 0, window->width, window->height, window->unk4);
            for (i = 0; i < kind->goodsCapacity[farm->goodsLevel - 1]; i++) {
                image.bg     = window->unk2;
                image.tiles  = window->unk8 + i * 0x20;
                image.file   = 2;
                image.width  = 0x10;
                image.height = 2;
                image.pixels = (void *) -1;
                image.map    = (void *) -1;
                image.flags  = 1;
                initTextCanvas(&image);
                if (farm->goods[i] == 0) {
                    printExpandedText(&image, getFarmText(0x28));
                    drawWindowPictureBg2(&image, 3, (s16) (i * 2 + 3), pages->windows[1]);
                    freeWindowImage(&image);
                } else {
                    goods = findFarmGoods(farm->goods[i]);

                    printExpandedText(&image, getFarmGoodsName((s16) goods->dataIndex));
                    drawWindowPictureBg2(&image, 3, (s16) (i * 2 + 3), pages->windows[1]);
                    freeWindowImage(&image);
                    pages->unk62[i] =
                        createLoopingSubSprite(0x1D8, (s16) ((window->unk16 + 1) * 8), (s16) ((window->unk18 + 3 + i * 2) * 8),
                                               pages->unk60, 0, 1, 0x40, 0);
                    pages->unk72[i] = createLoopingSubSprite(0x1D5, (s16) ((window->unk16 + 0xD) * 8),
                                                             (s16) ((window->unk18 + 3 + i * 2) * 8), pages->unk60, 0, 1, 0x40,
                                                             (s16) (goods->stage - 1));
                }
            }
            pages->imageX       = 0xE8;
            pages->imageY       = 0xA8;
            pages->image.flags  = 2;
            pages->image.bg     = 4;
            pages->image.tiles  = window->unkC;
            pages->image.file   = 4;
            pages->image.width  = 7;
            pages->image.height = 1;
            pages->image.pixels = (void *) -1;
            pages->image.map    = (void *) -1;
            /* match depends on storing unk24 and unk26 separately: the binary
             * writes it with two strh. */
            pages->image.unk24 = 0;
            pages->image.unk26 = 0;
            initTextCanvas(&pages->image);
            formatNumber(countFarmGoods(farm->id), 1, text, 0);
            text[1] = 0;
            text[2] = 0xB;
            text[3] = 0;
            formatNumber(kind->goodsCapacity[farm->goodsLevel - 1], 1, text + 4, 0);
            printExpandedText(&pages->image, text);
            drawTextCanvasSprites(&pages->image, pages->imageX, pages->imageY);
            pages->state = 0x12C;
            break;
        }
        case 0x3E8: {
            s32 tiles;
            s32 y;
            s32 rowOffset;
            s32 numTiles;

            if (pages->image.flags != 0) {
                freeWindowImage(&pages->image);
            }
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                freeMainSpriteSlot(&pages->unk62[i]);
                freeMainSpriteSlot(&pages->unk72[i]);
            }
            farm = (struct Farm *) getFarmById(pages->owner);
            getFarmKind(farm->kind);
            window = getWindow(pages->windows[1]);
            fillWindowMap24(pages->windows[1], 0, 0, window->width, window->height, window->unk4);
            setTextArg(0, farm->name);
            drawFarmTextInWindow(pages->windows[0], 0x6F);
            setWindowRedrawRect(pages->windows[1], 0xE, 1);
            setWindowRedrawRect(pages->windows[2], 0xE, 0x15);
            setMainSpritePos(window->sprites[0], 0x78, 0x40);
            setMainSpriteAnim(window->sprites[0], 2, -1);
            getFarmDailyExp(exp, pages->owner);
            i         = 0;
            total     = 0;
            tiles     = 0;
            y         = 3;
            rowOffset = 0;
            numTiles  = 0x60;
            for (; i < 8; i++) {
                drawWindowText(pages->windows[1], 3, (s16) y, 6, 2, getTableString(data_0210b7f0, i + 8), (u16) tiles, 2, 0);
                pages->unk62[i] =
                    createLoopingSubSprite(0x157, (s16) ((window->unk16 + 1) * 8), (s16) ((window->unk18 + 5 + rowOffset) * 8),
                                           pages->unk60, 0, 1, 0x40, (s16) i);
                total += exp[i];
                formatSignedNumberText(exp[i], 6, text);
                drawWindowText(pages->windows[1], 0xB, (s16) y, 6, 2, text, (u16) numTiles, 2, 8);
                tiles += 0xC;
                y += 2;
                rowOffset += 2;
                numTiles += 0xC;
            }
            if (total > 0x1869F) {
                total = 0x1869F;
            }
            window       = getWindow(pages->windows[2]);
            image.bg     = window->unk2;
            image.tiles  = window->unk8;
            image.file   = 2;
            image.width  = 6;
            image.height = 2;
            image.pixels = (void *) -1;
            image.map    = (void *) -1;
            image.flags  = 9;
            initTextCanvas(&image);
            formatNumber(total, 6, text, 0);
            printExpandedText(&image, text);
            drawWindowPictureBg2(&image, 0xB, 0, pages->windows[2]);
            freeWindowImage(&image);
            pages->state = 0x12C;
            break;
        }
        case 0x44C: {

            if (pages->image.flags != 0) {
                freeWindowImage(&pages->image);
            }
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                freeMainSpriteSlot(&pages->unk62[i]);
                freeMainSpriteSlot(&pages->unk72[i]);
            }
            farm = (struct Farm *) getFarmById(pages->owner);
            getFarmKind(farm->kind);
            window = getWindow(pages->windows[1]);
            fillWindowMap24(pages->windows[1], 0, 0, window->width, window->height, window->unk4);
            setTextArg(0, farm->name);
            drawFarmTextInWindow(pages->windows[0], 0x70);
            setWindowRedrawRect(pages->windows[1], 0xE, 1);
            setWindowRedrawRect(pages->windows[2], 0xE, 0x15);
            setMainSpritePos(window->sprites[0], 0x78, 0x40);
            setMainSpriteAnim(window->sprites[0], 3, -1);
            for (i = 0; i < 6; i++) {
                counts[i] = 0;
            }
            for (i = 0; i < FARM_SLOT_COUNT && farm->digimon[i] != 0; i++) {
                struct Digimon *digimon = getDigimon(farm->digimon[i]);

                if ((getDigimonStatusBits(digimon) & 0x10) == 0) {
                    counts[digimon->stage]++;
                }
            }
            counts[3] += counts[5];
            formatNumber(getFarmFoodProduced(pages->owner), 6, text, 0);
            setTextArg(0, text);
            drawWindowText(pages->windows[1], 2, 3, 0xE, 2, getFarmText(0x2A), 0, 2, 0);
            drawWindowText(pages->windows[1], 2, 6, 0xE, 2, getFarmText(0x2B), 0x1C, 2, 0);
            for (i = 0; i < 5; i++) {
                formatSignedNumberText(-(counts[i] * FOOD_PER_STAGE[i]), 6, text);
                setTextArg(1, text);
                formatNumber(counts[i], 1, text, 0);
                setTextArg(0, text);
                drawWindowText(pages->windows[1], 2, (s16) (i * 2 + 8), 7, 2, getFarmText((s16) (i + 0x2C)),
                               (u16) ((i + 2) * 0x20), 2, 0);
                text[0] = 0x15;
                text[1] = 0xFFF0;
                text[2] = 0x16;
                text[3] = 0xFFFF;
                drawWindowText(pages->windows[1], 9, (s16) (i * 2 + 8), 3, 2, text, (u16) ((i + 2) * 0x20 + 0xE), 2, 2);
                text[0] = 0xFFF1;
                text[1] = 0xFFFF;
                drawWindowText(pages->windows[1], 0xC, (s16) (i * 2 + 8), 5, 2, text, (u16) ((i + 2) * 0x20 + 0x14), 2, 8);
            }
            formatSignedNumberText(getFarmFoodProduced(pages->owner) - getFarmFoodConsumed(pages->owner), 6, text);
            {
                u16 flags;

                if (i < 0) {
                    flags = 0x28;
                } else {
                    flags = 8;
                }
                drawWindowText(pages->windows[2], 0xB, 0, 6, 2, text, 0, 2, flags);
            }
            pages->state = 0x12C;
            break;
        }
        case 0x4B0: {

            if (pages->image.flags != 0) {
                freeWindowImage(&pages->image);
            }
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                freeMainSpriteSlot(&pages->unk62[i]);
                freeMainSpriteSlot(&pages->unk72[i]);
            }
            farm   = (struct Farm *) getFarmById(pages->owner);
            window = getWindow(pages->windows[1]);
            fillWindowMap24(pages->windows[1], 0, 0, window->width, window->height, window->unk4);
            setTextArg(0, farm->name);
            drawFarmTextInWindow(pages->windows[0], 0x71);
            setWindowRedrawRect(pages->windows[1], 0xE, 1);
            setWindowRedrawRect(pages->windows[2], 0x2E, 0x15);
            setMainSpritePos(window->sprites[0], 0x78, 0x40);
            setMainSpriteAnim(window->sprites[0], 4, -1);
            computeFarmGrowthRates(rates, pages->owner);
            for (i = 0; i < 8; i++) {
                image.bg     = window->unk2;
                image.tiles  = window->unk8 + i * 0xC;
                image.file   = 2;
                image.width  = 6;
                image.height = 2;
                image.pixels = (void *) -1;
                image.map    = (void *) -1;
                image.flags  = 1;
                initTextCanvas(&image);
                printExpandedText(&image, getTableString(data_0210b7f0, i + 8));
                drawWindowPictureBg2(&image, 3, (s16) (i * 2 + 3), pages->windows[1]);
                freeWindowImage(&image);
                pages->unk62[i] =
                    createLoopingSubSprite(0x157, (s16) ((window->unk16 + 1) * 8), (s16) ((window->unk18 + 5 + i * 2) * 8),
                                           pages->unk60, 0, 1, 0x40, (s16) i);
                image.bg     = window->unk2;
                image.tiles  = window->unk8 + (i * 0xC + 0x60);
                image.file   = 2;
                image.width  = 6;
                image.height = 2;
                image.pixels = (void *) -1;
                image.map    = (void *) -1;
                image.flags  = 9;
                if (rates[i] > 100) {
                    image.flags |= 0x20;
                }
                if (rates[i] == 100) {
                    image.flags |= 0x100;
                }
                initTextCanvas(&image);
                formatNumber(rates[i], 3, text, 0);
                text[3] = 0xC;
                text[4] = 0xFFFF;
                printExpandedText(&image, text);
                drawWindowPictureBg2(&image, 0xB, (s16) (i * 2 + 3), pages->windows[1]);
                freeWindowImage(&image);
            }
            pages->state = 0x12C;
            break;
        }
        case 10000:
            closeFarmPages();
            break;
    }
}

/* The callback of a window of the farm's pages: keeps the window's first
 * sprite and the image where the window is. */
void onFarmPagesWindowMove(u16 flags, struct Window *window) {
    struct FarmPages *pages;

    if (data_021e5cb8 == 0) {
        return;
    }
    pages = findTask(data_021e5cb8);
    setMainSpritePos(window->sprites[0], (window->x + 1) * 8, (window->y + 8) * 8);
    if (pages->image.flags != 0) {
        repositionTextCanvasSprites(&pages->image, pages->imageX, pages->imageY);
    }
}

/* Turns to the page of the farm, if panel 4 is open. */
void setFarmPage(s32 owner, s16 page) {
    struct FarmPages *pages;

    if (getUiFlag(FARM_PANEL_PAGES) == 0) {
        return;
    }
    pages = findTask(data_021e5cb8);
    if (pages->owner == owner && pages->page == page) {
        return;
    }
    pages->page  = page;
    pages->owner = owner;
    pages->state = FARM_PAGE_STATES[page];
}

/* Closes panel 4. */
void closeFarmPages(void) {
    struct FarmPages *pages;
    s32 i;

    if (getUiFlag(FARM_PANEL_PAGES) == 0) {
        return;
    }
    pages = findTask(data_021e5cb8);
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        freeMainSpriteSlot(&pages->unk62[i]);
        freeMainSpriteSlot(&pages->unk72[i]);
    }
    closeWindow(pages->windows[0]);
    closeWindow(pages->windows[1]);
    closeWindow(pages->windows[2]);
    if (pages->image.flags != 0) {
        freeWindowImage(&pages->image);
    }
    releaseMainGfxSlotsWithFile(2);
    releaseGfxSlot(pages->gfxSlot);
    endTaskById(data_021e5cb8);
    data_021e5cb8 = 0;
    clearUiFlag(FARM_PANEL_PAGES);
}

/* Opens panel 0 on the digimon, or shows the digimon there if it is open. */
void openDigimonPanel(struct Digimon *digimon, s8 palette, s16 mode) {
    struct DigimonPanel *panel;

    if (getUiFlag(FARM_PANEL_DIGIMON) != 0) {
        showDigimonInFarmPanelById(digimon->id);
        return;
    }
    panel          = createTask(tickFarmPanelTask, 0x10F);
    data_021e5cb8  = getTaskId(panel);
    panel->state   = 0;
    panel->wait    = 0;
    panel->shown   = digimon;
    panel->digimon = panel->shown;
    panel->palette = palette;
    panel->mode    = mode;
    setUiFlag(FARM_PANEL_DIGIMON);
}

/* The same with panel 0xA. */
void openSecondDigimonPanel(struct Digimon *digimon, s8 palette, s16 mode) {
    struct DigimonPanel *panel;

    if (getUiFlag(FARM_PANEL_DIGIMON_B) != 0) {
        showDigimonInFarmPanelBById(digimon->id);
        return;
    }
    panel          = createTask(tickFarmPanelBTask, 0x10F);
    data_021e5cb0  = getTaskId(panel);
    panel->state   = 0;
    panel->wait    = 0;
    panel->shown   = digimon;
    panel->digimon = panel->shown;
    panel->palette = palette;
    panel->mode    = mode;
    setUiFlag(FARM_PANEL_DIGIMON_B);
}

/* Shows the digimon with the given id in panel 0, opening it if needed. */
void openFarmDigimonPanelById(s32 digimonId, s32 palette, s32 mode) {
    struct DigimonPanel *panel;

    if (getUiFlag(FARM_PANEL_DIGIMON) == 1) {
        showDigimonInFarmPanelById(digimonId);
        return;
    }
    panel          = createTask(tickFarmPanelTask, 0x10F);
    data_021e5cb8  = getTaskId(panel);
    panel->state   = 0;
    panel->wait    = 0;
    panel->shown   = getDigimon(digimonId);
    panel->digimon = panel->shown;
    panel->palette = palette;
    panel->mode    = mode;
    setUiFlag(FARM_PANEL_DIGIMON);
}
