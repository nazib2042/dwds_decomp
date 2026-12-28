#ifndef ENGINE_SAVE_GAME_STATE_H
#define ENGINE_SAVE_GAME_STATE_H

/* The save's counters: money, food, play time, the species' counts and
 * records of the Digimon kept. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021da78c;
extern u8 data_02127678[];
extern struct SpeciesRecord SPECIES_RECORDS[426];

/* The task that counts the play time (tickPlayTimeClock). */
struct PlayTimeTask {
    struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
};

/* One 32-byte entry of data_02127678 (getQuestRecord): the conditions command
 * 0x108 checks and the quest the matching screens draw. */
struct QuestRecord {
    /* 0x00 */ s8 rank;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s16 condition;          /* matchesDigimonCondition's */
    /* 0x0A */ s16 farmKindMask;       /* matchesFarmKindMask's */
    /* 0x0C */ s16 farmGoodsCondition; /* hasFarmGoodsOfStage's */
    /* 0x0E */ s16 countCondition;     /* meetsDigimonConditionCount's */
    /* 0x10 */ s8 count;               /* meetsDigimonConditionCount's */
    /* 0x11 */ s8 highestLevel;        /* SAVE->highestLevel's */
    /* 0x12 */ s8 maxRecordCount;      /* SAVE->unk4442's */
    /* 0x13 */ s8 eventFlagCount;      /* hasAtLeastSpeciesFlagCount's */
    /* 0x14 */ s8 flagCount;           /* hasAtLeastEventFlagCount's */
    /* 0x15 */ u8 unk15;
    /* 0x16 */ s16 playTimeHours;      /* SAVE->playTime's */
    /* 0x18 */ u16 points;             /* addSaveUnk3E38's */
    /* 0x1A */ u16 item;
    /* 0x1C */ u16 money;
    /* 0x1E */ u16 typeMask;           /* matchesDigimonUnk1DMask's */
};

BOOL isSaveDigimonInGroup(s32 group);
s32 getFlag2BC(s32 index);
void setFlag2BC(s32 index);
s16 getHighestLevel(void);
void recordHighestLevel(void);
void healPartyDigimon(void);
s16 raiseSaveUnk4444(s32 value);
u32 getSpeciesThirdCount(s32 id);
u32 addSpeciesThirdCount(s32 id, s32 delta);
void setFlag68(BOOL set);
s16 getDay(void);
s16 setDay(s16 value);
u32 addMoney(s32 amount);
u8 getSaveRankUnk3E34(void);
s32 addSaveUnk3E38(s32 amount);
BOOL isFoodSufficient(void);
s32 addDigimonUnk70(s32 id, s32 amount);
s32 startPlayTimeClock(void);
void healDigimon(s32 id);
struct QuestRecord *getQuestRecord(s32 index);
s16 getFlag1C9(s32 index);
void *getSpeciesRecord(); /* (s32 id), left open for a caller that passes none */
s16 subtractDigimonUnk72(s32 id, s32 amount);
s32 getFirstSetQuestIndex(void);
s16 countSetFlags1C9(void);
s32 sumSpeciesSecondCounts(void);
u32 addSpeciesSecondCount(s32 id, s32 delta);
u32 addSpeciesFirstCount(s32 id, s32 delta);
s32 addDay(s32 delta);
s32 addFood(s32 amount);
void recordDigimonRecordCount(void);

#endif /* ENGINE_SAVE_GAME_STATE_H */
