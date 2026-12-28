#include "engine/window/window.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/text/font.h"

/* Frees a graphics slot's buffers until the slot is no longer in use. */
void freeGfxSlotBuffers(s8 index) {
    struct GfxSlot *slot;

    for (;;) {
        slot = getGfxSlot(index);
        if (slot->flags == 0) {
            return;
        }
        releaseFontSlot(index);
    }
}

/* Frees every graphics slot's buffers. */
void freeAllGfxSlotBuffers(void) {
    s32 i;

    for (i = 0; i < 24; i++) {
        freeGfxSlotBuffers(i);
    }
}

/* Returns one of the 24 graphics slots that windows draw with. */
struct GfxSlot *getGfxSlot(s32 index) {
    return &GFX_SLOTS[index];
}

/* Makes a window from params in the first free slot, loading its graphics and
 * making its tile maps. Returns the slot, or 8 when all are in use. */
u8 createWindow(struct WindowParams *params) {
    /* match depends on the declaration order: it gives the original's
     * registers for the index and window. */
    u8 index;
    s16 count;
    s32 i;
    struct Window *window;
    struct GfxSlot *slot;

    index = 0;
    do {
        if (WINDOWS[index].flags == 0) {
            break;
        }
        index++;
    } while (index < 8);
    window        = getWindow(index);
    window->flags = params->flags;
    window->index = index;
    if (params->flags & 1) {
        window->unk2 = data_021e33b8;
        window->unk3 = data_021e33c0;
    } else {
        window->unk2 = data_021e33c4;
        window->unk3 = data_021e33bc;
    }
    window->unk4   = params->unk10;
    window->unk6   = params->unk12;
    window->x      = params->x;
    window->y      = params->y;
    window->width  = params->width;
    window->height = params->height;
    window->unk16  = 0;
    window->unk18  = 0;
    window->unk1A  = 0;
    window->unk1C  = 0;
    /* match depends on copying gfxSlot as a byte: the signed fields would
     * give ldrsb rather than ldrb. */
    *(u8 *) &window->gfxSlot = *(u8 *) &params->gfxSlot;
    window->unk2A            = params->unk8;
    window->unk2C            = params->unkA;
    window->callback         = params->callback;
    window->unk8             = 0xFFFF;
    window->unkA             = 0xFFFF;
    window->unkC             = 0xFFFF;
    if (params->flags & 1) {
        if (params->unk14 != 0xFFFF) {
            window->unk8 = allocSubVram((u8) window->unk2, (s16) params->unk14);
        }
        if (params->unk16 != 0xFFFF) {
            window->unkA = allocSubVram((u8) window->unk3, (s16) params->unk16);
        }
        if (params->unk18 != 0xFFFF) {
            window->unkC = allocSubVramTop(4, (s16) params->unk18);
        }
    } else {
        if (params->unk14 != 0xFFFF) {
            window->unk8 = allocMainVram((u8) window->unk2, (s16) params->unk14);
        }
        if (params->unk16 != 0xFFFF) {
            window->unkA = allocMainVram((u8) window->unk3, (s16) params->unk16);
        }
        if (params->unk18 != 0xFFFF) {
            window->unkC = allocMainVramTop(4, (s16) params->unk18);
        }
    }
    if (params->flags & 4) {
        window->unk20 = NULL;
    } else {
        window->unk20 = allocWindowMap(params->width * params->height, params->flags);
        if (params->flags & 0x2008) {
            /* match depends on multiplying height before width. */
            MIi_CpuClear16(window->unk6, window->unk20, window->height * window->width * 2);
        } else {
            slot  = getGfxSlot(window->gfxSlot);
            count = 0;
            if (slot->unk28->unk0 > 0x100) {
                count++;
            }
            if (slot->unk28->unk2 > 0x100) {
                count += 2;
            }
            copyBgTilesRectFromParams(window->unk2A, window->unk2C, window->width, window->height, slot->unk28->unk0 >> 3,
                                      &slot->unk28->data[0], window->unk20, count,
                                      (u16) ((s16) slot->unk6 | (slot->palette << 12)));
        }
    }
    if (params->flags & 2) {
        window->unk24 = NULL;
    } else {
        window->unk24 = allocWindowMap(params->width * params->height, params->flags);
        if (params->flags & 8) {
            slot  = getGfxSlot(window->gfxSlot);
            count = 0;
            if (slot->unk28->unk0 > 0x100) {
                count++;
            }
            if (slot->unk28->unk2 > 0x100) {
                count += 2;
            }
            copyBgTilesRectFromParams(window->unk2A, window->unk2C, window->width, window->height, slot->unk28->unk0 >> 3,
                                      &slot->unk28->data[0], window->unk24, count,
                                      (u16) ((s16) slot->unk6 | (slot->palette << 12)));
        } else {
            MIi_CpuClear16(window->unk4, window->unk24, window->height * window->width * 2);
        }
    }
    for (i = 0; i < 20; i++) {
        window->sprites[i] = 0xFF;
    }
    window->flags |= 0xC100;
    return index;
}

/* Empties both stacks of window maps, each down to its 0x1000-byte buffer. */
void resetWindowMapStacks(void) {
    s32 i;

    i = 0;
    do {
        data_021e33f8[i] = NULL;
        data_021e3438[i] = NULL;
        i++;
    } while (i < 16);
    data_021e33f8[0] = data_021e4ad8;
    data_021e3438[0] = data_021e3ad8;
}

/* Takes a map of size tiles for a window from the stack that bit 0 of its
 * flags picks: returns the top of the stack and pushes the end of the map. */
u16 *allocWindowMap(s32 size, s32 flags) {
    u16 **maps;
    u16 *map;
    s32 i;

    i = 15;
    if (flags & 1) {
        maps = data_021e33f8;
    } else {
        maps = data_021e3438;
    }
    do {
        if (maps[i] != NULL) {
            break;
        }
    } while (--i >= 0);
    map = maps[i];
    if (i < 15) {
        maps[i + 1] = map + size;
    }
    return map;
}

/* Removes a map from its stack and clears the maps pushed after it. */
void freeWindowMap(void *map, u32 flags) {
    u16 **maps;
    s32 i;
    s32 j;

    if (flags & 1) {
        maps = data_021e33f8;
    } else {
        maps = data_021e3438;
    }
    for (i = 0; i < 16; i++) {
        if (maps[i] == map) {
            for (j = i + 1; j < 16; j++) {
                maps[j] = NULL;
            }
            return;
        }
    }
}

/* Closes a window: runs its callback, frees its screen's graphics, its
 * sprites and its maps, and clears its flags. */
void closeWindow(u8 index) {
    struct Window *window = getWindow(index);
    s32 i;

    if (window->flags == 0) {
        return;
    }
    if (window->callback != NULL) {
        window->flags |= 0x400;
        window->callback(window->flags, window);
    }
    if (window->flags & 1) {
        if (window->unk8 != 0xFFFF) {
            popSubVramToMark((u8) window->unk2, window->unk8);
        }
        if (window->unkA != 0xFFFF) {
            popSubVramToMark((u8) window->unk3, window->unkA);
        }
        if (window->unkC != 0xFFFF) {
            popSubVramTopToMark(4, window->unkC);
        }
        for (i = 0; i < 20; i++) {
            if (window->sprites[i] != 0xFF) {
                freeSubSprite(window->sprites[i]);
            }
        }
        if (window->unk20 != NULL) {
            clearSubBgRect((u8) window->unk3, window->x, window->y, window->width, window->height, window->unk6);
        }
        if (window->unk24 != NULL) {
            clearSubBgRect((u8) window->unk2, window->x, window->y, window->width, window->height, window->unk4);
        }
    } else {
        if (window->unk8 != 0xFFFF) {
            popMainVramToMark((u8) window->unk2, window->unk8);
        }
        if (window->unkA != 0xFFFF) {
            popMainVramToMark((u8) window->unk3, window->unkA);
        }
        if (window->unkC != 0xFFFF) {
            popMainVramTopToMark(4, window->unkC);
        }
        for (i = 0; i < 20; i++) {
            if (window->sprites[i] != 0xFF) {
                freeMainSprite(window->sprites[i]);
            }
        }
        if (window->unk20 != NULL) {
            clearMainBgRect((u8) window->unk3, window->x, window->y, window->width, window->height, window->unk6);
        }
        if (window->unk24 != NULL) {
            clearMainBgRect((u8) window->unk2, window->x, window->y, window->width, window->height, window->unk4);
        }
    }
    if (window->unk20 != NULL) {
        freeWindowMap(window->unk20, window->flags);
    }
    if (window->unk24 != NULL) {
        freeWindowMap(window->unk24, window->flags);
    }
    window->flags = 0;
}

/* Closes the 8 windows. */
void closeAllWindows(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        closeWindow((u8) i);
    }
}

/* Returns one of the 8 windows, or NULL for an index out of range. */
void *getWindow(u32 index) {
    if (index >= 8) {
        return NULL;
    }
    return &WINDOWS[index];
}

/* Sets a window's unk16-unk1C rectangle to (x, y) with no size, and flags
 * 0xC200: 0xC000 redraws it (redrawWindow), 0x200 is what hasWindowFlag200
 * tests. */
void setWindowRedrawRect(u32 index, s16 x, s16 y) {
    struct Window *window = getWindow(index);

    window->unk16 = x;
    window->unk18 = y;
    window->unk1A = 0;
    window->unk1C = 0;
    window->flags |= 0xC200;
}

/* The same as setWindowRedrawRect, with a size. */
void setWindowRedrawRectWithSize(u32 index, s16 x, s16 y, s16 width, s16 height) {
    struct Window *window = getWindow(index);

    window->unk16 = x;
    window->unk18 = y;
    window->unk1A = width;
    window->unk1C = height;
    window->flags |= 0xC200;
}

/* Returns whether a window has flag 0x200 (setWindowRedrawRect sets it). */
BOOL hasWindowFlag200(u32 index) {
    struct Window *window;

    window = getWindow(index);
    if (window == NULL || !(window->flags & 0x200)) {
        return FALSE;
    }
    return TRUE;
}
