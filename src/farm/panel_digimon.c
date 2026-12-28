#include "farm/panel_digimon.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_buffers.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/goods_panel.h"
#include "farm/open_results.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "menus/widgets/digimon_detail.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/status_window.h"

/* The actor view's task: makes the digimon's actor when the shown one
 * changes, and frees it again for none. */
void tickFarmActorViewTask(void) {
    struct ActorView *view;
    struct Digimon *digimon;
    u16 kind;

    view = (struct ActorView *) getCurrentTask();
    if (view->wait > 0) {
        view->wait--;
        return;
    }
    switch (view->state) {
        case 0:
            view->delay     = 0;
            view->actorKind = 0xFFFF;
            view->unk32     = 0xFFFF;
            view->actor     = 0xFFFF;
            view->shown     = NULL;
            view->x         = 0x78;
            view->y         = 0x30;
            view->state     = 300;
            break;
        case 300:
            if (view->digimon != view->shown) {
                view->delay = 4;
                view->state = 500;
            }
            break;
        case 500:
            if (getPadHeld() != 0 || getTouchHeld() != 0) {
                view->state = 300;
                break;
            }
            view->delay--;
            if (view->delay > 0) {
                break;
            }
            digimon = view->digimon;
            if (view->mode == 0) {
                if (digimon == NULL) {
                    if (view->actor != 0xFFFF) {
                        endMainActor(view->actor);
                        view->actor     = 0xFFFF;
                        view->actorKind = 0xFFFF;
                    }
                } else {
                    kind = (u16) getSpeciesKey(digimon->species);
                    if (view->actorKind != kind) {
                        if (view->actor != 0xFFFF) {
                            endMainActor(view->actor);
                        }
                        view->actor = createMainActorInFreeSlot(kind, view->x, view->y, 0x10);
                        setMainActorPriority(view->actor, 0);
                        view->actorKind = kind;
                    }
                }
            }
            view->shown = view->digimon;
            view->state = 300;
            break;
        case 10000:
            endFarmActorView(view);
            break;
    }
}

/* Ends the actor view, freeing its actor in mode 0. */
void endFarmActorView(struct ActorView *view) {
    if (view->mode == 0 && view->actor != 0xFFFF) {
        endMainActor(view->actor);
    }
    endTask(view);
}

/* Shows the digimon with an id in panel 0. */
void showDigimonInFarmPanelById(s32 digimon) {
    showDigimonInFarmPanel(getDigimon(digimon));
}

/* Shows the digimon with an id in panel 0xA. */
void showDigimonInFarmPanelBById(s32 digimon) {
    showDigimonInFarmPanelB(getDigimon(digimon));
}

/* Shows the digimon in panel 0, drawn again even if it is the one shown. */
void redrawDigimonInFarmPanel(s32 digimon) {
    struct DigimonPanel *panel;
    struct ActorView *view;

    if (getUiFlag(FARM_PANEL_DIGIMON) == 0) {
        return;
    }
    panel        = findTask(data_021e5cb8);
    panel->shown = NULL;
    view         = findTask(panel->actorTask);
    view->shown  = NULL;
    showDigimonInFarmPanelById(digimon);
}

/* Shows the digimon with an id in panel 0, redrawing its view if needed. */
void showDigimonInFarmPanel(struct Digimon *digimon) {
    struct DigimonPanel *panel;

    if (getUiFlag(FARM_PANEL_DIGIMON) == 0) {
        return;
    }
    panel          = findTask(data_021e5cb8);
    panel->digimon = digimon;
}

/* Shows the digimon with an id in panel 0xA. */
void showDigimonInFarmPanelB(struct Digimon *digimon) {
    struct DigimonPanel *panel;

    if (getUiFlag(FARM_PANEL_DIGIMON_B) == 0) {
        return;
    }
    panel          = findTask(data_021e5cb0);
    panel->digimon = digimon;
}

/* Closes panel 0 and its actor view. */
void closeFarmDigimonPanel(void) {
    struct DigimonPanel *panel;
    struct ActorView *view;

    if (getUiFlag(FARM_PANEL_DIGIMON) == 0) {
        return;
    }
    panel = findTask(data_021e5cb8);
    view  = findTask(panel->actorTask);
    endFarmActorView(view);
    if (panel->statusUp != 0) {
        freeStatusWindowSprites(0);
        closeStatusWindow(0);
    }
    if (panel->unk38 != 0) {
        freeDigimonDetailSprites(0);
        closeDigimonDetailDisplay(0);
    }
    closeWindowAndClear(&panel->window);
    releaseMenuDisplays();
    releaseGfxSlot(panel->gfxSlot);
    endTaskById(data_021e5cb8);
    data_021e5cb8 = 0;
    freeTextBank();
    clearUiFlag(FARM_PANEL_DIGIMON);
}

/* Closes panel 0xA. */
void closeFarmDigimonPanelB(void) {
    struct DigimonPanel *panel;

    if (getUiFlag(FARM_PANEL_DIGIMON_B) == 0) {
        return;
    }
    panel = findTask(data_021e5cb0);
    if (panel->statusUp != 0) {
        freeStatusWindowSprites(1);
        closeStatusWindow(1);
    }
    if (panel->unk38 != 0) {
        freeDigimonDetailSprites(1);
        closeDigimonDetailDisplay(1);
    }
    closeWindowAndClear(&panel->window);
    releaseMenuDisplays();
    releaseGfxSlot(panel->gfxSlot);
    endTaskById(data_021e5cb0);
    data_021e5cb0 = 0;
    freeTextBank();
    clearUiFlag(FARM_PANEL_DIGIMON_B);
}

/* Opens the list of the goods of the farm with the id owner, from the given
 * entry and row on, sorted the first way. */
void openResultsGoodsList(s32 owner, s16 scroll, s16 cursor, s8 palette, s8 unk33, u16 unk2C) {
    struct FarmGoodsList *list;

    list                 = createTask(&tickResultsGoodsListTask, 0x108);
    DIGIMON_LIST_TASK_ID = getTaskId(list);
    list->state          = 0;
    list->wait           = 0;
    list->owner          = owner;
    list->scroll         = scroll;
    list->cursor         = cursor;
    list->palette        = palette;
    list->unk33          = unk33;
    list->unk2C          = unk2C;
    list->inputTask      = 0;
    list->cursorEffect   = -1;
    list->unkA0          = -1;
    list->count          = countFarmGoods(list->owner);
    list->unk3C          = getFarmGoodsCapacity(owner);
    collectFarmGoodsEntries(list->owner, list->entries);
    sortGoodsEntries(0, list->count, list->entries);
}

/* The goods list's task: makes its window and sprites, lays out the rows,
 * and closes itself for closeResultsGoodsList. */
void tickResultsGoodsListTask(void) {
    /* match depends on the separate row counter, the casts of unk38 through
     * (u16) and (s8), and this declaration order: they give the original's
     * conversions and registers. */
    struct FarmGoodsList *task;
    struct Window *window;
    struct WindowParams params;
    s32 i;
    s32 row;
    u16 unk38;
    s32 unk38Shift;

    task = (struct FarmGoodsList *) getCurrentTask();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            loadSubFontEntry(1, -1, 0xF);
            loadSubFontEntry(2, -1, 0xF);
            task->gfxSlot   = loadSubFontFileSlot(0x53, -1, task->palette);
            params.flags    = 3;
            params.x        = 1;
            params.y        = 4;
            params.gfxSlot  = task->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x1F;
            params.height   = 0xE;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0x1B2;
            params.unk18    = 6;
            params.callback = NULL;
            task->window    = createWindow(&params);
            window          = getWindow(task->window);
            task->unk38     = window->unk3;
            for (i = 0; i < 0x12; i++) {
                task->unk64[i] = 0xFFFF;
            }
            task->state = 0xC8;
            return;
        case 0xC8:
            window      = getWindow(task->window);
            task->unk9E = window->y * 8;
            unk38       = (u16) (s8) (u16) task->unk38;
            unk38Shift  = (s16) (s8) (u16) task->unk38 << 6;
            for (i = 0, row = 0; i < 6; i++) {
                task->unk64[i] =
                    createLoopingMainSprite(0x1E6, (s16) ((window->x + 0xB) * 8 + 0x100), (s16) ((window->y + 3 + row) * 8),
                                            (u16) (task->unk33 + 1), 0, unk38Shift, unk38, 0);
                task->unk64[i + 6] =
                    createLoopingMainSprite(0x1E6, (s16) ((window->x + 0xD) * 8 + 0x100), (s16) ((window->y + 3 + row) * 8),
                                            (u16) (task->unk33 + 1), 0, unk38Shift, unk38, 0);
                row += 2;
            }
            window->sprites[0] =
                createLoopingMainSprite(0x3A1, 0x3E7, 0x3E7, (u16) (task->unk33 + 2), 0, unk38Shift, unk38, 0);
            window->sprites[2] =
                createLoopingMainSprite(0x1DB, (s16) ((window->x + 0xE) * 8 + 0x100), (s16) ((window->y - 1) * 8 + 4),
                                        (u16) task->unk33, 0, unk38Shift, unk38, 0);
            window->sprites[3] =
                createLoopingMainSprite(0x1DB, (s16) ((window->x + 0xE) * 8 + 0x100), (s16) ((window->y + 0xD) * 8 + 4),
                                        (u16) task->unk33, 0, unk38Shift, unk38, 1);
            collectFarmGoodsEntries(task->owner, task->entries);
            sortGoodsEntries(0, task->count, task->entries);
            drawGoodsListRows(task->window, 0, task->scroll, task->unk3C, task->entries, task->unk64, 1,
                              (u16) (task->palette + 1), (u16) task->unk33);
            if (task->count != 0) {
                task->inputTask = createButtonGroup(1, (s16) (task->cursor + 2), onResultsGoodsListButton);
                addSpriteButton(window->sprites[2], 8, task->inputTask);
                addSpriteButton(window->sprites[3], 8, task->inputTask);
                for (i = 0; i < 6 && i < task->count; i++) {
                    addRectButton((s16) (window->x * 8), (s16) ((window->y + 1 + i * 2) * 8), 0xE0, 0x10, 0, task->inputTask);
                }
                task->cursorEffect =
                    startSubPaletteBlink((s16) (task->cursor + ((task->palette + 1) * 16 + 10)), 1, 0x7FFF, 0x50, 1, 2, 10000);
            }
            task->state = 0x12C;
            return;
        case 0x12C:
            return;
        case 10000:
            closeResultsGoodsList();
            return;
    }
}
