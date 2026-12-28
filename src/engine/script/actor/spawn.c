#include "engine/script/actor/spawn.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/script/interpreter.h"
#include "engine/script/operand.h"
#include "engine/ui/gauge.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_walk.h"
#include "field/event_scripts/event_scripts.h"
#include "field/map/data.h"
#include "field/map/map_files.h"
#include "field/map/map_state.h"

/* Command: makes an actor at a point, or at the right and bottom of a sub
 * map rectangle when both coordinates are -1, then faces it as the
 * rectangle's bits say, unless event flag 0x3E9 is set. */
s32 cmdCreateSubActorAt(struct ScriptThread *thread) {
    s16 x;
    s16 y;
    u16 index;
    struct Actor *actor;
    u16 flags;
    u16 direction;

    if (getGameFlag(0x3E9) == 0) {
        x                   = resolveOperand(thread, thread->pc[0]);
        y                   = resolveOperand(thread, thread->pc[1]);
        index               = getScriptGlobal(SCRIPT_GLOBAL(4));
        data_ov000_0220d958 = index;
        if (x == -1 && y == -1) {
            s16 left;
            s16 top;
            s16 right;
            s16 bottom;

            left   = SUB_MAP_RECTS[index].left;
            top    = SUB_MAP_RECTS[index].top;
            right  = SUB_MAP_RECTS[index].right;
            bottom = SUB_MAP_RECTS[index].bottom;
            x      = (right - left) * 8;
            x += left * 8;
            y = (bottom - top) * 8;
            y += top * 8;
        }
        if (getGameFlag(0x68) != 0) {
            createSubActor(1, x, y, 0, 0);
        } else {
            createSubActor(0, x, y, 0, 0);
        }
        actor     = getSubActor(0);
        flags     = SUB_MAP_RECTS[index].unk8;
        direction = 0;
        if (flags & 1) {
            direction |= 4;
        }
        if (flags & 4) {
            direction |= 1;
        }
        if (flags & 2) {
            direction |= 8;
        }
        if (flags & 8) {
            direction |= 2;
        }
        if (direction != 0) {
            faceActor(actor, direction);
        }
        addSubActorFlags(0, 0x2110);
    }
    thread->pc += 2;
    return 1;
}

/* Command: puts main actors 1-3 at the place of the first main actor with
 * flag 0x10, one for each of the party's slots 0-2 that getActivePartyDigimonId says
 * is filled. */
s32 cmdCreatePartyMainActors(struct ScriptThread *thread) {
    struct Actor *leader;
    struct Actor *actor;
    u16 animation;
    s32 id;

    leader    = findMainActor(0x10);
    animation = leader->animation;
    id        = getActivePartyDigimonId(0);
    if (id == 0) {
        return 1;
    }
    createMainActor((u16) getSpeciesKey(((struct Digimon *) getDigimon(id))->species), leader->x, (s16) (leader->y - 1), 1, 1);
    addMainActorFlags(1, 0x120);
    actor = getMainActor(1);
    setActorAnimation(actor, animation);
    id = getActivePartyDigimonId(1);
    if (id == 0) {
        return 1;
    }
    createMainActor((u16) getSpeciesKey(((struct Digimon *) getDigimon(id))->species), leader->x, (s16) (leader->y - 1), 2, 2);
    addMainActorFlags(2, 0x130);
    setActorAnimation(getMainActor(2), animation);
    id = getActivePartyDigimonId(2);
    if (id == 0) {
        return 1;
    }
    createMainActor((u16) getSpeciesKey(((struct Digimon *) getDigimon(id))->species), leader->x, (s16) (leader->y - 1), 3, 3);
    addMainActorFlags(3, 0x2140);
    setActorAnimation(getMainActor(3), animation);
    return 1;
}

/* Command 0x139: puts sub actors 1-3 at the place of the first sub actor with
 * flag 0x10, one for each of the party's slots 0-2 that getActivePartyDigimonId says
 * is filled, unless event flag 0x3E9 is set. */
s32 cmdCreatePartySubActors(struct ScriptThread *thread) {
    struct Actor *leader;
    s16 animation;
    s32 id;

    if (getGameFlag(0x3E9) == 0) {
        leader    = findSubActor(0x10);
        animation = leader->animation;
        id        = getActivePartyDigimonId(0);
        if (id == 0) {
            return 1;
        }
        createSubActor((u16) getSpeciesKey(((struct Digimon *) getDigimon(id))->species), leader->x, (s16) (leader->y - 1), 1,
                       1);
        addSubActorFlags(1, 0x120);
        setActorAnimation(getSubActor(1), animation);
        id = getActivePartyDigimonId(1);
        if (id == 0) {
            return 1;
        }
        createSubActor((u16) getSpeciesKey(((struct Digimon *) getDigimon(id))->species), leader->x, (s16) (leader->y - 1), 2,
                       2);
        addSubActorFlags(2, 0x130);
        setActorAnimation(getSubActor(2), animation);
        id = getActivePartyDigimonId(2);
        if (id == 0) {
            return 1;
        }
        createSubActor((u16) getSpeciesKey(((struct Digimon *) getDigimon(id))->species), leader->x, (s16) (leader->y - 1), 3,
                       3);
        addSubActorFlags(3, 0x2140);
        setActorAnimation(getSubActor(3), animation);
    }
    return 1;
}

/* Command 0x139: puts sub actors 1-3 at the place of the first sub actor with flag 0x10 (findMainActor), one for each of the
 * party's slots 0-2 that getActivePartyDigimonId says is filled. */
s32 cmdAlignPartyMainActors(struct ScriptThread *thread) {
    struct Actor *leader;
    struct Actor *member;

    leader = findMainActor(0x10);
    if (leader == NULL) {
        return 1;
    }
    if (getActivePartyDigimonId(0) == 0) {
        return 1;
    }
    member         = getMainActor(1);
    member->xFixed = leader->xFixed;
    member->yFixed = leader->yFixed;
    if (getActivePartyDigimonId(1) == 0) {
        return 1;
    }
    member         = getMainActor(2);
    member->xFixed = leader->xFixed;
    member->yFixed = leader->yFixed;
    if (getActivePartyDigimonId(2) == 0) {
        return 1;
    }
    member         = getMainActor(3);
    member->xFixed = leader->xFixed;
    member->yFixed = leader->yFixed;
    return 1;
}

/* Command 0x13A: the same with main actors (findSubActor). */
s32 cmdAlignPartySubActors(struct ScriptThread *thread) {
    struct Actor *leader;
    struct Actor *member;

    leader = findSubActor(0x10);
    if (leader == NULL) {
        return 1;
    }
    if (getActivePartyDigimonId(0) == 0) {
        return 1;
    }
    member         = getSubActor(1);
    member->xFixed = leader->xFixed;
    member->yFixed = leader->yFixed;
    if (getActivePartyDigimonId(1) == 0) {
        return 1;
    }
    member         = getSubActor(2);
    member->xFixed = leader->xFixed;
    member->yFixed = leader->yFixed;
    if (getActivePartyDigimonId(2) == 0) {
        return 1;
    }
    member         = getSubActor(3);
    member->xFixed = leader->xFixed;
    member->yFixed = leader->yFixed;
    return 1;
}

/* Command 0x36: calls stopMainMap. */
s32 cmdStopMainMap(struct ScriptThread *thread) {
    stopMainMap();
    return 1;
}

/* Command 0x37: calls stopSubMap. */
s32 cmdStopSubMap(struct ScriptThread *thread) {
    stopSubMap();
    return 1;
}

/* Command 0x38: goes on at an offset of the event scripts and sets global variable 3 to the third operand. */
s32 cmdJumpEventScript(struct ScriptThread *thread) {
    s16 value;
    u16 *pc;

    value      = (u16) resolveOperand(thread, thread->pc[2]);
    pc         = thread->pc;
    thread->pc = (u16 *) ((u8 *) &EVENT_SCRIPTS + (pc[0] + (pc[1] << 16)));
    setScriptGlobal(SCRIPT_GLOBAL(3), value);
    return 1;
}

/* Command 0x39: keeps the index of the script at an offset (storeEventScriptOffset), goes on there and sets global variable 4
 * to the third operand. */
s32 cmdJumpEventScriptAndRemember(struct ScriptThread *thread) {
    u16 value;
    u16 *pc;

    value = resolveOperand(thread, thread->pc[2]);
    pc    = thread->pc;
    storeEventScriptOffset(pc[0] + (pc[1] << 16));
    pc         = thread->pc;
    thread->pc = (u16 *) ((u8 *) &EVENT_SCRIPTS + (pc[0] + (pc[1] << 16)));
    setScriptGlobal(SCRIPT_GLOBAL(4), (s16) value);
    return 1;
}

/* Command 0x3C: startMainActorWander on a sub actor with two values. */
s32 cmdStartMainActorWander(struct ScriptThread *thread) {
    s32 b;
    u16 id;

    id = resolveOperand(thread, thread->pc[0]);
    b  = resolveOperand(thread, thread->pc[1]);
    startMainActorWander(id, b, resolveOperand(thread, thread->pc[2]));
    thread->pc += 3;
    return 1;
}

/* Command 0x3D: startSubActorWander on a main actor with two values, unless event flag 0x3E9 is set. */
s32 cmdStartSubActorWander(struct ScriptThread *thread) {
    u16 id;
    s32 b;

    if (getGameFlag(0x3E9) == 0) {
        id = resolveOperand(thread, thread->pc[0]);
        b  = resolveOperand(thread, thread->pc[1]);
        startSubActorWander(id, b, resolveOperand(thread, thread->pc[2]));
    }
    thread->pc += 3;
    return 1;
}

/* Command 0x3E: pauseMainActorWander on a sub actor. */
s32 cmdPauseMainActorWander(struct ScriptThread *thread) {
    pauseMainActorWander(resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x3F: pauseSubActorWander on a main actor, unless event flag 0x3E9 is set. */
s32 cmdPauseSubActorWander(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        pauseSubActorWander(resolveOperand(thread, *thread->pc));
    }
    thread->pc++;
    return 1;
}

/* Command 0x40: resumeMainActorWander on a sub actor. */
s32 cmdResumeMainActorWander(struct ScriptThread *thread) {
    resumeMainActorWander(resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x41: resumeSubActorWander on a main actor, unless event flag 0x3E9 is set. */
s32 cmdResumeSubActorWander(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        resumeSubActorWander(resolveOperand(thread, *thread->pc));
    }
    thread->pc++;
    return 1;
}
