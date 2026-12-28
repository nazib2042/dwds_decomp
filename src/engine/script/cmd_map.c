#include "engine/script/cmd_map.h"
#include "engine/data.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/save_data.h"
#include "engine/script/interpreter.h"
#include "engine/script/operand.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "field/map/map.h"
#include "field/map/map_character.h"
#include "field/map/map_state.h"
#include "title/title_menu.h"

/* Command 0x11: decrements the local variable whose index readOperand
 * returns. */
s32 cmdDecrementVar(struct ScriptThread *thread) {
    s16 index;

    index = readOperand(thread);
    thread->vars[index]--;
    return 1;
}

/* Command 0x15: sets a local variable to a value. */
s32 cmdSetVar(struct ScriptThread *thread) {
    s16 index;

    index               = readOperand(thread);
    thread->vars[index] = readOperand(thread);
    return 1;
}

/* Command 0x16: goes on if a local variable compares with a value as the operand's high byte says (SCRIPT_COMPARE_*), else
 * jumps. */
s32 cmdJumpUnlessVarCompares(struct ScriptThread *thread) {
    s32 result;
    s16 *operands; /* signed: the comparisons are */
    u16 operand;

    operands = (s16 *) thread->pc;
    result   = 0;
    operand  = operands[1];
    switch (operand & 0xFF00) {
        case SCRIPT_COMPARE_EQUAL << 8:
            if (operands[2] == thread->vars[operand & 0xFF]) {
                result = 1;
            }
            break;
        case SCRIPT_COMPARE_LESS << 8:
            if (thread->vars[operand & 0xFF] < operands[2]) {
                result = 1;
            }
            break;
        case SCRIPT_COMPARE_GREATER << 8:
            if (thread->vars[operand & 0xFF] > operands[2]) {
                result = 1;
            }
            break;
        case SCRIPT_COMPARE_LESS_EQUAL << 8:
            if (thread->vars[operand & 0xFF] <= operands[2]) {
                result = 1;
            }
            break;
        case SCRIPT_COMPARE_GREATER_EQUAL << 8:
            if (thread->vars[operand & 0xFF] >= operands[2]) {
                result = 1;
            }
            break;
        case SCRIPT_COMPARE_NOT_EQUAL << 8:
            if (operands[2] != thread->vars[operand & 0xFF]) {
                result = 1;
            }
            break;
    }
    if (result == 1) {
        thread->pc += 3;
    } else {
        thread->pc += (u16) operands[0];
    }
    return 1;
}

/* Command 0x17: goes on if one of the buttons given is held, pressed, repeated, double tapped or released (SCRIPT_BUTTONS_*),
 * or, with SCRIPT_BUTTONS_EXACTLY, held alone; else jumps. */
s32 cmdJumpUnlessButtons(struct ScriptThread *thread) {
    s32 kind;
    s32 result;
    u16 held;
    u16 operand;
    u16 *pc;

    result  = 0;
    held    = getPadHeld();
    pc      = thread->pc;
    operand = pc[1];
    if ((operand & SCRIPT_BUTTONS_EXACTLY) && (held != (operand & 0x2FFF))) {
        thread->pc = pc + pc[0];
        return 1;
    }
    kind = operand & 0x7000;
    switch (kind) {
        case SCRIPT_BUTTONS_HELD:
            if (operand & getPadHeld()) {
                result = 1;
            }
            break;
        case SCRIPT_BUTTONS_PRESSED:
            if (operand & getPadPressed()) {
                result = 1;
            }
            break;
        case SCRIPT_BUTTONS_FAST_REPEAT:
            if (operand & getPadFastRepeat()) {
                result = 1;
            }
            break;
        case SCRIPT_BUTTONS_DOUBLE_TAP:
            if (operand & getPadDoubleTap()) {
                result = 1;
            }
            break;
        case SCRIPT_BUTTONS_RELEASED:
            if (operand & getPadReleased()) {
                result = 1;
            }
            break;
    }
    if (result == 1) {
        thread->pc += 2;
    } else {
        pc         = thread->pc;
        thread->pc = pc + pc[0];
    }
    return 1;
}

/* Command 0x18: waits until the thread's sprites end their curve move, then ends the thread. */
s32 cmdEndThread(struct ScriptThread *thread) {
    if (thread->curve.frame != -1) {
        thread->pc -= 1;
    } else {
        endScriptThread((u8) thread->index);
    }
    return 0;
}

/* Command 0xE0: while the thread's curve move is still running, rewinds past
 * the command; otherwise ends the child thread in the slot given by its
 * operand, if the slot is in use, and clears the slot. */
s32 cmdFinishChildThreadAfterCurve(struct ScriptThread *thread) {
    s16 index;

    if (thread->curve.frame != -1) {
        thread->pc -= 1;
    } else {
        index = readOperand(thread);
        if (thread->children[index] != 0xff) {
            endScriptThread(thread->children[index]);
            thread->children[index] = 0xff;
        }
    }
    return 0;
}

/* Command 0x19: calls the overlay 3 function at data_ov003_0227b460
 * selected by the next script word, with the thread. */
s32 cmdCallOv003Handler(struct ScriptThread *thread) {
    u16 index = *thread->pc++;

    data_ov003_0227b460[index](thread);
    return 1;
}

/* Command 0x1C: loadMainMap with three operands, then lockMainPalettes. */
s32 cmdLoadMainMap(struct ScriptThread *thread) {
    s16 b;
    u16 a;

    a = resolveOperand(thread, thread->pc[0]);
    b = resolveOperand(thread, thread->pc[1]);
    loadMainMap(a, b, resolveOperand(thread, thread->pc[2]));
    lockMainPalettes();
    thread->pc += 3;
    return 1;
}

/* Command 0x1D: loadSubMap with three operands, then lockSubPalettes, unless event flag 0x3E9 is set. */
s32 cmdLoadSubMap(struct ScriptThread *thread) {
    u16 a;
    s16 b;

    if (getGameFlag(0x3E9) == 0) {
        a = resolveOperand(thread, thread->pc[0]);
        b = resolveOperand(thread, thread->pc[1]);
        loadSubMap(a, b, resolveOperand(thread, thread->pc[2]));
        lockSubPalettes();
    }
    thread->pc += 3;
    return 1;
}

/* Command 0x128: calls stopMainMapTask. */
s32 cmdStopMainMapTask(struct ScriptThread *thread) {
    stopMainMapTask();
    return 1;
}

/* Command 0x129: calls stopSubMapTask. */
s32 cmdStopSubMapTask(struct ScriptThread *thread) {
    stopSubMapTask();
    return 1;
}

/* Command 0x12A: closes the message windows (clearMainScreenPalettesAndGraphics, clearSubScreenPalettesAndGraphics), calls
 * setupDisplayModeScreens(5), setMainWindowBackgrounds and setSubWindowBackgrounds, fades both screens in over 8 steps and
 * frees the sprites. */
s32 cmdCloseMessagesAndFadeIn(struct ScriptThread *thread) {
    clearMainScreenPalettesAndGraphics();
    clearSubScreenPalettesAndGraphics();
    setupDisplayModeScreens(5);
    setMainWindowBackgrounds(1, 0);
    setSubWindowBackgrounds(1, 0);
    fadeInMainPalette(0, 0x100, 0, 0, 8);
    fadeInMainPalette(0x900, 0x100, 0, 0, 8);
    fadeInMainPalette(0xA00, 0x300, 0, 0, 8);
    fadeInSubPalette(0, 0x100, 0, 0, 8);
    fadeInSubPalette(0x900, 0x100, 0, 0, 8);
    fadeInSubPalette(0xA00, 0x300, 0, 0, 8);
    freeMainSprites();
    freeSubSprites();
    return 1;
}

/* Command 0xFD: closes the message windows, locks both screens' palettes and
 * starts the save task; when the task ends, restores the sub map through
 * restoreSubMapForThread, clears the gauges, sets event flags 0x3E9, 0x3EB and
 * 0x3F8 and resets the state; until then rewinds past the command. */
s32 cmdSaveThenRestoreSubMap(struct ScriptThread *thread) {
    u8 result;

    switch (data_021d8ca8) {
        case 0:
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            lockMainPalettes();
            lockSubPalettes();
            startSaveTask(thread);
            data_021d8ca8++;
            break;
        case 1:
            result = getSaveTaskResult();
            if (result != 0) {
                restoreSubMapForThread(thread);
                resetGameFlags();
                setGameFlag(0x3e9);
                setGameFlag(0x3eb);
                setGameFlag(0x3f8);
                data_021d8ca8 = 0;
                return 0;
            }
            break;
    }
    thread->pc -= 1;
    return 0;
}

/* Command 0xFF: runs the save task through data_021d8ca8's states; when the
 * task ends, sets game flag 0x3EB and script global 27 from its result, sets
 * or clears game flag 0x407, and resets the state; state 0x270F sets script
 * global 9 to 0x14; otherwise rewinds past the command. */
s32 cmdRunSaveTaskWithResult(struct ScriptThread *thread) {
    u8 result;

    switch (data_021d8ca8) {
        case 0:
            startSaveTask(thread);
            data_021d8ca8++;
            break;
        case 1:
            result = getSaveTaskResult();
            if (result != 0) {
                resetGameFlags();
                if (result == 1) {
                    setGameFlag(0x407);
                    setScriptGlobal(SCRIPT_GLOBAL(27), 1);
                } else if (result == 2) {
                    clearGameFlag(0x407);
                    setScriptGlobal(SCRIPT_GLOBAL(27), 0);
                } else if (result == 3) {
                    clearGameFlag(0x407);
                    setScriptGlobal(SCRIPT_GLOBAL(27), -1);
                }
                setGameFlag(0x3eb);
                data_021d8ca8 = 0;
                return 0;
            }
            break;
        case 0x270f:
            setScriptGlobal(SCRIPT_GLOBAL(9), 0x14);
            break;
    }
    thread->pc -= 1;
    return 0;
}

/* Command 0xFE: calls clearEventFlag3E9 and clears event flag 0x3ED. */
s32 cmdClearMapEventFlags(struct ScriptThread *thread) {
    clearEventFlag3E9();
    clearGameFlag(0x3ED);
    return 1;
}

/* Command 0xF9: calls startMainMapScrollEffects. */
s32 cmdStartMainMapScrolling(struct ScriptThread *thread) {
    startMainMapScrollEffects();
    return 1;
}

/* Command 0xFA: calls startSubMapScrollEffects, unless event flag 0x3E9 is set. */
s32 cmdStartSubMapScrolling(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        startSubMapScrollEffects();
    }
    return 1;
}

/* Command 0x1A: calls startMainMap. */
s32 cmdStartMainMap(struct ScriptThread *thread) {
    startMainMap();
    return 1;
}

/* Command 0x1B: calls startSubMap, unless event flag 0x3E9 is set. */
s32 cmdStartSubMap(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        startSubMap();
    }
    return 1;
}

/* Command 0x1E: calls startMainMapSpriteTask. */
s32 cmdStartMainMapSpriteTask(struct ScriptThread *thread) {
    startMainMapSpriteTask();
    return 1;
}

/* Command 0xA5: calls startSubMapSpriteTask, unless event flag 0x3E9 is set. */
s32 cmdStartSubMapSpriteTask(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        startSubMapSpriteTask();
    }
    return 1;
}
