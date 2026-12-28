#include "field/map/map_clear.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "field/actors/actor_files.h"
#include "field/map/data.h"
#include "field/map/map_collision.h"
#include "nitro/g2.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"

/* A screen map's collision layer, one of data_ov000_0220d910's (the sub
 * screen's) or data_ov000_0220d930's (the main screen's): its width and height
 * in pixels and a bit for each of its pixels. */
struct MapCollisionLayer {
    /* 0x00 */ u32 width;
    /* 0x04 */ u32 height;
    /* 0x08 */ u8 bits[];
};

/* A map character's optional mask file, /dat/mchr/%xh, of data_021eab20: its
 * width and height in pixels and a bit for each of its pixels. */
struct MapCharacterMask {
    /* 0x00 */ u32 width;
    /* 0x04 */ u32 height;
    /* 0x08 */ u8 bits[];
};

/* Sets the bits of the sub screen's collision layer under the mask of the
 * actor's character at its animation frame, or of its half-size rectangle
 * around where it stands when its character has no mask. */
void setSubActorCollision(s32 index) {
    /* match depends on the declaration order and the separate top2: they give
     * the original's registers for the bounds. */
    struct Actor *actor = getSubActor(index);
    s32 x;
    s32 j;
    u32 bit;
    u16 file;
    s32 top;
    s32 left;
    s32 i;
    s32 right;
    s32 bottom;
    u16 width;
    s32 top2;
    s32 y;
    struct MapCollisionLayer *layer = ((struct MapCollisionLayer **) data_ov000_0220d910)[actor->unk29];
    u8 *maskBits;

    if (layer == NULL) {
        return;
    }
    file = data_02107f34[actor->kind].graphics;
    if (file != 0xFFFF) {
        if (((struct MapCharacterMask **) data_021eab20)[file] != NULL) {
            maskBits = ((struct MapCharacterMask **) data_021eab20)[file]->bits;
            left     = actor->x - actor->animFrame->x;
            top      = actor->y - actor->animFrame->y;
            right    = left + ((struct MapCharacterMask **) data_021eab20)[file]->width;
            bottom   = top + ((struct MapCharacterMask **) data_021eab20)[file]->height;
            width    = layer->width;
            if (left < 0) {
                left = 0;
            }
            if (top < 0) {
                top = 0;
            }
            if (right >= width) {
                right = width - 1;
            }
            if (bottom >= layer->height) {
                bottom = layer->height - 1;
            }
            i = 0;
            for (y = top; y < bottom; y++) {
                j = 0;
                for (x = left; x < right; x++, j++) {
                    layer->bits[(y * width + x) >> 3] |=
                        ((maskBits[(i * ((struct MapCharacterMask **) data_021eab20)[file]->width + j) >> 3] >> (j & 7))
                         << (x & 7));
                }
                i++;
            }
            return;
        }
    }
    actor->halfWidth  = ((struct MapAnimFile *) data_021eb4bc[data_02107f34[actor->kind].anim])->frames[0].width >> 1;
    actor->halfHeight = ((struct MapAnimFile *) data_021eb4bc[data_02107f34[actor->kind].anim])->frames[0].height >> 1;
    x                 = actor->x;
    y                 = actor->y - actor->halfHeight;
    left              = x - actor->halfWidth;
    top2              = y - actor->halfHeight;
    right             = x + actor->halfWidth;
    bottom            = y + actor->halfHeight;
    width             = layer->width;
    if (left < 0) {
        left = 0;
    }
    if (top2 < 0) {
        top2 = 0;
    }
    if (right >= width) {
        right = width - 1;
    }
    if (bottom >= layer->height) {
        bottom = layer->height - 1;
    }
    for (x = left; x < right; x++) {
        bit = 1 << (x & 7);
        for (y = top2; y < bottom; y++) {
            layer->bits[(x + y * width) >> 3] |= bit;
        }
    }
}

/* Clears the bits of the main screen's collision layer under the mask of the
 * actor's character at its animation frame, or of its half-size rectangle
 * around where it stands when its character has no mask. */
void clearMainActorCollision(s32 index) {
    /* match depends on the declaration order and the separate top2: they give
     * the original's registers for the bounds. */
    struct Actor *actor = getMainActor(index);
    s32 x;
    s32 j;
    u32 bit;
    u16 file;
    s32 top;
    s32 left;
    s32 i;
    s32 right;
    s32 bottom;
    u16 width;
    s32 top2;
    s32 y;
    struct MapCollisionLayer *layer = ((struct MapCollisionLayer **) data_ov000_0220d930)[actor->unk29];
    u8 *maskBits;

    if (layer == NULL) {
        return;
    }
    file = data_02107f34[actor->kind].unk6;
    if (file != 0xFFFF) {
        if (((struct MapCharacterMask **) data_021eab20)[file] != NULL) {
            maskBits = ((struct MapCharacterMask **) data_021eab20)[file]->bits;
            left     = actor->x - actor->animFrame->x;
            top      = actor->y - actor->animFrame->y;
            right    = left + ((struct MapCharacterMask **) data_021eab20)[file]->width;
            bottom   = top + ((struct MapCharacterMask **) data_021eab20)[file]->height;
            width    = layer->width;
            if (left < 0) {
                left = 0;
            }
            if (top < 0) {
                top = 0;
            }
            if (right >= width) {
                right = width - 1;
            }
            if (bottom >= layer->height) {
                bottom = layer->height - 1;
            }
            i = 0;
            for (y = top; y < bottom; y++) {
                j = 0;
                for (x = left; x < right; x++, j++) {
                    layer->bits[(y * width + x) >> 3] &=
                        ~(((maskBits[(i * ((struct MapCharacterMask **) data_021eab20)[file]->width + j) >> 3] >> (j & 7))
                           << (x & 7)));
                }
                i++;
            }
            return;
        }
    }
    actor->halfWidth  = ((struct MapAnimFile *) data_021eb4bc[data_02107f34[actor->kind].anim])->frames[0].width >> 1;
    actor->halfHeight = ((struct MapAnimFile *) data_021eb4bc[data_02107f34[actor->kind].anim])->frames[0].height >> 1;
    x                 = actor->x;
    y                 = actor->y - actor->halfHeight;
    left              = x - actor->halfWidth;
    top2              = y - actor->halfHeight;
    right             = x + actor->halfWidth;
    bottom            = y + actor->halfHeight;
    width             = layer->width;
    if (left < 0) {
        left = 0;
    }
    if (top2 < 0) {
        top2 = 0;
    }
    if (right >= width) {
        right = width - 1;
    }
    if (bottom >= layer->height) {
        bottom = layer->height - 1;
    }
    for (x = left; x < right; x++) {
        bit = 1 << (x & 7);
        for (y = top2; y < bottom; y++) {
            layer->bits[(x + y * width) >> 3] &= ~bit;
        }
    }
}

/* The same on the sub screen. */
void clearSubActorCollision(s32 index) {
    /* match depends on the declaration order and the separate top2: they give
     * the original's registers for the bounds. */
    struct Actor *actor = getSubActor(index);
    s32 x;
    s32 j;
    u32 bit;
    u16 file;
    s32 top;
    s32 left;
    s32 i;
    s32 right;
    s32 bottom;
    u16 width;
    s32 top2;
    s32 y;
    struct MapCollisionLayer *layer = ((struct MapCollisionLayer **) data_ov000_0220d910)[actor->unk29];
    u8 *maskBits;

    if (layer == NULL) {
        return;
    }
    file = data_02107f34[actor->kind].unk6;
    if (file != 0xFFFF) {
        if (((struct MapCharacterMask **) data_021eab20)[file] != NULL) {
            maskBits = ((struct MapCharacterMask **) data_021eab20)[file]->bits;
            left     = actor->x - actor->animFrame->x;
            top      = actor->y - actor->animFrame->y;
            right    = left + ((struct MapCharacterMask **) data_021eab20)[file]->width;
            bottom   = top + ((struct MapCharacterMask **) data_021eab20)[file]->height;
            width    = layer->width;
            if (left < 0) {
                left = 0;
            }
            if (top < 0) {
                top = 0;
            }
            if (right >= width) {
                right = width - 1;
            }
            if (bottom >= layer->height) {
                bottom = layer->height - 1;
            }
            i = 0;
            for (y = top; y < bottom; y++) {
                j = 0;
                for (x = left; x < right; x++, j++) {
                    layer->bits[(y * width + x) >> 3] &=
                        ~(((maskBits[(i * ((struct MapCharacterMask **) data_021eab20)[file]->width + j) >> 3] >> (j & 7))
                           << (x & 7)));
                }
                i++;
            }
            return;
        }
    }
    actor->halfWidth  = ((struct MapAnimFile *) data_021eb4bc[data_02107f34[actor->kind].anim])->frames[0].width >> 1;
    actor->halfHeight = ((struct MapAnimFile *) data_021eb4bc[data_02107f34[actor->kind].anim])->frames[0].height >> 1;
    x                 = actor->x;
    y                 = actor->y - actor->halfHeight;
    left              = x - actor->halfWidth;
    top2              = y - actor->halfHeight;
    right             = x + actor->halfWidth;
    bottom            = y + actor->halfHeight;
    width             = layer->width;
    if (left < 0) {
        left = 0;
    }
    if (top2 < 0) {
        top2 = 0;
    }
    if (right >= width) {
        right = width - 1;
    }
    if (bottom >= layer->height) {
        bottom = layer->height - 1;
    }
    for (x = left; x < right; x++) {
        bit = 1 << (x & 7);
        for (y = top2; y < bottom; y++) {
            layer->bits[(x + y * width) >> 3] &= ~bit;
        }
    }
}

/* Clears the main screen: its BG and OBJ VRAM and its OAM, then calls the
 * library's GX_ResetBankForOBJExtPltt-GX_ResetBankForBG and turns its blending off. */
void clearMainScreenAndBlending(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    REG_BLDCNT = 0;
}

/* The same for the sub screen. */
void clearSubScreenAndBlending(void) {
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    REG_DB_BLDCNT = 0;
}
