#ifndef FARM_GOODS_LIST_H
#define FARM_GOODS_LIST_H

/* The list of the items given to the digimon of a farm, 6 rows at a time. */

#include "types.h"

struct ButtonGroup;
struct ItemList;

void setItemListCursorEffect(struct ItemList *list);
void closeFarmItemList(void);
void showItemList(s32 owner, s16 scroll, s16 cursor);
void drawItemList(struct ItemList *list);
void onItemListButton(s32 touched, s32 cursor, struct ButtonGroup *group);

extern s32 data_ov005_022a1d30;
extern s8 data_ov005_022a1ba0[4]; /* sprite animations for the item kinds */

#endif /* FARM_GOODS_LIST_H */
