#ifndef LINK_WIFI_FRIEND_CODE_H
#define LINK_WIFI_FRIEND_CODE_H

/* The Wi-Fi Friend Code menu's program and task. */

#include "types.h"

void onProgram104End(void);
u8 isFriendCodeMenuEnded(void);
void freeFriendCodeMenu(void);
void onFriendCodeMenuEnd(void);
void startProgram104(void);
void func_02072f68();
void runFriendCodeMenu();
void startFriendCodeMenu(void);

/* The graphics library's functions that func_02072f68 calls. */
void func_020d9ea8(s32 mode, s32 flags, s32 value);
void func_020da5b0(s32 value);
void func_020da63c(s32 value);
void func_020da6c8(s32 value);
void func_020da744(s32 value);
void func_020dad00(s32 value);
void func_020dadb8(s32 value);
void func_020daecc(s32 value);
void func_020db038(s32 value);

#endif /* LINK_WIFI_FRIEND_CODE_H */
