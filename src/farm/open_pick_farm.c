#include "farm/open_pick_farm.h"
#include "eggs/egg_hatch.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/palette/palette_buffers.h"
#include "engine/save/game_state.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_labels.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/dialogue_window.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farm_screen.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/goods_placing.h"
#include "farm/panel_digimon.h"
#include "farm/panel_pick_farm.h"
#include "field/actors/actor_files.h"
#include "items/inventory.h"

/* The task of the window with a digimon's name and icon: shows the
 * interaction's texts, choices and results, runs its script, and closes. */
void tickDigimonNameWindowTask(void) {
    struct DigimonNameWindow *task;
    struct Digimon *digimon;
    const struct FarmInteractionData *interaction;
    struct Actor *actor;
    void *text;
    void *text2;
    const u16 *texts;
    u16 textId;

    task        = (struct DigimonNameWindow *) getCurrentTask();
    digimon     = getDigimon(task->digimon);
    interaction = &data_ov005_0229513c[digimon->unk1D];
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            task->window  = 0xFF;
            task->gfxSlot = -1;
            /* match depends on the s16 cast: it truncates the event offset
             * before the u16 range check, as the binary does. */
            if ((u16) (s16) (task->unk2C - 0x4D) <= 1) {
                task->state = 600;
                return;
            }
            texts = interaction->texts;
            loadTextBank(digimon->unk1D + 8);
            task->unk44 = &texts[task->unk2C * 5];
            task->unk40 = 0;
            switch (task->unk2C) {
                case 0x23:
                case 0x24:
                case 0x25:
                case 0x26:
                case 0x27:
                    task->unk4A |= 1;
                    task->unk4C = getRandom(0x2328) / 0x1194;
                    break;
            }
            task->state++;
            return;
        case 1:
            data_021d8cb8 |= 8;
            createDigimonNameWindow(task);
            actor            = getSubActor(task->actor);
            actor->frameTime = 0;
            actor->animation = 0x10;
            if (task->unk4A & 1) {
                task->state = 500;
            } else {
                task->state = 200;
            }
            return;
        case 200:
            /* match depends on the post-increment in the index: it makes the
             * binary increment unk40 before loading the text and reuse its old
             * value as the index. */
            textId = task->unk44[task->unk40++];
            if (task->unk40 > 5 || textId == 0xFFFF) {
                if (task->unk2C == 0x22) {
                    addItem(interaction->items[4], 1);
                }
                task->state = 10000;
                return;
            }
            task->unk3C = startTextPrinter(getTextBankText(textId), task->window, 5, 2, 0xF, 4, 2, 2);
            task->state = 300;
            return;
        case 300:
            if (isTaskRunning(task->unk3C) != 1) {
                task->state = 200;
            }
            return;
        case 500:
            task->unk3C = startTextPrinter(getTextBankText(task->unk44[0]), task->window, 5, 2, 0xF, 4, 2, 2);
            task->state++;
            return;
        case 501:
            if (isTaskRunning(task->unk3C) == 1) {
                return;
            }
            freeDigimonNameWindow(task);
            task->wait = 0x10;
            task->state++;
            return;
        case 502:
            if (task->unk4C != 0) {
                text  = getTextBankText(task->unk44[2]);
                text2 = getTextBankText(task->unk44[1]);
            } else {
                text  = getTextBankText(task->unk44[1]);
                text2 = getTextBankText(task->unk44[2]);
            }
            openChoiceDialog(3, text, text2);
            task->state++;
            return;
        case 503:
            if (getChoiceDialogResult() == -1) {
                return;
            }
            createDigimonNameWindow(task);
            task->state++;
            return;
        case 504: {
            s32 result = getChoiceDialogResult();

            if (task->unk2C == 0x27) {
                if (result == task->unk4C) {
                    subtractDigimonUnk72(task->digimon, 5);
                } else {
                    addDigimonUnk72(task->digimon, 5);
                }
            } else if (result == task->unk4C) {
                addItem(interaction->items[task->unk2C - 0x23], 1);
            }
            if (result == task->unk4C) {
                text = getTextBankText(task->unk44[3]);
            } else {
                text = getTextBankText(task->unk44[4]);
            }
            task->unk3C = startTextPrinter(text, task->window, 5, 2, 0xF, 4, 2, 2);
            task->state++;
            return;
        }
        case 505:
            if (isTaskRunning(task->unk3C) != 1) {
                task->state = 10000;
            }
            return;
        case 600:
            if (task->unk2C == 0x4E) {
                text = getTableString(data_0211738c, 3);
            } else {
                text = getTableString(data_0211738c, 2);
            }
            openMessage(text, 0, 0xD, 9, 2);
            task->state++;
            return;
        case 601:
            if (getMessageWindowResult() == -1) {
                return;
            }
            closeMessageWindow();
            if (task->unk2C == 0x4E) {
                task->state++;
            } else {
                task->state = 10000;
            }
            return;
        case 602:
            digimon     = getDigimon(task->digimon);
            actor       = getSubActor(task->actor);
            task->unk4E = startEventScript(0x1CB);
            setScriptThreadVar(task->unk4E, 0, (s16) getSpeciesKey(digimon->species));
            setScriptThreadVar(task->unk4E, 2, actor->x);
            setScriptThreadVar(task->unk4E, 3, actor->y);
            hatchEgg(getDigimon(task->digimon));
            setScriptThreadVar(task->unk4E, 1, (s16) getSpeciesKey(((struct Digimon *) getDigimon(task->digimon))->species));
            freeFarmDigimonSubActors();
            task->state++;
            return;
        case 603:
            if (isScriptThreadUsed(task->unk4E) != 0) {
                return;
            }
            findFarmSlot(task->farm);
            createFarmDigimonSubActors();
            task->state++;
            return;
        case 604:
            redrawDigimonInFarmPanel(task->digimon);
            task->wait = 2;
            task->state++;
            return;
        case 605:
            digimon = getDigimon(task->digimon);
            setNameEntryDigimon(digimon->id);
            setNameEntry(1, 1, 8, digimon->name);
            setNameEntryFlag();
            setNameEntryValues(8, 0);
            startNameEntryScriptTask();
            task->state++;
            return;
        case 606:
            if (isNameEntryArg2Two() != 1) {
                return;
            }
            redrawDigimonInFarmPanel(task->digimon);
            addItem(0x2F, 1);
            data_021d8cb8 &= ~8;
            endTaskById(data_ov005_022a1d1c);
            data_ov005_022a1d1c = 0;
            return;
        case 10000:
            if ((digimon->flags & 0x400) == 0) {
                subtractDigimonUnk72(task->digimon, 0xF);
                addDigimonUnk70(task->digimon, 4);
                setDigimonFlags(task->digimon, 0x400);
                clearDigimonFlags(task->digimon, 0xC000);
                redrawDigimonInFarmPanel(task->digimon);
            }
            freeDigimonNameWindow(task);
            freeTextBank();
            data_021d8cb8 &= ~8;
            endTaskById(data_ov005_022a1d1c);
            data_ov005_022a1d1c = 0;
            return;
    }
}

/* Opens the window and its sprite, icon and texts for the actor. */
void createDigimonNameWindow(struct DigimonNameWindow *task) {
    struct WindowParams params;
    struct Rect rect;

    task->gfxSlot = loadSubFontFileSlot(0xB, -1, 0xE);
    getMainTextSpriteRect(&rect, task->actor, 0);
    params.flags    = 3;
    params.x        = rect.x;
    params.y        = rect.y;
    params.gfxSlot  = task->gfxSlot;
    params.unk8     = 0;
    params.unkA     = 0;
    params.width    = 0x17;
    params.height   = 8;
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    task->window    = createWindow(&params);
    task->unk32     = 0xFFFF;
    task->unk34     = 0xFFFF;
    task->icon      = 0xFFFF;
    task->nameText  = 0;
    positionDigimonNameWindowPointer(task);
    drawDigimonNameWindowIcon(task);
    drawDigimonNameWindowName(task);
}

/* Frees the name window's sprites, text, window and graphics slot. */
void freeDigimonNameWindow(struct DigimonNameWindow *task) {
    if (task->icon != 0xFFFF) {
        freeSubSprite(task->icon);
    }
    if (task->unk34 != 0xFFFF) {
        freeSubSprite(task->unk34);
    }
    if (task->unk32 != 0xFFFF) {
        freeSubSprite(task->unk32);
    }
    if (task->nameText != 0) {
        freeSubSpriteText(task->nameText);
    }
    if (task->window != 0xFF) {
        closeWindow(task->window);
    }
    if (task->gfxSlot != -1) {
        releaseGfxSlot(task->gfxSlot);
    }
}

/* Puts sprite 0x21D at the window's top when the actor is above it, or its
 * bottom when below, keeping it within the window's sides. */
void positionDigimonNameWindowPointer(struct DigimonNameWindow *task) {
    struct Window *window;
    struct Rect rect;
    s16 x;
    s16 y;
    s16 top;
    s16 anim;

    window = getWindow(task->window);
    getMainTextSpriteRect(&rect, task->actor, 0);
    x   = rect.x * 8;
    top = rect.y * 8;
    if (rect.height < top) {
        y    = window->y * 8;
        anim = 0;
    } else {
        y    = (window->y + 6) * 8;
        anim = 1;
    }
    if (rect.width - x < 0x40) {
        x = window->x * 8 + 0x29;
    } else if (rect.width - x > 0x77) {
        x = window->x * 8 + 0x6F;
    } else {
        x = rect.width - 8;
    }
    task->unk32 = createSubSprite(0x21D, x, y, 0xB, 0);
    setSubSpriteAnim(task->unk32, anim, -1);
    setSubSpriteBgPriority(task->unk32, 0);
    setSubSpriteUnk1D(task->unk32, 0x80);
}

/* Puts the icon of the digimon's species at the window's top left. */
void drawDigimonNameWindowIcon(struct DigimonNameWindow *task) {
    struct Window *window;
    struct Digimon *digimon;

    window  = getWindow(task->window);
    digimon = getDigimon(task->digimon);
    task->icon =
        createSubSprite(getSpeciesUnkC(digimon->species), (s16) ((window->x + 1) * 8), (s16) ((window->y + 2) * 8), 0xC, 0);
    setSubSpriteBgPriority(task->icon, 0);
}

/* Writes the digimon's name in the window, after sprite 0x21D. */
void drawDigimonNameWindowName(struct DigimonNameWindow *task) {
    struct Window *window;
    struct Digimon *digimon;

    window  = getWindow(task->window);
    digimon = getDigimon(task->digimon);
    task->nameText =
        startSubSpriteTextTask(digimon->name, (s16) ((window->x + 3) * 8 - 8), (s16) (window->y * 8), 0xD, 0, 0, 1, 0);
    task->unk34 = createSubSprite(0x21D, (s16) ((window->x + 2) * 8 - 8), (s16) (window->y * 8 - 2), 0xB, 0);
    setSubSpriteAnim(task->unk34, 2, -1);
    setSubSpriteBgPriority(task->unk34, 0);
    setSubSpriteUnk1D(task->unk34, 0x7E);
}

/* Opens panel 5 to pick a farm for the digimon. */
void openFarmChoice(s32 digimon, s16 flags) {
    struct FarmChoice *choice;

    if (getUiFlag(FARM_PANEL_PICK_FARM) != 0) {
        return;
    }
    choice          = createTask(tickFarmChoiceTask, 0x109);
    data_021e5cc4   = getTaskId(choice);
    choice->state   = 0;
    choice->wait    = 0;
    choice->digimon = digimon;
    choice->flags   = flags;
    setUiFlag(FARM_PANEL_PICK_FARM);
}
