#ifndef LINK_WIFI_FRIEND_ROSTER_DATA_H
#define LINK_WIFI_FRIEND_ROSTER_DATA_H

/* The friend roster's list data: filling the rows, the cursor, the picked row and the result. */

#include "engine/data.h"
#include "link/wifi_friend_roster.h"
#include "types.h"

extern u8 data_021db718[][12];

s32 isFriendRosterRowEmpty(u16 *text);
void drawFriendRosterRows(struct FriendRosterList *list);
void onFriendRosterListButton(s16 touched, s16 cursor, struct ButtonGroup *group);
s16 getFriendRosterListCursor(void);
s16 getFriendRosterListTop(void);
s32 getPickedFriendType(void);
void *getPickedFriendRow(void);
s64 getPickedFriendKey(void);
s32 getFriendRosterListResult(void);

#endif /* LINK_WIFI_FRIEND_ROSTER_DATA_H */
