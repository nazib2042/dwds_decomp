#include "engine/script/actor/flags.h"
#include "engine/data.h"
#include "engine/script/operand.h"
#include "engine/ui/gauge.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_save_flash.h"
#include "field/actors/route_commands.h"

/* Command 0x5C: addMainRouteFreeFacing on the current sub actor. */
s32 cmdAddMainRouteFreeFacing(struct ScriptThread *thread) {
    addMainRouteFreeFacing();
    return 1;
}

/* Command 0x5D: addSubRouteFreeFacing on the current main actor. */
s32 cmdAddSubRouteFreeFacing(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        addSubRouteFreeFacing();
    }
    return 1;
}

/* Command 0x5E: addMainRouteFixFacing on the current sub actor. */
s32 cmdAddMainRouteFixFacing(struct ScriptThread *thread) {
    addMainRouteFixFacing();
    return 1;
}

/* Command 0x5F: addSubRouteFixFacing on the current main actor. */
s32 cmdAddSubRouteFixFacing(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        addSubRouteFixFacing();
    }
    return 1;
}

/* Command 0x60: addMainRouteAnimation on the current sub actor with the operand. */
s32 cmdAddMainRouteAnimation(struct ScriptThread *thread) {
    addMainRouteAnimation(resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x61: addSubRouteAnimation on the current main actor with the operand. */
s32 cmdAddSubRouteAnimation(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        addSubRouteAnimation(resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x62: addMainRouteResumeAnimation on the current sub actor. */
s32 cmdAddMainRouteResumeAnimation(struct ScriptThread *thread) {
    addMainRouteResumeAnimation();
    return 1;
}

/* Command 0x63: addSubRouteResumeAnimation on the current main actor. */
s32 cmdAddSubRouteResumeAnimation(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        addSubRouteResumeAnimation();
    }
    return 1;
}

/* Command 0x64: addMainRoutePauseAnimation on the current sub actor. */
s32 cmdAddMainRoutePauseAnimation(struct ScriptThread *thread) {
    addMainRoutePauseAnimation();
    return 1;
}

/* Command 0x65: addSubRoutePauseAnimation on the current main actor. */
s32 cmdAddSubRoutePauseAnimation(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        addSubRoutePauseAnimation();
    }
    return 1;
}

/* Command 0x66: addMainRouteCell on the current sub actor with the operand. */
s32 cmdAddMainRouteCell(struct ScriptThread *thread) {
    addMainRouteCell(resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x67: addSubRouteCell on the current main actor with the operand. */
s32 cmdAddSubRouteCell(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        addSubRouteCell(resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x68: clears flag 0x4000 of a sub actor. */
s32 cmdFreeMainActorFacing(struct ScriptThread *thread) {
    freeMainActorFacing((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x69: clears flag 0x4000 of a main actor. */
s32 cmdFreeSubActorFacing(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        freeSubActorFacing((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x6A: sets flag 0x4000 of a sub actor. */
s32 cmdFixMainActorFacing(struct ScriptThread *thread) {
    fixMainActorFacing((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x6B: sets flag 0x4000 of a main actor. */
s32 cmdFixSubActorFacing(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        fixSubActorFacing((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x6C: setActorAnimation on a sub actor with a value. */
s32 cmdSetMainActorAnimation(struct ScriptThread *thread) {
    u16 id;
    s16 value;
    void *obj;

    id    = resolveOperand(thread, thread->pc[0]);
    value = resolveOperand(thread, thread->pc[1]);
    obj   = getMainActor(id);
    if (obj != NULL) {
        setActorAnimation(obj, value);
    }
    thread->pc += 2;
    return 1;
}

/* Command 0x6D: setActorAnimation on a main actor with a value. */
s32 cmdSetSubActorAnimation(struct ScriptThread *thread) {
    u16 id;
    s16 value;
    void *obj;

    if (getGameFlag(0x3E9) == 0) {
        id    = resolveOperand(thread, thread->pc[0]);
        value = resolveOperand(thread, thread->pc[1]);
        obj   = getSubActor(id);
        if (obj != NULL) {
            setActorAnimation(obj, value);
        }
    }
    thread->pc += 2;
    return 1;
}

/* Command 0x6E: clears flag 0x8000 of a sub actor. */
s32 cmdResumeMainActorAnimation(struct ScriptThread *thread) {
    resumeMainActorAnimation((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x6F: clears flag 0x8000 of a main actor. */
s32 cmdResumeSubActorAnimation(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        resumeSubActorAnimation((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x70: sets flag 0x8000 of a sub actor. */
s32 cmdPauseMainActorAnimation(struct ScriptThread *thread) {
    pauseMainActorAnimation((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x71: sets flag 0x8000 of a main actor. */
s32 cmdPauseSubActorAnimation(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        pauseSubActorAnimation((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x72: setActorCell on a sub actor with a value. */
s32 cmdSetMainActorCell(struct ScriptThread *thread) {
    u16 id;
    s16 value;
    void *obj;

    id    = resolveOperand(thread, thread->pc[0]);
    value = resolveOperand(thread, thread->pc[1]);
    obj   = getMainActor(id);
    if (obj != NULL) {
        setActorCell(obj, value);
    }
    thread->pc += 2;
    return 1;
}

/* Command 0x73: setActorCell on a main actor with a value. */
s32 cmdSetSubActorCell(struct ScriptThread *thread) {
    u16 id;
    s16 value;
    void *obj;

    if (getGameFlag(0x3E9) == 0) {
        id    = resolveOperand(thread, thread->pc[0]);
        value = resolveOperand(thread, thread->pc[1]);
        obj   = getSubActor(id);
        if (obj != NULL) {
            setActorCell(obj, value);
        }
    }
    thread->pc += 2;
    return 1;
}

/* Command 0x74: clears flag 0x10000 of a sub actor. */
s32 cmdUnfreezeMainActor(struct ScriptThread *thread) {
    unfreezeMainActor((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x75: clears flag 0x10000 of a main actor. */
s32 cmdUnfreezeSubActor(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        unfreezeSubActor((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x76: sets flag 0x10000 of a sub actor. */
s32 cmdFreezeMainActor(struct ScriptThread *thread) {
    freezeMainActor((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x77: sets flag 0x10000 of a main actor. */
s32 cmdFreezeSubActor(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        freezeSubActor((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x78: clears flag 0x1000 of a sub actor. */
s32 cmdShowMainActor(struct ScriptThread *thread) {
    showMainActor((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x79: clears flag 0x1000 of a main actor. */
s32 cmdShowSubActor(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        showSubActor((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x7A: sets flag 0x1000 of a sub actor. */
s32 cmdHideMainActor(struct ScriptThread *thread) {
    hideMainActor((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x7B: sets flag 0x1000 of a main actor. */
s32 cmdHideSubActor(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        hideSubActor((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x7C: clears flag 0x20000 of a sub actor. */
s32 cmdClearMainActorFlag20000(struct ScriptThread *thread) {
    clearMainActorFlag20000((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x7D: clears flag 0x20000 of a main actor. */
s32 cmdClearSubActorFlag20000(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        clearSubActorFlag20000((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}
