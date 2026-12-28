#ifndef MENUS_QUESTS_QUEST_LIST_H
#define MENUS_QUESTS_QUEST_LIST_H

/* The quest window's opening and the quest list's end. */

#include "types.h"

struct ButtonGroup;

void runQuestList(void);
void handleQuestListButtons(s16 touched, s16 cursor, struct ButtonGroup *group);
void buildQuestOrder(s8 *order, s8 mode);
void drawQuestListRows(u8 windowId, s16 index, s8 *quests);
void resumeQuestList(void);
s32 isQuestListInteractive(void);
void closeQuestList(void);
void openQuestWindow(s16 quest, u8 unk20, u8 unk21);

#endif /* MENUS_QUESTS_QUEST_LIST_H */
