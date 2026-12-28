#include "engine/script/cmd_var.h"
#include "engine/data.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/save_data.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/script/operand.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_save_flash.h"
#include "field/actors/actor_tasks.h"
#include "field/map/map.h"
#include "field/map/map_state.h"
#include "items/inventory.h"
#include "menus/experience/experience_screen.h"
#include "title/title_menu.h"

/* Command 0x169: starts runSubScreenSaveTask's task with the operand, sleeps until it
 * wakes the thread and sets event flag 0x409. */
s32 cmdSaveGame(struct ScriptThread *thread) {
    s16 value;
    struct Task020903f4 *task;

    value        = readOperand(thread);
    task         = createTask(&runSubScreenSaveTask, 0x123);
    task->state  = 0;
    task->wait   = 0;
    task->value  = value;
    task->thread = thread->index;
    suspendScriptThread(thread->index);
    setGameFlag(0x409);
    return 0;
}

/* The task of command 0x169: fades the sub screen and saves the game. */
void runSubScreenSaveTask(void) {
    struct Task020903f4 *task;
    s32 result;

    task = (struct Task020903f4 *) getCurrentTask();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            saveSubMapState();
            saveSubActors();
            freeSubSprites();
            deleteSubActors();
            endSubActorTask();
            stopSubMapTask();
            task->state++;
            return;
        case 1:
            clearSubScreenPalettesAndGraphics();
            clearSubPalettes();
            setupDisplayModeScreens(2);
            setSubWindowBackgrounds(0, 1);
            loadSubFontEntry(2, -1, 0xF);
            task->sprite = (s16) createLoopingMainSprite(0x3F1, 0x3E7, 0x3E7, 0, 0, 0, 0, 1);
            openMessage(getSystemText(0), 0, 0xD, 1, 0x4000);
            fadeInSubPalette(0, 0x100, 0, 0, 8);
            fadeInSubPalette(0x900, 0x100, 0, 0, 8);
            task->state = 0x1F4;
            return;
        case 0x1F4:
            result = getMessageWindowResult();
            if (result == -1) {
                return;
            }
            if (result != 0) {
                if (result == 1) {
                    task->state = 0x2710;
                }
            } else {
                showMessageWindowText(getSystemText(1), 0, 0x42);
                requestSaveWriter1And3();
                task->state = 0x258;
            }
            return;
        case 0x258:
            setSubSpritePos(task->sprite, 0x3E7, 0x3E7);
            result = runSaveWriter();
            switch (result) {
                case 0:
                    showMessageWindowText(getSystemText(3), 0, 2);
                    task->state++;
                    break;
                case 1:
                    if (isSaveWriterIdle() != 0) {
                        showMessageWindowText(getSystemText(2), 0, 0x42);
                        task->wait  = 0x100;
                        task->state = 0x2710;
                    } else {
                        setSubSpritePos(task->sprite, 0xD0, 0x60);
                    }
                    break;
                case -1:
                    clearDisplayFlag2();
                    task->state = 0x2BC;
                    break;
            }
            return;
        case 0x259:
            if (getMessageWindowResult() != -1) {
                task->state = 0x2710;
            }
            return;
        case 0x2BC:
            showMessageWindowText(getSystemText(4), 0, 0x42);
            task->state++;
            return;
        case 0x2BD:
            return;
        case 0x2710:
            closeMessageWindow();
            freeSubSprite(task->sprite);
            releaseSubGfxSlotsWithFile(2);
            wakeScriptThread((u8) task->thread);
            if ((u16) task->value & 1) {
                clearGameFlag(0x5F);
            }
            endTask(task);
            return;
    }
}

/* Command 0x109: takes one of an item away (addItem) and puts its name
 * into text argument 0. */
s32 cmdRemoveItemAndSetName(struct ScriptThread *thread) {
    u16 item;

    item = (u16) readOperand(thread);
    addItem(item, -1);
    setTextArg(0, getItemName((s16) item));
    return 1;
}

/* Command 0xC4: goes on if one more of an item fits (canAddItem), and
 * jumps ahead otherwise. */
s32 cmdJumpUnlessCanAddItem(struct ScriptThread *thread) {
    u16 *pc;

    if (canAddItem((u16) resolveOperand(thread, thread->pc[1]), 1) == 1) {
        thread->pc += 2;
    } else {
        pc         = thread->pc;
        thread->pc = pc + pc[0];
    }
    return 1;
}

/* Command 0xC5: goes on if having an item (hasItem) is as the second
 * operand says, nonzero for having it, and jumps ahead otherwise. */
s32 cmdJumpUnlessItemState(struct ScriptThread *thread) {
    u16 item;
    u16 *pc;

    item = (u16) resolveOperand(thread, thread->pc[1]);
    if ((u16) resolveOperand(thread, thread->pc[2]) == 0) {
        if (hasItem((u32) item) == 0) {
            thread->pc += 3;
        } else {
            pc         = thread->pc;
            thread->pc = pc + pc[0];
        }
    } else if (hasItem((u32) item) == 1) {
        thread->pc += 3;
    } else {
        pc         = thread->pc;
        thread->pc = pc + pc[0];
    }
    return 1;
}

/* Command: copies a local variable into a global one. The operand holds the
 * local's index in its top 4 bits and the global's in the rest. */
s32 cmdCopyVarToGlobal(struct ScriptThread *thread) {
    u16 operand;

    operand                                                           = *thread->pc;
    SCRIPT_GLOBALS[(s16) (operand & 0xFFF) - SCRIPT_GLOBAL_VAR_FIRST] = thread->vars[(s16) (operand >> 12)];
    thread->pc++;
    return 1;
}

/* Command 0x2D: copies a global variable into a local one. The operand holds
 * the local's index in its top 4 bits and the global's in the rest. */
s32 cmdCopyGlobalToVar(struct ScriptThread *thread) {
    u16 operand;

    operand                             = *thread->pc;
    thread->vars[(s16) (operand >> 12)] = SCRIPT_GLOBALS[(s16) (operand & 0xFFF) - SCRIPT_GLOBAL_VAR_FIRST];
    thread->pc++;
    return 1;
}

/* Command 0x2E: sets a global variable. */
s32 cmdSetGlobal(struct ScriptThread *thread) {
    s16 var;
    u16 *pc;

    pc  = thread->pc;
    var = pc[0];
    setScriptGlobal(var, resolveOperand(thread, pc[1]));
    thread->pc += 2;
    return 1;
}

/* Command 0x2F: waits until a global variable holds a value. */
s32 cmdWaitForGlobal(struct ScriptThread *thread) {
    s16 *operands;
    s16 var;
    s32 value;

    operands = (s16 *) thread->pc;
    var      = operands[0];
    value    = resolveOperand(thread, operands[1]);
    if (value == SCRIPT_GLOBALS[var - SCRIPT_GLOBAL_VAR_FIRST]) {
        thread->pc += 2;
        return 1;
    }
    thread->pc -= 1;
    return 0;
}

/* Command 0x30: adds to a global variable. */
s32 cmdAddToGlobal(struct ScriptThread *thread) {
    s16 *operands;
    s16 var;

    operands = (s16 *) thread->pc;
    var      = operands[0];
    SCRIPT_GLOBALS[var - SCRIPT_GLOBAL_VAR_FIRST] += resolveOperand(thread, operands[1]);
    thread->pc += 2;
    return 1;
}

/* Command 0x31: subtracts from a global variable. */
s32 cmdSubtractFromGlobal(struct ScriptThread *thread) {
    s16 *operands;
    s16 var;

    operands = (s16 *) thread->pc;
    var      = operands[0];
    SCRIPT_GLOBALS[var - SCRIPT_GLOBAL_VAR_FIRST] -= resolveOperand(thread, operands[1]);
    thread->pc += 2;
    return 1;
}

/* Command: jumps unless a global variable compares as the operand's command
 * says with the next operand's value. */
s32 cmdJumpUnlessGlobalCompares(struct ScriptThread *thread) {
    s32 result;
    s32 value;
    s16 var;

    var    = (s16) (thread->pc[1] & 0xFFF);
    result = 0;
    value  = resolveOperand(thread, (s16) thread->pc[2]);
    switch (thread->pc[1] & 0xF000) {
        case 0x0000:
            if (value == SCRIPT_GLOBALS[var]) {
                result = 1;
            }
            break;
        case 0x1000:
            if (SCRIPT_GLOBALS[var] < value) {
                result = 1;
            }
            break;
        case 0x2000:
            if (SCRIPT_GLOBALS[var] > value) {
                result = 1;
            }
            break;
        case 0x3000:
            if (SCRIPT_GLOBALS[var] <= value) {
                result = 1;
            }
            break;
        case 0x4000:
            if (SCRIPT_GLOBALS[var] >= value) {
                result = 1;
            }
            break;
        case 0x5000:
            if (value != SCRIPT_GLOBALS[var]) {
                result = 1;
            }
            break;
    }
    if (result == 1) {
        thread->pc += 3;
    } else {
        thread->pc += thread->pc[0];
    }
    return 1;
}
