#ifndef FARM_ITEM_INFO_H
#define FARM_ITEM_INFO_H

/* The window that describes the item under the item list's cursor, and opening
 * that list. */

#include "types.h"

void updateItemDescription(s32 item);
void drawItemDescription(u8 window, s16 item);
void closeItemInfo(void);
void tickItemListTask(void);
void openItemList(s32 owner, s16 scroll, s16 cursor, s8 palette, s8 unk2D, u16 unk2E);
s16 collectFarmItemEntries(s32 owner, s8 *entries);
void tickItemInfoTask(void);
void openItemInfo(s32 item, s8 palette, s16 unk2A);

#endif /* FARM_ITEM_INFO_H */
