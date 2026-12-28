#include "engine/script/cmd_fade.h"
#include "engine/data.h"
#include "engine/palette/palette_fade.h"
#include "engine/script/cmd_core.h"
#include "engine/script/cmd_thread.h"
#include "engine/script/interpreter.h"
#include "engine/script/operand.h"
#include "engine/system/system.h"
#include "engine/ui/gauge.h"
#include "engine/window/dialogue_window.h"
#include "field/map/map_state.h"

/* Command 0x98: fades the sub screen's palettes out (fadeMainScreenPalettesOut). */
s32 cmdFadeMainScreenPalettesOut(struct ScriptThread *thread) {
    stopMainMapScrollEffects();
    fadeMainScreenPalettesOut(0, 4);
    return 1;
}

/* Command 0x99: fades the main screen's palettes out (fadeSubScreenPalettesOut). */
s32 cmdFadeSubScreenPalettesOut(struct ScriptThread *thread) {
    stopSubMapScrollEffects();
    fadeSubScreenPalettesOut(0, 4);
    return 1;
}

/* Fades the sub screen's palettes out (fadeOutMainPalette). */
void fadeMainScreenPalettesOut(s16 interval, s16 step) {
    fadeOutMainPalette(0, 0x100, 0, interval, step);
    fadeOutMainPalette(0x900, 0x100, 0, interval, step);
    fadeOutMainPalette(0xA00, 0x300, 0, interval, step);
    data_021d8ca4 = 0;
}

/* Fades the main screen's palettes out (fadeOutSubPalette). */
void fadeSubScreenPalettesOut(s16 interval, s16 step) {
    fadeOutSubPalette(0, 0x100, 0, interval, step);
    fadeOutSubPalette(0x900, 0x100, 0, interval, step);
    fadeOutSubPalette(0xA00, 0x300, 0, interval, step);
    data_021d8ca0 = 0;
}

/* Command 0x165: command 0x98 at a given pace. */
s32 cmdFadeMainPaletteOutPaced(struct ScriptThread *thread) {
    s16 interval;
    s16 step;

    interval = readOperand(thread);
    step     = readOperand(thread);
    stopMainMapScrollEffects();
    fadeMainScreenPalettesOut(interval, step);
    return 1;
}

/* Command 0x166: command 0x99 at a given pace. */
s32 cmdFadeSubPaletteOutPaced(struct ScriptThread *thread) {
    s16 interval;
    s16 step;

    interval = readOperand(thread);
    step     = readOperand(thread);
    stopSubMapScrollEffects();
    fadeSubScreenPalettesOut(interval, step);
    return 1;
}

/* Command 0x13F: fades the sub screen's palettes out with three operands for
 * fadeOutMainPalette. */
s32 cmdFadeMainScreenPaletteToColorOut(struct ScriptThread *thread) {
    s16 a;
    s16 interval;
    s16 step;

    a             = readOperand(thread);
    interval      = readOperand(thread);
    step          = readOperand(thread);
    data_021d8ca4 = 0;
    stopMainMapScrollEffects();
    fadeOutMainPalette(0, 0x100, a, interval, step);
    fadeOutMainPalette(0x900, 0x100, a, interval, step);
    fadeOutMainPalette(0xA00, 0x800, a, interval, step);
    return 1;
}

/* Command 0x140: the same on the main screen (fadeOutSubPalette). */
s32 cmdFadeSubScreenPaletteToColorOut(struct ScriptThread *thread) {
    s16 a;
    s16 interval;
    s16 step;

    a             = readOperand(thread);
    interval      = readOperand(thread);
    step          = readOperand(thread);
    data_021d8ca0 = 0;
    stopSubMapScrollEffects();
    fadeOutSubPalette(0, 0x100, a, interval, step);
    fadeOutSubPalette(0x900, 0x100, a, interval, step);
    fadeOutSubPalette(0xA00, 0x800, a, interval, step);
    return 1;
}

/* Command 0x12E: starts runMainMapFadeTask's fade from level -16 up to 0, and sleeps until it is done. */
s32 cmdShiftMainScreenPaletteUp(struct ScriptThread *thread) {
    struct MapFadeTask *task;

    task              = createTask(&runMainMapFadeTask, 0xF000);
    task->state       = 0;
    task->wait        = 0;
    task->step        = 4;
    task->level       = 0 - task->step * 4;
    task->targetLevel = 0;
    task->thread      = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Command 0x12F: starts runSubMapFadeTask's fade from level -16 up to 0, and sleeps until it is done. */
s32 cmdShiftSubScreenPaletteUp(struct ScriptThread *thread) {
    struct MapFadeTask *task;

    task              = createTask(&runSubMapFadeTask, 0xF000);
    task->state       = 0;
    task->wait        = 0;
    task->step        = 4;
    task->level       = 0 - task->step * 4;
    task->targetLevel = 0;
    task->thread      = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Command 0x130: starts runMainMapFadeTask's fade from level 0 down to -16, and sleeps until it is done. */
s32 cmdShiftMainScreenPaletteDown(struct ScriptThread *thread) {
    struct MapFadeTask *task;

    task              = createTask(&runMainMapFadeTask, 0xF000);
    task->state       = 0;
    task->wait        = 0;
    task->step        = -4;
    task->level       = 0;
    task->targetLevel = task->step * 4;
    task->thread      = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Command 0x131: starts runSubMapFadeTask's fade from level 0 down to -16, and sleeps until it is done. */
s32 cmdShiftSubScreenPaletteDown(struct ScriptThread *thread) {
    struct MapFadeTask *task;

    task              = createTask(&runSubMapFadeTask, 0xF000);
    task->state       = 0;
    task->wait        = 0;
    task->step        = -4;
    task->level       = 0;
    task->targetLevel = task->step * 4;
    task->thread      = thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Command 0x9A: waits until the sub screen's palette fades are done; after a
 * fade in, calls startMainMapScrollEffects. */
s32 cmdWaitForMainScreenPaletteFade(struct ScriptThread *thread) {
    if (isMainPaletteEffectRunning(-1) == 0) {
        if ((u8) data_021d8ca4 != 0) {
            data_021d8ca4 = 0;
            startMainMapScrollEffects();
        }
        return 1;
    }
    thread->pc -= 1;
    return 0;
}

/* Command 0x9B: the same on the main screen, with startSubMapScrollEffects. */
s32 cmdWaitForSubScreenPaletteFade(struct ScriptThread *thread) {
    if (isSubPaletteEffectRunning(-1) == 0) {
        if ((u8) data_021d8ca0 != 0) {
            data_021d8ca0 = 0;
            startSubMapScrollEffects();
        }
        return 1;
    }
    thread->pc -= 1;
    return 0;
}

/* Command: the same for the second message window. */
s32 cmdShowMainMessage(struct ScriptThread *thread) {
    s16 bank;
    s16 text;

    bank = readOperand(thread);
    text = readOperand(thread);
    setGameFlag(0x3F3);
    if (getGameFlag(0x3F6) != 0) {
        thread->pc -= 3;
        return 0;
    }
    if (data_021d8cb8 & 1) {
        return 1;
    }
    data_021d8cb8 |= 1;
    openBankedMessageWindow(thread, bank, text);
    setGameFlag(0x3F4);
    return 0;
}

/* Command: shows a message in the first window and sets event flag 0x3F4;
 * if a message is showing, sets flag 0x3F3 and rewinds the script. */
s32 cmdShowSubMessage(struct ScriptThread *thread) {
    s16 bank;
    s16 text;

    bank = readOperand(thread);
    text = readOperand(thread);
    setGameFlag(0x3F3);
    if (getGameFlag(0x3F6) != 0) {
        thread->pc -= 3;
        return 0;
    }
    if (data_021d8cb8 & 2) {
        return 1;
    }
    data_021d8cb8 |= 2;
    openBankedMessageWindow(thread, bank, text);
    setGameFlag(0x3F4);
    return 0;
}

/* Opens a message window for a text in a text bank and starts the task that
 * sleeps the thread until the message closes. */
void openBankedMessageWindow(struct ScriptThread *thread, s16 bank, s16 text) {
    struct ThreadWaitTask *task;

    loadTextBank(bank);
    if (data_021d8cb8 & 1) {
        startMainTextBox((u16) text, 0);
        task = createTask(&waitMainTextBoxCloseTask, 0x106);
        data_021d8cb8 |= 4;
    } else if (data_021d8cb8 & 2) {
        startSubTextBox((u16) text, 0);
        task = createTask(&waitSubTextBoxCloseTask, 0x106);
        data_021d8cb8 |= 8;
    }
    task->thread = thread->index;
    suspendScriptThread(thread->index);
}

/* Wakes its thread once bit 2 of data_021d8cb8 is clear. */
void waitMainTextBoxCloseTask(void) {
    struct ThreadWaitTask *task;

    task = (struct ThreadWaitTask *) getCurrentTask();
    if (data_021d8cb8 & 4) {
        return;
    }
    wakeScriptThread(task->thread);
    endTask(task);
}

/* Wakes its thread once bit 3 of data_021d8cb8 is clear. */
void waitSubTextBoxCloseTask(void) {
    struct ThreadWaitTask *task;

    task = (struct ThreadWaitTask *) getCurrentTask();
    if (data_021d8cb8 & 8) {
        return;
    }
    wakeScriptThread(task->thread);
    endTask(task);
}

/* Command 0xAA: closes the message of the first message window, if one is
 * showing, and sleeps until its task has ended (waitMainMessageCloseTask). */
s32 cmdCloseMainMessage(struct ScriptThread *thread) {
    if (!(data_021d8cb8 & 1)) {
        return 1;
    }
    ((struct MessageWindowTask *) findTask(data_021e33d8))->state                    = 0x2710;
    ((struct ThreadWaitTask *) createTask(&waitMainMessageCloseTask, 0x105))->thread = (u16) thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Command 0xAB: the same for the second message window (waitSubMessageCloseTask). */
s32 cmdCloseSubMessage(struct ScriptThread *thread) {
    if (!(data_021d8cb8 & 2)) {
        return 1;
    }
    ((struct MessageWindowTask *) findTask(data_021e33dc))->state                   = 0x2710;
    ((struct ThreadWaitTask *) createTask(&waitSubMessageCloseTask, 0x105))->thread = (u16) thread->index;
    suspendScriptThread(thread->index);
    return 0;
}

/* Once the first message window's task has ended, wakes its thread and clears
 * event flags 0x3F5, 0x3F4, 0x3F2 and 0x3F6. */
void waitMainMessageCloseTask(void) {
    struct ThreadWaitTask *task;

    task = (struct ThreadWaitTask *) getCurrentTask();
    if (data_021e33d8 != 0) {
        return;
    }
    wakeScriptThread(task->thread);
    endTask(task);
    clearGameFlag(0x3F5);
    clearGameFlag(0x3F4);
    clearGameFlag(0x3F2);
    clearGameFlag(0x3F6);
}

/* The same for the second message window. */
void waitSubMessageCloseTask(void) {
    struct ThreadWaitTask *task;

    task = (struct ThreadWaitTask *) getCurrentTask();
    if (data_021e33dc != 0) {
        return;
    }
    wakeScriptThread(task->thread);
    endTask(task);
    clearGameFlag(0x3F5);
    clearGameFlag(0x3F4);
    clearGameFlag(0x3F2);
    clearGameFlag(0x3F6);
}
