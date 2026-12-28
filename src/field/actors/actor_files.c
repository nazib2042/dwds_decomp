#include "field/actors/actor_files.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/system.h"
#include "engine/ui/captions.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_tasks.h"
#include "field/map/data.h"

/* Ends a main screen actor: removes its collision, frees its resources and
 * files, gives back its graphics' VRAM and clears its record. */
void endMainActor(u32 index) {
    struct Actor *actor;
    s16 block;

    if (index >= ACTOR_COUNT) {
        return;
    }
    actor = &MAIN_ACTORS[index];
    if (!(actor->flags & ACTOR_ACTIVE)) {
        return;
    }
    removeMainActorCollision(actor);
    freeResources((struct Resource *) actor->updates);
    freeMapCharacterFiles(actor->kind);
    block = actor->vramBlock - data_021e9ca8;
    func_020c201c(block);
    if (actor->extra.kind != 0xFFFF) {
        freeMapCharacterFiles(actor->extra.kind);
        block = actor->extra.vramBlock - data_021e9ca8;
        func_020c201c(block);
    }
    MI_CpuFill8(actor, 0, sizeof(struct Actor));
}

/* The same for a sub screen actor. */
void endSubActor(u32 index) {
    struct Actor *actor;
    s16 block;

    if (index >= ACTOR_COUNT) {
        return;
    }
    actor = &SUB_ACTORS[index];
    if (!(actor->flags & ACTOR_ACTIVE)) {
        return;
    }
    removeSubActorCollision(actor);
    freeResources((struct Resource *) actor->updates);
    freeMapCharacterFiles(actor->kind);
    block = actor->vramBlock - data_021e9cac;
    func_020c1fc8(block);
    if (actor->extra.kind != 0xFFFF) {
        freeMapCharacterFiles(actor->extra.kind);
        block = actor->extra.vramBlock - data_021e9cac;
        func_020c1fc8(block);
    }
    MI_CpuFill8(actor, 0, sizeof(struct Actor));
}

/* Loads a main screen actor's "%xc" graphics file unless it is in, reserves
 * the main screen's actor VRAM for as many blocks as it needs, and counts one
 * more user of it. Returns its VRAM block. */
s16 loadMainActorGraphics(s32 character, s32 palette) {
    char name[8];
    char path[24];
    u16 graphics;
    u32 height;
    s16 blocks;
    s16 vram;

    graphics = data_02107f34[character].graphics;
    if (data_021ebe58[graphics] == NULL) {
        data_021ea0a0[graphics] = palette;
        OS_SPrintf(name, data_02138318, graphics);
        joinPath(path, data_0213831c, name);
        loadCompressedGfxAtFront(&data_021ebe58[graphics], path);
    }
    height = ((struct MapGraphics *) data_021ebe58[graphics])->height;
    blocks = (s16) (((s16) (height * 2) / 128) + (s16) (((s16) (height * 2) % 128) != 0));
    /* match depends on subtracting the negated base: the compiler then adds
     * the call result first and extends the sum to s16 around the user count. */
    vram = func_020c2034(blocks) - (-data_021e9ca8);
    data_021ea308[graphics]++;
    return vram;
}

/* The same for the sub screen. */
s16 loadSubActorGraphics(s32 character, s32 palette) {
    char name[8];
    char path[24];
    u16 graphics;
    u32 height;
    s16 blocks;
    s16 vram;

    graphics = data_02107f34[character].graphics;
    if (data_021ebe58[graphics] == NULL) {
        data_021ea0a0[graphics] = palette;
        OS_SPrintf(name, data_02138308, graphics);
        joinPath(path, data_0213830c, name);
        loadCompressedGfxAtFront(&data_021ebe58[graphics], path);
    }
    height = ((struct MapGraphics *) data_021ebe58[graphics])->height;
    blocks = (s16) (((s16) (height * 2) / 128) + (s16) (((s16) (height * 2) % 128) != 0));
    /* match depends on subtracting the negated base, as loadMainActorGraphics. */
    vram = func_020c1fe0(blocks) - (-data_021e9cac);
    data_021ea308[graphics]++;
    return vram;
}

/* Loads the animation file (/dat/mchr/%xa) of a map character, unless it is
 * loaded, and counts a user more. */
void loadActorAnim(s32 character) {
    s8 name[8];
    s8 path[0x40];
    u16 anim;

    anim = data_02107f34[character].anim;
    if (data_021eb4bc[anim] == NULL && data_021e9e38[anim] == 0) {
        OS_SPrintf(name, data_021382f8, anim);
        joinPath(path, data_021382fc, name);
        loadCompressedGfxAtFront(&data_021eb4bc[anim], path);
    }
    data_021e9e38[anim]++;
}

/* Loads an effect's "%xp" palette file unless it is in, counts one more user
 * and copies its 16 colours to the main screen's palette `palette`. */
void loadMainActorPalette(s32 character, s32 palette) {
    char name[8];
    char path[64];
    u16 file;
    s32 size;

    file = data_02107f34[character].palette;
    if (data_021ed7f4[file].file == NULL && data_021ea570[file] == 0) {
        OS_SPrintf(name, data_021382e8, file);
        joinPath(path, data_021382ec, name);
        size                     = loadCompressedGfxAtFront(&data_021ed7f4[file].file, path);
        data_021ed7f4[file].size = size;
    }
    loadMainPalette((u16) (palette * 16 + 0xA00), 16, (s32) data_021ed7f4[file].file);
    data_021ea570[file]++;
}

/* The same for the sub screen. */
void loadSubActorPalette(s32 character, s32 palette) {
    char name[8];
    char path[64];
    u16 file;
    s32 size;

    file = data_02107f34[character].palette;
    if (data_021ed7f4[file].file == NULL && data_021ea570[file] == 0) {
        OS_SPrintf(name, data_021382d8, file);
        joinPath(path, data_021382dc, name);
        size                     = loadCompressedGfxAtFront(&data_021ed7f4[file].file, path);
        data_021ed7f4[file].size = size;
    }
    loadSubPalette((u16) (palette * 16 + 0xA00), 16, (s32) data_021ed7f4[file].file);
    data_021ea570[file]++;
}

/* Loads the /dat/mchr/%xh file of a map character, unless it has none or it
 * is loaded. */
void loadMapCharacterMask(s32 character) {
    char name[8];
    char path[24];
    u16 file;

    file = data_02107f34[character].unk6;
    if (file == 0xFFFF) {
        return;
    }
    if (data_021eab20[file] != NULL) {
        return;
    }
    OS_SPrintf(name, data_021382c8, file);
    joinPath(path, data_021382cc, name);
    loadCompressedGfxAtFront(&data_021eab20[file], path);
}

/* Frees a map character's files: gives back one user of its graphics, its
 * animation and its palette, and frees each file once no user is left. Then
 * frees its optional mask file. */
void freeMapCharacterFiles(s32 character) {
    u16 graphics;
    u16 anim;
    u16 palette;
    u16 file;

    graphics = data_02107f34[character].graphics;
    anim     = data_02107f34[character].anim;
    palette  = data_02107f34[character].palette;
    file     = data_02107f34[character].unk6;
    data_021ea308[graphics]--;
    if (data_021ea308[graphics] <= 0) {
        data_021ea308[graphics] = 0;
        if (data_021ebe58[graphics] != NULL) {
            heapFree(data_021ebe58[graphics]);
            data_021ebe58[graphics] = NULL;
            data_021ea0a0[graphics] = 0xFF;
        }
    }
    data_021e9e38[anim]--;
    if (data_021e9e38[anim] <= 0) {
        data_021e9e38[anim] = 0;
        if (data_021eb4bc[anim] != NULL) {
            heapFree(data_021eb4bc[anim]);
            data_021eb4bc[anim] = NULL;
        }
    }
    data_021ea570[palette]--;
    if (data_021ea570[palette] <= 0) {
        data_021ea570[palette] = 0;
        if (data_021ed7f4[palette].file != NULL) {
            heapFree(data_021ed7f4[palette].file);
            data_021ed7f4[palette].file = NULL;
            data_021ed7f4[palette].size = 0;
        }
    }
    if (file != 0xFFFF) {
        if (data_021eab20[file] != NULL) {
            heapFree(data_021eab20[file]);
            data_021eab20[file] = NULL;
        }
    }
}

/* Returns the main screen's actor at index, or NULL when it isn't active. */
void *getMainActor(u32 index) {
    if (index >= ACTOR_COUNT) {
        return NULL;
    }
    if (MAIN_ACTORS[index].flags & ACTOR_ACTIVE) {
        return &MAIN_ACTORS[index];
    }
    return NULL;
}

/* Returns the sub screen's actor at index, or NULL when it isn't active. */
void *getSubActor(u32 index) {
    if (index >= ACTOR_COUNT) {
        return NULL;
    }
    if (SUB_ACTORS[index].flags & ACTOR_ACTIVE) {
        return &SUB_ACTORS[index];
    }
    return NULL;
}

/* Returns the first active actor of the main screen with all the given flags,
 * or NULL. */
struct Actor *findMainActor(s32 flags) {
    s32 i;
    struct Actor *actor;
    s32 actorFlags;

    actor = MAIN_ACTORS;
    for (i = 0; i < ACTOR_COUNT; i++) {
        actorFlags = actor->flags;
        if ((actorFlags & ACTOR_ACTIVE) && flags == (flags & actorFlags)) {
            return &MAIN_ACTORS[i];
        }
        actor++;
    }
    return NULL;
}

/* Returns the first active actor of the sub screen with all the given flags,
 * or NULL. */
struct Actor *findSubActor(s32 flags) {
    s32 i;
    struct Actor *actor;
    s32 actorFlags;

    actor = SUB_ACTORS;
    for (i = 0; i < ACTOR_COUNT; i++) {
        actorFlags = actor->flags;
        if ((actorFlags & ACTOR_ACTIVE) && flags == (flags & actorFlags)) {
            return &SUB_ACTORS[i];
        }
        actor++;
    }
    return NULL;
}
