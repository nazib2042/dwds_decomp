#include "field/map/map_collision.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/system.h"
#include "field/actors/actor_files.h"
#include "field/map/data.h"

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

/* Tests a rectangle against the collision map and moves it out of the cells
 * it touches, or puts it back at pos when it is trapped. mode selects the sub
 * screen's map instead of the main screen's. Returns whether it moved. */
/* match depends on the declaration order and on reading actor->flags before
 * left: they give the original's registers and instruction order. */
s32 resolveMapCollision(s32 *rect, s32 *pos, struct Actor *actor, s32 offset, u8 mode) {
    u16 x;
    struct MapCollisionLayer *other;
    u16 y;
    u16 width;
    u8 layerIndex;
    u32 bit;
    s16 left;
    s16 top;
    s16 centerX;
    s16 centerY;
    s16 bottom;
    s16 right;
    struct MapCollisionLayer *layer;
    u8 *layerBits;
    u8 *otherBits;
    BOOL found;
    u8 hits;
    u8 parity;
    s32 check;
    s32 index;
    s32 flags;

    hits       = 0;
    check      = 2;
    layerIndex = actor->unk29;
    if (mode) {
        layer = ((struct MapCollisionLayer **) data_ov000_0220d910)[layerIndex];
    } else {
        layer = ((struct MapCollisionLayer **) data_ov000_0220d930)[layerIndex];
    }
    if (mode) {
        other = (struct MapCollisionLayer *) data_ov000_0220d90c;
    } else {
        other = (struct MapCollisionLayer *) data_ov000_0220d908;
    }
    parity    = offset & 1;
    width     = layer->width;
    flags     = actor->flags;
    left      = rect[0] - rect[2];
    otherBits = other->bits;
    layerBits = layer->bits;
    top       = rect[1] - rect[3];
    centerX   = rect[0];
    centerY   = rect[1];
    if (flags & 0x200) {
        check = 0;
    } else if (flags & 0x400) {
        check = 1;
    }
    if (left < 0 || top < 0 || centerX > width || centerY > layer->height) {
        rect[0] = pos[0];
        rect[1] = pos[1];
        return 0;
    }

    index = top * width + left;
    for (x = left; x < centerX; x++) {
        bit   = 1 << (x & 7);
        found = FALSE;
        for (y = top; y < centerY; y++) {
            if (check == 2) {
                if ((layerBits[index >> 3] & bit) != 0 || (otherBits[index >> 3] & bit) != 0) {
                    hits |= 1;
                    found = TRUE;
                    break;
                }
            } else if (check == 1) {
                if ((layerBits[index >> 3] & bit) != 0) {
                    hits |= 1;
                    found = TRUE;
                    break;
                }
            } else {
                if ((otherBits[index >> 3] & bit) != 0) {
                    hits |= 1;
                    found = TRUE;
                    break;
                }
            }
            index += width;
        }
        if (found) {
            break;
        }
        index -= (centerY - top) * width;
        index++;
    }

    centerY = rect[1];
    bottom  = rect[1] + rect[3] - 1;
    index   = bottom * width + left;
    for (x = left; x < centerX; x++) {
        bit   = 1 << (x & 7);
        found = FALSE;
        for (y = bottom; y >= centerY; y--) {
            if (check == 2) {
                if ((layerBits[index >> 3] & bit) != 0 || (otherBits[index >> 3] & bit) != 0) {
                    hits |= 2;
                    found = TRUE;
                    break;
                }
            } else if (check == 1) {
                if ((layerBits[index >> 3] & bit) != 0) {
                    hits |= 2;
                    found = TRUE;
                    break;
                }
            } else {
                if ((otherBits[index >> 3] & bit) != 0) {
                    hits |= 2;
                    found = TRUE;
                    break;
                }
            }
            index -= width;
        }
        if (found) {
            break;
        }
        index += (bottom + 1 - centerY) * width;
        index++;
    }

    top     = rect[1] - rect[3];
    centerX = rect[0];
    right   = rect[0] + rect[2] - 1;
    centerY = rect[1];
    index   = top * width + right;
    for (x = right; x >= centerX; x--) {
        bit   = 1 << (x & 7);
        found = FALSE;
        for (y = top; y < centerY; y++) {
            if (check == 2) {
                if ((layerBits[index >> 3] & bit) != 0 || (otherBits[index >> 3] & bit) != 0) {
                    hits |= 4;
                    found = TRUE;
                    break;
                }
            } else if (check == 1) {
                if ((layerBits[index >> 3] & bit) != 0) {
                    hits |= 4;
                    found = TRUE;
                    break;
                }
            } else {
                if ((otherBits[index >> 3] & bit) != 0) {
                    hits |= 4;
                    found = TRUE;
                    break;
                }
            }
            index += width;
        }
        if (found) {
            break;
        }
        index -= (centerY - top) * width;
        index--;
    }

    centerY = rect[1];
    bottom  = rect[1] + rect[3] - 1;
    index   = bottom * width + right;
    for (x = right; x >= centerX; x--) {
        bit   = 1 << (x & 7);
        found = FALSE;
        for (y = bottom; y >= centerY; y--) {
            if (check == 2) {
                if ((layerBits[index >> 3] & bit) != 0 || (otherBits[index >> 3] & bit) != 0) {
                    hits |= 8;
                    found = TRUE;
                    break;
                }
            } else if (check == 1) {
                if ((layerBits[index >> 3] & bit) != 0) {
                    hits |= 8;
                    found = TRUE;
                    break;
                }
            } else {
                if ((otherBits[index >> 3] & bit) != 0) {
                    hits |= 8;
                    found = TRUE;
                    break;
                }
            }
            index -= width;
        }
        if (found) {
            break;
        }
        index += (bottom + 1 - centerY) * width;
        index--;
    }

    switch (hits) {
        case 0:
            return 0;
        case 3:
            rect[0]++;
            return 1;
        case 5:
            rect[1]++;
            return 1;
        case 12:
            rect[0]--;
            return 1;
        case 10:
            rect[1]--;
            return 1;
        case 6:
        case 9:
        case 15:
            rect[0] = pos[0];
            rect[1] = pos[1];
            return 0;
        default:
            check = 0;
            if (hits & 1) {
                if (offset >= 8) {
                    if (parity == 0) {
                        rect[0]++;
                    }
                    rect[1]++;
                } else {
                    if (parity == 0) {
                        rect[0]++;
                    } else {
                        rect[1]++;
                    }
                }
                check = 1;
            }
            if (hits & 2) {
                if (offset >= 8) {
                    if (parity == 0) {
                        rect[0]++;
                    }
                    rect[1]--;
                } else {
                    if (parity == 0) {
                        rect[0]++;
                    } else {
                        rect[1]--;
                    }
                }
                check = 1;
            }
            if (hits & 4) {
                if (offset >= 8) {
                    if (parity == 0) {
                        rect[0]--;
                    }
                    rect[1]++;
                } else {
                    if (parity == 0) {
                        rect[0]--;
                    } else {
                        rect[1]++;
                    }
                }
                check = 1;
            }
            if (hits & 8) {
                if (offset >= 8) {
                    if (parity == 0) {
                        rect[0]--;
                    }
                    rect[1]--;
                } else {
                    if (parity == 0) {
                        rect[0]--;
                    } else {
                        rect[1]--;
                    }
                }
                check = 1;
            }
            return check;
    }
}

/* Frees the main screen map's eight buffers of data_ov000_0220d930 and the
 * one of data_ov000_0220d908. */
void freeMainMapCollisionBuffers(void) {
    s32 i;
    void *buffer;

    for (i = 0; i < 8; i++) {
        buffer = data_ov000_0220d930[i];
        if (buffer != NULL) {
            heapFree(buffer);
            data_ov000_0220d930[i] = NULL;
        }
    }
    buffer = data_ov000_0220d908;
    if (buffer != NULL) {
        heapFree(buffer);
        data_ov000_0220d908 = NULL;
    }
}

/* The same for the sub screen map's, data_ov000_0220d910 and
 * data_ov000_0220d90c. */
void freeSubMapCollisionBuffers(void) {
    s32 i;
    void *buffer;

    for (i = 0; i < 8; i++) {
        buffer = data_ov000_0220d910[i];
        if (buffer != NULL) {
            heapFree(buffer);
            data_ov000_0220d910[i] = NULL;
        }
    }
    buffer = data_ov000_0220d90c;
    if (buffer != NULL) {
        heapFree(buffer);
        data_ov000_0220d90c = NULL;
    }
}

/* Sets the bits of the main screen's collision layer under the rectangle. */
void setMainCollisionRectBits(s32 *rect) {
    /* match depends on the declaration order: it gives the original's
     * registers for the bounds. */
    struct MapCollisionLayer *layer;
    s32 x;
    s32 y;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u32 bit;
    u16 width;

    if (data_ov000_0220d908 == NULL) {
        return;
    }
    layer  = ((struct MapCollisionLayer **) data_ov000_0220d930)[0];
    left   = rect[0] - rect[2];
    top    = rect[1] - rect[3];
    right  = rect[0] + rect[2];
    bottom = rect[1] + rect[3];
    width  = layer->width;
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
    for (x = left; x < right; x++) {
        bit = 1 << (x & 7);
        for (y = top; y < bottom; y++) {
            ((struct MapCollisionLayer *) data_ov000_0220d908)->bits[((y * width + x) >> 3)] |= bit;
        }
    }
}

/* Sets the bits of the sub screen's collision layer under the rectangle. */
void setSubCollisionRectBits(s32 *rect) {
    /* match depends on the declaration order: it gives the original's
     * registers for the bounds. */
    struct MapCollisionLayer *layer;
    s32 x;
    s32 y;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u32 bit;
    u16 width;

    if (data_ov000_0220d90c == NULL) {
        return;
    }
    layer  = ((struct MapCollisionLayer **) data_ov000_0220d910)[0];
    left   = rect[0] - rect[2];
    top    = rect[1] - rect[3];
    right  = rect[0] + rect[2];
    bottom = rect[1] + rect[3];
    width  = layer->width;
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
    for (x = left; x < right; x++) {
        bit = 1 << (x & 7);
        for (y = top; y < bottom; y++) {
            ((struct MapCollisionLayer *) data_ov000_0220d90c)->bits[((y * width + x) >> 3)] |= bit;
        }
    }
}

/* Clears the bits of the main screen's collision layer under the rectangle. */
void clearMainCollisionRectBits(s32 *rect) {
    /* match depends on the declaration order: it gives the original's
     * registers for the bounds. */
    struct MapCollisionLayer *layer;
    s32 x;
    s32 y;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u32 bit;
    u16 width;

    if (data_ov000_0220d908 == NULL) {
        return;
    }
    layer  = ((struct MapCollisionLayer **) data_ov000_0220d930)[0];
    left   = rect[0] - rect[2];
    top    = rect[1] - rect[3];
    right  = rect[0] + rect[2];
    bottom = rect[1] + rect[3];
    width  = layer->width;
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
    for (x = left; x < right; x++) {
        bit = 1 << (x & 7);
        for (y = top; y < bottom; y++) {
            ((struct MapCollisionLayer *) data_ov000_0220d908)->bits[((y * width + x) >> 3)] &= ~bit;
        }
    }
}

/* Clears the bits of the sub screen's collision layer under the rectangle. */
void clearSubCollisionRectBits(s32 *rect) {
    /* match depends on the declaration order: it gives the original's
     * registers for the bounds. */
    struct MapCollisionLayer *layer;
    s32 x;
    s32 y;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    u32 bit;
    u16 width;

    if (data_ov000_0220d90c == NULL) {
        return;
    }
    layer  = ((struct MapCollisionLayer **) data_ov000_0220d910)[0];
    left   = rect[0] - rect[2];
    top    = rect[1] - rect[3];
    right  = rect[0] + rect[2];
    bottom = rect[1] + rect[3];
    width  = layer->width;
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
    for (x = left; x < right; x++) {
        bit = 1 << (x & 7);
        for (y = top; y < bottom; y++) {
            ((struct MapCollisionLayer *) data_ov000_0220d90c)->bits[((y * width + x) >> 3)] &= ~bit;
        }
    }
}

/* Sets the bits of the main screen's collision layer under the mask of the
 * actor's character at its animation frame, or of its half-size rectangle
 * around where it stands when its character has no mask. */
void setMainActorCollision(u32 index) {
    /* match depends on the declaration order: they give the original's
     * registers for the bounds. */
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

/* The collision layer buffers and pointers. The order of the definitions
 * is chosen for mwccarm's section ordering. */
s32 data_ov000_0220d900;
void *data_ov000_0220d90c;
s32 data_ov000_0220d904;
void *data_ov000_0220d908;
void *data_ov000_0220d930[8];
void *data_ov000_0220d910[8];
