#include "engine/script/interpreter.h"
#include "eggs/egg_breeding.h"
#include "eggs/egg_hatch.h"
#include "eggs/egg_list.h"
#include "eggs/egg_panel.h"
#include "eggs/family_tree_sprites.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_upload.h"
#include "engine/script/cmd_choice.h"
#include "engine/script/cmd_core.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/dial.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_files.h"
#include "field/event_scripts/event_scripts.h"
#include "link/farm_visit.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The DigiEgg menu's task: sets up its window, sprites and grid, moves between
 * pages of eggs, opens the egg panel and list, and closes its popup. */
void runEggMenuTask(void) {
    struct FieldPopupTask *task;
    struct Window *window;
    struct WindowParams params;
    s32 i;

    task = (struct FieldPopupTask *) getCurrentTask();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            task->page     = 0;
            task->selected = 0;
            if (!(task->egg & 2)) {
                startSubMapFadeOut();
                task->wait = 0x20;
            }
            task->state = 0xC8;
            break;
        case 0xC8:
            setSubWindowBackgrounds(0, 1);
            task->font         = loadSubFontFileSlot(0x77, -1, task->palette);
            params.flags       = 1;
            params.x           = 2;
            params.y           = 4;
            params.gfxSlot     = task->font;
            params.unk8        = 0;
            params.unkA        = 0;
            params.width       = 0x1C;
            params.height      = 0x11;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0x20;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            task->window       = createWindow(&params);
            window             = getWindow(task->window);
            window->sprites[0] = createLoopingMainSprite(0x413, (s16) (window->x * 8 - 4), (s16) (window->y * 8 + 0x34),
                                                         task->unk23, 0, 0, 0, 0);
            window->sprites[1] = createLoopingMainSprite(0x413, (s16) (window->x * 8 + 0xD4), (s16) (window->y * 8 + 0x34),
                                                         task->unk23, 0, 0, 0, 1);
            window->sprites[2] = createLoopingMainSprite(0x411, 0, 0, (u16) (task->unk23 + 1), 0, 0x40, 1, 0);
            window->sprites[3] = createLoopingMainSprite(0x412, 0xB8, 0x10, (u16) (task->unk23 + 2), 0, 0x40, 1, 0);
            window->sprites[4] = createLoopingMainSprite(0x40C, 0, 0xC0, (u16) (task->unk23 + 2), 0, 0x40, 1, 0);
            window->sprites[5] = createLoopingMainSprite(0x1CF, 0x3E7, 0x3E7, (u16) (task->unk23 + 3), 0, 0x40, 1, 0);
            task->state++;
            break;
        case 0xC9:
            layoutEggPage(task->window, task->page, task->sprites);
            task->state++;
            break;
        case 0xCA:
            if (task->egg & 1) {
                openEggPanel(0, task->unk20, task->unk22, 0);
            }
            task->state++;
            break;
        case 0xCB:
            window        = getWindow(task->window);
            task->buttons = createButtonGroup(2, 0, eggMenuButtonCallback);
            for (i = 0; i < 16; i++) {
                addRectButton((s16) (window->x * 8 + data_02116bcc[i][0]), (s16) (window->y * 8 + data_02116bcc[i][1]), 0x20,
                              0x28, 0, task->buttons);
            }
            addSpriteButton(window->sprites[0], 8, task->buttons);
            addSpriteButton(window->sprites[1], 8, task->buttons);
            addSpriteButton(window->sprites[3], 8, task->buttons);
            addSpriteButton(window->sprites[4], 8, task->buttons);
            task->state = 0x1F4;
            break;
        case 0x1F4:
            switch (task->selected) {
                case -1:
                    setWindowRedrawRectWithSize(task->window, 0x20, 4, 3, 0);
                    task->page--;
                    if (task->page < 0) {
                        task->page = 2;
                    }
                    playSound(0xD);
                    task->state = 0x258;
                    break;
                case -2:
                    setWindowRedrawRectWithSize(task->window, -0x20, 4, 3, 0);
                    task->page++;
                    if (task->page > 2) {
                        task->page = 0;
                    }
                    playSound(0xD);
                    task->state = 0x2BC;
                    break;
                case -3:
                    playSound(0xE);
                    task->state = 0x320;
                    break;
                case -4:
                    playSound(3);
                    task->state = 0x2710;
                    break;
            }
            break;
        case 0x258:
            if (hasWindowFlag200(task->window) != FALSE) {
                return;
            }
            clearPopupSpriteCells(task->window, task->sprites);
            setWindowRedrawRect(task->window, -0x20, 0);
            task->state++;
            break;
        case 0x259:
            layoutEggPage(task->window, task->page, task->sprites);
            memcpy(getSubPaletteColor((s16) ((u8) task->palette << 4)),
                   getSubPaletteBase((s16) (((u8) task->palette + task->page) << 4)), 0x20);
            markSubStandardPalettesDirty();
            setWindowRedrawRectWithSize(task->window, 2, 4, 3, 0);
            task->state++;
            break;
        case 0x25A:
            if (hasWindowFlag200(task->window) == FALSE) {
                task->selected = 0;
                task->state    = 0x1F4;
            }
            break;
        case 0x2BC:
            if (hasWindowFlag200(task->window) != FALSE) {
                return;
            }
            clearPopupSpriteCells(task->window, task->sprites);
            setWindowRedrawRect(task->window, 0x20, 0);
            task->state++;
            break;
        case 0x2BD:
            /* match depends on keeping this case separate from 0x259: the
             * original emits the same handler twice. */
            layoutEggPage(task->window, task->page, task->sprites);
            memcpy(getSubPaletteColor((s16) ((u8) task->palette << 4)),
                   getSubPaletteBase((s16) (((u8) task->palette + task->page) << 4)), 0x20);
            markSubStandardPalettesDirty();
            setWindowRedrawRectWithSize(task->window, 2, 4, 3, 0);
            task->state++;
            break;
        case 0x2BE:
            /* match depends on keeping this case separate from 0x25A. */
            if (hasWindowFlag200(task->window) == FALSE) {
                task->selected = 0;
                task->state    = 0x1F4;
            }
            break;
        case 0x320:
            clearPopupSpriteCells(task->window, task->sprites);
            closeButtonGroup(task->buttons);
            closeWindow(task->window);
            releaseGfxSlot(task->font);
            closeEggPanel();
            task->state++;
            break;
        case 0x321:
            openEggList(task->palette, task->unk23, 0);
            task->state++;
            break;
        case 0x322:
            if (isEggListOpen() == FALSE) {
                task->state = 0x383;
            }
            break;
        case 0x383:
            task->selected = 0;
            task->state    = 0xC8;
            break;
        case 0x2710:
            closeEggPanel();
            closeEggPopup();
            if (!(task->egg & 2)) {
                startSubMapFadeIn();
            }
            break;
    }
}

/* Lays out the 16 eggs of a page: makes their actors, hides empty cells'
 * sprites and draws their numbers. */
void layoutEggPage(u8 window, s8 page, s16 *sprites) {
    s32 i;
    struct Window *win;
    struct Actor *actor;
    union Fixed16 mapX;
    union Fixed16 mapY;
    u16 text[16];
    s32 base;
    s32 index;
    /* match depends on the local gallery pointer: it gives the literal load r2. */
    struct EggRecord *eggs;

    eggs = EGG_GALLERY;
    win  = getWindow(window);
    fillWindowMap24(window, -1, -1, -1, -1, 0xFFFF);
    getSubMapView(&mapX.value, &mapY.value, NULL, NULL);
    base = page << 4;
    for (i = 0, index = base; i < 16; index++, i++) {
        if (eggs[index].count != 0) {
            sprites[i] = createSubActorInFreeSlot(
                (u16) (i + 0x135 + base), (s16) (mapX.part.whole + win->x * 8 + data_02116bcc[i][0] + 0x10),
                (s16) (mapY.part.whole + win->y * 8 + data_02116bcc[i][1] + 0x20), (u16) (i + 0x10));
            actor        = (struct Actor *) getSubActor(sprites[i]);
            actor->unk82 = 0x41;
            actor->unk80 = 1;
        } else {
            sprites[i] = -1;
        }
        formatNumber(index + 1, 2, text, 1);
        drawWindowText(window, (s16) (data_02116bcc[i][0] / 8), (s16) (data_02116bcc[i][1] / 8 + 4), 2, 1, text, (u16) (i * 2),
                       5, 2);
    }
}

/* Moves the egg menu's selection by the pad and window sprites and shows the
 * selected egg on the panel. */
void eggMenuButtonCallback(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct FieldPopupTask *task;
    struct Actor *actor;
    union Fixed16 mapX;
    union Fixed16 mapY;
    u16 held;
    s32 i;
    /* match depends on window being declared after the other locals: it
     * gives cursor r6 and window r5. */
    struct Window *window;

    held   = getPadPressed();
    task   = (struct FieldPopupTask *) findTask(data_021da400);
    window = getWindow(task->window);
    getSubMapView(&mapX.value, &mapY.value, NULL, NULL);
    if (task->selected >= 0) {
        if (task->selected != cursor) {
            showEggOnPanel((s8) (cursor + (task->page << 4)));
            task->selected = cursor;
        } else if ((held & 0x200) || isSpriteTapped(window->sprites[0]) != 0) {
            task->selected = -1;
        } else if ((held & 0x100) || isSpriteTapped(window->sprites[1]) != 0) {
            task->selected = -2;
        } else if ((held & 0x400) || isSpriteTapped(window->sprites[3]) != 0) {
            task->selected = -3;
        } else if ((held & PAD_BUTTON_B) || isSpriteTapped(window->sprites[4]) != 0) {
            task->selected = -4;
        }
        showEggOnPanel((s8) (cursor + (task->page << 4)));
        setSubSpritePos(window->sprites[5], (u16) (window->x * 8 + data_02116bcc[cursor][0] + 0x10),
                        (u16) (window->y * 8 + data_02116bcc[cursor][1] + 0x10));
    } else {
        setSubSpritePos(window->sprites[5], 0x3E7, 0x3E7);
    }
    for (i = 0; i < 16; i++) {
        if (task->sprites[i] != -1) {
            actor    = (struct Actor *) getSubActor(task->sprites[i]);
            actor->x = (s16) (mapX.part.whole + window->x * 8 + data_02116bcc[i][0] + 0x10);
            actor->y = (s16) (mapY.part.whole + window->y * 8 + data_02116bcc[i][1] + 0x20);
        }
    }
}

/* Whether the field popup of runEggMenuTask (system flag 0xE) is open. */
BOOL isEggPopupOpen(void) {
    if (getUiFlag(0xE) != 0) {
        return TRUE;
    }
    return FALSE;
}

/* Closes the field popup of runEggMenuTask: its window, sprites, buttons and
 * font. */
void closeEggPopup(void) {
    struct FieldPopupTask *task;

    if (getUiFlag(0xE) == 0) {
        return;
    }
    task = findTask(data_021da400);
    clearPopupSpriteCells(task->window, task->sprites);
    closeButtonGroup(task->buttons);
    closeWindow(task->window);
    releaseGfxSlot(task->font);
    endTask(task);
    data_021da400 = 0;
    clearUiFlag(0xE);
}

/* Removes the actors of a popup's sprite cells and marks them none. */
void clearPopupSpriteCells(u8 window, s16 *sprites) {
    s32 i;

    getWindow(window);
    for (i = 0; i < 16; i++) {
        if (sprites[i] != -1) {
            endSubActor(sprites[i]);
            sprites[i] = -1;
        }
    }
}

/* Calls getDigimonStatusBits with getPartnerDigimon's result for a Digimon id. */
void getOtherDsDigimonStatus(s32 id) {
    getDigimonStatusBits((void *) getPartnerDigimon(id));
}

/* The farm (0-3) a Digimon is on, or -1. */
s32 findDigimonFarmIndex(s32 id) {
    s32 i;
    s32 j;
    struct Farm *group;

    if (id == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        group = getOtherDsFarmAtPlace(i);
        if (group == NULL) {
            return -1;
        }
        for (j = 0; j < 8 && group->digimon[j] != 0; j++) {
            if (id == group->digimon[j]) {
                return i;
            }
        }
    }
    return -1;
}

/* Starts the script interpreter task and resets the threads, globals and
 * script-owned handles. */
void initScripts(void) {
    struct ScriptTask *task;
    s32 i;

    task        = (struct ScriptTask *) createTask(tickScripts, 0x123);
    SCRIPT_TASK = getTaskId(task);
    task->state = 0;
    task->unk20 = 0;
    task->unk22 = 0;
    for (i = 0; i < SCRIPT_THREAD_COUNT; i++) {
        SCRIPT_THREADS[i].flags = 0;
    }
    SCRIPT_SAVED_BGM = -1;
    data_021d8cb8    = 0;
    for (i = 0; i < 4; i++) {
        data_021d8ccc[i] = 0;
    }
    data_021d8cbc = 0;
    data_021d8cc0 = 0;
    for (i = 0; i < 8; i++) {
        data_021d8cdc[i] = 0;
    }
    data_021d8ca8          = 0;
    data_021d8c94          = -1;
    *(s8 *) &data_021d8c90 = -1;
    data_021d8cb0          = -1;
    data_021d8c9c          = -1;
    data_021d8c98          = -1;
    data_021d8cac          = -1;
    CHOICE_MENU_TASK       = 0;
}

/* The script interpreter's task: runs each awake thread's commands until one
 * waits, steps its sprites' curves and wakes sleeping threads. */
void tickScripts(void) {
    struct ScriptTask *task;
    struct ScriptThread *thread;
    s32 i;

    task = (struct ScriptTask *) getCurrentTask();
    switch (task->state) {
        case 0:
            task->state = 0x12C;
        case 0x12C:
            for (i = 0; i < SCRIPT_THREAD_COUNT; i++) {
                thread = &SCRIPT_THREADS[i];
                if (!(thread->flags & SCRIPT_THREAD_RUNNING)) {
                    continue;
                }
                if (thread->flags & 0x18) {
                    if (stepCurve(&thread->curve) == FALSE) {
                        thread->curve.frame = -1;
                    }
                    if (thread->flags & SCRIPT_THREAD_MOVING_SPRITES) {
                        if (thread->mainSprite != 0xFFFF) {
                            setMainSpritePos(thread->mainSprite, thread->curve.x, thread->curve.y);
                        }
                        if (thread->subSprite != 0xFFFF) {
                            setSubSpritePos(thread->subSprite, thread->curve.x, thread->curve.y);
                        }
                    }
                    if (thread->curve.frame == -1) {
                        thread->flags &= ~0x18;
                    }
                } else if (!(thread->flags & SCRIPT_THREAD_ASLEEP)) {
                    while (SCRIPT_COMMANDS[*thread->pc++](thread) == 1) {
                    }
                } else {
                    if (thread->sleepFrames == 0) {
                        thread->flags &= ~SCRIPT_THREAD_ASLEEP;
                    } else if (thread->sleepFrames > 0) {
                        thread->sleepFrames--;
                    }
                }
            }
            break;
        case 0x1F4:
            break;
    }
}

/* Pauses the script task: tickScripts runs no thread until resumed. */
void pauseScripts(void) {
    struct ScriptTask *task = findTask(SCRIPT_TASK);

    task->state = 0x1F4;
}

/* Resumes the paused script task, loading the event scripts' overlay again. */
void resumeScripts(void) {
    struct ScriptTask *task;

    task = findTask(SCRIPT_TASK);
    if (task->state != 0x1F4) {
        return;
    }
    loadOverlay(1);
    task->state = 0x12C;
}

/* Starts a thread on an event script, searching for a free thread from 0. */
u8 startEventScript(s32 script) {
    return startEventScriptFrom(script, 0);
}

/* The index of the event script at an offset. */
s32 findEventScript(s32 offset) {
    s32 i;

    for (i = 0;; i++) {
        if (offset == (s32) EVENT_SCRIPTS.offsets[i]) {
            break;
        }
    }
    return i;
}

/* The offset of an event script in the event scripts. */
s32 getEventScriptOffset(s32 index) {
    return (s32) EVENT_SCRIPTS.offsets[index];
}

/* Starts a thread on an event script at an offset of the event scripts. */
s32 startEventScriptFrom(s32 script, s32 first) {
    struct ScriptThread *thread;
    s32 i;

    while (first < SCRIPT_THREAD_COUNT) {
        if (SCRIPT_THREADS[first].flags == 0) {
            break;
        }
        first++;
    }
    thread              = &SCRIPT_THREADS[first];
    thread->flags       = SCRIPT_THREAD_RUNNING;
    thread->index       = first;
    thread->pc          = (u16 *) ((u8 *) &EVENT_SCRIPTS + (EVENT_SCRIPTS.offsets[script] & ~1));
    thread->unk1C       = 0;
    thread->sleepFrames = 0;
    thread->mainSprite  = 0xFFFF;
    thread->subSprite   = 0xFFFF;
    thread->parent      = 0xFF;
    for (i = 0; i < 16; i++) {
        thread->children[i] = 0xFF;
    }
    thread->curve.frame = -1;
    for (i = 0; i < 8; i++) {
        thread->vars[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        ((u8 *) thread->localFlags)[i] = 0;
    }
    return first & 0xFF;
}

/* Starts a thread at a script address, searching for a free thread from
 * first. */
u8 startScriptThread(u16 *pc, s32 first) {
    struct ScriptThread *thread;
    s32 i;

    while (first < SCRIPT_THREAD_COUNT) {
        if (SCRIPT_THREADS[first].flags == 0) {
            break;
        }
        first++;
    }
    thread              = &SCRIPT_THREADS[first];
    thread->flags       = SCRIPT_THREAD_RUNNING;
    thread->index       = first;
    thread->pc          = pc;
    thread->unk1C       = 0;
    thread->sleepFrames = 0;
    thread->mainSprite  = 0xFFFF;
    thread->subSprite   = 0xFFFF;
    thread->parent      = 0xFF;
    for (i = 0; i < 16; i++) {
        thread->children[i] = 0xFF;
    }
    thread->unk70[0]    = 0xFFFF;
    thread->unk70[1]    = 0xFFFF;
    thread->unk70[2]    = 0xFFFF;
    thread->unk70[3]    = 0xFFFF;
    thread->curve.frame = -1;
    for (i = 0; i < 8; i++) {
        thread->vars[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        ((u8 *) thread->localFlags)[i] = 0;
    }
    return first;
}

/* A script thread, or NULL for an index of 16 and up. */
struct ScriptThread *getScriptThread(u32 index) {
    if (index < 16) {
        return &SCRIPT_THREADS[index];
    }
    return NULL;
}

/* Ends a script thread and its children, freeing its sprites and clearing its
 * slot in its parent. */
void endScriptThread(u8 index) {
    struct ScriptThread *thread;
    u8 parent;
    s32 i;

    if (index >= SCRIPT_THREAD_COUNT) {
        return;
    }
    thread = &SCRIPT_THREADS[index];
    if (thread->flags == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (thread->children[i] != 0xFF) {
            endScriptThread(thread->children[i]);
        }
    }
    parent = thread->parent;
    if (parent != 0xFF) {
        if (!(thread->flags & SCRIPT_THREAD_KEEP_MAIN_SPRITE) && thread->mainSprite != 0xFFFF) {
            freeMainSprite(thread->mainSprite);
        }
        if (!(thread->flags & SCRIPT_THREAD_KEEP_SUB_SPRITE) && thread->subSprite != 0xFFFF) {
            freeSubSprite(thread->subSprite);
        }
        i = 0;
        while (1) {
            if (SCRIPT_THREADS[parent].children[i] == index) {
                break;
            }
            i++;
        }
        SCRIPT_THREADS[parent].children[i] = 0xFF;
    } else {
        if (thread->mainSprite != 0xFFFF) {
            freeMainSprite(thread->mainSprite);
        }
        if (thread->subSprite != 0xFFFF) {
            freeSubSprite(thread->subSprite);
        }
    }
    thread->flags = 0;
}

/* Sets a global script variable. */
void setScriptGlobal(s32 var, s16 value) {
    SCRIPT_GLOBALS[var - SCRIPT_GLOBAL_VAR_FIRST] = value;
}
