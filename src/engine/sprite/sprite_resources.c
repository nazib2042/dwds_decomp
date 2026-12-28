#include "engine/sprite/sprite_resources.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/system.h"
#include "nitro/g2d.h"
#include "nitro/gx.h"

/* A free entry of the characters' table, or -1. */
s16 findFreeSpriteCharsEntry(void) {
    s32 i;

    for (i = 0; i < SPRITE_RESOURCE_COUNT; i++) {
        if (SPRITE_CHARS[i].id == -1) {
            return i;
        }
    }
    return -1;
}

/* The index of the set of characters of an id in its table, or -1. */
s16 findSpriteChars(s16 id) {
    s32 i;

    for (i = 0; i < SPRITE_RESOURCE_COUNT; i++) {
        if (id == SPRITE_CHARS[i].id) {
            return i;
        }
    }
    return -1;
}

/* A free entry of the cells' table, or -1. */
s16 findFreeSpriteCellsEntry(void) {
    s32 i;

    for (i = 0; i < SPRITE_RESOURCE_COUNT; i++) {
        if (SPRITE_CELLS[i].id == -1) {
            return i;
        }
    }
    return -1;
}

/* The same for the cells. */
s16 findSpriteCells(s16 id) {
    s32 i;

    for (i = 0; i < SPRITE_RESOURCE_COUNT; i++) {
        if (id == SPRITE_CELLS[i].id) {
            return i;
        }
    }
    return -1;
}

/* A free entry of the palettes' table, or -1. */
s16 findFreeSpritePalette(void) {
    s32 i;

    for (i = 0; i < SPRITE_RESOURCE_COUNT; i++) {
        if (SPRITE_PALETTES[i].id == -1) {
            return i;
        }
    }
    return -1;
}

/* The index of the palette of an id in its table, or -1. */
s16 findSpritePalette(s16 id) {
    s32 i;

    for (i = 0; i < SPRITE_RESOURCE_COUNT; i++) {
        if (id == SPRITE_PALETTES[i].id) {
            return i;
        }
    }
    return -1;
}

/* Sets up a main screen sprite's characters of kind, using the set for arg. */
s32 setupMainSpriteChars(struct Sprite *sprite, s32 kind, u16 arg) {
    s16 id;
    s16 i;
    struct SpriteChars *chars;
    char name[8];
    char path[0x1C];
    u8 *pixels;

    id = findSpriteChars(kind);
    if (id == -1) {
        id = findFreeSpriteCharsEntry();
        if (id == -1) {
            return 0;
        }
    }
    chars           = getSpriteChars(id);
    chars->id       = getSpriteKindChars(kind);
    sprite->charsId = chars->id;
    i               = 0;
    while (i < SPRITE_CHAR_SETS) {
        if (arg == chars->unk74[i] || chars->unk74[i] == 0xFF) {
            break;
        }
        i++;
    }
    if (i >= SPRITE_CHAR_SETS) {
        return 0;
    }
    if (chars->data[i] == NULL) {
        chars->unk74[i] = (u8) arg;
        OS_SPrintf(name, data_0212f080, chars->id);
        joinPath(path, data_0212f084, name);
        loadCompressedGfxAtFront(&chars->files[i], path);
        NNS_G2dGetUnpackedCharacterData(chars->files[i], &chars->data[i]);
        pixels = chars->data[i]->data;
        if (chars->data[i]->format == GX_TEXFMT_PLTT256) {
            addPaletteToChars(pixels, arg & 0xFF, chars->data[i]->size);
        }
    }
    if (chars->mainSlot[i] == 0xFFFF) {
        chars->mainSlot[i] = allocMainVram(4, (s16) ((chars->data[i]->size >> 7) + 1));
    }
    chars->mainUsers[i]++;
    chars->mainDirty[i] = 1;
    sprite->charsId     = chars->id;
    sprite->unk40       = chars->data[i];
    sprite->charSlot    = chars->mainSlot[i];
    sprite->charIndex   = i;
    return 1;
}

/* Sets up a sub screen sprite's characters of kind, using the set for arg. */
s32 setupSubSpriteChars(struct Sprite *sprite, s32 kind, u16 arg) {
    s32 id;
    s32 i;
    struct SpriteChars *chars;
    struct CharacterData *data;
    char name[8];
    char path[0x1C];
    u8 *pixels;

    id = findSpriteChars(kind);
    if (id == -1) {
        id = findFreeSpriteCharsEntry();
        if (id == -1) {
            return 0;
        }
    }
    chars           = getSpriteChars(id);
    chars->id       = getSpriteKindChars(kind);
    sprite->charsId = chars->id;
    i               = 0;
    while (i < SPRITE_CHAR_SETS) {
        if (arg == chars->unk74[i] || chars->unk74[i] == 0xFF) {
            break;
        }
        i++;
    }
    if (i >= SPRITE_CHAR_SETS) {
        return 0;
    }
    if (chars->data[i] == NULL) {
        chars->unk74[i] = (u8) arg;
        OS_SPrintf(name, data_0212f070, chars->id);
        joinPath(path, data_0212f074, name);
        loadCompressedGfxAtFront(&chars->files[i], path);
        NNS_G2dGetUnpackedCharacterData(chars->files[i], &chars->data[i]);
        data   = chars->data[i];
        pixels = data->data;
        if (data->format == GX_TEXFMT_PLTT256) {
            addPaletteToChars(pixels, arg & 0xFF, data->size);
        }
    }
    if (chars->subSlot[i] == 0xFFFF) {
        chars->subSlot[i] = allocSubVram(4, (s16) ((chars->data[i]->size >> 7) + 1));
    }
    chars->subUsers[i]++;
    chars->subDirty[i] = 1;
    sprite->charsId    = chars->id;
    sprite->unk40      = chars->data[i];
    sprite->charSlot   = chars->subSlot[i];
    sprite->charIndex  = i;
    return 1;
}

/* Sets up a sub screen sprite's cells of kind. */
s32 setupSubSpriteCells(struct Sprite *sprite, s32 kind) {
    struct SpriteCells *cells;
    s32 id;
    char name[8];
    char path[0x18];
    s32 i;

    id = findSpriteCells(kind);
    if (id == -1) {
        id = findFreeSpriteCellsEntry();
        if (id == -1) {
            return 0;
        }
    }
    cells         = getSpriteCells(id);
    cells->id     = getSpriteKindCells(kind);
    sprite->unk22 = cells->id;
    if (cells->unkC == NULL && cells->users == 0) {
        OS_SPrintf(name, data_0212f060, cells->id);
        joinPath(path, data_0212f064, name);
        loadCompressedGfxAtFront(&cells->unk4, path);
        NNS_G2dGetUnpackedCellBank(cells->unk4, &cells->unkC);
        for (i = 0;; i++) {
            if (path[i] == 'l') {
                path[i] = 'a';
                break;
            }
        }
        loadCompressedGfxAtFront(&cells->unk8, path);
        NNS_G2dGetUnpackedAnimBank(cells->unk8, &cells->unk10);
        cells->unk14 = heapAlloc(0x54, 4);
        NNS_G2dInitCellAnimation(cells->unk14, cells->unk10->entries, cells->unkC);
    }
    cells->users++;
    sprite->unk22    = cells->id;
    sprite->unk44    = cells->unkC;
    sprite->unk4C    = cells->unk10;
    sprite->cellAnim = cells->unk14;
    return 1;
}

/* The first row of 16 halfwords of palette that is all zero, or 16. */
u16 findFreeSpritePaletteRow(u16 *palette) {
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        u16 *row = palette + i * 16;
        for (j = 0; j < 16; j++) {
            if (row[j] != 0) {
                break;
            }
        }
        if (j == 16) {
            break;
        }
    }
    return i;
}

/* Sets up a main screen sprite's 256-colour palette of kind. */
s32 setupMainSpritePalette256(struct Sprite *sprite, s32 kind, s32 paletteNo, u16 arg) {
    struct SpritePalette *palette;
    s16 id;
    s32 paletteIndex;
    char path[0x18];

    id = findSpritePalette(kind);
    if (id == -1) {
        id = findFreeSpritePalette();
        if (id == -1) {
            return 0;
        }
    }
    palette       = getSpritePalette(id);
    palette->id   = getSpriteKindPalette(kind);
    sprite->unk20 = palette->id;
    if (palette->data == NULL && palette->users == 0) {
        joinPath(path, data_0212f054, data_02130ea0[palette->id]);
        loadCompressedGfxAtFront(&palette->file, path);
        NNS_G2dGetUnpackedPaletteData(palette->file, &palette->data);
    }
    paletteIndex = findFreeSpritePaletteRow((u16 *) palette->data->pRawData);
    loadMainPalette((u16) (0xA00 + paletteNo * 0x100 + arg * 0x10), (u16) (paletteIndex * 0x10),
                    (s32) palette->data->pRawData);
    palette->users++;
    sprite->unk2A   = paletteIndex;
    sprite->palette = (u8) paletteNo;
    sprite->unk29   = (u8) arg;
    sprite->unk50   = palette->data;
    return 1;
}

/* Sets up a sub screen sprite's 256-colour palette of kind. */
s32 setupSubSpritePalette256(struct Sprite *sprite, s32 kind, s32 paletteNo, u16 arg) {
    struct SpritePalette *palette;
    s16 id;
    s32 paletteIndex;
    char path[0x18];

    id = findSpritePalette(kind);
    if (id == -1) {
        id = findFreeSpritePalette();
        if (id == -1) {
            return 0;
        }
    }
    palette       = getSpritePalette(id);
    palette->id   = getSpriteKindPalette(kind);
    sprite->unk20 = palette->id;
    if (palette->data == NULL && palette->users == 0) {
        joinPath(path, data_0212f048, data_02130ea0[palette->id]);
        loadCompressedGfxAtFront(&palette->file, path);
        NNS_G2dGetUnpackedPaletteData(palette->file, &palette->data);
    }
    paletteIndex = findFreeSpritePaletteRow((u16 *) palette->data->pRawData);
    loadSubPalette((u16) (0xA00 + paletteNo * 0x100 + arg * 0x10), (u16) (paletteIndex * 0x10), (s32) palette->data->pRawData);
    palette->users++;
    sprite->unk2A   = paletteIndex;
    sprite->palette = (u8) paletteNo;
    sprite->unk29   = (u8) arg;
    sprite->unk50   = palette->data;
    return 1;
}

/* Sets up a main screen sprite's palette of kind. */
s32 setupMainSpritePalette(struct Sprite *sprite, s32 kind, s32 paletteNo, u16 arg) {
    struct SpritePalette *palette;
    s16 id;
    char path[0x18];

    id = findSpritePalette(kind);
    if (id == -1) {
        id = findFreeSpritePalette();
        if (id == -1) {
            return 0;
        }
    }
    palette       = getSpritePalette(id);
    palette->id   = getSpriteKindPalette(kind);
    sprite->unk20 = palette->id;
    if (palette->data == NULL && palette->users == 0) {
        joinPath(path, data_0212f03c, data_02130ea0[palette->id]);
        loadCompressedGfxAtFront(&palette->file, path);
        NNS_G2dGetUnpackedPaletteData(palette->file, &palette->data);
    }
    if (arg != 0xFFFF) {
        loadMainPalette((u16) (0x900 + paletteNo * 0x10), (u16) (getPaletteSize((s32) palette->file, palette->data) >> 1),
                        (s32) palette->data->pRawData);
    }
    palette->users++;
    sprite->unk2A   = 1;
    sprite->palette = (u8) paletteNo;
    if (arg != 0xFFFF) {
        sprite->unk29 = (u8) arg;
    }
    sprite->unk50 = palette->data;
    return 1;
}

/* Sets up a sub screen sprite's palette of kind. */
s32 setupSubSpritePalette(struct Sprite *sprite, s32 kind, s32 paletteNo, u16 arg) {
    struct SpritePalette *palette;
    s16 id;
    char path[0x18];

    id = findSpritePalette(kind);
    if (id == -1) {
        id = findFreeSpritePalette();
        if (id == -1) {
            return 0;
        }
    }
    palette       = getSpritePalette(id);
    palette->id   = getSpriteKindPalette(kind);
    sprite->unk20 = palette->id;
    if (palette->data == NULL && palette->users == 0) {
        joinPath(path, data_0212f030, data_02130ea0[palette->id]);
        loadCompressedGfxAtFront(&palette->file, path);
        NNS_G2dGetUnpackedPaletteData(palette->file, &palette->data);
    }
    if (arg != 0xFFFF) {
        loadSubPalette((u16) (0x900 + paletteNo * 0x10), (u16) (getPaletteSize((s32) palette->file, palette->data) >> 1),
                       (s32) palette->data->pRawData);
    }
    palette->users++;
    sprite->unk2A   = 1;
    sprite->palette = (u8) paletteNo;
    if (arg != 0xFFFF) {
        sprite->unk29 = (u8) arg;
    }
    sprite->unk50 = palette->data;
    return 1;
}
