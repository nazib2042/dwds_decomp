#include "engine/script/actor/anim.h"
#include "engine/data.h"
#include "engine/script/operand.h"
#include "engine/ui/gauge.h"
#include "field/actors/actor_save_flash.h"
#include "field/actors/route_commands.h"
#include "field/actors/route_run.h"
#include "field/map/map_character.h"

/* Command 0xD1: scrollSubMapTo with three operands, unless event flag
 * 0x3E9 is set. */
s32 cmdScrollSubMapTo(struct ScriptThread *thread) {
    s16 x;
    s16 y;

    if (getGameFlag(0x3E9) == 0) {
        x = (u16) resolveOperand(thread, thread->pc[0]);
        y = (u16) resolveOperand(thread, thread->pc[1]);
        scrollSubMapTo(x, y, resolveOperand(thread, thread->pc[2]));
    }
    thread->pc += 3;
    return 1;
}

/* Command 0xD2: scrollMainMapBy with three operands. */
s32 cmdScrollMainMapBy(struct ScriptThread *thread) {
    s16 x;
    s16 y;
    s16 z;

    x = (u16) resolveOperand(thread, thread->pc[0]);
    y = (u16) resolveOperand(thread, thread->pc[1]);
    z = resolveOperand(thread, thread->pc[2]);
    scrollMainMapBy(x, y, z);
    thread->pc += 3;
    return 1;
}

/* Command 0xD3: scrollSubMap with three operands, unless event flag
 * 0x3E9 is set. */
s32 cmdScrollSubMapBy(struct ScriptThread *thread) {
    s16 x;
    s16 y;

    if (getGameFlag(0x3E9) == 0) {
        x = (u16) resolveOperand(thread, thread->pc[0]);
        y = (u16) resolveOperand(thread, thread->pc[1]);
        scrollSubMap(x, y, resolveOperand(thread, thread->pc[2]));
    }
    thread->pc += 3;
    return 1;
}

/* Command 0xD4: waits until isMainMapScrollDone says done. */
s32 cmdWaitForMainMapScroll(struct ScriptThread *thread) {
    if (isMainMapScrollDone() != 0) {
        return 1;
    }
    thread->pc--;
    return 0;
}

/* Command 0xD5: waits until isSubMapScrollDone says done, unless event flag
 * 0x3E9 is set. */
s32 cmdWaitForSubMapScroll(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) != 0) {
        return 1;
    }
    if (isSubMapScrollDone() != 0) {
        return 1;
    }
    thread->pc -= 1;
    return 0;
}

/* Command 0x4C: startMainActorRoute on a sub actor with two values. */
s32 cmdStartMainActorRoute(struct ScriptThread *thread) {
    u16 id = resolveOperand(thread, thread->pc[0]);
    s32 b  = resolveOperand(thread, thread->pc[1]);
    u8 c   = resolveOperand(thread, thread->pc[2]);

    startMainActorRoute(id, b, c);
    thread->pc += 3;
    return 1;
}

/* Command 0x4D: startSubActorRoute on a main actor with two values. */
s32 cmdStartSubActorRoute(struct ScriptThread *thread) {
    u16 id;
    s32 b;
    u8 c;

    if (getGameFlag(0x3E9) == 0) {
        id = resolveOperand(thread, thread->pc[0]);
        b  = resolveOperand(thread, thread->pc[1]);
        c  = resolveOperand(thread, thread->pc[2]);
        startSubActorRoute(id, b, c);
    }
    thread->pc += 3;
    return 1;
}

/* Command 0xA6: stopMainActorRoute on a sub actor. */
s32 cmdStopMainActorRoute(struct ScriptThread *thread) {
    stopMainActorRoute(resolveOperand(thread, *thread->pc));
    thread->pc += 1;
    return 1;
}

/* Command 0xA7: stopSubActorRoute on a main actor. */
s32 cmdStopSubActorRoute(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        stopSubActorRoute(resolveOperand(thread, *thread->pc));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x4E: waits until isMainActorRouteDone says a sub actor is done. */
s32 cmdWaitForMainActorRoute(struct ScriptThread *thread) {
    if (isMainActorRouteDone(resolveOperand(thread, *thread->pc)) != 0) {
        thread->pc += 1;
        return 1;
    }
    thread->pc -= 1;
    return 0;
}

/* Command 0x4F: waits until isSubActorRouteDone says a main actor is done. */
s32 cmdWaitForSubActorRoute(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) != 0) {
        thread->pc++;
        return 1;
    }
    if (isSubActorRouteDone(resolveOperand(thread, *thread->pc))) {
        thread->pc++;
        return 1;
    }
    thread->pc--;
    return 0;
}

/* Command 0x50: endMainRoute on the current sub actor. */
s32 cmdEndMainRoute(struct ScriptThread *thread) {
    endMainRoute();
    return 1;
}

/* Command 0x51: endSubRoute on the current main actor. */
s32 cmdEndSubRoute(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        endSubRoute();
    }
    return 1;
}

/* Command 0x52: addMainRouteWalkTo with four operands (sub actors). */
s32 cmdAddMainRouteWalkTo(struct ScriptThread *thread) {
    u8 a  = (u16) resolveOperand(thread, thread->pc[0]);
    s32 b = resolveOperand(thread, thread->pc[1]);
    s32 c = resolveOperand(thread, thread->pc[2]);
    s8 d  = resolveOperand(thread, thread->pc[3]);

    addMainRouteWalkTo(a, b, c, d);
    thread->pc += 4;
    return 1;
}

/* Command 0x53: addSubRouteWalkTo with four operands (main actors). */
s32 cmdAddSubRouteWalkTo(struct ScriptThread *thread) {
    u8 a;
    s32 b;
    s32 c;
    s8 d;

    if (getGameFlag(0x3E9) == 0) {
        a = (u16) resolveOperand(thread, thread->pc[0]);
        b = resolveOperand(thread, thread->pc[1]);
        c = resolveOperand(thread, thread->pc[2]);
        d = resolveOperand(thread, thread->pc[3]);
        addSubRouteWalkTo(a, b, c, d);
    }
    thread->pc += 4;
    return 1;
}

/* Command 0x54: addMainRouteWalkBy with four operands (sub actors). */
s32 cmdAddMainRouteWalkBy(struct ScriptThread *thread) {
    u8 a  = (u16) resolveOperand(thread, thread->pc[0]);
    s32 b = resolveOperand(thread, thread->pc[1]);
    s32 c = resolveOperand(thread, thread->pc[2]);
    s8 d  = resolveOperand(thread, thread->pc[3]);

    addMainRouteWalkBy(a, b, c, d);
    thread->pc += 4;
    return 1;
}

/* Command 0x55: addSubRouteWalkBy with four operands (main actors). */
s32 cmdAddSubRouteWalkBy(struct ScriptThread *thread) {
    u8 a;
    s32 b;
    s32 c;
    s8 d;

    if (getGameFlag(0x3E9) == 0) {
        a = (u16) resolveOperand(thread, thread->pc[0]);
        b = resolveOperand(thread, thread->pc[1]);
        c = resolveOperand(thread, thread->pc[2]);
        d = resolveOperand(thread, thread->pc[3]);
        addSubRouteWalkBy(a, b, c, d);
    }
    thread->pc += 4;
    return 1;
}

/* Command 0x56: addMainRouteWaitArrival on the current sub actor. */
s32 cmdAddMainRouteWaitArrival(struct ScriptThread *thread) {
    addMainRouteWaitArrival();
    return 1;
}

/* Command 0x57: addSubRouteWaitArrival on the current main actor. */
s32 cmdAddSubRouteWaitArrival(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        addSubRouteWaitArrival();
    }
    return 1;
}

/* Command 0x58: addMainRouteWait with the operand. */
s32 cmdAddMainRouteWait(struct ScriptThread *thread) {
    addMainRouteWait((s16) (u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Queues a route wait of the operand's frames on the current sub actor,
 * unless event flag 0x3E9 is set. */
s32 cmdAddSubRouteWait(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        addSubRouteWait((s16) (u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc++;
    return 1;
}

/* Command 0x5A: addMainRouteFace with the operand. */
s32 cmdAddMainRouteFace(struct ScriptThread *thread) {
    addMainRouteFace((u8) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Queues a route facing of the operand on the current sub actor, unless event
 * flag 0x3E9 is set. */
s32 cmdAddSubRouteFace(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        addSubRouteFace((u8) resolveOperand(thread, *thread->pc));
    }
    thread->pc++;
    return 1;
}
