#ifndef BATTLE_CHARACTERS_BG_EFFECT_FILES_H
#define BATTLE_CHARACTERS_BG_EFFECT_FILES_H

/* The effects of /dat/bgeff/: loading and unloading their files for each
 * screen. */

#include "battle/characters/data.h"
#include "types.h"

struct BgEffectFile;

void stopSubBgEffectTask(void);
s16 getSubBgEffectVram(s32 effect, s32 vramSlot);
s16 getMainBgEffectVram(s32 effect, s32 vramSlot);
void loadSubBgEffectPalette(s32 effect, s32 palette);
void loadMainBgEffectPalette(s32 effect, s32 palette);
void func_ov001_021fdeec(s32 effect);
void func_ov001_021fdf6c(s32 effect, struct BgEffectFile *file);
void func_ov001_021fe034(s32 effect, struct BgEffectFile *file);
s16 loadSubBgEffectChars(s32 effect, s32 bg, s32 vramSlot, struct BgEffectFile *file);
s16 loadMainBgEffectChars(s32 effect, s32 bg, s32 vramSlot, struct BgEffectFile *file);
void func_ov001_021fe408(s32 effect);
void func_ov001_021fe44c(s32 effect);
void loadSubBgEffect(s32 effect, s32 vramSlot, s32 palette);
void loadMainBgEffect(s32 effect, s32 vramSlot, s32 palette);

extern u16 SUB_BG_EFFECT_PALETTES[BG_EFFECT_FILE_COUNT];
extern u16 MAIN_BG_EFFECT_PALETTES[BG_EFFECT_FILE_COUNT];
extern s16 SUB_BG_EFFECT_VRAM[BG_EFFECT_FILE_COUNT][8];
extern s16 MAIN_BG_EFFECT_VRAM[BG_EFFECT_FILE_COUNT][8];
/* The effects' names in /dat/bgeff/ are a table at data_ov001_02200564, four
 * an effect: two lists of names, then its "<n>p" and "<n>d" files. The "p" and
 * "d" files are the table's third and fourth pointers. */
extern char **const data_ov001_02200564[][4];
#define data_ov001_0220056c ((char *(*) [4])((u8 *) data_ov001_02200564 + 8))
#define data_ov001_02200570 ((char *(*) [4])((u8 *) data_ov001_02200564 + 12))
extern char data_ov001_02201378[];
extern char data_ov001_02201384[];
extern char data_ov001_02201390[];
extern char data_ov001_0220139c[];
extern char data_ov001_022013a8[];
extern char data_ov001_022013b4[];
extern char data_ov001_022013c0[];
extern s16 BG_EFFECT_PALETTE_USERS[BG_EFFECT_FILE_COUNT];
extern s16 BG_EFFECT_CHAR_USERS[BG_EFFECT_FILE_COUNT];
extern s16 data_ov001_022123c0[BG_EFFECT_FILE_COUNT];
extern s16 data_ov001_02212574[BG_EFFECT_FILE_COUNT];
extern s8 data_ov001_02211b38[BG_EFFECT_FILE_COUNT];
extern s8 data_ov001_02211c14[BG_EFFECT_FILE_COUNT];
extern struct BgEffectFile *data_ov001_02212df0[BG_EFFECT_FILE_COUNT];
extern struct NNSG2dPaletteData *data_ov001_02212728[BG_EFFECT_FILE_COUNT];
extern void *data_ov001_02212a8c[BG_EFFECT_FILE_COUNT];
extern void *data_ov001_0221a0b4[BG_EFFECT_FILE_COUNT][16];
extern struct CharacterData *data_ov001_02216a74[BG_EFFECT_FILE_COUNT][16];
extern void *data_ov001_0221d6f4[BG_EFFECT_FILE_COUNT][32];
extern struct ScreenData *data_ov001_02224374[BG_EFFECT_FILE_COUNT][32];

#endif /* BATTLE_CHARACTERS_BG_EFFECT_FILES_H */
