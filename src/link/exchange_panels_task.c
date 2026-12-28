#include "link/exchange_panels_task.h"
#include "engine/bg/bg_load.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "farm/panel_digimon.h"
#include "link/exchange_panels.h"
#include "nitro/g2.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"

/* Clears both screens' backgrounds, sprites and blending. */
void clearExchangeScreens(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    G2_BlendNone();
    G2S_BlendNone();
}

/* Sets up the exchange's panel buttons, first Digimon and background. */
void openExchangePanelScreen(struct Exchange *exchange) {
    struct ButtonGroup *group;
    void *text;
    s16 *rects;
    s32 i;

    exchange->unk4C[0] = 0;
    rects              = data_02116944;
    exchange->buttons  = createButtonGroup(0x30, (s16) exchange->unk4C[0], onExchangePanelSwitchButton);
    for (i = 0; i < 3; i++) {
        addRectButton(rects[i * 4], rects[i * 4 + 1], rects[i * 4 + 2], rects[i * 4 + 3], 0, exchange->buttons);
    }
    group = findTask(exchange->buttons);
    setupExchangeDigimonPanel(0, (struct Digimon *) exchange->unk30, 7, 6, 0, 2, 0);
    loadSubBgGraphicsEntry(&exchange->work->bgs[2], 0x71, 1, 0xA, 4, 6, 0, 0x1B, 0x18, 4, 0x40, 0x40);
    putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 4, 0xC, 0, 0x20, 0x18, 4, 0x40, 0x40);
    putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 0xC, 0x12, 8, 0x25, 8, 4, 0x40, 0x40);
    ((u8 *) group->work)[0] = 0;
    text                    = getMenuHelpText(0x33);
    drawSubBgTextWidth(0xA, 4, text, 0, 0x38, 8, 0x10);
    text = getMenuHelpText(0x34);
    drawSubBgTextWidth(0xA, 0xA, text, 0, 0x58, 8, 0x10);
}

/* Closes the exchange's panel buttons, panels and background. */
void closeExchangePanelScreen(struct Exchange *exchange) {
    struct ScreenCopy copy;

    if (exchange->buttons != -1) {
        closeButtonGroup(exchange->buttons);
        exchange->buttons = -1;
    }
    freeExchangeDigimonPanel(0);
    freeExchangeDigimonPanel(1);
    freeBgGraphics(&exchange->work->bgs[2]);
    copy.bg        = 1;
    copy.unk2      = 0;
    copy.unk4      = 0;
    copy.x         = 4;
    copy.y         = 6;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 0x18;
    copy.height    = 4;
    copy.src       = NULL;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    copySubBgScreenAndFlush((u8 *) &copy);
    copy.x = 4;
    copy.y = 0xC;
    copySubBgScreenAndFlush((u8 *) &copy);
    copy.x = 0xC;
    copy.y = 0x12;
    copySubBgScreenAndFlush((u8 *) &copy);
    clearSubBgArea(0xA, 4, 0x12, 2);
    clearSubBgArea(0xA, 0xA, 0x12, 2);
}

/* The exchange panel buttons' callback: switches panels and redraws them on a
 * tap. */
void onExchangePanelSwitchButton(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 id;
    s32 changed;
    struct Exchange *exchange;
    u8 *work;

    work     = (u8 *) group->work;
    exchange = (struct Exchange *) findTask(EXCHANGE_TASK_ID);
    id       = getTaskId(group);
    changed  = 0;
    getTouchX();
    getTouchY();
    if (touched != -1) {
        if (exchange->unk4C[0] != touched) {
            exchange->unk4C[0] = touched;
            changed            = 1;
        }
    }
    if (exchange->packetType != 3 && ((struct Digimon *) exchange->unk28)->species != -1) {
        if (work[0] == 0) {
            setupExchangeDigimonPanel(1, (struct Digimon *) exchange->unk28, 7, 0xC, 0x14, 2, 1);
            work[0] = 1;
        }
    } else if (((struct Digimon *) exchange->unk28)->species == -1 && work[0] == 1) {
        freeExchangeDigimonPanel(1);
        work[0] = 0;
    }
    if (changed == 1) {
        switch (exchange->unk4C[0]) {
            case 0:
                showDigimonInFarmPanel((struct Digimon *) exchange->unk30);
                putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 4, 6, 0, 0x1B, 0x18, 4, 0x40, 0x40);
                putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 4, 0xC, 0, 0x20, 0x18, 4, 0x40, 0x40);
                putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 0xC, 0x12, 8, 0x25, 8, 4, 0x40, 0x40);
                break;
            case 1:
                if (exchange->packetType != 3 && ((struct Digimon *) exchange->unk28)->species != -1) {
                    showDigimonInFarmPanel((struct Digimon *) exchange->unk28);
                }
                putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 4, 6, 0, 0x20, 0x18, 4, 0x40, 0x40);
                putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 4, 0xC, 0, 0x1B, 0x18, 4, 0x40, 0x40);
                putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 0xC, 0x12, 8, 0x25, 8, 4, 0x40, 0x40);
                break;
            case 2:
                putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 4, 6, 0, 0x20, 0x18, 4, 0x40, 0x40);
                putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 4, 0xC, 0, 0x20, 0x18, 4, 0x40, 0x40);
                putSubBgGraphics(&exchange->work->bgs[2], 1, 0xA, 0xC, 0x12, 0, 0x25, 8, 4, 0x40, 0x40);
                break;
        }
    }
    if ((getPadPressed() & 1) != 0 || takeButtonGroupTap(id) != 0) {
        if (exchange->unk4C[0] == 0) {
            closeExchangePanelScreen(exchange);
            exchange->subState += 2;
            clearSubBgArea(0x10, 4, 0xC, 2);
            clearSubBgArea(0x10, 0xA, 0xC, 2);
            return;
        }
        if (exchange->unk4C[0] == 2 && exchange->packetType != 3 && ((struct Digimon *) exchange->unk28)->species != -1) {
            closeExchangePanelScreen(exchange);
            exchange->subState++;
        }
        return;
    }
    if ((getPadPressed() & 2) != 0) {
        closeExchangePanelScreen(exchange);
        exchange->subState += 2;
    }
}
