#ifndef BATTLE_CHARACTERS_CHR_H
#define BATTLE_CHARACTERS_CHR_H

/* A battle character: its files in /dat/btchr/, its sequences and its placing
 * in one of the five slots of the main or the sub screen. */

#include "battle/characters/data.h"
#include "types.h"

struct BattleChr;
struct BtchrFrame;

void clearSubBattleChrFlags(u32 slot, s32 flags);
void clearMainBattleChrFlags(u32 slot, s32 flags);
void endBattleChrs(void);
void removeAllSubBattleChrs(void);
void removeAllMainBattleChrs(void);
void playMainBattleChrSeq(u32 slot, s16 seq, s16 loopLimit);
void setSubBattleChrFlags(u32 slot, s32 flags);
void setMainBattleChrFlags(u32 slot, s32 flags);
void freeBattleChrFiles(s32 chr);
void removeSubBattleChr(u32 slot);
void removeMainBattleChr(u32 slot);
/* Both return a struct BattleChr *, which positionEnemyUnitNumber keeps in a u8 *. */
void *getSubBattleChr(u32 slot);
void *getMainBattleChr(u32 slot);
void playSubBattleChrSeq(u32 slot, s16 seq, s16 loopLimit);
void reallocSubBattleChrTiles(u32 offset);
void reallocMainBattleChrTiles(u32 offset);
void loadSubBattleChrPalette(s32 chr, s32 palette);
void loadMainBattleChrPalette(s32 chr, s32 palette);
void loadBattleChrAnim(s32 chr);
void loadBattleChrChars(s32 chr);
void loadBattleChrCellAnim(s32 chr);
void startMainBattleChrPlaceTask(u16 chr, s16 x, s16 y, u16 palette, u32 slot, u16 place, u8 unk2E, u8 withSprite, s32 delay,
                                 u16 priority);
void startSubBattleChrPlaceTask(u16 chr, s16 x, s16 y, u16 palette, u32 slot, u16 place, u8 unk2E, u8 withSprite, s32 delay,
                                u16 priority, u8 show);
void tickMainBattleChrPlaceTask(void);
void tickSubBattleChrPlaceTask(void);
void placeSubBattleChr(u16 chr, s16 x, s16 y, u16 palette, u32 slot, u16 place, u8 unk2E, u8 withSprite);
void placeMainBattleChr(u16 chr, s16 x, s16 y, u16 palette, u32 slot, u16 place, u8 unk2E, u8 withSprite);
void skipBattleChrSeqs(struct BtchrFrame **frames, u16 seq);
s16 getBattleChrCell(struct BattleChr *chr);

extern struct BattleChr MAIN_BATTLE_CHRS[BATTLE_CHR_COUNT];
extern struct BattleChr SUB_BATTLE_CHRS[BATTLE_CHR_COUNT];
extern struct ChrPlaceTask *SUB_BATTLE_CHR_PLACE_TASKS[BATTLE_CHR_COUNT];
extern struct ChrPlaceTask *MAIN_BATTLE_CHR_PLACE_TASKS[BATTLE_CHR_COUNT];
extern u8 SUB_BATTLE_CHR_RELOAD[BATTLE_CHR_FILE_COUNT];
extern u8 MAIN_BATTLE_CHR_RELOAD[BATTLE_CHR_FILE_COUNT];
extern const struct BtchrFiles BATTLE_CHR_FILES[BATTLE_CHR_FILE_COUNT];
extern char data_ov001_02201300[];
extern char data_ov001_02201308[];
extern char data_ov001_02201314[];
extern char data_ov001_0220131c[];
extern char data_ov001_02201328[];
extern char data_ov001_02201330[];
extern char data_ov001_0220133c[];
extern char data_ov001_02201344[];
extern char data_ov001_02201350[];
extern char data_ov001_02201358[];
extern char data_ov001_02201364[];
extern char data_ov001_0220136c[];
extern s8 BTCHR_P_USERS[BATTLE_CHR_FILE_COUNT];
extern s8 BTCHR_A_USERS[BATTLE_CHR_FILE_COUNT];
extern s8 BTCHR_C_USERS[BATTLE_CHR_FILE_COUNT];
extern void *BTCHR_C_FILES[BATTLE_CHR_FILE_COUNT];
extern struct NNSG2dPaletteData *BTCHR_PALETTES[BATTLE_CHR_FILE_COUNT];
extern void *BTCHR_P_FILES[BATTLE_CHR_FILE_COUNT];
extern void *BTCHR_A_FILES[BATTLE_CHR_FILE_COUNT];
extern struct CharacterData *BTCHR_CHAR_DATA[BATTLE_CHR_FILE_COUNT];
extern s8 data_ov001_022091a4[BATTLE_CHR_FILE_COUNT];
extern s8 data_ov001_022093d4[BATTLE_CHR_FILE_COUNT];
extern void *data_ov001_022098d4[BATTLE_CHR_FILE_COUNT];
extern void *data_ov001_0220b2e4[BATTLE_CHR_FILE_COUNT];
extern struct BtchrCellBank *data_ov001_0220b73c[BATTLE_CHR_FILE_COUNT];
extern struct CellAnimFile *data_ov001_0220ae8c[BATTLE_CHR_FILE_COUNT];
extern struct BtchrCellAnim data_ov001_0220bfec[BATTLE_CHR_FILE_COUNT];

#endif /* BATTLE_CHARACTERS_CHR_H */
