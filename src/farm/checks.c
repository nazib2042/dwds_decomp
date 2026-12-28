#include "farm/checks.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/game_state.h"
#include "engine/save/progress.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "farm/data.h"
#include "farm/event_script.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farm_task.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/panel_digimon.h"
#include "farm/panel_pages.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "field/actors/actor_walk.h"
#include "field/map/map.h"
#include "items/inventory.h"
#include "menus/digiconvert/digiconvert_open.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The task tickFarmTask starts on state 0x14: it marks the farm's digimon
 * with sprites, previews the one picked, and runs its event script. */
void tickFarmDigimonInteractionTask(void) {
    struct FarmTask *parent;
    struct Task022920f0 *task;
    u16 pressed;
    s32 value;

    parent  = findTask(FARM_TASK_ID);
    task    = (struct Task022920f0 *) getCurrentTask();
    pressed = getPadPressed();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            updateQuestEventFlags();
            createFarmTaskSprites(FARM_TASK_ID);
            parent->unk4C = 0;
            parent->unk4E = 0;
            openFarmDigimonPanelById(0, 9, 0);
            task->state = 300;
            break;
        case 300:
            if ((pressed & PAD_BUTTON_B) != 0 || isSpriteTapped(parent->unk38) != 0) {
                playSound(3);
                freeFarmTaskSprites(FARM_TASK_ID, 0);
                task->state = 10000;
            } else if ((pressed & PAD_BUTTON_A) != 0 || getTouchTap() != 0) {
                if (parent->picked != -1) {
                    playSound(1);
                    task->digimon = data_ov005_022a1d9c[parent->picked];
                    task->actor   = FARM_DIGIMON_ACTORS[parent->picked];
                    showDigimonInFarmPanelById(task->digimon);
                    freeFarmTaskSprites(FARM_TASK_ID, 1);
                    task->state = 500;
                    return;
                }
            }
            task->unk26 = 0;
            handleFarmScreenInput(parent, 0x100);
            if ((pressed & 0x300) != 0) {
                task->wait = 1;
            }
            if (parent->picked != -1) {
                showDigimonInFarmPanelById(data_ov005_022a1d9c[parent->picked]);
            }
            break;
        case 500: {
            struct Actor *actor = getSubActor(task->actor);

            actor->frameTime = 0;
            actor->animation = 0x10;
            setTextArg(0, getDigimonName(task->digimon));
            if ((getDigimonStatusBitsById(task->digimon) & 8) != 0 || SAVE->unk443C == 0) {
                task->thread = startEventScript(0x1a9);
                setScriptThreadVar(task->thread, 0, findDigimonIndex(task->digimon));
                setScriptThreadVar(task->thread, 1, task->actor);
                task->quest = getFirstSetQuestIndex();
                task->state++;
            } else {
                task->state = 600;
            }
            break;
        }
        case 501:
            if (isScriptThreadUsed(task->thread) == 1) {
                break;
            }
            value = getScriptGlobal(SCRIPT_GLOBAL(24));
            switch (value) {
                case 0:
                    break;
                case 1:
                    setDigimonStatusBitsById(task->digimon, 8);
                    SAVE->unk443C = task->digimon;
                    setFlag2BC(getFirstSetQuestIndex());
                    task->state = 10000;
                    break;
                case 2:
                    clearDigimonStatusBitsById(task->digimon, 8);
                    SAVE->unk443C = 0;
                    task->state   = 10000;
                    break;
                case 3: {
                    struct QuestRecord *entry;

                    clearDigimonStatusBitsById(task->digimon, 8);
                    entry = getQuestRecord(task->quest);
                    addSaveUnk3E38(entry->points);
                    addDigimonUnk70(task->digimon, 0x32);
                    addItem(entry->item, 1);
                    addMoney(entry->money);
                    SAVE->unk443C = 0;
                    task->state   = 10000;
                    break;
                }
                case 4:
                    clearDigimonStatusBitsById(task->digimon, 8);
                    SAVE->unk443C = 0;
                    task->state   = 10000;
                    break;
                case 5:
                    task->state = 10000;
                    break;
                case 99:
                    task->state = 600;
                    break;
            }
            updateQuestEventFlags();
            break;
        case 600:
            task->event = pickFarmDigimonEvent(task->digimon, getFarmId((s8) task->slot));
            openDigimonNameWindow(task->actor, task->digimon, getFarmId((s8) task->slot), task->event);
            task->state++;
            break;
        case 601: {
            struct Farm *farm;

            if (isDigimonNameWindowOpen() != 0) {
                break;
            }
            doNothingOnFarmEvent(task->actor, task->digimon, task->event);
            switch (task->event) {
                case 0x3a:
                case 0x3b:
                    clearAllDigimonFlags(0x10);
                    break;
                case 0x3d:
                case 0x3e:
                case 0x3f:
                    clearFarmDigimonFlags(getFarmId((s8) task->slot), 0x20);
                    break;
                case 0x40:
                case 0x41:
                case 0x42:
                case 0x43:
                case 0x44:
                case 0x45:
                case 0x46:
                case 0x47:
                case 0x48:
                case 0x49:
                    clearFarmDigimonFlags(getFarmId((s8) task->slot), 0x40);
                    break;
                case 0x22:
                    setDigimonFlags(task->digimon, 0x80);
                    break;
                case 0x23:
                case 0x24:
                case 0x25:
                case 0x26:
                    setDigimonFlags(task->digimon, 0x100);
                    break;
                case 0x27:
                    setDigimonFlags(task->digimon, 0x200);
                    break;
                case 0x4e:
                    farm = findDigimonFarm(task->digimon);
                    if (setFlagsOnOtherFarmDigimon(farm->id, task->digimon, 0x20) != 0) {
                        farm->unk64 = task->digimon;
                    }
                    clearDigimonFlags(task->digimon, 0xffff);
                    setDigimonFlags(task->digimon, 2);
                    break;
            }
            if (task->event != 0x4e) {
                setDigimonFlags(task->digimon, 1);
            }
            resumeSubActorWander(FARM_DIGIMON_ACTORS[parent->picked]);
            parent->picked = -1;
            createFarmTaskSprites(FARM_TASK_ID);
            task->wait  = 8;
            task->state = 300;
            break;
        }
        case 10000:
            resumeSubActorWander(FARM_DIGIMON_ACTORS[parent->picked]);
            parent->picked = -1;
            setSubWindowBackgrounds(0, 1);
            closeFarmDigimonPanel();
            endTask(task);
            data_021e5ca4 = 0;
            break;
    }
}

/* Makes the sprites of tickFarmTask's task: the icon, the back and confirm
 * sprites, and the marks over its digimon. */
void createFarmTaskSprites(s32 id) {
    struct FarmTask *task = findTask(id);
    s32 i;

    task->icon   = createLoopingMainSprite(0x1cf, task->iconX, task->iconY, 0, 0, 0, 0, 1);
    task->unk3A  = createLoopingMainSprite(0x1c4, 0x3e7, 0x3e7, 0, 0, 0xc0, 3, 0);
    task->unk38  = createLoopingMainSprite(0x1d0, 0x18, 0xa0, 8, 0, 0x81, 2, 0);
    task->picked = -1;
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        task->marks[i] = 0xffff;
        if (data_ov005_022a1d9c[i] != 0) {
            task->marks[i] = createLoopingMainSprite(0x1f4, 0x3e7, 0x3e7, 0, 0, 0x40, 1,
                                                     (getDigimonStatusBitsById(data_ov005_022a1d9c[i]) & 8) ? 1 : 0);
        }
    }
}

/* Frees the sprites of tickFarmTask's task id, and the pick of its digimon
 * unless keepPicked. */
void freeFarmTaskSprites(s32 id, s32 keepPicked) {
    struct FarmTask *task = findTask(id);
    s32 i;

    freeSubSpriteSlot(&task->icon);
    freeSubSpriteSlot(&task->unk3A);
    freeSubSpriteSlot(&task->unk38);
    if (keepPicked == 0 && task->picked != -1) {
        resumeSubActorWander(FARM_DIGIMON_ACTORS[task->picked]);
        task->picked = -1;
    }
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (task->marks[i] != 0xFFFF) {
            freeSubSpriteSlot(&task->marks[i]);
        }
    }
}

/* Does nothing. */
void doNothingOnFarmEvent(u16 actor, s32 digimon, s16 event) {}

/* Frees the actors of the farm's digimon and makes them again
 * (createFarmDigimonSubActors). */
void rebuildFarmDigimonActors(void) {
    freeFarmDigimonSubActors();
    findFarmSlot(data_ov005_022a1d0c);
    createFarmDigimonSubActors();
}

/* These checks give 1 when the digimon id can be used, or a negative reason
 * why not; the farm task (tickFarmTask) runs them for its menus. This one
 * fails with -6 when id is already in getDigimonPartySlot's list of 10 ids and -7
 * when 6 of them are in use: probably the party, whose texts are "Already in
 * your party" and "Your party is full". The ones below fail with -5 when id is
 * the only one in the list. */
s32 checkDigimonCanJoinParty(s32 id) {
    struct Digimon *digimon = getDigimon(id);
    u16 status;

    if (getDigimonPartySlot(id) != -1) {
        return -6;
    }
    if (countPartyDigimon() >= 6) {
        return -7;
    }
    status = getDigimonStatusBits(digimon);
    if (status & 8) {
        return -1;
    }
    if (status & 2) {
        return -2;
    }
    if (status & 4) {
        return -3;
    }
    if (status & 0x10) {
        return -4;
    }
    return 1;
}

/* The same without the check for a full party. */
s32 checkDigimonCanJoinPartyNoLimit(s32 id) {
    struct Digimon *digimon = getDigimon(id);
    u16 status;

    if (getDigimonPartySlot(id) != -1) {
        return -6;
    }
    status = getDigimonStatusBits(digimon);
    if (status & 8) {
        return -1;
    }
    if (status & 2) {
        return -2;
    }
    if (status & 4) {
        return -3;
    }
    if (status & 0x10) {
        return -4;
    }
    return 1;
}

/* Fails with -1 for status bit 8, -5 for the list's only digimon and -13 for
 * status bit 4. */
s32 checkDigimonCanMoveToFarm(s32 id) {
    u16 status = getDigimonStatusBits(getDigimon(id));

    if (status & 8) {
        return -1;
    }
    if (getDigimonPartySlot(id) != -1 && countPartyDigimon() == 1) {
        return -5;
    }
    if (status & 4) {
        return -13;
    }
    return 1;
}

/* Fails with -1 for status bit 8, -5 for the list's only digimon and -8 when
 * getDigimonPlace gives 2 for it. */
s32 checkDigimonCanMoveElsewhere(s32 id) {
    if (getDigimonStatusBits(getDigimon(id)) & 8) {
        return -1;
    }
    if (getDigimonPartySlot(id) != -1 && countPartyDigimon() == 1) {
        return -5;
    }
    if (getDigimonPlace(id) == 2) {
        return -8;
    }
    return 1;
}

/* Fails with -9 for status bit 8 and -5 for the list's only digimon. */
s32 checkDigimonCanDelete(s32 id) {
    if (getDigimonStatusBits(getDigimon(id)) & 8) {
        return -9;
    }
    if (getDigimonPartySlot(id) != -1 && countPartyDigimon() == 1) {
        return -5;
    }
    return 1;
}

/* Closes the screen of tickFarmTask's task, fading out, and gives it back
 * state 0. */
void tickDigiconvertTransitionTask(void) {
    struct Task02291a34 *task = (struct Task02291a34 *) getCurrentTask();
    struct FarmTask *parent   = findTask(FARM_TASK_ID);

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            if (data_021e5c80 != -1) {
                stopSubPaletteEffects(data_021e5c80);
            }
            if (data_021e5c98 != -1) {
                stopSubPaletteEffects(data_021e5c98);
            }
            data_021e5c80 = -1;
            data_021e5c98 = -1;
            if (data_021e5cc0 != 0) {
                closeButtonGroup(data_021e5cc0);
            }
            if (data_021e5cac != 0) {
                closeButtonGroup(data_021e5cac);
            }
            data_021e5cc0 = 0;
            data_021e5cac = 0;
            freeTextBank();
            closeAllWindows();
            freeAllGfxSlotBuffers();
            freeMainSprites();
            freeSubSprites();
            endMainActorTask();
            endSubActorTask();
            stopSubMapTask();
            freeFarmMapBackground();
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
            task->wait = 8;
            task->state++;
            break;
        case 1:
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            task->state++;
            break;
        case 2:
            loadOverlay(3);
            loadBattleCharsAndOpenDigiconvert();
            task->state = 300;
            break;
        case 300:
            if (isDigiconvertClosed() == 0) {
                break;
            }
            loadOverlay(2);
            task->state = 10000;
            break;
        case 10000:
            endTask(task);
            parent->state = 0;
            data_021e5ca4 = 0;
            break;
    }
}
