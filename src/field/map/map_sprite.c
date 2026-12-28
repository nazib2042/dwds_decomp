#include "field/map/map_sprite.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "field/actors/actor_files.h"
#include "field/map/data.h"
#include "field/map/map_character.h"
#include "field/map/map_sprite_draw.h"
#include "field/map/map_task_end.h"

/* Makes a main screen map sprite of map character `character` at x, y with
 * palette, animation 8, its files and shape, in the first free slot. Returns
 * its slot, or -1 when none is free. */
s32 createMainMapSprite(s32 character, s32 x, s32 y, s32 palette) {
    /* match depends on: this declaration order gives the saved slot r6 and
     * the sprite pointer r5, and keeps the shifted palette in r4. */
    s32 i;
    s32 slot;
    struct MapSprite *sprite;
    s32 vram;
    s32 pal;

    for (i = MAP_SPRITE_COUNT - 1; i >= 0; i--) {
        if (!(MAIN_MAP_SPRITES[i].flags & MAP_SPRITE_IN_USE)) {
            slot = i;
            break;
        }
    }
    if (i == MAP_SPRITE_COUNT) {
        return -1;
    }
    pal               = palette + 0x30;
    sprite            = &MAIN_MAP_SPRITES[i];
    sprite->x         = x;
    sprite->y         = y;
    sprite->index     = i;
    sprite->character = character;
    sprite->animation = 8;
    sprite->frameTime = 0;
    sprite->starts    = 0;
    sprite->flags |= MAP_SPRITE_IN_USE;
    vram              = loadMainMapCharacterGraphics(character, pal);
    sprite->unk40     = (vram & 0xFFFF0000) >> 16;
    sprite->vramBlock = vram;
    sprite->unk44     = 0;
    loadMapCharacterAnim(character);
    sprite->graphics   = data_021ebe58[data_02107f34[sprite->character].graphics];
    sprite->animFile   = data_021eb4bc[data_02107f34[sprite->character].anim];
    sprite->animFrame  = sprite->animFile->frames;
    sprite->halfWidth  = sprite->animFrame->width >> 1;
    sprite->halfHeight = sprite->animFrame->height >> 1;
    switch (sprite->animFile->shape) {
        case 0:
            sprite->shapeSize    = 0;
            sprite->charsPerCell = 1;
            break;
        case 1:
            sprite->shapeSize    = 0x40000000;
            sprite->charsPerCell = 2;
            break;
        case 2:
            sprite->shapeSize    = 0x80000000;
            sprite->charsPerCell = 8;
            break;
        case 3:
            sprite->shapeSize    = 0xC0000000;
            sprite->charsPerCell = 0x20;
            break;
        case 4:
            sprite->shapeSize    = 0x4000;
            sprite->charsPerCell = 1;
            break;
        case 5:
            sprite->shapeSize    = 0x40004000;
            sprite->charsPerCell = 2;
            break;
        case 6:
            sprite->shapeSize    = 0x80004000;
            sprite->charsPerCell = 4;
            break;
        case 7:
            sprite->shapeSize    = 0xC0004000;
            sprite->charsPerCell = 0x10;
            break;
        case 8:
            sprite->shapeSize    = 0x8000;
            sprite->charsPerCell = 1;
            break;
        case 9:
            sprite->shapeSize    = 0x40008000;
            sprite->charsPerCell = 2;
            break;
        case 10:
            sprite->shapeSize    = 0x80008000;
            sprite->charsPerCell = 4;
            break;
        case 11:
            sprite->shapeSize    = 0xC0008000;
            sprite->charsPerCell = 0x10;
            break;
        default:
            sprite->shapeSize    = 0;
            sprite->charsPerCell = 1;
            break;
    }
    sprite->cell      = findMapAnimFrame(&sprite->animFrame, sprite->animation, &sprite->frameTime);
    sprite->drawnCell = -1;
    sprite->unk42     = pal;
    if (data_021ab7b0 != NULL) {
        sprite->priority = data_021ab7b0->unk28;
    } else {
        sprite->priority = 3;
    }
    sprite->unk3A = 0x40;
    return slot;
}

/* The same for the sub screen. */
s32 createSubMapSprite(s32 character, s32 x, s32 y, s32 palette) {
    /* match depends on: this declaration order gives the saved slot r6 and
     * the sprite pointer r5, and keeps the shifted palette in r4. */
    s32 i;
    s32 slot;
    struct MapSprite *sprite;
    s32 vram;
    s32 pal;

    for (i = MAP_SPRITE_COUNT - 1; i >= 0; i--) {
        if (!(SUB_MAP_SPRITES[i].flags & MAP_SPRITE_IN_USE)) {
            slot = i;
            break;
        }
    }
    if (i == MAP_SPRITE_COUNT) {
        return -1;
    }
    pal               = palette + 0x30;
    sprite            = &SUB_MAP_SPRITES[i];
    sprite->x         = x;
    sprite->y         = y;
    sprite->index     = i;
    sprite->character = character;
    sprite->animation = 8;
    sprite->frameTime = 0;
    sprite->starts    = 0;
    sprite->flags |= MAP_SPRITE_IN_USE;
    sprite->unk44     = 0;
    vram              = loadSubMapCharacterGraphics(character, pal);
    sprite->unk40     = (vram & 0xFFFF0000) >> 16;
    sprite->vramBlock = vram;
    sprite->graphics  = data_021ebe58[data_02107f34[sprite->character].graphics];
    loadMapCharacterAnim(character);
    sprite->animFile   = data_021eb4bc[data_02107f34[sprite->character].anim];
    sprite->animFrame  = sprite->animFile->frames;
    sprite->halfWidth  = sprite->animFrame->width >> 1;
    sprite->halfHeight = sprite->animFrame->height >> 1;
    switch (sprite->animFile->shape) {
        case 0:
            sprite->shapeSize    = 0;
            sprite->charsPerCell = 1;
            break;
        case 1:
            sprite->shapeSize    = 0x40000000;
            sprite->charsPerCell = 2;
            break;
        case 2:
            sprite->shapeSize    = 0x80000000;
            sprite->charsPerCell = 8;
            break;
        case 3:
            sprite->shapeSize    = 0xC0000000;
            sprite->charsPerCell = 0x20;
            break;
        case 4:
            sprite->shapeSize    = 0x4000;
            sprite->charsPerCell = 1;
            break;
        case 5:
            sprite->shapeSize    = 0x40004000;
            sprite->charsPerCell = 2;
            break;
        case 6:
            sprite->shapeSize    = 0x80004000;
            sprite->charsPerCell = 4;
            break;
        case 7:
            sprite->shapeSize    = 0xC0004000;
            sprite->charsPerCell = 0x10;
            break;
        case 8:
            sprite->shapeSize    = 0x8000;
            sprite->charsPerCell = 1;
            break;
        case 9:
            sprite->shapeSize    = 0x40008000;
            sprite->charsPerCell = 2;
            break;
        case 10:
            sprite->shapeSize    = 0x80008000;
            sprite->charsPerCell = 4;
            break;
        case 11:
            sprite->shapeSize    = 0xC0008000;
            sprite->charsPerCell = 0x10;
            break;
        default:
            sprite->shapeSize    = 0;
            sprite->charsPerCell = 1;
            break;
    }
    sprite->cell      = findMapAnimFrame(&sprite->animFrame, sprite->animation, &sprite->frameTime);
    sprite->drawnCell = -1;
    sprite->unk42     = pal;
    if (data_021ab7a8 != NULL) {
        sprite->priority = data_021ab7a8->unk28;
    } else {
        sprite->priority = 3;
    }
    sprite->unk3A = 0x40;
    return slot;
}

/* Ends all the main screen's map sprites. */
void endAllMainMapSprites(void) {
    s32 i;

    for (i = 0; i < MAP_SPRITE_COUNT; i++) {
        endMainMapSprite(i);
    }
}

/* Ends all the sub screen's map sprites. */
void endAllSubMapSprites(void) {
    s32 i;

    for (i = 0; i < MAP_SPRITE_COUNT; i++) {
        endSubMapSprite(i);
    }
}

/* Ends a main screen map sprite: its character's files lose a user, and the
 * graphics' VRAM is freed once no sprite uses them. */
void endMainMapSprite(u32 index) {
    struct MapSprite *sprite;
    u16 graphics;

    if (index >= MAP_SPRITE_COUNT) {
        return;
    }
    sprite = &MAIN_MAP_SPRITES[index];
    if (!(sprite->flags & MAP_SPRITE_IN_USE)) {
        return;
    }
    releaseMapCharacterFiles(sprite->character);
    graphics = data_02107f34[sprite->character].graphics;
    if (data_021ea308[graphics] == 0 && MAIN_MAP_CHARACTER_VRAM[graphics] != 0xFFFF) {
        freeMainMapSpriteVram(MAIN_MAP_CHARACTER_VRAM[graphics]);
        MAIN_MAP_CHARACTER_VRAM[data_02107f34[sprite->character].graphics] = 0xFFFF;
    }
    memset(sprite, 0, sizeof(struct MapSprite));
}

/* Ends a main screen map sprite at the end of its task's frame. */
void requestEndMainMapSprite(u32 index) {
    struct MapSprite *sprite;

    if (index >= MAP_SPRITE_COUNT) {
        return;
    }
    sprite = &MAIN_MAP_SPRITES[index];
    if (sprite->flags & MAP_SPRITE_IN_USE) {
        MAIN_MAP_SPRITES_ENDING[index] = 1;
    }
}

/* The same for the sub screen. */
void endSubMapSprite(u32 index) {
    struct MapSprite *sprite;
    u16 graphics;

    if (index >= MAP_SPRITE_COUNT) {
        return;
    }
    sprite = &SUB_MAP_SPRITES[index];
    if (!(sprite->flags & MAP_SPRITE_IN_USE)) {
        return;
    }
    releaseMapCharacterFiles(sprite->character);
    graphics = data_02107f34[sprite->character].graphics;
    if (data_021ea308[graphics] == 0 && SUB_MAP_CHARACTER_VRAM[graphics] != 0xFFFF) {
        freeSubMapSpriteVram(SUB_MAP_CHARACTER_VRAM[graphics]);
        SUB_MAP_CHARACTER_VRAM[data_02107f34[sprite->character].graphics] = 0xFFFF;
    }
    memset(sprite, 0, sizeof(struct MapSprite));
}

/* Ends a sub screen map sprite at the end of its task's frame. */
void requestEndSubMapSprite(u32 index) {
    struct MapSprite *sprite;

    if (index >= MAP_SPRITE_COUNT) {
        return;
    }
    sprite = &SUB_MAP_SPRITES[index];
    if (sprite->flags & MAP_SPRITE_IN_USE) {
        SUB_MAP_SPRITES_ENDING[index] = 1;
    }
}

/* Loads a main screen map character's "%xc" graphics file unless it is in,
 * reserves the main screen's sprite VRAM for it once, expands its pixels, and
 * queues their transfer to that VRAM. Counts one more user and returns its
 * VRAM block. */
s16 loadMainMapCharacterGraphics(s32 character, u16 palette) {
    char name[6];
    char path[26];
    struct VramCopy copy = {0};
    u16 graphics;
    u32 height;
    s16 blocks;

    graphics = data_02107f34[character].graphics;
    if (data_021ebe58[graphics] == NULL) {
        data_021ea0a0[graphics] = palette;
        OS_SPrintf(name, data_ov000_022067b0, graphics);
        joinPath(path, data_ov000_022067b4, name);
        loadCompressedGfxAtEnd(&data_021ebe58[graphics], path);
    }
    if (MAIN_MAP_CHARACTER_VRAM[graphics] == 0xFFFF) {
        height                            = ((struct MapGraphics *) data_021ebe58[graphics])->height;
        blocks                            = (s16) (((s16) (height * 2) / 128) + (s16) (((s16) (height * 2) % 128) != 0));
        MAIN_MAP_CHARACTER_VRAM[graphics] = allocMainMapSpriteVram(blocks);
        copy.src                          = ((struct MapGraphics *) data_021ebe58[graphics])->pixels;
        copy.dest = (void *) (0x06400000 + ((MAIN_MAP_SPRITE_VRAM_BASE + MAIN_MAP_CHARACTER_VRAM[graphics]) << 7));
        copy.size =
            ((struct MapGraphics *) data_021ebe58[graphics])->height * ((struct MapGraphics *) data_021ebe58[graphics])->width;
        queueVramTransfer(&copy);
    }
    data_021ea308[graphics]++;
    return MAIN_MAP_CHARACTER_VRAM[graphics];
}

/* Loads a sub screen map character's "%xc" graphics file unless it is in,
 * reserves the sub screen's sprite VRAM for it once, expands its pixels with
 * palette `palette`, and queues their transfer to that VRAM. Counts one more
 * user and returns its VRAM block. */
s16 loadSubMapCharacterGraphics(s32 character, u16 palette) {
    char name[6];
    char path[26];
    struct VramCopy copy = {0};
    u16 graphics;
    u32 pixels;
    s16 blocks;
    u8 *expanded;

    graphics = data_02107f34[character].graphics;
    if (data_021ebe58[graphics] == NULL) {
        data_021ea0a0[graphics] = palette;
        OS_SPrintf(name, data_ov000_022067a0, graphics);
        joinPath(path, data_ov000_022067a4, name);
        loadCompressedGfxAtFront(&data_021ebe58[graphics], path);
    }
    if (SUB_MAP_CHARACTER_VRAM[graphics] == 0xFFFF) {
        /* match depends on: initializing a local destination pointer before the
         * calls keeps the 0x06600000 base in r6 and uses it as the add's
         * shifted-register operand once the palette is expanded. */
        u8 *dest = (u8 *) 0x06600000;

        pixels =
            ((struct MapGraphics *) data_021ebe58[graphics])->height * ((struct MapGraphics *) data_021ebe58[graphics])->width;
        blocks                           = (s16) (((s16) (pixels * 2) / 128) + (s16) (((s16) (pixels * 2) % 128) != 0));
        SUB_MAP_CHARACTER_VRAM[graphics] = allocSubMapSpriteVram(blocks);
        expanded = (u8 *) allocVramTransferData(((struct MapGraphics *) data_021ebe58[graphics])->height *
                                                ((struct MapGraphics *) data_021ebe58[graphics])->width * 2);
        expandPixels(((struct MapGraphics *) data_021ebe58[graphics])->pixels, expanded, (u8) (palette << 4),
                     ((struct MapGraphics *) data_021ebe58[graphics])->height *
                         ((struct MapGraphics *) data_021ebe58[graphics])->width);
        copy.src = expanded;
        dest += SUB_MAP_CHARACTER_VRAM[graphics] << 7;
        copy.dest = dest;
        copy.size = ((struct MapGraphics *) data_021ebe58[graphics])->height *
                    ((struct MapGraphics *) data_021ebe58[graphics])->width * 2;
        queueVramTransfer(&copy);
    }
    data_021ea308[graphics]++;
    return SUB_MAP_CHARACTER_VRAM[graphics];
}

/* Loads a map character's animation file, unless it is loaded, and counts a
 * user more. */
void loadMapCharacterAnim(s32 character) {
    char name[6];
    char path[26];
    u16 anim;

    anim = data_02107f36[character][0];
    if (data_021eb4bc[anim] == NULL && data_021e9e38[anim] == 0) {
        OS_SPrintf(name, data_ov000_02206790, anim);
        joinPath(path, data_ov000_02206794, name);
        loadCompressedGfxAtFront(&data_021eb4bc[anim], path);
    }
    data_021e9e38[anim]++;
}

/* Loads a map character's "%xp" palette file unless it is in, counts one more
 * user and copies its 16 colours to the sub screen's palette `palette`. */
void loadMapCharacterPalette(s32 character, u16 palette) {
    char name[6];
    char path[26];
    u16 file;
    s32 size;

    file = data_02107f34[character].palette;
    if (data_021ed7f4[file].file == NULL && data_021ea570[file] == 0) {
        OS_SPrintf(name, data_ov000_02206780, file);
        joinPath(path, data_ov000_02206784, name);
        size                     = loadCompressedGfxAtFront(&data_021ed7f4[file].file, path);
        data_021ed7f4[file].size = size;
    }
    loadSubPalette((u16) (palette * 16 + 0xA00), 16, (s32) data_021ed7f4[file].file);
    data_021ea570[file]++;
}

/* Frees a map character's files: gives back one user of its graphics, its
 * animation and its palette, and frees each file once no user is left. Then
 * frees its optional mask file. */
void releaseMapCharacterFiles(s32 character) {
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

/* Returns a main screen map sprite, NULL past the last. */
struct MapSprite *getMainMapSprite(u32 index) {
    if (index >= MAP_SPRITE_COUNT) {
        return NULL;
    }
    return &MAIN_MAP_SPRITES[index];
}

/* Returns a sub screen map sprite, NULL past the last. */
struct MapSprite *getSubMapSprite(u32 index) {
    if (index >= MAP_SPRITE_COUNT) {
        return NULL;
    }
    return &SUB_MAP_SPRITES[index];
}

/* Map character path format strings. The order of the definitions is chosen
 * for mwccarm's section ordering. */
s16 SUB_MAP_SPRITE_VRAM_USED;
s16 SUB_MAP_SPRITE_VRAM_SIZE;
s16 MAIN_MAP_SPRITE_VRAM_SIZE;
s16 SUB_MAP_SPRITE_VRAM_BASE;
s16 MAIN_MAP_SPRITE_VRAM_BASE;
s16 MAIN_MAP_SPRITE_VRAM_USED;
s32 MAIN_MAP_SPRITE_TASK_ID;
s32 SUB_MAP_SPRITE_TASK_ID;
u8 SUB_MAP_SPRITES_ENDING[MAP_SPRITE_COUNT];
u8 MAIN_MAP_SPRITES_ENDING[MAP_SPRITE_COUNT];
struct MapSprite *MAIN_MAP_SPRITE_ORDER[MAP_SPRITE_COUNT];
struct MapSprite *SUB_MAP_SPRITE_ORDER[MAP_SPRITE_COUNT];
u16 MAIN_MAP_CHARACTER_VRAM[615];
u16 SUB_MAP_CHARACTER_VRAM[615];
struct MapSprite SUB_MAP_SPRITES[MAP_SPRITE_COUNT];
struct MapSprite MAIN_MAP_SPRITES[MAP_SPRITE_COUNT];
char data_ov000_02206794[] = "/dat/mchr/";
char data_ov000_02206790[] = "%xa";
