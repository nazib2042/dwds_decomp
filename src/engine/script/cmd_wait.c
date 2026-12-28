#include "engine/script/cmd_wait.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/palette/palette_fade.h"
#include "engine/script/cmd_core.h"
#include "engine/script/cmd_fade.h"
#include "engine/script/interpreter.h"
#include "engine/script/operand.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/system.h"
#include "engine/ui/gauge.h"
#include "farm/farms.h"

/* Command: shows a message about a Digimon in the first message window, choosing the text bank from
 * its stage and the value's tens, and sets event flag 0x3F5. */
s32 cmdShowMainDigimonStageMessage(struct ScriptThread *thread) {
    s32 id;
    s16 text;
    s32 value;
    struct Digimon *digimon;
    s16 bank;

    id    = readOperand(thread);
    text  = readOperand(thread);
    value = readOperand(thread);
    if (!(data_021d8cb8 & 0x1)) {
        data_021d8cb8 |= 0x1;
        if (id == 0x270F) {
            digimon = getDigimonAt(thread->vars[0]);
            bank    = (s16) (digimon->unk1D * 6 + 0x23 + value / 10);
            openBankedMessageWindow(thread, bank, text);
        } else {
            digimon = getDigimonAt(id);
            bank    = (s16) (digimon->unk1D * 6 + 0x23 + value / 10);
            openBankedMessageWindow(thread, bank, text);
        }
        setGameFlag(0x3F5);
    }
    return 0;
}

/* The same for the second message window. */
s32 cmdShowSubDigimonStageMessage(struct ScriptThread *thread) {
    s32 id;
    s16 text;
    s32 value;
    struct Digimon *digimon;
    s16 bank;

    id    = readOperand(thread);
    text  = readOperand(thread);
    value = readOperand(thread);
    if (!(data_021d8cb8 & 0x2)) {
        data_021d8cb8 |= 0x2;
        if (id == 0x270F) {
            digimon = getDigimonAt(thread->vars[0]);
            bank    = (s16) (digimon->unk1D * 6 + 0x23 + value / 10);
            openBankedMessageWindow(thread, bank, text);
        } else {
            digimon = getDigimonAt(id);
            bank    = (s16) (digimon->unk1D * 6 + 0x23 + value / 10);
            openBankedMessageWindow(thread, bank, text);
        }
        setGameFlag(0x3F5);
    }
    return 0;
}

/* Command 0xF5: sets a local variable of a child thread. */
s32 cmdSetChildVar(struct ScriptThread *thread) {
    s16 slot;
    s16 var;
    s16 value;
    struct ScriptThread *child;

    slot  = readOperand(thread);
    var   = readOperand(thread);
    value = readOperand(thread);
    child = getScriptThread(thread->children[slot]);
    if (child != NULL) {
        child->vars[var] = value;
    }
    return 1;
}

/* Command 0xF6: copies a local variable of a child thread into one of this
 * thread. Its third operand is read and dropped. */
s32 cmdCopyChildVar(struct ScriptThread *thread) {
    s16 slot;
    s16 var;
    s16 childVar;
    struct ScriptThread *child;

    slot     = readOperand(thread);
    childVar = readOperand(thread);
    readOperand(thread);
    var   = readOperand(thread);
    child = getScriptThread(thread->children[slot]);
    if (child != NULL) {
        thread->vars[var] = child->vars[childVar];
    }
    return 1;
}

/* Command: adds an operand to a child thread's local variable. */
s32 cmdAddChildVar(struct ScriptThread *thread) {
    s16 slot;
    s16 var;
    s16 value;
    struct ScriptThread *child;

    slot  = readOperand(thread);
    var   = readOperand(thread);
    value = readOperand(thread);
    child = getScriptThread(thread->children[slot]);
    if (child != NULL) {
        child->vars[var] += value;
    }
    return 1;
}

/* Command: subtracts an operand from a child thread's local variable. */
s32 cmdSubtractChildVar(struct ScriptThread *thread) {
    s16 slot;
    s16 var;
    s16 value;
    struct ScriptThread *child;

    slot  = readOperand(thread);
    var   = readOperand(thread);
    value = readOperand(thread);
    child = getScriptThread(thread->children[slot]);
    if (child != NULL) {
        child->vars[var] -= value;
    }
    return 1;
}

/* Command 0x167: goes on if the farms have fewer than 50 goods, and jumps
 * ahead otherwise. */
s32 cmdJumpIfGoodsFull(struct ScriptThread *thread) {
    u16 *pc;

    if (countPlayerGoods() < 50) {
        thread->pc += 1;
    } else {
        pc         = thread->pc;
        thread->pc = pc + *pc;
    }
    return 1;
}

/* Command 0xAE: waits until one of the given buttons is pressed. */
s32 cmdWaitForButtons(struct ScriptThread *thread) {
    u16 buttons;

    buttons = (u16) readOperand(thread);
    if (!(buttons & getPadPressed())) {
        thread->pc -= 2;
    }
    return 0;
}

/* Command 0xFB: waits until an event flag is in a given state. */
s32 cmdWaitForEventFlag(struct ScriptThread *thread) {
    s16 flag;
    s16 state;

    flag  = readOperand(thread);
    state = readOperand(thread);
    if (state != getGameFlag(flag)) {
        thread->pc -= 3;
    }
    return 0;
}

/* Command 0xAF: puts a child thread to sleep until woken. */
s32 cmdSuspendChildThread(struct ScriptThread *thread) {
    suspendScriptThread(thread->children[(u16) readOperand(thread)]);
    return 1;
}

/* Command 0xB0: wakes a child thread. */
s32 cmdWakeChildThread(struct ScriptThread *thread) {
    wakeScriptThread(thread->children[(u16) readOperand(thread)]);
    return 1;
}

/* Command 0xB1: pauseMainPaletteEffects with -1. */
s32 cmdPauseMainPaletteEffects(struct ScriptThread *thread) {
    pauseMainPaletteEffects(-1);
    return 1;
}

/* Command 0xB2: pauseSubPaletteEffects with -1. */
s32 cmdPauseSubPaletteEffects(struct ScriptThread *thread) {
    pauseSubPaletteEffects(-1);
    return 1;
}

/* Command 0xB3: resumeMainPaletteEffects with -1. */
s32 cmdResumeMainPaletteEffects(struct ScriptThread *thread) {
    resumeMainPaletteEffects(-1);
    return 1;
}

/* Command 0xB4: resumeSubPaletteEffects with -1. */
s32 cmdResumeSubPaletteEffects(struct ScriptThread *thread) {
    resumeSubPaletteEffects(-1);
    return 1;
}

/* Command: jumps if one of the listed event flags does not have its operand's state. */
s32 cmdJumpIfAnyFlagDiffers(struct ScriptThread *thread) {
    s16 i;
    s16 count;
    s32 operand;

    count = (s16) thread->pc[1];
    for (i = 0; i < count; i++) {
        operand = (thread->pc + 2)[i];
        if (((operand << 1) >> 16) != getGameFlag((s16) (operand & 0x7FFF))) {
            break;
        }
    }
    if (i == count) {
        thread->pc += count + 2;
    } else {
        thread->pc += thread->pc[0];
    }
    return 1;
}

/* Command: jumps unless one of the listed event flags has its operand's state. */
s32 cmdJumpUnlessAnyFlagsMatch(struct ScriptThread *thread) {
    s16 i;
    s16 count;
    s32 operand;

    count = (s16) thread->pc[1];
    for (i = 0; i < count; i++) {
        operand = (thread->pc + 2)[i];
        if (((operand << 1) >> 16) == getGameFlag((s16) (operand & 0x7FFF))) {
            break;
        }
    }
    if (i != count) {
        thread->pc += count + 2;
    } else {
        thread->pc += thread->pc[0];
    }
    return 1;
}

/* Command: creates the thread's main sprite from six operands. */
s32 cmdCreateThreadMainSprite(struct ScriptThread *thread) {
    u16 kind;
    u16 palette;
    u16 unk1D;
    u16 priority;
    s32 x;
    s32 y;

    kind     = readOperand(thread);
    x        = readOperand(thread);
    y        = readOperand(thread);
    palette  = readOperand(thread);
    unk1D    = readOperand(thread);
    priority = readOperand(thread);
    if (!(thread->flags & SCRIPT_THREAD_KEEP_MAIN_SPRITE) && thread->mainSprite != 0xFFFF) {
        freeMainSprite(thread->mainSprite);
    }
    thread->mainSprite = (u16) createMainSprite(kind, x, y, palette, 0);
    thread->flags &= ~SCRIPT_THREAD_KEEP_MAIN_SPRITE;
    if (unk1D != 0xFFFF) {
        setMainSpriteUnk1D(thread->mainSprite, unk1D);
    }
    if (priority != 0xFFFF) {
        setMainSpriteBgPriority(thread->mainSprite, priority);
    }
    return 1;
}

/* Command: creates the thread's sub sprite from six operands. */
s32 cmdCreateThreadSubSprite(struct ScriptThread *thread) {
    u16 kind;
    u16 palette;
    u16 unk1D;
    u16 priority;
    s32 x;
    s32 y;

    kind     = readOperand(thread);
    x        = readOperand(thread);
    y        = readOperand(thread);
    palette  = readOperand(thread);
    unk1D    = readOperand(thread);
    priority = readOperand(thread);
    if (!(thread->flags & SCRIPT_THREAD_KEEP_SUB_SPRITE) && thread->subSprite != 0xFFFF) {
        freeSubSprite(thread->subSprite);
    }
    thread->flags &= ~SCRIPT_THREAD_KEEP_MAIN_SPRITE;
    thread->subSprite = (u16) createSubSprite(kind, x, y, palette, 0);
    if (unk1D != 0xFFFF) {
        setSubSpriteUnk1D(thread->subSprite, unk1D);
    }
    if (priority != 0xFFFF) {
        setSubSpriteBgPriority(thread->subSprite, priority);
    }
    return 1;
}

/* Command 0xB9: puts the thread's sprites at a point. */
s32 cmdSetThreadSpritePos(struct ScriptThread *thread) {
    s16 x;
    s16 y;

    x = readOperand(thread);
    y = readOperand(thread);
    if (thread->mainSprite != 0xFFFF) {
        setMainSpritePos(thread->mainSprite, x, y);
    }
    if (thread->subSprite != 0xFFFF) {
        setSubSpritePos(thread->subSprite, x, y);
    }
    return 1;
}
