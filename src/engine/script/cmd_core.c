#include "engine/script/cmd_core.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/script/interpreter.h"
#include "engine/script/operand.h"
#include "engine/system/system.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "field/event_scripts/event_scripts.h"
#include "field/map/map_state.h"

/* The value of a global script variable, given as its operand. */
s32 getScriptGlobal(s32 var) {
    return SCRIPT_GLOBALS[var - SCRIPT_GLOBAL_VAR_FIRST];
}

/* Whether a script thread is in use. */
s32 isScriptThreadUsed(s32 index) {
    s16 running;

    if (SCRIPT_THREADS[index].flags != 0) {
        running = TRUE;
    } else {
        running = FALSE;
    }
    return running;
}

/* Puts a script thread to sleep until another one wakes it. */
void suspendScriptThread(u8 thread) {
    sleepScriptThread(thread, -1);
}

/* Puts a script thread asleep for frames. */
void sleepScriptThread(u8 thread, s16 frames) {
    struct ScriptThread *t = &SCRIPT_THREADS[thread];

    if (t->flags != 0) {
        t->flags |= SCRIPT_THREAD_ASLEEP;
        t->sleepFrames = frames;
    }
}

/* Starts runSubMapFadeTask's fade from level 0 down to -16. */
void startSubMapFadeOut(void) {
    struct MapFadeTask *task;

    task              = createTask(runSubMapFadeTask, 0xF000);
    task->state       = 0;
    task->wait        = 0;
    task->step        = -4;
    task->level       = 0;
    task->targetLevel = task->step * 4;
    task->thread      = 0xFF;
}

/* Shifts three palette ranges (shiftMainPalette) by level, a step every frame,
 * until it reaches its target, then wakes its thread. */
void runMainMapFadeTask(void) {
    struct MapFadeTask *task = (struct MapFadeTask *) getCurrentTask();

    switch (task->state) {
        case 0:
            stopMainMapScrollEffects();
            task->state = 0x12C;
            return;
        case 0x12C:
            task->level = task->level + task->step;
            shiftMainPalette(0, 0x90, task->level);
            shiftMainPalette(0x900, 0x100, task->level);
            shiftMainPalette(0xA00, 0x800, task->level);
            markMainPalettesDirty();
            if (task->level == task->targetLevel) {
                task->state = 0x2710;
            }
            return;
        case 0x2710:
            startMainMapScrollEffects();
            if (task->thread != 0xFF) {
                wakeScriptThread(task->thread);
            }
            endTask(task);
            return;
    }
}

/* The same with shiftSubPalette, the other screen's version of shiftMainPalette. */
void runSubMapFadeTask(void) {
    struct MapFadeTask *task = (struct MapFadeTask *) getCurrentTask();

    switch (task->state) {
        case 0:
            stopSubMapScrollEffects();
            task->state = 0x12C;
            return;
        case 0x12C:
            task->level = task->level + task->step;
            shiftSubPalette(0, 0x90, task->level);
            shiftSubPalette(0x900, 0x100, task->level);
            shiftSubPalette(0xA00, 0x800, task->level);
            markSubPalettesDirty();
            if (task->level == task->targetLevel) {
                task->state = 0x2710;
            }
            return;
        case 0x2710:
            startSubMapScrollEffects();
            if (task->thread != 0xFF) {
                wakeScriptThread(task->thread);
            }
            endTask(task);
            return;
    }
}

/* Starts runSubMapFadeTask's fade from level -16 back up to 0. */
void startSubMapFadeIn(void) {
    struct MapFadeTask *task = createTask(runSubMapFadeTask, 0xF000);

    task->state       = 0;
    task->wait        = 0;
    task->step        = 4;
    task->level       = task->step * -4;
    task->targetLevel = 0;
    task->thread      = 0xFF;
}

/* Returns whether any of the main screen's palette fades is still going. */
s32 isMainPaletteFadeRunning(void) {
    return isMainPaletteEffectRunning(-1);
}

/* Wakes a script thread. */
void wakeScriptThread(u8 thread) {
    struct ScriptThread *t = &SCRIPT_THREADS[thread];

    if (t->flags != 0) {
        t->flags &= ~SCRIPT_THREAD_ASLEEP;
        t->sleepFrames = 0;
    }
}

/* Sets a script thread's local variable index to value. */
void setScriptThreadVar(s32 thread, s32 index, s16 value) {
    getScriptThread(thread)->vars[index] = value;
}

/* Sets a script thread's sub screen sprite. */
void setScriptThreadSubSprite(u8 index, s16 sprite) {
    getScriptThread(index)->subSprite = sprite;
}

/* Command 0x00: jumps back by the operand and waits for the next frame. */
s32 cmdJumpBackAndWait(struct ScriptThread *thread) {
    thread->pc -= *thread->pc;
    return 0;
}

/* Command 0x01: jumps ahead by the operand and waits for the next frame. */
s32 cmdJumpAheadAndWait(struct ScriptThread *thread) {
    thread->pc += *thread->pc;
    return 0;
}

/* Command 0xC0: jumps ahead and waits for the next frame if a local variable
 * holds a value. */
s32 cmdJumpAheadIfVarEqualsAndWait(struct ScriptThread *thread) {
    s32 index = resolveOperand(thread, thread->pc[1]);
    s32 value = resolveOperand(thread, thread->pc[2]);

    if (value == thread->vars[index]) {
        thread->pc += *thread->pc;
        return 0;
    }
    thread->pc += 3;
    return 1;
}

/* Command 0x154: jumps ahead and waits for the next frame if an event flag is
 * set. */
s32 cmdJumpAndWaitIfFlag(struct ScriptThread *thread) {
    if (getGameFlag(resolveOperand(thread, thread->pc[1])) != 0) {
        thread->pc += *thread->pc;
        return 0;
    }
    thread->pc += 2;
    return 1;
}

/* Command 0x07: jumps ahead by the operand. */
s32 cmdJumpAhead(struct ScriptThread *thread) {
    thread->pc += *thread->pc;
    return 1;
}

/* Command 0x02: calls the script at an offset of the event scripts. */
s32 cmdCall(struct ScriptThread *thread) {
    s32 i;
    u16 *pc;

    for (i = 3; i > 0; i--) {
        thread->returnStack[i] = thread->returnStack[i - 1];
    }
    thread->returnStack[0] = thread->pc + 2;
    pc                     = thread->pc;
    thread->pc             = (u16 *) ((u8 *) &EVENT_SCRIPTS + (pc[0] + (pc[1] << 16)));
    return 1;
}

/* Command 0x03: returns from the latest call. */
s32 cmdReturn(struct ScriptThread *thread) {
    s32 i;

    thread->pc = thread->returnStack[0];
    for (i = 0; i < 3; i++) {
        thread->returnStack[i] = thread->returnStack[i + 1];
    }
    return 1;
}

/* Command 0x04: goes on at an offset of the event scripts. */
s32 cmdGoto(struct ScriptThread *thread) {
    u16 *pc;

    pc         = thread->pc;
    thread->pc = (u16 *) ((u8 *) &EVENT_SCRIPTS + (pc[0] + (pc[1] << 16)));
    return 1;
}

/* Command 0x138: makes another thread go on at an offset of the event
 * scripts. */
s32 cmdGotoInThread(struct ScriptThread *thread) {
    s16 index;
    s32 offset;

    index                           = readOperand(thread);
    offset                          = readScriptWord(thread);
    getScriptThread((u8) index)->pc = (u16 *) (offset + (s32) &EVENT_SCRIPTS);
    return 1;
}

/* Command 0x05: sleeps for a number of frames. */
s32 cmdSleep(struct ScriptThread *thread) {
    sleepScriptThread(thread->index, readOperand(thread));
    return 0;
}

/* Command 0x08: draws a random number below the operand into unk1C. */
s32 cmdRandom(struct ScriptThread *thread) {
    thread->unk1C = getRandom(*thread->pc);
    thread->pc += 1;
    return 1;
}

/* Command 0x145: draws a random number below the first operand into the local
 * variable of the second. */
s32 cmdRandomRangeToVar(struct ScriptThread *thread) {
    s16 range;
    s16 index;

    range               = readOperand(thread);
    index               = readOperand(thread);
    thread->vars[index] = getRandom((u16) range);
    return 1;
}

/* Command 0x09: sets an event flag. */
s32 cmdSetFlag(struct ScriptThread *thread) {
    setGameFlag(resolveOperand(thread, *thread->pc));
    thread->pc += 1;
    return 1;
}

/* Command 0x0A: clears an event flag. */
s32 cmdClearFlag(struct ScriptThread *thread) {
    clearGameFlag(resolveOperand(thread, *thread->pc));
    thread->pc += 1;
    return 1;
}

/* Command 0x0B: sets one of the thread's own flags. */
s32 cmdSetLocalFlag(struct ScriptThread *thread) {
    setBit(*thread->pc, thread->localFlags);
    thread->pc += 1;
    return 1;
}

/* Command 0x0C: clears one of the thread's own flags. */
s32 cmdClearLocalFlag(struct ScriptThread *thread) {
    clearBit(*thread->pc, thread->localFlags);
    thread->pc += 1;
    return 1;
}

/* Command 0x06: goes on if an event flag is in the state the operand's top
 * bit gives, and jumps ahead otherwise. */
s32 cmdJumpUnlessFlagIs(struct ScriptThread *thread) {
    u32 operand = thread->pc[1];
    u8 isSet    = getGameFlag((s16) (operand & 0x7FFF));

    if (isSet == (operand << 1) >> 16) {
        thread->pc += 2;
    } else {
        thread->pc += thread->pc[0];
    }
    return 1;
}

/* Command: tests a local flag and jumps ahead unless it has the operand's
 * state. */
s32 cmdJumpUnlessLocalFlag(struct ScriptThread *thread) {
    s32 bit = testBit(resolveOperand(thread, (s16) thread->pc[1]), thread->localFlags);

    if (bit == thread->pc[2]) {
        thread->pc += 3;
    } else {
        thread->pc += *thread->pc;
    }
    return 1;
}

/* Command 0x0E: plays a BGM, or stops it for SCRIPT_BGM_STOP. */
s32 cmdPlayBgm(struct ScriptThread *thread) {
    s16 bgm;

    bgm = readOperand(thread);
    if (bgm == SCRIPT_BGM_STOP) {
        stopBgm();
    } else {
        playBgm(bgm);
    }
    return 1;
}

/* Command 0x0F: plays a sound (playSound); a negative one calls
 * stopSound. */
s32 cmdPlaySound(struct ScriptThread *thread) {
    s16 sound = resolveOperand(thread, *thread->pc);

    if (sound < 0) {
        stopSound(-sound);
    } else {
        playSound(sound);
    }
    thread->pc += 1;
    return 1;
}

/* Command: increments the local variable of the operand. */
s32 cmdIncrementVar(struct ScriptThread *thread) {
    s16 index;

    index = readOperand(thread);
    thread->vars[index]++;
    return 1;
}

/* Command: adds the second operand to the local variable of the first. */
s32 cmdAddToVar(struct ScriptThread *thread) {
    s16 index;
    s16 value;

    index = readOperand(thread);
    value = readOperand(thread);
    thread->vars[index] += value;
    return 1;
}

/* Command: negates the local variable of the operand. */
s32 cmdNegateVar(struct ScriptThread *thread) {
    s16 index;

    index               = readOperand(thread);
    thread->vars[index] = -thread->vars[index];
    return 1;
}

/* Command: subtracts the second operand from the local variable of the first. */
s32 cmdSubtractVar(struct ScriptThread *thread) {
    s16 index;
    s16 value;

    index               = readOperand(thread);
    value               = readOperand(thread);
    thread->vars[index] = thread->vars[index] - value;
    return 1;
}
