#ifndef ENGINE_SAVE_GAME_STATE_H
#define ENGINE_SAVE_GAME_STATE_H

/* The save's counters: money, food, play time, the species' counts and
 * records of the Digimon kept. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021da78c;
extern u8 data_02127678[];
extern struct SpeciesRecord SPECIES_RECORDS[426];

/* The task that counts the play time (func_020a0130). */
struct PlayTimeTask {
    struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
};

/* One 32-byte entry of data_02127678 (func_020a0258): the conditions command
 * 0x108 checks and the quest the matching screens draw. */
struct QuestRecord {
    /* 0x00 */ s8 rank;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s16 condition;          /* func_0208b2b4's */
    /* 0x0A */ s16 farmKindMask;       /* func_0208b23c's */
    /* 0x0C */ s16 farmGoodsCondition; /* func_0208b1ac's */
    /* 0x0E */ s16 countCondition;     /* func_0208b0f4's */
    /* 0x10 */ s8 count;               /* func_0208b0f4's */
    /* 0x11 */ s8 highestLevel;        /* SAVE->highestLevel's */
    /* 0x12 */ s8 maxRecordCount;      /* SAVE->unk4442's */
    /* 0x13 */ s8 eventFlagCount;      /* func_0208b0d8's */
    /* 0x14 */ s8 flagCount;           /* func_0208b0b4's */
    /* 0x15 */ u8 unk15;
    /* 0x16 */ s16 playTimeHours;      /* SAVE->playTime's */
    /* 0x18 */ u16 points;             /* func_020a0864's */
    /* 0x1A */ u16 item;
    /* 0x1C */ u16 money;
    /* 0x1E */ u16 typeMask;           /* func_0208b35c's */
};

BOOL func_020a01d8(s32 group);
s32 func_020a0268(s32 index);
void func_020a0278(s32 index);
s16 getHighestLevel(void);
void recordHighestLevel(void);
void func_020a03f0(void);
s16 func_020a0428(s32 value);
u32 func_020a04a0(s32 id);
u32 func_020a04c0(s32 id, s32 delta);
void func_020a0724(BOOL set);
s16 func_020a0754(void);
s16 func_020a07e8(s16 value);
u32 addMoney(s32 amount);
u8 func_020a0854(void);
s32 func_020a0864(s32 amount);
BOOL func_020a0894(void);
s32 func_020a0908(s32 id, s32 amount);
s32 startPlayTimeClock(void);
void healDigimon(s32 id);
struct QuestRecord *func_020a0258(s32 index);
s16 func_020a0288(s32 index);
void *func_020a0470(); /* (s32 id), left open for a caller that passes none */
s16 func_020a0980(s32 id, s32 amount);
s32 func_020a020c(void);
s16 func_020a02b0(void);
s32 func_020a0570(void);
u32 func_020a05e4(s32 id, s32 delta);
u32 func_020a0684(s32 id, s32 delta);
s32 func_020a0764(s32 delta);
s32 addFood(s32 amount);
void func_020a02f4(void);

#endif /* ENGINE_SAVE_GAME_STATE_H */
