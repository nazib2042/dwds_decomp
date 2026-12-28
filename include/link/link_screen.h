#ifndef LINK_LINK_SCREEN_H
#define LINK_LINK_SCREEN_H

/* The link screen: its list of partners, its fonts and its link level
 * icons. */

#include "engine/data.h"
#include "link/link_session.h"
#include "types.h"

extern s32 data_021b77e8[];
extern s8 data_021b77c4;
extern u16 data_021b77c8;

struct ButtonGroup;

void runLinkSession(void);
#ifdef LINK_SCREEN_SOURCE
void updateSessionBeacon(struct LinkSession *session, s32 reset);
void drawLinkStatusRow(struct LinkSession *session, s32 reset);
u8 readSessionLinkPacket(struct LinkSession *session);
#else
void updateSessionBeacon(); /* (struct LinkSession *session, s32 reset) */
void drawLinkStatusRow(); /* (struct LinkSession *session, s32 reset) */
u8 readSessionLinkPacket(); /* (struct LinkSession *session) */
#endif
void showMainLinkIcon(s32 palette, u16 unk12);
void freeLinkScreenFonts(void);
void loadLinkScreenFonts(void);
void clearLinkScreens(void);
void printLinkSystemText(struct LinkSession *session, s32 show);
s32 freeMainLinkIcon(void);
s32 freeSubLinkIcon(void);
void updateLocalLinkIcons(void);
void showSubLinkIcon(s32 palette, u16 unk12);
void closeLinkList(struct LinkSession *session);
#ifdef LINK_SCREEN_SOURCE
void onLinkListButton(s16 touched, s16 cursor, struct ButtonGroup *group);
#else
void onLinkListButton();
#endif
void openLinkList(struct LinkSession *session);

#endif /* LINK_LINK_SCREEN_H */
