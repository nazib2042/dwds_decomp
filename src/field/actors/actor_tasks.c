#include "field/actors/actor_tasks.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/system.h"
#include "engine/ui/captions.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_update.h"
#include "field/actors/route_commands.h"
#include "field/map/data.h"
#include "field/map/map_task_end.h"

/* Clears the actors, their files and their records. */
void clearActors(void) {
    s32 i;

    memset(ACTOR_ROUTES, -1, sizeof(ACTOR_ROUTES));
    CLEAR(MAIN_ACTORS, sizeof(MAIN_ACTORS));
    for (i = 0; i < ACTOR_COUNT; i++) {
        data_021e9d78[i] = &MAIN_ACTORS[i];
    }
    CLEAR(SUB_ACTORS, sizeof(SUB_ACTORS));
    for (i = 0; i < ACTOR_COUNT; i++) {
        data_021e9cb8[i] = &SUB_ACTORS[i];
    }
    CLEAR(data_021ebe58, sizeof(data_021ebe58));
    memset(data_021ea308, 0, sizeof(data_021ea308));
    memset(data_021ea0a0, 0xFF, sizeof(data_021ea0a0));
    CLEAR(data_021eb4bc, sizeof(data_021eb4bc));
    memset(data_021e9e38, 0, sizeof(data_021e9e38));
    CLEAR(data_021ed7f4, sizeof(data_021ed7f4));
    memset(data_021ea570, 0, sizeof(data_021ea570));
    CLEAR(data_021eab20, sizeof(data_021eab20));
    data_021e9cb0 = -1;
    data_021e9cb4 = -1;
    data_021e9c9c = 0xFFFF;
    data_021e9c98 = 0xFFFF;
    data_021e9ca4 = 0;
    data_021e9c8c = 0;
    data_021e9ca8 = -1;
    data_021e9cac = -1;
    data_021e9c90 = 0x300;
    data_021e9c94 = 0x300;
}

/* Starts the task that runs and draws the main screen's actors, with
 * 0x300 blocks of the main screen's sprite VRAM for their graphics. */
void startMainActorTask(void) {
    struct Task *task;

    task          = createTask(tickMainActors, 0x11E);
    data_021e9cb0 = getTaskId(task);
    task->onEnd   = NULL;
    data_021e9c90 = 0x300;
    data_021e9ca8 = allocMainVram(4, 0x300);
}

/* Starts the task that runs and draws the sub screen's actors, with
 * 0x300 blocks of the sub screen's sprite VRAM for their graphics. */
void startSubActorTask(void) {
    struct Task *task;

    task          = createTask(tickSubActors, 0x11E);
    data_021e9cb4 = getTaskId(task);
    task->onEnd   = NULL;
    data_021e9c94 = 0x300;
    data_021e9cac = allocSubVram(4, 0x300);
}

/* Starts the task that runs and draws the main screen's actors, with
 * blocks blocks of the main screen's sprite VRAM for their graphics. */
void startMainActorTaskWithVram(s16 blocks) {
    struct Task *task;

    task          = createTask(tickMainActors, 0x11E);
    data_021e9cb0 = getTaskId(task);
    task->onEnd   = NULL;
    data_021e9c90 = blocks;
    data_021e9ca8 = allocMainVram(4, blocks);
}

/* Starts the task that runs and draws the sub screen's actors, with
 * blocks blocks of the sub screen's sprite VRAM for their graphics. */
void startSubActorTaskWithVram(s16 blocks) {
    struct Task *task;

    task          = createTask(tickSubActors, 0x11E);
    data_021e9cb4 = getTaskId(task);
    task->onEnd   = NULL;
    data_021e9c94 = blocks;
    data_021e9cac = allocSubVram(4, blocks);
}

/* Ends the task of the main screen's actors and frees their sprite VRAM. */
s32 endMainActorTask(void) {
    if (data_021e9cb0 == -1) {
        return data_021e9cb0;
    }
    endTaskById(data_021e9cb0);
    data_021e9cb0 = -1;
    return popMainVramToMark(4, (u16) data_021e9ca8);
}

/* Ends the task of the sub screen's actors and frees their sprite VRAM. */
s32 endSubActorTask(void) {
    if (data_021e9cb4 == -1) {
        return data_021e9cb4;
    }
    endTaskById(data_021e9cb4);
    data_021e9cb4 = -1;
    return popSubVramToMark(4, (u16) data_021e9cac);
}

/* Makes a main screen actor of a map character at a place, with its palette,
 * its animation frame and its second sprite, in the first free slot. Returns
 * its slot, or -1 when none is free. */
s32 createMainActorInFreeSlot(s32 kind, s32 x, s32 y, s32 palette) {
    /* match depends on: this declaration order gives the actor pointer r4 and
     * the saved slot r5, and repeating the u16 cast of the extra kind keeps its
     * truncation at each call. */
    s32 i;
    s32 slot;
    struct Actor *actor;
    s32 vram;

    for (i = ACTOR_COUNT - 1; i >= 0; i--) {
        if (!(MAIN_ACTORS[i].flags & ACTOR_ACTIVE)) {
            slot = i;
            break;
        }
    }
    if (i == ACTOR_COUNT) {
        return -1;
    }
    actor            = &MAIN_ACTORS[slot];
    actor->x         = x;
    actor->y         = y;
    actor->kind      = kind;
    actor->index     = slot;
    actor->animation = ACTOR_ANIM_DOWN;
    actor->frameTime = 0;
    actor->flags |= ACTOR_ACTIVE;
    vram             = loadMainActorGraphics(kind, palette);
    actor->unk86     = 0;
    actor->vramBlock = vram;
    actor->unk8A     = 0;
    actor->state     = 0;
    loadActorAnim(kind);
    loadMainActorPalette(kind, palette);
    loadMapCharacterMask(kind);
    actor->graphics   = data_021ebe58[data_02107f34[actor->kind].graphics];
    actor->animFile   = data_021eb4bc[data_02107f36[actor->kind][0]];
    actor->animFrame  = actor->animFile->frames;
    actor->unk98      = &data_021ed7f4[data_02107f38[actor->kind][0]];
    actor->unk2E      = actor->animFrame->width >> 1;
    actor->unk30      = actor->animFrame->height >> 1;
    actor->halfWidth  = actor->animFrame->width >> 1;
    actor->halfHeight = actor->animFrame->height >> 1;
    switch (actor->animFile->shape) {
        case 0:
            actor->shapeSize = 0;
            break;
        case 1:
            actor->shapeSize = 0x40000000;
            break;
        case 2:
            actor->shapeSize = 0x80000000;
            break;
        case 3:
            actor->shapeSize = 0xC0000000;
            break;
        case 4:
            actor->shapeSize = 0x4000;
            break;
        case 5:
            actor->shapeSize = 0x40004000;
            break;
        case 6:
            actor->shapeSize = 0x80004000;
            break;
        case 7:
            actor->shapeSize = 0xC0004000;
            break;
        case 8:
            actor->shapeSize = 0x8000;
            break;
        case 9:
            actor->shapeSize = 0x40008000;
            break;
        case 10:
            actor->shapeSize = 0x80008000;
            break;
        case 11:
            actor->shapeSize = 0xC0008000;
            break;
        default:
            actor->shapeSize = 0;
            break;
    }
    actor->animFrame = getActorAnimationFrame(actor->animFile, actor->animation, &actor->frameTime);
    actor->cell      = actor->animFrame->cell;
    actor->drawnCell = -1;
    actor->palette   = palette;
    if (data_021ab7b0 != NULL) {
        actor->unk80 = data_021ab7b0->unk28;
    } else {
        actor->unk80 = 3;
    }
    actor->unk82 = 0x40;
    initResources((struct Resource *) actor->updates, 3);
    actor->extra.kind = 0xFFFF;
    if (actor->animFile->unk2 != 0xFFFF) {
        actor->extra.x.part.whole = x;
        actor->extra.y.part.whole = y + actor->halfHeight;
        actor->extra.kind         = 0x26F + actor->animFile->unk2;
        actor->extra.animation    = 0;
        actor->extra.frameTime    = 0;
        vram                      = loadMainActorGraphics(actor->extra.kind, 0x2F);
        actor->extra.unk2E        = 0;
        actor->extra.vramBlock    = vram;
        loadActorAnim((u16) (0x26F + actor->animFile->unk2));
        loadMainActorPalette((u16) (0x26F + actor->animFile->unk2), 0x2F);
        loadMapCharacterMask((u16) (0x26F + actor->animFile->unk2));
        actor->extra.graphics  = data_021ebe58[data_02107f34[actor->extra.kind].graphics];
        actor->extra.animFile  = data_021eb4bc[data_02107f36[actor->extra.kind][0]];
        actor->extra.animFrame = actor->extra.animFile->frames;
        actor->extra.unk40     = &data_021ed7f4[data_02107f38[actor->extra.kind][0]];
        switch (actor->extra.animFile->shape) {
            case 0:
                actor->extra.shapeSize = 0;
                break;
            case 1:
                actor->extra.shapeSize = 0x40000000;
                break;
            case 2:
                actor->extra.shapeSize = 0x80000000;
                break;
            case 3:
                actor->extra.shapeSize = 0xC0000000;
                break;
            case 4:
                actor->extra.shapeSize = 0x4000;
                break;
            case 5:
                actor->extra.shapeSize = 0x40004000;
                break;
            case 6:
                actor->extra.shapeSize = 0x80004000;
                break;
            case 7:
                actor->extra.shapeSize = 0xC0004000;
                break;
            case 8:
                actor->extra.shapeSize = 0x8000;
                break;
            case 9:
                actor->extra.shapeSize = 0x40008000;
                break;
            case 10:
                actor->extra.shapeSize = 0x80008000;
                break;
            case 11:
                actor->extra.shapeSize = 0xC0008000;
                break;
            default:
                actor->extra.shapeSize = 0;
                break;
        }
        actor->extra.animFrame =
            getActorAnimationFrame(actor->extra.animFile, actor->extra.animation, &actor->extra.frameTime);
        actor->extra.cell      = actor->extra.animFrame->cell;
        actor->extra.drawnCell = -1;
        actor->extra.palette   = 0x2F;
        if (data_021ab7b0 != NULL) {
            actor->extra.priority = data_021ab7b0->unk28;
        } else {
            actor->extra.priority = 3;
        }
        actor->extra.unk2A = actor->unk82 + 1;
    }
    return slot;
}
