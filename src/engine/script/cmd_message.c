#include "engine/script/cmd_message.h"
#include "engine/data.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/script/cmd_core.h"
#include "engine/script/cmd_window.h"
#include "engine/script/interpreter.h"
#include "engine/script/message.h"
#include "engine/script/operand.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "engine/ui/gauge.h"
#include "engine/window/dialogue_window.h"
#include "farm/open_results.h"
#include "farm/results.h"
#include "field/actors/actor_save_flash.h"
#include "field/actors/actor_tasks.h"
#include "field/map/map.h"
#include "field/map/map_character.h"
#include "field/map/map_files.h"
#include "field/map/map_state.h"

/* Command 0x111: calls resetMainMapHitRect. */
s32 cmdResetMainMapHitTracker(struct ScriptThread *thread) {
    resetMainMapHitRect();
    return 1;
}

/* Command 0x112: calls resetSubMapHitRect. */
s32 cmdResetSubMapHitTracker(struct ScriptThread *thread) {
    resetSubMapHitRect();
    return 1;
}

/* Command 0x113: starts runFarmResultsTask's task with global variable 10 and
 * ends the thread's frame. */
s32 cmdShowFarmResults(struct ScriptThread *thread) {
    struct FarmResultsTask *task;

    task        = createTask(&runFarmResultsTask, 0x107);
    task->state = 0;
    task->wait  = 0;
    task->unk64 = getScriptGlobal(SCRIPT_GLOBAL(10));
    return 0;
}

/* Leaves the field for the farm results: fades both screens out, ends the
 * map, its actors and the sprites, pauses the scripts and shows the results
 * (runFarmDayResults when unk64 is set, else openResults until
 * isResultsOpen says they are done); then loads the overlays 2, 1 and
 * 4 again, fades in, resumes the scripts and sets global variable 9 to 1. */
void runFarmResultsTask(void) {
    s32 wait;
    struct FarmResultsTask *task;

    task = (struct FarmResultsTask *) getCurrentTask();
    wait = task->wait;
    if (wait > 0) {
        task->wait = wait - 1;
        return;
    }
    switch (task->state) {
        case 0:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x800, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x800, 0, 0, 4);
            task->wait  = 0x20;
            task->state = task->state + 1;
            return;
        case 1:
            saveSubMapState();
            saveSubActors();
            task->state = task->state + 1;
            return;
        case 2:
            freeMainSprites();
            freeSubSprites();
            endSubActorTask();
            stopSubMapSpriteTask();
            stopSubMapTask();
            task->state = task->state + 1;
            return;
        case 3:
            pauseScripts();
            if (task->unk64 != 0) {
                runFarmDayResults();
                task->wait  = 8;
                task->state = 0x2710;
                return;
            }
            openResults();
            task->state = 0x1F4;
            return;
        case 0x1F4:
            if (isResultsOpen() == 0) {
                task->state = 0x2710;
            }
            return;
        case 0x2710:
            loadOverlay(2);
            loadOverlay(1);
            loadOverlay(4);
            task->state = task->state + 1;
            return;
        case 0x2711:
            restoreSubMap();
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x800, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x800, 0, 0, 4);
            task->wait  = 0x20;
            task->state = task->state + 1;
            return;
        case 0x2712:
            resumeScripts();
            startSubMapScrollEffects();
            setScriptGlobal(SCRIPT_GLOBAL(9), 1);
            endTask(task);
            return;
    }
}

/* Command 0xAC: prints a text (three operands, as runMainMessageTask's task
 * takes them) in the sub message window and sleeps until it ends. */
s32 cmdPrintMainMessageText(struct ScriptThread *thread) {
    struct MessageWindowTask *window;
    s16 text;
    s16 nameText;
    s16 unk2A;
    struct MessageTask *task;

    window         = findTask(data_021e33d8);
    text           = readOperand(thread);
    nameText       = readOperand(thread);
    unk2A          = readOperand(thread);
    task           = createTask(&runMainMessageTask, 0x107);
    task->state    = 0;
    task->wait     = 0;
    task->flags    = 0;
    task->text     = text;
    task->nameText = nameText;
    task->unk2A    = unk2A;
    task->window   = window->window;
    task->unk30    = window->unk2E;
    task->unk64    = window->unk26;
    task->thread   = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Command 0xAD: prints a text (three operands, as runSubMessageTask's task
 * takes them) in the main message window and sleeps until it ends. */
s32 cmdPrintSubMessageText(struct ScriptThread *thread) {
    struct MessageWindowTask *window;
    s16 text;
    s16 nameText;
    s16 unk2A;
    struct MessageTask *task;

    window         = findTask(data_021e33dc);
    text           = readOperand(thread);
    nameText       = readOperand(thread);
    unk2A          = readOperand(thread);
    task           = createTask(&runSubMessageTask, 0x107);
    task->state    = 0;
    task->wait     = 0;
    task->flags    = 0;
    task->text     = text;
    task->nameText = nameText;
    task->unk2A    = unk2A;
    task->window   = window->window;
    task->unk30    = window->unk2E;
    task->unk64    = window->unk26;
    task->thread   = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Creates the message task runMainMessageTask (the sub message window) and fills
 * in the text, name, window and thread, like cmdPrintSubMessageText: when game flag
 * 0x68 is set, the name is the second operand and text ids shift by 0x373;
 * otherwise the text is the first operand and they shift by 0x36F. */
s32 cmdPrintMainMessageConditional(struct ScriptThread *thread) {
    struct MessageWindowTask *window;
    s16 text;
    s16 nameText;
    s16 unk2A;
    struct MessageTask *task;

    window      = findTask(data_021e33d8);
    text        = readOperand(thread);
    nameText    = readOperand(thread);
    unk2A       = readOperand(thread);
    task        = createTask(runMainMessageTask, 0x107);
    task->state = 0;
    task->wait  = 0;
    task->flags = 0;
    if (getGameFlag(0x68) != 0) {
        task->nameText = 0x5DC;
        task->text     = nameText;
        task->unk2A    = unk2A + 0x373;
    } else {
        task->nameText = 0x5DC;
        task->text     = text;
        task->unk2A    = unk2A + 0x36F;
    }
    task->window = window->window;
    task->unk30  = window->unk2E;
    task->unk64  = window->unk26;
    task->thread = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* The same for the main message window, runSubMessageTask and data_021e33dc. */
s32 cmdPrintSubMessageConditional(struct ScriptThread *thread) {
    struct MessageWindowTask *window;
    s16 text;
    s16 nameText;
    s16 unk2A;
    struct MessageTask *task;

    window      = findTask(data_021e33dc);
    text        = readOperand(thread);
    nameText    = readOperand(thread);
    unk2A       = readOperand(thread);
    task        = createTask(runSubMessageTask, 0x107);
    task->state = 0;
    task->wait  = 0;
    task->flags = 0;
    if (getGameFlag(0x68) != 0) {
        task->nameText = 0x5DC;
        task->text     = nameText;
        task->unk2A    = unk2A + 0x373;
    } else {
        task->nameText = 0x5DC;
        task->text     = text;
        task->unk2A    = unk2A + 0x36F;
    }
    task->window = window->window;
    task->unk30  = window->unk2E;
    task->unk64  = window->unk26;
    task->thread = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Command 0x11A: slides in the window of data_021d8cb0 (mode 0-3), if there is
 * one, and sleeps until it is in place. */
s32 cmdSlideInMainScreenWindow(struct ScriptThread *thread) {
    s16 mode;
    struct WindowSlideTask *task;

    mode = readOperand(thread);
    if (data_021d8cb0 != -1) {
        task = createTask(slideInMainScreenWindowTask, 0x107);
        if (mode == 0) {
            task->state = 500;
        }
        if (mode == 1) {
            task->state = 600;
        }
        if (mode == 2) {
            task->state = 700;
        }
        if (mode == 3) {
            task->state = 800;
        }
        task->thread = thread->index;
        suspendScriptThread(thread->index);
        unlockMainPalettes();
        markMainPalettesDirty();
        return 0;
    }
    return 1;
}

/* Command 0x11B: slides in the window of data_021d8c9c (mode 0-3), if there is
 * one, and sleeps until it is in place. */
s32 cmdSlideInSubScreenWindow(struct ScriptThread *thread) {
    s16 mode;
    struct WindowSlideTask *task;

    mode = readOperand(thread);
    if (data_021d8c9c != -1) {
        task = createTask(slideInSubScreenWindowTask, 0x107);
        if (mode == 0) {
            task->state = 500;
        }
        if (mode == 1) {
            task->state = 600;
        }
        if (mode == 2) {
            task->state = 700;
        }
        if (mode == 3) {
            task->state = 800;
        }
        task->thread = thread->index;
        suspendScriptThread(thread->index);
        unlockSubPalettes();
        markSubPalettesDirty();
        return 0;
    }
    return 1;
}
