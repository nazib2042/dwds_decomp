#include "engine/script/actor/party.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/script/message.h"
#include "engine/script/operand.h"
#include "engine/system/display_modes.h"
#include "engine/ui/gauge.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "field/map/data.h"
#include "field/map/map_files.h"

/* Command 0x1F: calls startMainActorTask. */
s32 cmdStartMainActorTask(struct ScriptThread *thread) {
    startMainActorTask();
    return 1;
}

/* Command 0xA4: calls startSubActorTask, unless event flag 0x3E9 is set. */
s32 cmdStartSubActorTask(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        startSubActorTask();
    }
    return 1;
}

/* Command 0x20: setMainMapRect with six operands. */
s32 cmdSetMainMapRect(struct ScriptThread *thread) {
    s32 d;
    s32 c;
    s32 b;
    s32 e;
    u16 a;

    a = resolveOperand(thread, thread->pc[0]);
    b = resolveOperand(thread, thread->pc[1]);
    c = resolveOperand(thread, thread->pc[2]);
    d = resolveOperand(thread, thread->pc[3]);
    e = resolveOperand(thread, thread->pc[4]);
    setMainMapRect(a, b, c, d, e, (u16) resolveOperand(thread, thread->pc[5]));
    thread->pc += 6;
    return 1;
}

/* Command: sets one of the sub map's rectangles from six operands, unless
 * event flag 0x3E9 is set. */
s32 cmdSetSubMapRect(struct ScriptThread *thread) {
    u16 index;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    u16 value;

    if (getGameFlag(0x3E9) == 0) {
        index  = resolveOperand(thread, thread->pc[0]);
        left   = resolveOperand(thread, thread->pc[1]);
        top    = resolveOperand(thread, thread->pc[2]);
        right  = resolveOperand(thread, thread->pc[3]);
        bottom = resolveOperand(thread, thread->pc[4]);
        value  = resolveOperand(thread, thread->pc[5]);
        setSubMapRect(index, left, top, right, bottom, value);
    }
    thread->pc += 6;
    return 1;
}

/* Command 0x22: makes a sub actor (createMainActorInFreeSlot) of a kind at x, y and z and sets its flags (addMainActorFlags)
 * to a 32-bit operand; from SCRIPT_DIGIMON_FIRST on, the kind is the species of that party Digimon (getDigimonAt). */
s32 cmdCreateMainActorInFreeSlot(struct ScriptThread *thread) {
    u16 id;
    u16 z;
    s32 flags;
    s32 x;
    s32 y;

    id    = resolveOperand(thread, thread->pc[0]);
    x     = resolveOperand(thread, thread->pc[1]);
    y     = resolveOperand(thread, thread->pc[2]);
    z     = resolveOperand(thread, thread->pc[3]);
    flags = peekScriptWord(thread, 4);
    if (id >= SCRIPT_DIGIMON_FIRST) {
        id = ((struct Digimon *) getDigimonAt(id - SCRIPT_DIGIMON_FIRST))->species;
    }
    addMainActorFlags(createMainActorInFreeSlot(id, x, y, z), flags);
    thread->pc += 6;
    return 1;
}

/* Command 0x23: the same for a main actor (createSubActorInFreeSlot, addSubActorFlags), unless event flag 0x3E9 is set. */
s32 cmdCreateSubActorInFreeSlot(struct ScriptThread *thread) {
    u16 id;
    u16 z;
    s32 flags;
    s32 x;
    s32 y;

    if (getGameFlag(0x3E9) == 0) {
        id    = resolveOperand(thread, thread->pc[0]);
        x     = resolveOperand(thread, thread->pc[1]);
        y     = resolveOperand(thread, thread->pc[2]);
        z     = resolveOperand(thread, thread->pc[3]);
        flags = peekScriptWord(thread, 4);
        if (id >= SCRIPT_DIGIMON_FIRST) {
            id = ((struct Digimon *) getDigimonAt(id - SCRIPT_DIGIMON_FIRST))->species;
        }
        addSubActorFlags(createSubActorInFreeSlot(id, x, y, z), flags);
    }
    thread->pc += 6;
    return 1;
}

/* Command: makes a main actor (createMainActor) of a kind at x, y and z and
 * sets its flags; from SCRIPT_DIGIMON_FIRST on, the kind is getSpeciesKey's
 * for that party Digimon's species. */
s32 cmdCreateMainActor(struct ScriptThread *thread) {
    u16 id;
    u16 z;
    u16 slot;
    s32 flags;
    s32 x;
    s32 y;

    id    = resolveOperand(thread, thread->pc[0]);
    x     = resolveOperand(thread, thread->pc[1]);
    y     = resolveOperand(thread, thread->pc[2]);
    z     = resolveOperand(thread, thread->pc[3]);
    flags = peekScriptWord(thread, 4);
    slot  = resolveOperand(thread, thread->pc[6]);
    if (id >= SCRIPT_DIGIMON_FIRST) {
        id = getSpeciesKey(((struct Digimon *) getDigimonAt(id - SCRIPT_DIGIMON_FIRST))->species);
    }
    createMainActor(id, x, y, z, slot);
    addMainActorFlags(slot, flags);
    thread->pc += 7;
    return 1;
}

/* Command 0x25: makes main actor slot (createSubActor) of a kind at x, y and z and sets its flags; from SCRIPT_DIGIMON_FIRST
 * on, the kind is getSpeciesKey's for that party Digimon's species. */
s32 cmdCreateSubActor(struct ScriptThread *thread) {
    u16 id;
    u16 z;
    u16 slot;
    s32 flags;
    s32 x;
    s32 y;

    if (getGameFlag(0x3E9) == 0) {
        id    = resolveOperand(thread, thread->pc[0]);
        x     = resolveOperand(thread, thread->pc[1]);
        y     = resolveOperand(thread, thread->pc[2]);
        z     = resolveOperand(thread, thread->pc[3]);
        flags = peekScriptWord(thread, 4);
        slot  = resolveOperand(thread, thread->pc[6]);
        if (id >= SCRIPT_DIGIMON_FIRST) {
            id = getSpeciesKey(((struct Digimon *) getDigimonAt(id - SCRIPT_DIGIMON_FIRST))->species);
        }
        createSubActor(id, x, y, z, slot);
        addSubActorFlags(slot, flags);
    }
    thread->pc += 7;
    return 1;
}

/* Command 0x84: endMainActor on a sub actor. */
s32 cmdEndMainActor(struct ScriptThread *thread) {
    endMainActor((u16) resolveOperand(thread, *thread->pc));
    thread->pc += 1;
    return 1;
}

/* Command 0x85: endSubActor on a main actor, unless event flag 0x3E9 is set. */
s32 cmdEndSubActor(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        endSubActor((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc++;
    return 1;
}

/* Command 0x26: sets data_ov000_0220d950. */
s32 cmdSetMainMapFlag950(struct ScriptThread *thread) {
    setMainMapFlag();
    return 1;
}

/* Command 0x27: sets data_ov000_0220d954 and clears event flag 0x5F. */
s32 cmdSetSubMapFlag954(struct ScriptThread *thread) {
    setSubMapFlag();
    return 1;
}

/* Command 0x3A: clears data_ov000_0220d950. */
s32 cmdClearMainMapFlag950(struct ScriptThread *thread) {
    clearMainMapFlag();
    return 1;
}

/* Command 0x3B: clears data_ov000_0220d954 and sets event flag 0x5F. */
s32 cmdClearSubMapFlag954(struct ScriptThread *thread) {
    clearSubMapFlag();
    return 1;
}

/* Command: makes an actor at a point, or at the right and bottom of a main
 * map rectangle when both coordinates are -1, then faces it as the
 * rectangle's bits say. */
s32 cmdCreateMainActorAt(struct ScriptThread *thread) {
    s16 x;
    s16 y;
    u16 index;
    struct Actor *actor;
    u16 flags;
    u16 direction;

    x                   = resolveOperand(thread, thread->pc[0]);
    y                   = resolveOperand(thread, thread->pc[1]);
    index               = getScriptGlobal(SCRIPT_GLOBAL(3));
    data_ov000_0220d95c = index;
    if (x == -1 && y == -1) {
        s16 left;
        s16 top;
        s16 right;
        s16 bottom;

        left   = MAIN_MAP_RECTS[index].left;
        top    = MAIN_MAP_RECTS[index].top;
        right  = MAIN_MAP_RECTS[index].right;
        bottom = MAIN_MAP_RECTS[index].bottom;
        x      = (right - left) * 8;
        x += left * 8;
        y = (bottom - top) * 8;
        y += top * 8;
    }
    if (getGameFlag(0x68) != 0) {
        createMainActor(1, x, y, 0, 0);
    } else {
        createMainActor(0, x, y, 0, 0);
    }
    actor     = getMainActor(0);
    flags     = MAIN_MAP_RECTS[index].unk8;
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
    addMainActorFlags(0, 0x2110);
    thread->pc += 2;
    return 1;
}
