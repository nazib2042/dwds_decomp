#include "battle/characters/bg_effect_files.h"
#include "battle/characters/chr_system.h"
#include "battle/characters/data.h"
#include "battle/characters/fade_sprite_slot.h"
#include "engine/bg/bg_layers.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/system.h"
#include "nitro/g2d.h"

/* Ends the sub screen's effects task. */
void stopSubBgEffectTask(void) {
    endTask(SUB_BG_EFFECT_TASK);
}

/* Loads a main screen effect: its "d" file, its characters into the sprite
 * VRAM it reserves for vramSlot, its cells and its colours into palette. The
 * move script's command 0. */
void loadMainBgEffect(s32 effect, s32 vramSlot, s32 palette) {
    loadBgEffectFile(effect);
    loadMainBgEffectChars(effect, 0, vramSlot, data_ov001_02212df0[effect]);
    loadMainBgEffectCells(effect, data_ov001_02212df0[effect]);
    loadMainBgEffectPalette(effect, palette);
}

/* Loads a sub screen effect: its "d" file, its characters into the sprite VRAM
 * it reserves for vramSlot, its cells and its colours into palette. The move
 * script's command 1. */
void loadSubBgEffect(s32 effect, s32 vramSlot, s32 palette) {
    loadBgEffectFile(effect);
    loadSubBgEffectChars(effect, 0, vramSlot, data_ov001_02212df0[effect]);
    loadSubBgEffectCells(effect, data_ov001_02212df0[effect]);
    loadSubBgEffectPalette(effect, palette);
}

/* Unloads an effect: forgets the users of its files and frees them. The move
 * script's command 2; command 3 runs the same code, unloadBgEffectCmd3. */
void unloadBgEffectCmd2(s32 effect) {
    BG_EFFECT_CHAR_USERS[effect]    = 0;
    data_ov001_02212574[effect]     = 0;
    BG_EFFECT_PALETTE_USERS[effect] = 0;
    data_ov001_022123c0[effect]     = 0;
    freeBgEffectFiles(effect);
}

/* Unloads an effect: forgets the users of its files and frees them. The move
 * script's command 3. */
void unloadBgEffectCmd3(s32 effect) {
    BG_EFFECT_CHAR_USERS[effect]    = 0;
    data_ov001_02212574[effect]     = 0;
    BG_EFFECT_PALETTE_USERS[effect] = 0;
    data_ov001_022123c0[effect]     = 0;
    freeBgEffectFiles(effect);
}

/* Loads a main screen effect's character files unless they are in, reserves
 * the main screen's sprite VRAM for vramSlot on background bg, and counts one
 * more user. Returns the VRAM slot. */
s16 loadMainBgEffectChars(s32 effect, s32 bg, s32 vramSlot, struct BgEffectFile *file) {
    char path[64];
    s32 count;
    s32 i;

    count = file->unk2 == 1 ? file->unk6 : 1;
    for (i = 0; i < count; i++) {
        if (data_ov001_02216a74[effect][i] == NULL) {
            joinPath(path, data_ov001_022013c0, data_ov001_02200564[effect][1][i]);
            loadCompressedGfxAtFront(&data_ov001_0221a0b4[effect][i], path);
            NNS_G2dGetUnpackedCharacterData(data_ov001_0221a0b4[effect][i], &data_ov001_02216a74[effect][i]);
        }
    }
    if (MAIN_BG_EFFECT_VRAM[effect][vramSlot] == -1) {
        if ((data_ov001_02216a74[effect][0]->size >> 5) == 0x400) {
            data_ov001_02216a74[effect][0]->size -= 0x80;
        }
        MAIN_BG_EFFECT_VRAM[effect][vramSlot] = allocMainVram(bg & 0xFF, (s16) (data_ov001_02216a74[effect][0]->size >> 5));
    }
    if (data_ov001_02211c14[effect] == -1) {
        data_ov001_02211c14[effect] = bg;
    }
    BG_EFFECT_CHAR_USERS[effect]++;
    return MAIN_BG_EFFECT_VRAM[effect][vramSlot];
}

/* The same for the sub screen. */
s16 loadSubBgEffectChars(s32 effect, s32 bg, s32 vramSlot, struct BgEffectFile *file) {
    char path[64];
    s32 count;
    s32 i;

    count = file->unk2 == 1 ? file->unk6 : 1;
    for (i = 0; i < count; i++) {
        if (data_ov001_02216a74[effect][i] == NULL) {
            joinPath(path, data_ov001_022013b4, data_ov001_02200564[effect][1][i]);
            loadCompressedGfxAtFront(&data_ov001_0221a0b4[effect][i], path);
            NNS_G2dGetUnpackedCharacterData(data_ov001_0221a0b4[effect][i], &data_ov001_02216a74[effect][i]);
        }
    }
    if (SUB_BG_EFFECT_VRAM[effect][vramSlot] == -1) {
        SUB_BG_EFFECT_VRAM[effect][vramSlot] = allocSubVram(bg & 0xFF, (s16) (data_ov001_02216a74[effect][0]->size >> 5));
    }
    if (data_ov001_02211b38[effect] == -1) {
        data_ov001_02211b38[effect] = bg;
    }
    BG_EFFECT_CHAR_USERS[effect]++;
    return SUB_BG_EFFECT_VRAM[effect][vramSlot];
}

/* The main screen sprite VRAM reserved for an effect's characters in vramSlot. */
s16 getMainBgEffectVram(s32 effect, s32 vramSlot) {
    return MAIN_BG_EFFECT_VRAM[effect][vramSlot];
}

/* The sub screen sprite VRAM reserved for an effect's characters in vramSlot. */
s16 getSubBgEffectVram(s32 effect, s32 vramSlot) {
    return SUB_BG_EFFECT_VRAM[effect][vramSlot];
}

/* Loads a main screen effect's cell files unless they are in, and counts one
 * more user. */
void loadMainBgEffectCells(s32 effect, struct BgEffectFile *file) {
    char path[64];
    s32 count;
    s32 i;

    count = file->unk2 == 0 ? file->unk6 : 1;
    for (i = 0; i < count; i++) {
        if (data_ov001_02224374[effect][i] == NULL) {
            joinPath(path, data_ov001_022013a8, data_ov001_02200564[effect][0][i]);
            loadCompressedGfxAtFront(&data_ov001_0221d6f4[effect][i], path);
            NNS_G2dGetUnpackedScreenData(data_ov001_0221d6f4[effect][i], &data_ov001_02224374[effect][i]);
        }
    }
    data_ov001_02212574[effect]++;
}

/* The same for the sub screen. */
void loadSubBgEffectCells(s32 effect, struct BgEffectFile *file) {
    char path[64];
    s32 count;
    s32 i;

    count = file->unk2 == 0 ? file->unk6 : 1;
    for (i = 0; i < count; i++) {
        if (data_ov001_02224374[effect][i] == NULL) {
            joinPath(path, data_ov001_0220139c, data_ov001_02200564[effect][0][i]);
            loadCompressedGfxAtFront(&data_ov001_0221d6f4[effect][i], path);
            NNS_G2dGetUnpackedScreenData(data_ov001_0221d6f4[effect][i], &data_ov001_02224374[effect][i]);
        }
    }
    data_ov001_02212574[effect]++;
}

/* Loads an effect's "<n>d" file from /dat/bgeff/ unless it is in, and counts
 * one more user. */
void loadBgEffectFile(s32 effect) {
    char path[64];

    if (data_ov001_02212df0[effect] == NULL && data_ov001_022123c0[effect] == 0) {
        joinPath(path, data_ov001_02201390, data_ov001_02200570[effect][0]);
        loadCompressedGfxAtFront(&data_ov001_02212df0[effect], path);
    }
    data_ov001_022123c0[effect]++;
}

/* Loads an effect's "<n>p" palette file unless it is in, counts one more
 * user, and copies its colours to the main screen's palette `palette` when it
 * does not hold it yet. */
void loadMainBgEffectPalette(s32 effect, s32 palette) {
    char path[64];

    if (data_ov001_02212728[effect] == NULL && BG_EFFECT_PALETTE_USERS[effect] == 0) {
        joinPath(path, data_ov001_02201384, data_ov001_0220056c[effect][0]);
        loadCompressedGfxAtFront(&data_ov001_02212a8c[effect], path);
        NNS_G2dGetUnpackedPaletteData(data_ov001_02212a8c[effect], &data_ov001_02212728[effect]);
    }
    if (MAIN_BG_EFFECT_PALETTES[effect] == 0xFFFF) {
        MAIN_BG_EFFECT_PALETTES[effect] = palette;
        loadMainPalette((u16) (palette << 4), 16, (s32) data_ov001_02212728[effect]->pRawData);
    }
    BG_EFFECT_PALETTE_USERS[effect]++;
}

/* The same for the sub screen. */
void loadSubBgEffectPalette(s32 effect, s32 palette) {
    char path[64];

    if (data_ov001_02212728[effect] == NULL && BG_EFFECT_PALETTE_USERS[effect] == 0) {
        joinPath(path, data_ov001_02201378, data_ov001_0220056c[effect][0]);
        loadCompressedGfxAtFront(&data_ov001_02212a8c[effect], path);
        NNS_G2dGetUnpackedPaletteData(data_ov001_02212a8c[effect], &data_ov001_02212728[effect]);
    }
    if (SUB_BG_EFFECT_PALETTES[effect] == 0xFFFF) {
        SUB_BG_EFFECT_PALETTES[effect] = palette;
        loadSubPalette((u16) (palette << 4), 16, (s32) data_ov001_02212728[effect]->pRawData);
    }
    BG_EFFECT_PALETTE_USERS[effect]++;
}

/* Overlay 1's data object sections, in mwccarm's section order. */
char data_ov001_022013b4[] = "/dat/bgeff/";
char data_ov001_022013a8[] = "/dat/bgeff/";
char data_ov001_0220139c[] = "/dat/bgeff/";
char data_ov001_02201390[] = "/dat/bgeff/";
char data_ov001_02201384[] = "/dat/bgeff/";
char data_ov001_02201378[] = "/dat/bgeff/";
char data_ov001_022013c0[] = "/dat/bgeff/";
