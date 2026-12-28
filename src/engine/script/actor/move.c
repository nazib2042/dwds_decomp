#include "engine/script/actor/move.h"
#include "engine/data.h"
#include "engine/script/operand.h"
#include "engine/ui/gauge.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_walk.h"
#include "field/actors/route_run.h"
#include "field/map/map_files.h"
#include "field/map/map_state.h"

/* Command: moves a sub actor (walkSubActorTo) to the middle of one of the sub
 * map's rectangles, keeping its y, unless event flag 0x3E9 is set. */
s32 cmdWalkSubActorToRectX(struct ScriptThread *thread) {
    u16 id;
    u8 unk1;
    u16 index;
    s8 mode;
    struct Actor *actor;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;

    if (getGameFlag(0x3E9) == 0) {
        id    = resolveOperand(thread, thread->pc[0]);
        unk1  = resolveOperand(thread, thread->pc[1]);
        index = resolveOperand(thread, thread->pc[2]);
        mode  = resolveOperand(thread, thread->pc[3]);
        actor = getSubActor(id);
        if (actor != NULL) {
            getSubMapRect(index, &left, &top, &right, &bottom, NULL);
            right *= 8;
            bottom *= 8;
            left *= 8;
            top *= 8;
            right += 8;
            bottom += 8;
            walkSubActorTo(id, unk1, (s16) ((right + left) / 2), actor->y, mode);
        }
    }
    thread->pc += 4;
    return 1;
}

/* Command 0xA0: moves a sub actor (walkMainActorTo) to its own x and the middle
 * of the y range of one of the map's rectangles (getMainMapRect). */
s32 cmdWalkMainActorToRectY(struct ScriptThread *thread) {
    u16 id;
    u8 unk1;
    u16 index;
    s8 mode;
    struct Actor *actor;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;

    id    = resolveOperand(thread, thread->pc[0]);
    unk1  = resolveOperand(thread, thread->pc[1]);
    index = resolveOperand(thread, thread->pc[2]);
    mode  = resolveOperand(thread, thread->pc[3]);
    actor = getMainActor(id);
    if (actor != NULL) {
        getMainMapRect(index, &left, &top, &right, &bottom, NULL);
        right *= 8;
        bottom *= 8;
        left *= 8;
        top *= 8;
        right += 8;
        bottom += 8;
        walkMainActorTo(id, unk1, actor->x, (s16) ((bottom + top) / 2), mode);
    }
    thread->pc += 4;
    return 1;
}

/* Command: moves a sub actor (walkSubActorTo) to its own x and the middle of
 * the y range of one of the sub map's rectangles, unless event flag 0x3E9 is
 * set. */
s32 cmdWalkSubActorToRectY(struct ScriptThread *thread) {
    u16 id;
    u8 unk1;
    u16 index;
    s8 mode;
    struct Actor *actor;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;

    if (getGameFlag(0x3E9) == 0) {
        id    = resolveOperand(thread, thread->pc[0]);
        unk1  = resolveOperand(thread, thread->pc[1]);
        index = resolveOperand(thread, thread->pc[2]);
        mode  = resolveOperand(thread, thread->pc[3]);
        actor = getSubActor(id);
        if (actor != NULL) {
            getSubMapRect(index, &left, &top, &right, &bottom, NULL);
            right *= 8;
            bottom *= 8;
            left *= 8;
            top *= 8;
            right += 8;
            bottom += 8;
            walkSubActorTo(id, unk1, actor->x, (s16) ((bottom + top) / 2), mode);
        }
    }
    thread->pc += 4;
    return 1;
}

/* Command 0xC6: moves a sub actor (walkMainActorTo) to another one's place plus
 * an offset. */
s32 cmdWalkMainActorToActorOffset(struct ScriptThread *thread) {
    u16 id;
    u8 unk1;
    u16 target;
    s32 dx;
    s32 dy;
    s8 mode;
    struct Actor *actor;

    id     = resolveOperand(thread, thread->pc[0]);
    unk1   = resolveOperand(thread, thread->pc[1]);
    target = resolveOperand(thread, thread->pc[2]);
    dx     = resolveOperand(thread, thread->pc[3]);
    dy     = resolveOperand(thread, thread->pc[4]);
    mode   = resolveOperand(thread, thread->pc[5]);
    actor  = getMainActor(target);
    if (actor == NULL) {
        thread->pc += 6;
        return 1;
    }
    walkMainActorTo(id, unk1, (s16) (actor->x + dx), (s16) (actor->y + dy), mode);
    thread->pc += 6;
    return 1;
}

/* Command: moves a sub actor (walkSubActorTo) to another sub actor's place
 * plus an offset, unless event flag 0x3E9 is set. */
s32 cmdWalkSubActorToActorOffset(struct ScriptThread *thread) {
    u16 id;
    u8 unk1;
    u16 target;
    s32 dx;
    s32 dy;
    s8 mode;
    struct Actor *actor;

    if (getGameFlag(0x3E9) == 0) {
        id     = resolveOperand(thread, thread->pc[0]);
        unk1   = resolveOperand(thread, thread->pc[1]);
        target = resolveOperand(thread, thread->pc[2]);
        dx     = resolveOperand(thread, thread->pc[3]);
        dy     = resolveOperand(thread, thread->pc[4]);
        mode   = resolveOperand(thread, thread->pc[5]);
        actor  = getSubActor(target);
        if (actor == NULL) {
            thread->pc += 6;
            return 1;
        }
        walkSubActorTo(id, unk1, (s16) (actor->x + dx), (s16) (actor->y + dy), mode);
    }
    thread->pc += 6;
    return 1;
}

/* Command 0x46: waits until isMainActorWalkDone says a sub actor is done. */
s32 cmdWaitForMainActorWalk(struct ScriptThread *thread) {
    u16 id;

    id = resolveOperand(thread, *thread->pc);
    if (isMainActorWalkDone(id) == 0) {
        thread->pc -= 1;
        return 0;
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x47: waits until isSubActorWalkDone says a main actor is done, unless
 * event flag 0x3E9 is set. */
s32 cmdWaitForSubActorWalk(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        if (isSubActorWalkDone((u16) resolveOperand(thread, thread->pc[0])) == 0) {
            thread->pc -= 1;
            return 0;
        }
    }
    thread->pc += 1;
    return 1;
}

/* Command 0x48: scrollMainMapToActor on a sub actor with a value. */
s32 cmdScrollMainMapToActor(struct ScriptThread *thread) {
    u16 id;

    id = resolveOperand(thread, thread->pc[0]);
    scrollMainMapToActor(id, resolveOperand(thread, thread->pc[1]));
    thread->pc += 2;
    return 1;
}

/* Command 0x49: scrollSubMapToActor on a main actor with a value. */
s32 cmdScrollSubMapToActor(struct ScriptThread *thread) {
    u16 first;

    if (getGameFlag(0x3E9) == 0) {
        first = resolveOperand(thread, thread->pc[0]);
        scrollSubMapToActor(first, resolveOperand(thread, thread->pc[1]));
    }
    thread->pc += 2;
    return 1;
}

/* Command 0x4A: clears flag 0x2 of a sub actor and MAIN_MAP_STATE's words at
 * 0x3C-0x4E (clearMainActorScroll). */
s32 cmdClearMainActorScroll(struct ScriptThread *thread) {
    clearMainActorScroll((u16) resolveOperand(thread, *thread->pc));
    thread->pc += 1;
    return 1;
}

/* Command 0x4B: the same for a main actor and SUB_MAP_STATE (clearSubActorScroll). */
s32 cmdClearSubActorScroll(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        clearSubActorScroll((u16) resolveOperand(thread, thread->pc[0]));
    }
    thread->pc += 1;
    return 1;
}

/* Command 0xD0: scrollMainMapTo with three operands. */
s32 cmdScrollMainMapTo(struct ScriptThread *thread) {
    s16 x;
    s16 y;

    x = (u16) resolveOperand(thread, thread->pc[0]);
    y = (u16) resolveOperand(thread, thread->pc[1]);
    scrollMainMapTo(x, y, resolveOperand(thread, thread->pc[2]));
    thread->pc += 3;
    return 1;
}
