#include "field/actors/actor_create.h"
#include "engine/data.h"
#include "engine/ui/captions.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "field/actors/actor_update.h"
#include "field/actors/actor_walk.h"
#include "field/map/data.h"
#include "field/map/map_task_end.h"

/* Makes a main screen actor of a map character at a place, with its palette,
 * its animation frame and its second sprite. */
void createMainActor(s32 kind, s32 x, s32 y, s32 palette, u32 index) {
    struct Actor *actor;
    struct MapAnimFile *animFile;
    s32 vram;

    if (index >= ACTOR_COUNT) {
        return;
    }
    endMainActor(index);
    actor            = &MAIN_ACTORS[index];
    actor->x         = x;
    actor->y         = y;
    actor->kind      = kind;
    actor->index     = index;
    actor->animation = ACTOR_ANIM_DOWN;
    actor->frameTime = 0;
    actor->flags |= ACTOR_ACTIVE;
    actor->unk8A     = 0;
    vram             = loadMainActorGraphics(kind, palette);
    actor->unk86     = 0;
    actor->vramBlock = vram;
    actor->graphics  = data_021ebe58[data_02107f34[actor->kind].graphics];
    loadActorAnim(kind);
    actor->animFile   = data_021eb4bc[data_02107f36[actor->kind][0]];
    actor->animFrame  = actor->animFile->frames;
    actor->unk2E      = actor->animFrame->width >> 1;
    actor->unk30      = actor->animFrame->height >> 1;
    actor->halfWidth  = actor->animFrame->width >> 1;
    actor->halfHeight = actor->animFrame->height >> 1;
    loadMainActorPalette(kind, palette);
    actor->unk98 = &data_021ed7f4[data_02107f38[actor->kind][0]];
    loadMapCharacterMask(kind);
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
    actor->state = 0;
    initResources((struct Resource *) actor->updates, 3);
    actor->extra.kind = 0xFFFF;
    if (actor->animFile->unk2 == 0xFFFF) {
        return;
    }
    actor->extra.x.part.whole = x;
    actor->extra.y.part.whole = y + actor->halfHeight;
    actor->extra.kind         = 0x26F + actor->animFile->unk2;
    actor->extra.animation    = 0;
    actor->extra.frameTime    = 0;
    vram                      = loadMainActorGraphics(actor->extra.kind, 0x2F);
    actor->extra.unk2E        = 0;
    actor->extra.vramBlock    = vram;
    loadActorAnim(actor->extra.kind);
    loadMainActorPalette(actor->extra.kind, 0x2F);
    loadMapCharacterMask(actor->extra.kind);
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
    actor->extra.animFrame = getActorAnimationFrame(actor->extra.animFile, actor->extra.animation, &actor->extra.frameTime);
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

/* Makes a sub screen actor of a map character at a place, with its palette,
 * its animation frame and its second sprite. */
void createSubActor(s32 kind, s32 x, s32 y, s32 palette, u32 index) {
    struct Actor *actor;
    struct MapAnimFile *animFile;
    s32 vram;

    if (index >= ACTOR_COUNT) {
        return;
    }
    endSubActor(index);
    actor            = &SUB_ACTORS[index];
    actor->x         = x;
    actor->y         = y;
    actor->kind      = kind;
    actor->index     = index;
    actor->animation = ACTOR_ANIM_DOWN;
    actor->frameTime = 0;
    actor->flags |= ACTOR_ACTIVE;
    actor->unk8A     = 0;
    vram             = loadSubActorGraphics(kind, palette);
    actor->unk86     = 0;
    actor->vramBlock = vram;
    actor->graphics  = data_021ebe58[data_02107f34[actor->kind].graphics];
    loadActorAnim(kind);
    actor->animFile   = data_021eb4bc[data_02107f36[actor->kind][0]];
    actor->animFrame  = actor->animFile->frames;
    actor->unk2E      = actor->animFrame->width >> 1;
    actor->unk30      = actor->animFrame->height >> 1;
    actor->halfWidth  = actor->animFrame->width >> 1;
    actor->halfHeight = actor->animFrame->height >> 1;
    loadSubActorPalette(kind, palette);
    actor->unk98 = &data_021ed7f4[data_02107f38[actor->kind][0]];
    loadMapCharacterMask(kind);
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
    if (data_021ab7a8 != NULL) {
        actor->unk80 = data_021ab7a8->unk28;
    } else {
        actor->unk80 = 3;
    }
    actor->unk82 = 0x40;
    actor->state = 0;
    initResources((struct Resource *) actor->updates, 3);
    actor->extra.kind = 0xFFFF;
    if (actor->animFile->unk2 == 0xFFFF) {
        return;
    }
    actor->extra.x.part.whole = x;
    actor->extra.y.part.whole = y + actor->halfHeight;
    actor->extra.kind         = 0x26F + actor->animFile->unk2;
    actor->extra.animation    = 0;
    actor->extra.frameTime    = 0;
    vram                      = loadSubActorGraphics(actor->extra.kind, 0x2F);
    actor->extra.unk2E        = 0;
    actor->extra.vramBlock    = vram;
    loadActorAnim(actor->extra.kind);
    loadSubActorPalette(actor->extra.kind, 0x2F);
    loadMapCharacterMask(actor->extra.kind);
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
    actor->extra.animFrame = getActorAnimationFrame(actor->extra.animFile, actor->extra.animation, &actor->extra.frameTime);
    actor->extra.cell      = actor->extra.animFrame->cell;
    actor->extra.drawnCell = -1;
    actor->extra.palette   = 0x2F;
    if (data_021ab7a8 != NULL) {
        actor->extra.priority = data_021ab7a8->unk28;
    } else {
        actor->extra.priority = 3;
    }
    actor->extra.unk2A = actor->unk82 + 1;
}

/* Sets the flags of the main screen's actor at index to the given ones, and
 * starts what its new mode needs: leading, following or startMainActorAnimate. */
void setMainActorFlags(u32 index, s32 flags) {
    struct Actor *actor;
    u32 mode;

    if (index >= ACTOR_COUNT) {
        return;
    }
    actor = &MAIN_ACTORS[index];
    if (!(actor->flags & ACTOR_ACTIVE)) {
        return;
    }
    mode = flags & ACTOR_MODE;
    if (mode != 0) {
        actor->flags &= ~ACTOR_MODE;
    }
    actor->flags = flags | ACTOR_ACTIVE;
    switch (mode) {
        case ACTOR_MODE_LEADER:
            startActorLeading(actor);
            break;
        case ACTOR_MODE_FOLLOWER1:
        case ACTOR_MODE_FOLLOWER2:
        case ACTOR_MODE_FOLLOWER3:
            actor->flags |= ACTOR_PASS_THROUGH;
            startActorFollowing(actor);
            break;
        case 0x50:
            startMainActorAnimate(actor->index);
            break;
    }
}

/* Sets the flags of the sub screen's actor at index to the given ones, and
 * starts what its new mode needs: leading, following or startSubActorAnimate. */
void setSubActorFlags(u32 index, s32 flags) {
    struct Actor *actor;
    u32 mode;

    if (index >= ACTOR_COUNT) {
        return;
    }
    actor = &SUB_ACTORS[index];
    if (!(actor->flags & ACTOR_ACTIVE)) {
        return;
    }
    mode = flags & ACTOR_MODE;
    if (mode != 0) {
        actor->flags &= ~ACTOR_MODE;
    }
    actor->flags = flags | ACTOR_ACTIVE;
    switch (mode) {
        case ACTOR_MODE_LEADER:
            startActorLeading(actor);
            break;
        case ACTOR_MODE_FOLLOWER1:
        case ACTOR_MODE_FOLLOWER2:
        case ACTOR_MODE_FOLLOWER3:
            actor->flags |= ACTOR_PASS_THROUGH;
            startActorFollowing(actor);
            break;
        case 0x50:
            startSubActorAnimate(actor->index);
            break;
    }
}

/* Adds flags to the main screen's actor at index, and starts what a new mode
 * needs: leading, following or startMainActorAnimate. */
void addMainActorFlags(u32 index, s32 flags) {
    struct Actor *actor;
    u32 mode;

    if (index >= ACTOR_COUNT) {
        return;
    }
    actor = &MAIN_ACTORS[index];
    if (!(actor->flags & ACTOR_ACTIVE)) {
        return;
    }
    mode = flags & ACTOR_MODE;
    if (mode != 0) {
        actor->flags &= ~ACTOR_MODE;
    }
    actor->flags |= flags;
    switch (mode) {
        case ACTOR_MODE_LEADER:
            startActorLeading(actor);
            break;
        case ACTOR_MODE_FOLLOWER1:
        case ACTOR_MODE_FOLLOWER2:
        case ACTOR_MODE_FOLLOWER3:
            actor->flags |= ACTOR_PASS_THROUGH;
            startActorFollowing(actor);
            break;
        case 0x50:
            startMainActorAnimate(actor->index);
            break;
    }
}

/* Adds flags to the sub screen's actor at index, and starts what a new mode
 * needs: leading, following or startSubActorAnimate. */
void addSubActorFlags(u32 index, s32 flags) {
    struct Actor *actor;
    u32 mode;

    if (index >= ACTOR_COUNT) {
        return;
    }
    actor = &SUB_ACTORS[index];
    if (!(actor->flags & ACTOR_ACTIVE)) {
        return;
    }
    mode = flags & ACTOR_MODE;
    if (mode != 0) {
        actor->flags &= ~ACTOR_MODE;
    }
    actor->flags |= flags;
    switch (mode) {
        case ACTOR_MODE_LEADER:
            startActorLeading(actor);
            break;
        case ACTOR_MODE_FOLLOWER1:
        case ACTOR_MODE_FOLLOWER2:
        case ACTOR_MODE_FOLLOWER3:
            actor->flags |= ACTOR_PASS_THROUGH;
            startActorFollowing(actor);
            break;
        case 0x50:
            startSubActorAnimate(actor->index);
            break;
    }
}

/* Clears flags of the main screen's actor at index. */
void clearMainActorFlags(u32 index, s32 flags) {
    struct Actor *actor;

    if (index >= ACTOR_COUNT) {
        return;
    }
    actor = &MAIN_ACTORS[index];
    if (actor->flags & ACTOR_ACTIVE) {
        actor->flags &= ~flags;
    }
}

/* Clears flags of the sub screen's actor at index. */
void clearSubActorFlags(u32 index, s32 flags) {
    struct Actor *actor;

    if (index >= ACTOR_COUNT) {
        return;
    }
    actor = &SUB_ACTORS[index];
    if (actor->flags & ACTOR_ACTIVE) {
        actor->flags &= ~flags;
    }
}

/* Deletes every actor of the main screen. */
void deleteMainActors(void) {
    s32 i;

    i = 0;
    do {
        endMainActor(i);
        i++;
    } while (i < ACTOR_COUNT);
}

/* Deletes every actor of the sub screen. */
void deleteSubActors(void) {
    s32 i;

    i = 0;
    do {
        endSubActor(i);
        i++;
    } while (i < ACTOR_COUNT);
}
