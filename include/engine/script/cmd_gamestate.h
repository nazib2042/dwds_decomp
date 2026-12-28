#ifndef ENGINE_SCRIPT_CMD_GAMESTATE_H
#define ENGINE_SCRIPT_CMD_GAMESTATE_H

/* The script engine's game state commands: counters, the conditions command
 * 0x108 checks on the Digimon, and waits on the choice menu. */

#include "types.h"

struct ButtonGroup;
struct Digimon;
struct ScriptThread;

/* The condition values of matchesDigimonCondition and meetsDigimonConditionCount: below 2000 a
 * Digimon's species, then ranges of 100 for its unk1D, unk1A and stage; 9999
 * fits any Digimon. */
#define CONDITION_UNK1D 2000
#define CONDITION_UNK1A 2100
#define CONDITION_UNK1E 2200
#define CONDITION_ANY 9999

s32 cmdAskTwoAnswerQuestion(struct ScriptThread *thread);
s32 cmdAdvanceSaveRank(struct ScriptThread *thread);
s32 hasFarmGoodsOfStage(s32 condition, struct Digimon *digimon);
s32 cmdJumpUnlessQuestConditionMet(struct ScriptThread *thread);
s32 hasAtLeastSpeciesFlagCount(s32 count);
s32 meetsDigimonConditionCount(s32 condition, s32 count);
s32 matchesDigimonCondition(s32 condition, struct Digimon *digimon);
s32 matchesDigimonUnk1DMask(s32 mask, struct Digimon *digimon);
s32 cmdAddMoney(struct ScriptThread *thread);
s32 cmdGetDigimonPlace(struct ScriptThread *thread);
s32 cmdAddSaveUnk3E38(struct ScriptThread *thread);
s32 hasAtLeastEventFlagCount(s32 count);
s32 matchesFarmKindMask(s32 mask, struct Digimon *digimon);
void choiceMenuButtonCallbackFirstChoice(s16 touched, s16 cursor, struct ButtonGroup *group);
s32 cmdOpenChoiceMenu(struct ScriptThread *thread);
s32 cmdCloseChoiceMenu(struct ScriptThread *thread);
void choiceMenuButtonCallback(s16 touched, s16 cursor, struct ButtonGroup *group);

#endif /* ENGINE_SCRIPT_CMD_GAMESTATE_H */
