#include "farm/panel_status.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/panel_digimon.h"
#include "menus/widgets/digimon_detail.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/status_window.h"

/* Panel 0's task: makes its window, actor view and displays, and turns to
 * the digimon picked. */
void tickFarmPanelTask(void) {
    struct DigimonPanel *panel;
    struct Window *window;
    struct WindowParams params;
    struct ActorView *view;
    struct Digimon *digimon;

    panel = (struct DigimonPanel *) getCurrentTask();
    switch (panel->state) {
        case 0:
            panel->unk38    = 0;
            panel->statusUp = 0;
            panel->gfxSlot  = loadMainFontFileSlot(0x3A, -1, panel->palette);
            startMenuDisplaysTask();
            panel->state = 0xC8;
            break;
        case 0xC8:
            view             = createTask(tickFarmActorViewTask, 0x10F);
            view->state      = 0;
            view->wait       = 0;
            view->mode       = panel->mode;
            view->digimon    = panel->shown;
            panel->actorTask = getTaskId(view);
            /* match depends on the argument 0 to getStatusWindowTileCount: it lets the
             * call share the x constant's r0 with the field stores. */
            switch (panel->mode) {
                case 0:
                    params.x      = 0;
                    params.y      = 4;
                    params.unk8   = 0x20;
                    params.unkA   = 0x2A;
                    params.width  = 0x20;
                    params.height = 0x13;
                    params.unk14  = ((s32(*)(s32)) getStatusWindowTileCount)(0) + 0x40 + getDigimonDetailTileCount();
                    break;
                case 1:
                    params.x      = 0;
                    params.y      = 4;
                    params.unk8   = 0xF;
                    params.unkA   = 0x15;
                    params.width  = 0x11;
                    params.height = 0x12;
                    params.unk14  = ((s32(*)(s32)) getStatusWindowTileCount)(0);
                    break;
                case 2:
                    break;
            }
            params.flags    = 0;
            params.gfxSlot  = panel->gfxSlot;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            panel->window   = createWindow(&params);
            window          = getWindow(panel->window);
            digimon         = panel->shown;
            createWindowSprite(0x41F, (s16) (window->x * 8 + 0x80), (s16) (window->y * 8 + 0x3FF), 0xB, 0, 0, 0, 0,
                               panel->window, 0);
            if (panel->mode == 0) {
                updateFarmPanelDigimonDetails(panel, digimon);
            }
            updateFarmPanelDigimonStatus(panel, digimon);
            panel->state = 0x12C;
            break;
        case 0x12C:
            digimon = (struct Digimon *) panel->digimon;
            if (digimon == panel->shown) {
                break;
            }
            view          = findTask(panel->actorTask);
            view->digimon = digimon;
            fillWindowMap24(panel->window, -1, -1, -1, -1, 0xFFFF);
            redrawWindow(panel->window);
            updateFarmPanelDigimonStatus(panel, digimon);
            if (panel->mode == 0) {
                updateFarmPanelDigimonDetails(panel, digimon);
            }
            panel->shown = panel->digimon;
            break;
        case 0x258:
            break;
        case 0x2BC:
            fillWindowMap24(panel->window, -1, -1, -1, -1, 0xFFFF);
            updateFarmPanelDigimonDetails(panel, NULL);
            updateFarmPanelDigimonStatus(panel, NULL);
            panel->state = 0x258;
            break;
        case 10000:
            closeFarmDigimonPanel();
            break;
    }
}

/* Panel 0xA's task: makes its window and displays, and turns to the digimon
 * picked. */
void tickFarmPanelBTask(void) {
    struct DigimonPanel *panel;
    struct Window *window;
    struct WindowParams params;
    struct Digimon *digimon;

    panel = (struct DigimonPanel *) getCurrentTask();
    switch (panel->state) {
        case 0:
            panel->unk38    = 0;
            panel->statusUp = 0;
            panel->gfxSlot  = loadSubFontFileSlot(0x3A, -1, panel->palette);
            startMenuDisplaysTask();
            panel->state = 0xC8;
            break;
        case 0xC8:
            /* match depends on the argument 1 to getStatusWindowTileCount: it lets the
             * call share the y constant's r0 with the field stores. */
            switch (panel->mode) {
                case 0:
                    params.x      = 0;
                    params.y      = 1;
                    params.unk8   = 0x20;
                    params.unkA   = 0x2A;
                    params.width  = 0x20;
                    params.height = 0x13;
                    params.unk14  = ((s32(*)(s32)) getStatusWindowTileCount)(1) + 0x40 + getDigimonDetailTileCount();
                    break;
                case 1:
                    params.x      = 0;
                    params.y      = 1;
                    params.unk8   = 0xF;
                    params.unkA   = 0x15;
                    params.width  = 0x11;
                    params.height = 0x12;
                    params.unk14  = ((s32(*)(s32)) getStatusWindowTileCount)(1);
                    break;
                case 2:
                    break;
            }
            params.flags    = 1;
            params.gfxSlot  = panel->gfxSlot;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            panel->window   = createWindow(&params);
            window          = getWindow(panel->window);
            digimon         = panel->shown;
            createWindowSprite(0x41F, (s16) (window->x * 8 + 0x80), (s16) (window->y * 8 + 0x3FF), 0xB, 0, 0, 0, 0,
                               panel->window, 0);
            if (panel->mode == 0) {
                updateFarmPanelBDigimonDetails(panel, digimon);
            }
            updateFarmPanelBDigimonStatus(panel, digimon);
            panel->state = 0x12C;
            break;
        case 0x12C:
            digimon = (struct Digimon *) panel->digimon;
            if (digimon == panel->shown) {
                break;
            }
            fillWindowMap24(panel->window, -1, -1, -1, -1, 0xFFFF);
            redrawWindow(panel->window);
            updateFarmPanelBDigimonStatus(panel, digimon);
            if (panel->mode == 0) {
                updateFarmPanelBDigimonDetails(panel, digimon);
            }
            panel->shown = panel->digimon;
            break;
        case 0x258:
            break;
        case 0x2BC:
            fillWindowMap24(panel->window, -1, -1, -1, -1, 0xFFFF);
            updateFarmPanelBDigimonDetails(panel, NULL);
            updateFarmPanelBDigimonStatus(panel, NULL);
            panel->state = 0x258;
            break;
        case 10000:
            closeFarmDigimonPanelB();
            break;
    }
}

/* Shows the digimon's status in the panel's window with the status display of
 * slot 0, made the first time and refreshed after; removes it for NULL. */
void updateFarmPanelDigimonStatus(struct DigimonPanel *panel, struct Digimon *digimon) {
    struct StatusParams params;
    struct Window *window;

    window = getWindow(panel->window);
    if (digimon == NULL) {
        if (panel->statusUp == 0) {
            return;
        }
        freeStatusWindowSprites(0);
        closeStatusWindow(0);
        panel->statusUp = 0;
        return;
    }
    if (panel->statusUp != 0) {
        updateStatusWindow(0, digimon);
        return;
    }
    if (panel->mode == 0) {
        params.y    = 7;
        params.unk8 = 3;
    } else {
        params.y    = 6;
        params.unk8 = 2;
    }
    params.window   = panel->window;
    params.x        = 2;
    params.unk6     = 2;
    params.digimon  = digimon;
    params.unk10    = 3;
    params.unk12    = 4;
    params.unk14    = 5;
    params.unk16    = 5;
    params.unk18[0] = 0;
    params.unk18[1] = 0;
    params.unk18[2] = 0;
    params.unk18[3] = 0;
    params.unk18[4] = 0;
    params.unk22    = 1;
    params.unk24    = window->unk2;
    params.unk26    = window->unk8;
    params.unk28    = 2;
    params.unk2A    = 0;
    params.unk2C    = 1;
    drawStatusWindow(0, &params);
    panel->statusUp = 1;
}

/* The same for panel 0xA, with slot 1. */
void updateFarmPanelBDigimonStatus(struct DigimonPanel *panel, struct Digimon *digimon) {
    struct StatusParams params;
    struct Window *window;

    window = getWindow(panel->window);
    if (digimon == NULL) {
        if (panel->statusUp == 0) {
            return;
        }
        freeStatusWindowSprites(1);
        closeStatusWindow(1);
        panel->statusUp = 0;
        return;
    }
    if (panel->statusUp != 0) {
        updateStatusWindow(1, digimon);
        return;
    }
    if (panel->mode == 0) {
        params.y    = 7;
        params.unk8 = 3;
    } else {
        params.y    = 6;
        params.unk8 = 2;
    }
    params.window   = panel->window;
    params.x        = 2;
    params.unk6     = 2;
    params.digimon  = digimon;
    params.unk10    = 3;
    params.unk12    = 4;
    params.unk14    = 5;
    params.unk16    = 5;
    params.unk18[0] = 0;
    params.unk18[1] = 0;
    params.unk18[2] = 0;
    params.unk18[3] = 0;
    params.unk18[4] = 0;
    params.unk22    = 2;
    params.unk24    = window->unk2;
    params.unk26    = window->unk8;
    params.unk28    = 2;
    params.unk2A    = 1;
    params.unk2C    = 1;
    drawStatusWindow(1, &params);
    panel->statusUp = 1;
}

/* Shows the digimon's details in panel 0's window, made the first time and
 * refreshed after; removes them for NULL. */
void updateFarmPanelDigimonDetails(struct DigimonPanel *panel, struct Digimon *digimon) {
    struct Params02059d8c params;
    struct Window *window;
    void *text;

    window = getWindow(panel->window);
    if (digimon == NULL) {
        if (panel->unk38 != 0) {
            freeDigimonDetailSprites(0);
            closeDigimonDetailDisplay(0);
            panel->unk38 = 0;
        }
        setWindowSpritePosition(panel->window, 0, 0x3E7, 0x3E7);
        return;
    }
    if ((getDigimonStatusBits(digimon) & 0x10) != 0) {
        setWindowSpritePosition(panel->window, 0, (s16) (window->x * 8 + 0x80), (s16) (window->y * 8 + 0x18));
        if (panel->unk38 != 0) {
            freeDigimonDetailSprites(0);
            closeDigimonDetailDisplay(0);
            panel->unk38 = 0;
        }
        loadTextBank(0x57);
        text = getTextBankText(digimon->eggKind);
        drawWindowText(panel->window, 0x11, 5, 0xC, 0xC, text, (u16) ((s32(*)(s32)) getStatusWindowTileCount)(1), 2, 0x80);
        freeTextBank();
        return;
    }
    setWindowSpritePosition(panel->window, 0, 0x3E7, 0x3E7);
    if (panel->unk38 != 0) {
        setDigimonDetailDigimon(0, digimon);
        return;
    }
    setWindowSpritePosition(panel->window, 0, 0x3E7, 0x3E7);
    params.window   = panel->window;
    params.x        = 0x11;
    params.y        = 3;
    params.digimon  = digimon;
    params.unkC     = 6;
    params.unkE     = 7;
    params.unk10    = 8;
    params.unk12    = 8;
    params.unk1E    = 1;
    params.unk14[0] = 0;
    params.unk14[1] = 0;
    params.unk14[2] = 0;
    params.unk14[3] = 0;
    params.unk14[4] = 0;
    params.unk20    = window->unk2;
    params.unk22    = window->unk8 + ((s32(*)(s32)) getStatusWindowTileCount)(1);
    params.unk24    = 2;
    params.unk26    = 8;
    drawDigimonDetail(0, &params);
    panel->unk38 = 1;
}

/* Shows the digimon's details in panel 0xA's window, made the first time and
 * refreshed after; removes them for NULL. */
void updateFarmPanelBDigimonDetails(struct DigimonPanel *panel, struct Digimon *digimon) {
    struct Params02059d8c params;
    struct Window *window;
    void *text;

    window = getWindow(panel->window);
    if (digimon == NULL) {
        if (panel->unk38 != 0) {
            freeDigimonDetailSprites(1);
            closeDigimonDetailDisplay(1);
            panel->unk38 = 0;
        }
        setWindowSpritePosition(panel->window, 0, 0x3E7, 0x3E7);
        return;
    }
    if ((getDigimonStatusBits(digimon) & 0x10) != 0) {
        setWindowSpritePosition(panel->window, 0, (s16) (window->x * 8 + 0x80), (s16) (window->y * 8 + 0x18));
        if (panel->unk38 != 0) {
            freeDigimonDetailSprites(1);
            closeDigimonDetailDisplay(1);
            panel->unk38 = 0;
        }
        loadTextBank(0x57);
        text = getTextBankText(digimon->eggKind);
        drawWindowText(panel->window, 0x11, 5, 0xC, 0xC, text, (u16) ((s32(*)(s32)) getStatusWindowTileCount)(1), 2, 0x80);
        freeTextBank();
        return;
    }
    setWindowSpritePosition(panel->window, 0, 0x3E7, 0x3E7);
    if (panel->unk38 != 0) {
        setDigimonDetailDigimon(1, digimon);
        return;
    }
    setWindowSpritePosition(panel->window, 0, 0x3E7, 0x3E7);
    params.window   = panel->window;
    params.x        = 0x11;
    params.y        = 3;
    params.digimon  = digimon;
    params.unkC     = 6;
    params.unkE     = 7;
    params.unk10    = 8;
    params.unk12    = 8;
    params.unk1E    = 1;
    params.unk14[0] = 0;
    params.unk14[1] = 0;
    params.unk14[2] = 0;
    params.unk14[3] = 0;
    params.unk14[4] = 0;
    params.unk20    = window->unk2;
    params.unk22    = window->unk8 + ((s32(*)(s32)) getStatusWindowTileCount)(1);
    params.unk24    = 2;
    params.unk26    = 9;
    drawDigimonDetail(1, &params);
    panel->unk38 = 1;
}
