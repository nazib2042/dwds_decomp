#ifndef LINK_WIFI_MATCHING_H
#define LINK_WIFI_MATCHING_H

/* The Wi-Fi matching session: its globals, its end and its fonts; then the
 * quest window. */

#include "link/wifi_matching_screen.h"
#include "types.h"

/* The UI flag (getUiFlag) of an open quest window. */
#define UI_FLAG_QUEST_WINDOW 0x12

/* The quest window, a task. */
struct QuestWindow {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s8 unk20;
    /* 0x21 */ s8 unk21;
    /* 0x22 */ s16 quest; /* the one shown */
    /* 0x24 */ u16 unk24; /* 0 when it opens */
    /* 0x26 */ s8 font;   /* a font slot, freed by releaseGfxSlot */
    /* 0x27 */ u8 unk27;  /* a window slot */
    /* 0x28 */ u8 window; /* the window the quest is drawn in */
    /* 0x29 */ u8 unk29[3];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ u8 unk30;
    /* 0x31 */ s8 unk31[0x3D]; /* as struct QuestList's quests */
};

extern s32 QUEST_WINDOW_TASK_ID; /* the quest window's task id, 0 for none */

void clearWifiMatchingScreens(void);
void freeWifiMatchingFonts(void);
void loadWifiMatchingFonts(void);
void setWifiMatchingResult(s32 value);
void clearWifiMatchingResult(void);
s32 getWifiMatchingResult(void);
void forceWifiMatchingTimeout(void);
u8 isWifiMatchingComplete(void);
u8 isWifiMatchingEnded(void);
void freeWifiMatching(void);
void onWifiMatchingEnd(void);
void syncWifiSaveAndDispatch(s32 mode, s32 unk);
void closeQuestWindow(void);
#ifdef WIFI_MATCHING_SOURCE
void startWifiMatching(u8 *sendData, void *recvData, u32 dataSize);
void showQuestWindowQuest(s32 quest, u16 unk24);
void drawQuest(u8 window, s32 quest, u16 unk24);
void runQuestWindow(void);
#else
/* The other translation units keep the old-style declarations they were
 * compiled with, without conversions to the typed parameters. */
void startWifiMatching();
void showQuestWindowQuest(s32 quest, s16 unk24);
s32 drawQuest();
void runQuestWindow();
#endif

#endif /* LINK_WIFI_MATCHING_H */
