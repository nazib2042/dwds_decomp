#ifndef MENUS_QUESTS_QUEST_LIST_H
#define MENUS_QUESTS_QUEST_LIST_H

/* The quest window's opening and the quest list's end. */

#include "types.h"

struct ButtonGroup;

void runQuestList(void);
void func_0207a680(s16 touched, s16 cursor, struct ButtonGroup *group);
void func_0207a574(s8 *order, s8 mode);
void func_0207a2fc(u8 windowId, s16 index, s8 *quests);
void func_0207a2c0(void);
s32 func_0207a278(void);
void closeQuestList(void);
void openQuestWindow(s16 quest, u8 unk20, u8 unk21);

#endif /* MENUS_QUESTS_QUEST_LIST_H */
