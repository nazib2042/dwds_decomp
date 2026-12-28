#define ENGINE_SPRITE_SPRITE_DRAW_SOURCE
#include "engine/sprite/sprite_draw.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/movie/movie_player.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/setup.h"
#include "nitro/fs.h"

/* A main screen sprite's two 16.16 position words, the second addressed by
 * data_021a8ca4, the symbol at its start. */
struct SpriteWord {
    union Fixed16 value;
    u8 rest[0x50];
};
extern struct SpriteWord data_021a8ca4[];

/* Adds two fixed-point offsets to a main screen sprite's position. */
struct Sprite *addMainSpriteOffset(u32 index, union Fixed16 dx, union Fixed16 dy) {
    if (index >= SPRITE_COUNT) {
        return NULL;
    }
    ((struct SpriteWord *) MAIN_SPRITES)[index].value.value += dx.value;
    data_021a8ca4[index].value.value += dy.value;
    return &MAIN_SPRITES[index];
}

/* Sets a main screen sprite's scale factors. */
struct Sprite *setMainSpriteScale(u32 index, union Fixed16 x, union Fixed16 y) {
    if (index >= SPRITE_COUNT) {
        return NULL;
    }
    MAIN_SPRITES[index].unk38 = x.value;
    MAIN_SPRITES[index].unk3C = y.value;
    return &MAIN_SPRITES[index];
}

/* Finds the frame of an animation that shows after time frames, from the
 * animation file's entry for animIndex in *frame: leaves it in *frame and
 * returns its index. Past the animation's end, *frame is left null and -1 is
 * returned. */
/* match depends on the declaration order, on indexing anim->entries directly
 * rather than through a local, and on the (s16) cast on the returned index:
 * they give the original's registers and sign extension. */
s32 findCellAnimFrame(struct CellAnimFile *anim, s32 animIndex, u16 time, struct CellAnimFrame **frame) {
    s32 i;
    s32 frameCount = anim->entries[animIndex].frameCount;
    s32 total;

    i     = 0;
    total = 0;
    for (; i < frameCount; i++) {
        total += anim->entries[animIndex].frames[i].duration;
        if (total >= time) {
            *frame = &anim->entries[animIndex].frames[i];
            return (s16) i;
        }
    }
    *frame = NULL;
    return -1;
}

/* Draws every main screen sprite in use: steps its animation, adds its cell's
 * OAM entries and their affine parameters. */
void drawMainSprites(void) {
    s32 i;
    s32 j;
    struct Sprite *sprite;
    s32 x;
    s32 y;
    struct CellData *cell;
    struct CellAnimEntry *anim;
    s32 affine;
    s32 hasAffine;
    union OamAttr attr;
    struct CellAnimFrame *frame;
    struct CellTransform transform;
    s32 width;
    s32 height;
    s16 xpos;
    s16 ypos;

    uploadMainSpriteChars();
    for (i = 0; i < SPRITE_COUNT; i++) {
        sprite    = &MAIN_SPRITES[i];
        affine    = -1;
        hasAffine = FALSE;
        if (!(sprite->flags & SPRITE_IN_USE) || (sprite->flags & SPRITE_HIDDEN)) {
            continue;
        }
        sprite->unk2C++;
        x    = sprite->x;
        y    = sprite->y;
        anim = NNS_G2dGetAnimSequenceByIdx(sprite->unk4C, sprite->anim);
        if (anim == NULL) {
            anim = NNS_G2dGetAnimSequenceByIdx(sprite->unk4C, 0);
        }
        NNS_G2dSetCellAnimationSequence(sprite->cellAnim, anim);
        if (sprite->unk4C->count <= sprite->anim) {
            sprite->anim = sprite->unk4C->count - 1;
        }
        sprite->unk2E = findCellAnimFrame(sprite->unk4C, sprite->anim, sprite->unk2C, &frame);
        if (sprite->unk2E == -1) {
            if (sprite->animLoops != -1) {
                sprite->animLoopsDone++;
                if (sprite->animLoopsDone >= sprite->animLoops) {
                    sprite->animLoopsDone = sprite->animLoops;
                    sprite->unk2C--;
                } else {
                    sprite->unk2C = 0;
                }
            } else {
                sprite->unk2C = 0;
            }
            sprite->unk2E = findCellAnimFrame(sprite->unk4C, sprite->anim, sprite->unk2C, &frame);
        }
        NNS_G2dTickCellAnimation(sprite->cellAnim, sprite->unk2E);
        cell = sprite->cellAnim->cell;
        for (j = cell->numOAMAttrs - 1; j >= 0; j--) {
            struct CellOamAttr *oam = &cell->oamAttrs[(u16) j];

            attr.halfwords[0] = oam->attr0;
            attr.halfwords[1] = oam->attr1;
            attr.halfwords[2] = oam->attr2;
            if (!hasAffine) {
                if (attr.bits.affine != 0 && frame != NULL) {
                    switch (anim->unk4 & 0xFFFF) {
                        case 1:
                            affine = allocMainOamAffine(frame->transform);
                            break;
                        case 2:
                            affine = allocMainOamRotation(frame->transform);
                            break;
                    }
                    hasAffine = TRUE;
                } else if (sprite->unk36 != 0 || sprite->unk38 != 0x10000 || sprite->unk3C != 0x10000) {
                    attr.bits.affine = 3;
                    transform.unk0   = 0;
                    transform.angle  = sprite->unk36;
                    transform.scaleX = sprite->unk38 / 16;
                    transform.scaleY = sprite->unk3C / 16;
                    transform.unkC   = 0;
                    transform.unkE   = 0;
                    affine           = allocMainOamAffine(&transform);
                    hasAffine        = TRUE;
                }
            }
            if (attr.bits.affine != 0 && frame != NULL) {
                attr.bits.affineParam = affine;
            }
            xpos = attr.bits.x - ((u32) attr.bits.x >= 0x100 ? 0x200 : 0);
            ypos = attr.bits.y - ((u32) attr.bits.y >= 0x80 ? 0x100 : 0);
            switch (attr.words[0] & 0xC000C000) {
                case 0x00000000:
                    width  = 8;
                    height = 8;
                    break;
                case 0x40000000:
                    width  = 16;
                    height = 16;
                    break;
                case 0x80000000:
                    width  = 32;
                    height = 32;
                    break;
                case 0xC0000000:
                    width  = 64;
                    height = 64;
                    break;
                case 0x00004000:
                    width  = 16;
                    height = 8;
                    break;
                case 0x40004000:
                    width  = 32;
                    height = 8;
                    break;
                case 0x80004000:
                    width  = 32;
                    height = 16;
                    break;
                case 0xC0004000:
                    width  = 64;
                    height = 32;
                    break;
                case 0x00008000:
                    width  = 8;
                    height = 16;
                    break;
                case 0x40008000:
                    width  = 8;
                    height = 32;
                    break;
                case 0x80008000:
                    width  = 16;
                    height = 32;
                    break;
                case 0xC0008000:
                    width  = 32;
                    height = 64;
                    break;
            }
            if (xpos + x >= 0x100) {
                continue;
            }
            if (xpos + x + width <= 0) {
                continue;
            }
            if (ypos + y >= 0xC0) {
                continue;
            }
            if (ypos + y + height <= 0) {
                continue;
            }
            attr.bits.x = x + attr.bits.x;
            attr.bits.y = attr.bits.y + y;
            if (sprite->unk36 != 0 || sprite->unk38 != 0x10000 || sprite->unk3C != 0x10000) {
                s16 dx = -(width / 2);
                s16 dy = -(height / 2);
                dx += (-dx * (sprite->unk38 - 0x10000) / 0x10000) / 2;
                dy += (-dy * (sprite->unk3C - 0x10000) / 0x10000) / 2;
                attr.bits.x = attr.bits.x + dx;
                attr.bits.y = attr.bits.y + dy;
            }
            attr.bits.tile = attr.bits.tile * sprite->unk31 >> 7;
            attr.bits.tile = attr.bits.tile + sprite->charSlot;
            if (!attr.bits.color256) {
                attr.bits.palette = sprite->palette + attr.bits.palette;
            } else {
                attr.bits.palette = sprite->palette;
            }
            attr.bits.priority = sprite->unk1C;
            addMainOamEntry(&attr, sprite->unk1D);
        }
    }
}

/* Draws every sub screen sprite in use: steps its animation, adds its cell's
 * OAM entries and their affine parameters. */
void drawSubSprites(void) {
    s32 i;
    s32 j;
    struct Sprite *sprite;
    s32 x;
    s32 y;
    struct CellData *cell;
    struct CellAnimEntry *anim;
    s32 affine;
    s32 hasAffine;
    union OamAttr attr;
    struct CellAnimFrame *frame;
    struct CellTransform transform;
    s32 width;
    s32 height;
    s16 xpos;
    s16 ypos;

    uploadSubSpriteChars();
    for (i = 0; i < SPRITE_COUNT; i++) {
        sprite    = &SUB_SPRITES[i];
        affine    = -1;
        hasAffine = FALSE;
        if (!(sprite->flags & SPRITE_IN_USE) || (sprite->flags & SPRITE_HIDDEN)) {
            continue;
        }
        sprite->unk2C++;
        x    = sprite->x;
        y    = sprite->y;
        anim = NNS_G2dGetAnimSequenceByIdx(sprite->unk4C, sprite->anim);
        if (anim == NULL) {
            anim = NNS_G2dGetAnimSequenceByIdx(sprite->unk4C, 0);
        }
        NNS_G2dSetCellAnimationSequence(sprite->cellAnim, anim);
        if (sprite->unk4C->count <= sprite->anim) {
            sprite->anim = sprite->unk4C->count - 1;
        }
        sprite->unk2E = findCellAnimFrame(sprite->unk4C, sprite->anim, sprite->unk2C, &frame);
        if (sprite->unk2E == -1) {
            if (sprite->animLoops != -1) {
                sprite->animLoopsDone++;
                if (sprite->animLoopsDone >= sprite->animLoops) {
                    sprite->animLoopsDone = sprite->animLoops;
                    sprite->unk2C--;
                } else {
                    sprite->unk2C = 0;
                }
            } else {
                sprite->unk2C = 0;
            }
            sprite->unk2E = findCellAnimFrame(sprite->unk4C, sprite->anim, sprite->unk2C, &frame);
        }
        NNS_G2dTickCellAnimation(sprite->cellAnim, sprite->unk2E);
        cell = sprite->cellAnim->cell;
        for (j = cell->numOAMAttrs - 1; j >= 0; j--) {
            struct CellOamAttr *oam = &cell->oamAttrs[(u16) j];

            attr.halfwords[0] = oam->attr0;
            attr.halfwords[1] = oam->attr1;
            attr.halfwords[2] = oam->attr2;
            if (!hasAffine) {
                if (attr.bits.affine != 0 && frame != NULL) {
                    switch (anim->unk4 & 0xFFFF) {
                        case 1:
                            affine = allocSubOamAffine(frame->transform);
                            break;
                        case 2:
                            affine = allocSubOamRotation(frame->transform);
                            break;
                    }
                    hasAffine = TRUE;
                } else if (sprite->unk36 != 0 || sprite->unk38 != 0x10000 || sprite->unk3C != 0x10000) {
                    transform.unk0   = 0;
                    transform.angle  = sprite->unk36;
                    transform.scaleX = sprite->unk38 / 16;
                    transform.scaleY = sprite->unk3C / 16;
                    transform.unkC   = 0;
                    transform.unkE   = 0;
                    affine           = allocSubOamAffine(&transform);
                    hasAffine        = TRUE;
                }
            }
            if (attr.bits.affine != 0 && frame != NULL) {
                attr.bits.affineParam = affine;
            }
            xpos = attr.bits.x - ((u32) attr.bits.x >= 0x100 ? 0x200 : 0);
            ypos = attr.bits.y - ((u32) attr.bits.y >= 0x80 ? 0x100 : 0);
            switch (attr.words[0] & 0xC000C000) {
                case 0x00000000:
                    width  = 8;
                    height = 8;
                    break;
                case 0x40000000:
                    width  = 16;
                    height = 16;
                    break;
                case 0x80000000:
                    width  = 32;
                    height = 32;
                    break;
                case 0xC0000000:
                    width  = 64;
                    height = 64;
                    break;
                case 0x00004000:
                    width  = 16;
                    height = 8;
                    break;
                case 0x40004000:
                    width  = 32;
                    height = 8;
                    break;
                case 0x80004000:
                    width  = 32;
                    height = 16;
                    break;
                case 0xC0004000:
                    width  = 64;
                    height = 32;
                    break;
                case 0x00008000:
                    width  = 8;
                    height = 16;
                    break;
                case 0x40008000:
                    width  = 8;
                    height = 32;
                    break;
                case 0x80008000:
                    width  = 16;
                    height = 32;
                    break;
                case 0xC0008000:
                    width  = 32;
                    height = 64;
                    break;
            }
            if (xpos + x >= 0x100) {
                continue;
            }
            if (xpos + x + width <= 0) {
                continue;
            }
            if (ypos + y >= 0xC0) {
                continue;
            }
            if (ypos + y + height <= 0) {
                continue;
            }
            attr.bits.x = x + attr.bits.x;
            attr.bits.y = attr.bits.y + y;
            if (sprite->unk36 != 0 || sprite->unk38 != 0x10000 || sprite->unk3C != 0x10000) {
                s16 dx = -(width / 2);
                s16 dy = -(height / 2);
                dx += (-dx * (sprite->unk38 - 0x10000) / 0x10000) / 2;
                dy += (-dy * (sprite->unk3C - 0x10000) / 0x10000) / 2;
                attr.bits.x = attr.bits.x + dx;
                attr.bits.y = attr.bits.y + dy;
            }
            attr.bits.tile = attr.bits.tile * sprite->unk31 >> 7;
            attr.bits.tile = attr.bits.tile + sprite->charSlot;
            if (!attr.bits.color256) {
                attr.bits.palette = sprite->palette + attr.bits.palette;
            } else {
                attr.bits.palette = sprite->palette;
            }
            attr.bits.priority = sprite->unk1C;
            addSubOamEntry(&attr, sprite->unk1D);
        }
    }
}

/* Adds palette << 4 to every nonzero byte of a 256-color character set's
 * pixels. */
void addPaletteToChars(u8 *data, u32 palette, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        if (data[i] != 0) {
            data[i] += (u8) (palette << 4);
        }
    }
}

/* Sets a main screen sprite's BG priority if it is in use. */
void setMainSpriteBgPriority(u32 index, s32 priority) {
    if (index >= SPRITE_COUNT) {
        return;
    }
    if (MAIN_SPRITES[index].flags & SPRITE_IN_USE) {
        MAIN_SPRITES[index].unk1C = priority;
    }
}

/* Sets a sub screen sprite's BG priority if it is in use. */
void setSubSpriteBgPriority(u32 index, s32 priority) {
    if (index >= SPRITE_COUNT) {
        return;
    }
    if (SUB_SPRITES[index].flags & SPRITE_IN_USE) {
        SUB_SPRITES[index].unk1C = priority;
    }
}

/* Sets the BG priority of every main screen sprite in use. */
void setMainSpritesBgPriority(u8 priority) {
    s32 i;

    for (i = 0; i < SPRITE_COUNT; i++) {
        setMainSpriteBgPriority(i, priority);
    }
}

/* Sets the BG priority of every sub screen sprite in use. */
void setSubSpritesBgPriority(u8 priority) {
    s32 i;

    for (i = 0; i < SPRITE_COUNT; i++) {
        setSubSpriteBgPriority(i, priority);
    }
}

/* Sets a main screen sprite's unk1D if it is in use. */
void setMainSpriteUnk1D(u32 index, u8 value) {
    if (index >= SPRITE_COUNT) {
        return;
    }
    if (MAIN_SPRITES[index].flags & SPRITE_IN_USE) {
        MAIN_SPRITES[index].unk1D = value;
    }
}

/* Sets a sub screen sprite's unk1D if it is in use. */
void setSubSpriteUnk1D(u32 index, u8 value) {
    if (index >= SPRITE_COUNT) {
        return;
    }
    if (SUB_SPRITES[index].flags & SPRITE_IN_USE) {
        SUB_SPRITES[index].unk1D = value;
    }
}

/* Whether a main screen sprite's animation is done: true too for no sprite and
 * for a sprite not in use. */
s32 isMainSpriteAnimDone(u32 index) {
    if (index >= SPRITE_COUNT) {
        return TRUE;
    }
    if (!(MAIN_SPRITES[index].flags & SPRITE_IN_USE)) {
        return TRUE;
    }
    if (MAIN_SPRITES[index].animLoops != -1 && MAIN_SPRITES[index].animLoopsDone >= MAIN_SPRITES[index].animLoops) {
        return TRUE;
    }
    return FALSE;
}

/* Reads a file of the movie whole into dest. FALSE if it could not all be
 * read; a file that does not open counts as read. */
s32 readMovieFile(void *dest, const char *path) {
    s32 length;

    FS_InitFile(&MOVIE_FILE);
    if (FS_OpenFile(&MOVIE_FILE, path) != 0) {
        length = FS_GetLength(&MOVIE_FILE);
        if (length != FS_ReadFileAsync(&MOVIE_FILE, dest, length)) {
            return FALSE;
        }
    }
    return TRUE;
}
