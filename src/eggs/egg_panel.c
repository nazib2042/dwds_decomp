#include "eggs/egg_panel.h"
#include "eggs/egg_breeding.h"
#include "engine/data.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "link/farm_visit.h"

#define UI_FLAG_EGG_PANEL 0xC
#define UI_FLAG_EGG_MENU 0xE
#define STATE_SHOW_NEXT 600 /* runEggPanel shows nextEgg */

/* Opens the DigiEgg panel on an egg, or only shows that egg when the panel
 * is open. */
void openEggPanel(s8 egg, s8 palette, s8 unk21, s16 unk24) {
    struct EggPanel *panel;

    if (getUiFlag(UI_FLAG_EGG_PANEL) != 0) {
        showEggOnPanel(egg);
        return;
    }
    panel          = createTask(runEggPanel, 0x113);
    panel->state   = 0;
    panel->wait    = 0;
    panel->palette = palette;
    panel->unk21   = unk21;
    panel->egg     = egg;
    panel->unk24   = unk24;
    data_021da3fc  = getTaskId(panel);
    setUiFlag(UI_FLAG_EGG_PANEL);
}

/* The DigiEgg panel's task: creates its window and sprites and shows the
 * egg; state 0x258 shows another egg then goes back to 0x1f4. */
void runEggPanel(void) {
    struct EggPanel *panel;
    struct Window *win;
    struct WindowParams params;

    panel = (struct EggPanel *) getCurrentTask();
    if (panel->wait != 0) {
        panel->wait--;
        return;
    }
    switch (panel->state) {
        case 0:
            panel->gfxSlot  = loadMainFontFileSlot(0x76, -1, panel->palette);
            params.flags    = 0;
            params.x        = 0;
            params.y        = 0;
            params.gfxSlot  = panel->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x20;
            params.height   = 0x18;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0x100;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            panel->window   = createWindow(&params);
            win             = getWindow(panel->window);
            win->sprites[0] = createLoopingSubSprite(0x157, 0x3E7, 0x3E7, panel->unk21, 0, 0, 0, 0);
            win->sprites[1] = createLoopingSubSprite(0x157, 0x3E7, 0x3E7, panel->unk21, 0, 0, 0, 0);
            win->sprites[2] = createLoopingSubSprite(0x157, 0x3E7, 0x3E7, panel->unk21, 0, 0, 0, 0);
            win->sprites[3] = createLoopingSubSprite(0x157, 0x3E7, 0x3E7, panel->unk21, 0, 0, 0, 0);
            panel->unk28    = -1;
            drawEggPanel(panel->window, panel->egg, &panel->unk28);
            panel->state = 0x1F4;
            break;
        case 0x1F4:
            break;
        case 0x258:
            drawEggPanel(panel->window, panel->nextEgg, &panel->unk28);
            panel->egg   = panel->nextEgg;
            panel->state = 0x1F4;
            break;
        case 0x2710:
            closeEggPanel();
            break;
    }
}
/* Draws the DigiEgg panel's window: the egg's kind, its hatch count and
 * size, its three possible species and its hatch text, and makes the egg's
 * main actor when it has hatched. */
void drawEggPanel(u8 window, s8 egg, s32 *actor) {
    struct Window *win;
    struct EggRecord *record;
    struct DigiEgg *eggData;
    struct Actor *mainActor;
    void *text;

    fillWindowMap24(window, -1, -1, -1, -1, 0xFFFF);
    if (*actor != -1) {
        endMainActor(*actor);
        *actor = -1;
    }
    win = getWindow(window);
    /* match depends on comparing egg with -1 rather than 0. */
    if (egg > -1) {
        setWindowRedrawRect(window, 0, 0);
        record  = &EGG_GALLERY[egg];
        eggData = getDigiEgg(egg);
        setNumberTextArgFlags(0, egg + 1, 2, 1);
        text = getTableString(data_0211738c, 4);
        drawWindowText(window, 0, 0, 5, 2, text, 0, 2, 0x88);
        setNumberTextArg(0, record->count, 3);
        text = getTableString(data_0211738c, 5);
        drawWindowText(window, 4, 0x10, 4, 2, text, 0x1A, 2, 8);
        setNumberTextArg(0, record->bestSize / 10, 3);
        setNumberTextArg(1, record->bestSize % 10, 1);
        text = getTableString(data_0211738c, 6);
        drawWindowText(window, 2, 0x14, 7, 2, text, 0x22, 2, 8);

        if (record->hatched & 1) {
            text = getSpeciesShortName(eggData->species[0]);
            drawWindowText(window, 0x12, 0x10, 8, 2, text, 0xD0, 2, 0x80);
            setMainSpritePos(win->sprites[0], 0x78, 0x90);
            setMainSpriteAnim(win->sprites[0], (s16) getSpeciesRecordByte3(eggData->species[0]), -1);
        } else {
            setMainSpritePos(win->sprites[0], 0x3E7, 0x3E7);
        }
        if (record->hatched & 2) {
            text = getSpeciesShortName(eggData->species[1]);
            drawWindowText(window, 0x12, 0x12, 8, 2, text, 0xE0, 2, 0x80);
            setMainSpritePos(win->sprites[1], 0x78, 0xA0);
            setMainSpriteAnim(win->sprites[1], (s16) getSpeciesRecordByte3(eggData->species[1]), -1);
        } else {
            setMainSpritePos(win->sprites[1], 0x3E7, 0x3E7);
        }
        if (record->hatched & 4) {
            text = getSpeciesShortName(eggData->species[2]);
            drawWindowText(window, 0x12, 0x14, 8, 2, text, 0xF0, 2, 0x80);
            setMainSpritePos(win->sprites[2], 0x78, 0xB0);
            setMainSpriteAnim(win->sprites[2], (s16) getSpeciesRecordByte3(eggData->species[2]), -1);
        } else {
            setMainSpritePos(win->sprites[2], 0x3E7, 0x3E7);
        }

        if (record->count != 0) {
            text = getSpeciesShortName(egg + 0x17A);
            drawWindowText(window, 2, 2, 8, 2, text, 0xA, 2, 0x80);
            *actor           = createMainActorInFreeSlot((u16) (egg + 0x135), 0x30, 0x58, 1);
            mainActor        = getMainActor(*actor);
            mainActor->unk82 = 1;
            mainActor->unk80 = 0;
            loadTextBank(0x56);
            text = getTextBankText(egg);
        } else {
            loadTextBank(0x55);
            text = getTextBankText(egg);
        }
        drawWindowText(window, 0xD, 4, 0x10, 0xA, text, 0x30, 2, 0x84);
        freeTextBank();
    } else {
        setWindowRedrawRect(window, 0, 0x18);
    }
}

/* Shows another egg on the open DigiEgg panel. */
void showEggOnPanel(s8 egg) {
    struct EggPanel *panel;

    if (getUiFlag(UI_FLAG_EGG_PANEL) == 0) {
        return;
    }
    panel = findTask(data_021da3fc);
    if (panel->egg != egg) {
        panel->state   = STATE_SHOW_NEXT;
        panel->nextEgg = egg;
    }
}

/* Closes the DigiEgg panel. */
void closeEggPanel(void) {
    struct EggPanel *panel;

    if (getUiFlag(UI_FLAG_EGG_PANEL) == 0) {
        return;
    }
    panel = findTask(data_021da3fc);
    if (panel->unk28 != -1) {
        endMainActor(panel->unk28);
    }
    closeWindow(panel->window);
    releaseGfxSlot(panel->gfxSlot);
    endTask(panel);
    data_021da3fc = 0;
    clearUiFlag(UI_FLAG_EGG_PANEL);
}

/* Starts the menu around the DigiEgg panel (runEggMenuTask) on an egg,
 * unless it runs. */
void openEggMenu(s8 unk20, s8 palette, s8 unk22, s8 unk23, u16 egg) {
    struct EggMenu *menu;

    if (getUiFlag(UI_FLAG_EGG_MENU) != 0) {
        return;
    }
    menu          = createTask(runEggMenuTask, 0x113);
    menu->state   = 0;
    menu->wait    = 0;
    menu->unk20   = unk20;
    menu->palette = palette;
    menu->unk22   = unk22;
    menu->unk23   = unk23;
    menu->egg     = egg;
    data_021da400 = getTaskId(menu);
    setUiFlag(UI_FLAG_EGG_MENU);
}
