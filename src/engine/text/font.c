#define ENGINE_TEXT_FONT_SOURCE
#include "engine/text/font.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "nitro/g2d.h"

/* Match depends on the s8 index: engine/window/window.h declares getGfxSlot's
 * index as s32, which changes the loop conversions in this file. */
struct GfxSlot *getGfxSlot(s8 index);

/* One entry of the font table data_02127184: the palette and character files
 * of a font and three of its fields. */
struct FontFileEntry {
    /* 0x00 */ const char *paletteFile;
    /* 0x04 */ const char *charFile;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
};

extern struct FontFileEntry data_02127184[7];

/* The fields of a graphics slot that this file uses. engine/data.h's
 * struct GfxSlot leaves out the pointers at 0x14 to 0x28. */
struct FontGfxSlot {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 file;
    /* 0x04 */ u8 unk4[2];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 users;
    /* 0x0A */ s16 palette;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ void *paletteFile;
    /* 0x18 */ void *charFile;
    /* 0x1C */ void *screenFile;
    /* 0x20 */ struct NNSG2dPaletteData *paletteData;
    /* 0x24 */ struct CharacterData *chars;
    /* 0x28 */ struct ScreenData *screen;
};

/* The same through loadMainGfxFile, on the background setMainWindowBackgrounds set last
 * (data_021e33bc). */
void loadMainGfxFileOnCurrentBg(void *file, s8 slot, s16 tiles, s32 palette) {
    loadMainGfxFile(file, slot, tiles, palette, data_021e33bc);
}

/* The same through loadSubGfxFile, on the background setSubWindowBackgrounds set last
 * (data_021e33c0). */
void loadSubGfxFileOnCurrentBg(void *file, s8 slot, s16 tiles, s32 palette) {
    loadSubGfxFile(file, slot, tiles, palette, data_021e33c0);
}

/* Loads a font file into a graphics slot for the main screen, reusing the
 * slot that already has it or taking a free one. */
s32 loadMainFontFileSlot(s32 file, s16 tiles, s32 palette) {
    struct FontGfxSlot *slotPtr;
    s8 slot;

    slot = findMainFontFileSlot(file, (u8) data_021e33bc);
    if (slot == -1) {
        slot = findFreeGfxSlot();
    }
    slotPtr = (struct FontGfxSlot *) getGfxSlot(slot);
    loadMainGfxFile(getBgGraphicsFiles(file), slot, tiles, palette, data_021e33bc);
    slotPtr->file = file;
    return slot;
}

/* Loads a font file into a graphics slot for the sub screen, reusing the slot
 * that already has it or taking a free one. */
s32 loadSubFontFileSlot(s32 file, s16 tiles, s32 palette) {
    struct FontGfxSlot *slotPtr;
    s8 slot;

    slot = findSubFontFileSlot(file, (u8) data_021e33c0);
    if (slot == -1) {
        slot = findFreeGfxSlot();
    }
    slotPtr = (struct FontGfxSlot *) getGfxSlot(slot);
    loadSubGfxFile(getBgGraphicsFiles(file), slot, tiles, palette, data_021e33c0);
    slotPtr->file = file;
    return slot;
}

/* Loads a graphics file into a graphics slot on the main screen. */
void loadMainGfxFile(const char **files, s8 slot, s16 tiles, s32 palette, u8 bg) {
    struct FontGfxSlot *gfxSlot;
    u32 size;

    gfxSlot = (struct FontGfxSlot *) getGfxSlot(slot);
    if (gfxSlot->flags & 1) {
        gfxSlot->users++;
        return;
    }
    gfxSlot->flags       = 1;
    gfxSlot->file        = 0xFFFF;
    gfxSlot->users       = 1;
    gfxSlot->unk4[0]     = bg;
    gfxSlot->charFile    = (void *) loadTempCharFile(&gfxSlot->chars, files[1]);
    gfxSlot->paletteFile = NULL;
    gfxSlot->screenFile  = NULL;
    if (files[2] != NULL) {
        gfxSlot->screenFile = loadScreenFile(&gfxSlot->screen, files[2]);
        if (tiles == -1) {
            gfxSlot->flags |= 2;
        }
        gfxSlot->unk6     = loadMainBgChars(bg, tiles, gfxSlot->chars);
        gfxSlot->charFile = NULL;
    } else {
        gfxSlot->flags |= 0x10;
    }
    if (palette < 0) {
        gfxSlot->palette = -palette;
        return;
    }
    gfxSlot->palette = palette;
    if (files[0] == NULL) {
        return;
    }
    gfxSlot->paletteFile = (void *) loadTempPaletteFile(&gfxSlot->paletteData, files[0]);
    size                 = getPaletteSize((s32) gfxSlot->paletteFile, gfxSlot->paletteData);
    loadMainPalette((u16) (palette << 4), (u32) (size << 0xF) >> 0x10, (s32) gfxSlot->paletteData->pRawData);
    gfxSlot->paletteFile = NULL;
}

/* Loads a graphics file into a graphics slot on the sub screen. */
void loadSubGfxFile(const char **files, s8 slot, s16 tiles, s32 palette, u8 bg) {
    struct FontGfxSlot *gfxSlot;
    u32 size;

    gfxSlot = (struct FontGfxSlot *) getGfxSlot(slot);
    if (gfxSlot->flags & 1) {
        gfxSlot->users++;
        return;
    }
    gfxSlot->flags       = 5;
    gfxSlot->file        = 0xFFFF;
    gfxSlot->users       = 1;
    gfxSlot->unk4[0]     = bg;
    gfxSlot->charFile    = (void *) loadTempCharFile(&gfxSlot->chars, files[1]);
    gfxSlot->paletteFile = NULL;
    gfxSlot->screenFile  = NULL;
    if (files[2] != NULL) {
        gfxSlot->screenFile = loadScreenFile(&gfxSlot->screen, files[2]);
        if (tiles == -1) {
            gfxSlot->flags |= 2;
        }
        gfxSlot->unk6     = loadSubBgChars(bg, tiles, gfxSlot->chars);
        gfxSlot->charFile = NULL;
    } else {
        gfxSlot->flags |= 0x10;
    }
    if (palette < 0) {
        gfxSlot->palette = -palette;
        return;
    }
    gfxSlot->palette = palette;
    if (files[0] == NULL) {
        return;
    }
    gfxSlot->paletteFile = (void *) loadTempPaletteFile(&gfxSlot->paletteData, files[0]);
    size                 = getPaletteSize((s32) gfxSlot->paletteFile, gfxSlot->paletteData);
    loadSubPalette((u16) (palette << 4), (u32) (size << 0xF) >> 0x10, (s32) gfxSlot->paletteData->pRawData);
    gfxSlot->paletteFile = NULL;
}

/* Loads a graphics file into a graphics slot on the main screen and marks
 * its characters on background A. */
void loadMainGfxFileBgA(void *files, s8 slot, s16 tiles, s32 palette) {
    struct FontGfxSlot *gfxSlot;

    gfxSlot = (struct FontGfxSlot *) getGfxSlot(slot);
    loadMainGfxFile(files, slot, tiles, palette, data_021e33c4);
    gfxSlot->flags |= 8;
}

/* Loads a graphics file into a graphics slot on the sub screen and marks its
 * characters on background A. */
void loadSubGfxFileBgA(void *files, s8 slot, s16 tiles, s32 palette) {
    struct FontGfxSlot *gfxSlot;

    gfxSlot = (struct FontGfxSlot *) getGfxSlot(slot);
    loadSubGfxFile(files, slot, tiles, palette, data_021e33b8);
    gfxSlot->flags |= 8;
}

/* Loads a font file into a graphics slot for the main screen. */
s32 loadMainFontFileBgA(s32 file, s16 tiles, s32 palette) {
    struct FontGfxSlot *slotPtr;
    void *files;
    s8 slot;

    slot = findMainFontFileSlot(file, (u8) data_021e33c4);
    if (slot == -1) {
        slot = findFreeGfxSlot();
    }
    slotPtr = (struct FontGfxSlot *) getGfxSlot(slot);
    files   = getBgGraphicsFiles(file);
    loadMainGfxFileBgA(files, slot, tiles, palette);
    slotPtr->file = file;
    return slot;
}

/* Loads a font file into a graphics slot for the sub screen. */
s32 loadSubFontFileBgA(s32 file, s16 tiles, s32 palette) {
    struct FontGfxSlot *slotPtr;
    void *files;
    s8 slot;

    slot = findSubFontFileSlot(file, (u8) data_021e33c4);
    if (slot == -1) {
        slot = findFreeGfxSlot();
    }
    slotPtr = (struct FontGfxSlot *) getGfxSlot(slot);
    files   = getBgGraphicsFiles(file);
    loadSubGfxFileBgA(files, slot, tiles, palette);
    slotPtr->file = file;
    return slot;
}

/* Loads a font of the font table into a graphics slot for the main screen,
 * reusing the slot that already has it or taking a free one. */
s32 loadMainFontEntry(s32 index, s8 slotIndex, s32 palette) {
    struct FontFileEntry *entry;
    struct FontGfxSlot *gfxSlot;
    u32 *paletteFile;
    s8 slot;

    entry = &data_02127184[index];
    slot  = slotIndex;
    if (slot == -1) {
        slot = findMainFontEntrySlot(index, palette);
        if (slot != -1) {
            ((struct FontGfxSlot *) getGfxSlot(slot))->users++;
            return slot;
        }
        slot = findFreeGfxSlot();
    }
    gfxSlot              = (struct FontGfxSlot *) getGfxSlot(slot);
    gfxSlot->users       = 1;
    gfxSlot->flags       = 0x11;
    gfxSlot->unk6        = -1;
    gfxSlot->palette     = palette;
    gfxSlot->unkC        = entry->unk8;
    gfxSlot->unkE        = entry->unkA;
    gfxSlot->unk10       = entry->unkC;
    gfxSlot->file        = index;
    gfxSlot->charFile    = NULL;
    gfxSlot->paletteFile = NULL;
    gfxSlot->screenFile  = NULL;
    if (entry->charFile != NULL) {
        gfxSlot->charFile = loadFile(entry->charFile);
    }
    if (entry->paletteFile != NULL && palette != -1) {
        gfxSlot->paletteFile = loadFile(entry->paletteFile);
        paletteFile          = gfxSlot->paletteFile;
        if (gfxSlot->palette < 0x10) {
            loadMainPalette((u16) (gfxSlot->palette << 4), (u32) (paletteFile[0] << 0xF) >> 0x10, (s32) (paletteFile + 1));
        } else {
            gfxSlot->flags |= 0x20;
            gfxSlot->palette -= 0x10;
            loadMainPalette((u16) ((gfxSlot->palette << 4) + 0x900), (u32) (paletteFile[0] << 0xF) >> 0x10,
                            (s32) (paletteFile + 1));
        }
    }
    return slot;
}

/* Loads a font of the font table into a graphics slot for the sub screen,
 * reusing the slot that already has it or taking a free one. */
s32 loadSubFontEntry(s32 index, s8 slotIndex, s32 palette) {
    struct FontFileEntry *entry;
    struct FontGfxSlot *gfxSlot;
    u32 *paletteFile;
    s8 slot;

    entry = &data_02127184[index];
    slot  = slotIndex;
    if (slot == -1) {
        slot = findSubFontEntrySlot(index, palette);
        if (slot != -1) {
            ((struct FontGfxSlot *) getGfxSlot(slot))->users++;
            return slot;
        }
        slot = findFreeGfxSlot();
    }
    gfxSlot              = (struct FontGfxSlot *) getGfxSlot(slot);
    gfxSlot->users       = 1;
    gfxSlot->flags       = 0x15;
    gfxSlot->unk6        = -1;
    gfxSlot->palette     = palette;
    gfxSlot->unkC        = entry->unk8;
    gfxSlot->unkE        = entry->unkA;
    gfxSlot->unk10       = entry->unkC;
    gfxSlot->file        = index;
    gfxSlot->charFile    = NULL;
    gfxSlot->paletteFile = NULL;
    gfxSlot->screenFile  = NULL;
    if (entry->charFile != NULL) {
        gfxSlot->charFile = loadFile(entry->charFile);
    }
    if (entry->paletteFile != NULL && palette != -1) {
        gfxSlot->paletteFile = loadFile(entry->paletteFile);
        paletteFile          = gfxSlot->paletteFile;
        if (gfxSlot->palette < 0x10) {
            loadSubPalette((u16) (gfxSlot->palette << 4), (u32) (paletteFile[0] << 0xF) >> 0x10, (s32) (paletteFile + 1));
        } else {
            gfxSlot->flags |= 0x20;
            gfxSlot->palette -= 0x10;
            loadSubPalette((u16) ((gfxSlot->palette << 4) + 0x900), (u32) (paletteFile[0] << 0xF) >> 0x10,
                           (s32) (paletteFile + 1));
        }
    }
    return slot;
}

/* Returns the first graphics slot of the sub screen with the file and
 * background, or -1. */
s8 findMainFontEntrySlot(s32 file, s32 palette) {
    struct FontGfxSlot *slot;
    s8 i;

    for (i = 0; i < 24; i++) {
        slot = (struct FontGfxSlot *) getGfxSlot(i);
        if ((slot->flags & 1) && !(slot->flags & 4) && (slot->flags & 0x10) && slot->file == file) {
            break;
        }
    }
    if (i < 24) {
        return i;
    }
    return -1;
}

/* Returns the first graphics slot of the main screen with the file, or -1. */
s8 findSubFontEntrySlot(s32 file, s32 palette) {
    struct FontGfxSlot *slot;
    s8 i;

    for (i = 0; i < 24; i++) {
        slot = (struct FontGfxSlot *) getGfxSlot(i);
        if ((slot->flags & 1) && (slot->flags & 4) && (slot->flags & 0x10) && slot->file == file) {
            break;
        }
    }
    if (i < 24) {
        return i;
    }
    return -1;
}

/* Returns the last of the 24 graphics slots not in use, or -1. */
s8 findFreeGfxSlot(void) {
    s8 i;

    for (i = 23; i >= 0; i--) {
        if (!(getGfxSlot(i)->flags & 1)) {
            break;
        }
    }
    return i;
}

/* Returns the first graphics slot of the sub screen with the file and
 * background, or -1. */
s8 findMainFontFileSlot(s32 file, s32 bg) {
    struct FontGfxSlot *slot;
    s8 i;

    for (i = 0; i < 24; i++) {
        slot = (struct FontGfxSlot *) getGfxSlot(i);
        if ((slot->flags & 1) && !(slot->flags & 0x14) && slot->file == file && slot->unk4[0] == bg) {
            return i;
        }
    }
    return -1;
}

/* Returns the first graphics slot of the main screen with the file and
 * background, or -1. */
s8 findSubFontFileSlot(s32 file, s32 bg) {
    struct FontGfxSlot *slot;
    s8 i;

    for (i = 0; i < 24; i++) {
        slot = (struct FontGfxSlot *) getGfxSlot(i);
        if ((slot->flags & 1) && (slot->flags & 4) && !(slot->flags & 0x10) && slot->file == file && slot->unk4[0] == bg) {
            return i;
        }
    }
    return -1;
}

/* Releases every sub-screen graphics slot with the file. */
void releaseMainGfxSlotsWithFile(s32 file) {
    struct FontGfxSlot *slot;
    s32 i;

    for (i = 0; i < 24; i++) {
        slot = (struct FontGfxSlot *) getGfxSlot(i);
        if ((slot->flags & 1) && !(slot->flags & 4) && (slot->flags & 0x10) && slot->file == file) {
            releaseGfxSlot(i);
        }
    }
}

/* Releases every main-screen graphics slot with the file. */
void releaseSubGfxSlotsWithFile(s32 file) {
    struct FontGfxSlot *slot;
    s32 i;

    for (i = 0; i < 24; i++) {
        slot = (struct FontGfxSlot *) getGfxSlot(i);
        if ((slot->flags & 1) && (slot->flags & 4) && (slot->flags & 0x10) && slot->file == file) {
            releaseGfxSlot(i);
        }
    }
}

/* Releases a graphics slot, the same as releaseGfxSlot. */
void releaseMainGfxSlot(s8 index) {
    releaseGfxSlot(index);
}

/* Releases a graphics slot, the same as releaseGfxSlot. */
void releaseSubGfxSlot(s8 index) {
    releaseGfxSlot(index);
}

/* Returns the first graphics slot with the file and no characters on the sub
 * screen, or -1. */
void *getMainCharGfxSlot(s32 file) {
    s32 i;
    struct FontGfxSlot *slot;

    for (i = 0; i < 24; i++) {
        slot = (struct FontGfxSlot *) getGfxSlot(i);
        if ((slot->flags & 1) && (slot->flags & 0x10) && !(slot->flags & 4) && slot->file == file) {
            break;
        }
    }
    if (i == 24) {
        OS_Terminate();
    }
    return slot;
}

/* Returns the first graphics slot with the file and characters on the main
 * screen, or -1. */
void *getSubCharGfxSlot(s32 file) {
    s32 i;
    struct FontGfxSlot *slot;

    for (i = 0; i < 24; i++) {
        slot = (struct FontGfxSlot *) getGfxSlot(i);
        if ((slot->flags & 1) && (slot->flags & 0x10) && (slot->flags & 4) && slot->file == file) {
            break;
        }
    }
    if (i == 24) {
        OS_Terminate();
    }
    return slot;
}

/* Frees a graphics slot's files and characters and clears it. */
void releaseGfxSlot(s8 index) {
    struct FontGfxSlot *slot;
    u16 flags;

    slot = (struct FontGfxSlot *) getGfxSlot(index);
    if (slot->flags == 0) {
        return;
    }
    slot->users--;
    if (slot->users > 0) {
        return;
    }
    if (slot->paletteFile != NULL) {
        heapFree(slot->paletteFile);
    }
    if (slot->charFile != NULL) {
        heapFree(slot->charFile);
    }
    if (slot->screenFile != NULL) {
        heapFree(slot->screenFile);
    }
    flags = slot->flags;
    if (flags & 2) {
        if (flags & 4) {
            if (flags & 8) {
                popSubVramToMark((u8) data_021e33b8, (u16) slot->unk6);
            } else {
                popSubVramToMark((u8) data_021e33c0, (u16) slot->unk6);
            }
        } else {
            if (flags & 8) {
                popMainVramToMark((u8) data_021e33c4, (u16) slot->unk6);
            } else {
                popMainVramToMark((u8) data_021e33bc, (u16) slot->unk6);
            }
        }
    }
    slot->flags = 0;
}

/* Releases a graphics slot, the same as releaseGfxSlot. */
void releaseFontSlot(s8 index) {
    releaseGfxSlot(index);
}
