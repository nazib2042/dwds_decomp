#ifndef LINK_WIFI_FRIEND_CODE_H
#define LINK_WIFI_FRIEND_CODE_H

/* The Wi-Fi Friend Code menu's program and task. */

#include "types.h"

void onProgram104End(void);
u8 isFriendCodeMenuEnded(void);
void freeFriendCodeMenu(void);
void onFriendCodeMenuEnd(void);
void startProgram104(void);
void setupWifiMenuDisplay();
void runFriendCodeMenu();
void startFriendCodeMenu(void);

/* The graphics library's functions that setupWifiMenuDisplay calls. */
void GX_SetGraphicsMode(s32 mode, s32 flags, s32 value);
void GX_SetBankForSubOBJExtPltt(s32 value);
void GX_SetBankForSubBGExtPltt(s32 value);
void GX_SetBankForSubOBJ(s32 value);
void GX_SetBankForSubBG(s32 value);
void GX_SetBankForOBJExtPltt(s32 value);
void GX_SetBankForBGExtPltt(s32 value);
void GX_SetBankForOBJ(s32 value);
void GX_SetBankForBG(s32 value);

#endif /* LINK_WIFI_FRIEND_CODE_H */
