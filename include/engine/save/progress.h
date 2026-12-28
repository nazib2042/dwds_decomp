#ifndef ENGINE_SAVE_PROGRESS_H
#define ENGINE_SAVE_PROGRESS_H

/* Save progress: the play time, the link battle records and the family
 * trees. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021da770;
extern s16 data_021da774;
extern struct LinkRecords data_021e0af8;
extern u8 data_02127030[];
extern struct PlayTime PLAY_TIME;

struct Digimon;
struct DigimonAncestor;

void setQuest330Flag251(s32 flag);
void updateQuestEventFlags(void);
void clearDigimonParents(struct DigimonAncestor *ancestors);
void clearDigimonFamilyTree(struct Digimon *digimon);
s16 addLinkLosses(s32 count);
s16 addLinkWins(s32 count);
BOOL hasDigimonRecordUnk10C(s32 id);
s16 countGuideSpecies(void);
s32 getPlayTimeParts(s32 *hours, s32 *minutes, s32 *seconds);
void setPlayTime(s32 hours, s32 minutes, s32 seconds);
void tickPlayTimeClock(void);
void openExperienceScreen(s32 unk20);
void bytesToWideText(u16 *dest, u8 *src);
void wideTextToBytes(u8 *dest, u16 *src);
void recordEggParents(struct Digimon *egg, struct Digimon *parentA, u16 *tamerA, struct Digimon *parentB, u16 *tamerB);
void *getAreaNameById(s32 id);
s32 countDigimonWithStatus2Or4(void);
s32 getTradeBlockMask();

#endif /* ENGINE_SAVE_PROGRESS_H */
