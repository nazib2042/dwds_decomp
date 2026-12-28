#ifndef BATTLE_BATTLE_MODE_LINK_SETUP_H
#define BATTLE_BATTLE_MODE_LINK_SETUP_H

/* The link battle's preparation: the party screen and the options screen, each
 * DS sending the other its state, party and option. */

#include "types.h"

struct LinkSetupTask;
struct TextWindow;
struct WindowLayout;

BOOL readFileAsync(void *dest, const char *path);
void waitForLinkOption(struct LinkSetupTask *task);
void showLinkOptionsScreen(struct LinkSetupTask *task);
void waitForLinkParty(struct LinkSetupTask *task);
void hideCursorDigimonPreview(struct LinkSetupTask *task);
void clearPartySlotFrame(void);
void showLinkPartyScreen(struct LinkSetupTask *task);
void copyLinkWindowLayout(struct WindowLayout *layout, struct TextWindow *window);
void tickLinkSetupTask(void);
void finishLinkSetup(struct LinkSetupTask *task);
void closeLinkOptionsScreen(struct LinkSetupTask *task);
void initLinkOptionsScreen(struct LinkSetupTask *task);
void closeLinkPartyScreen(struct LinkSetupTask *task);
void updateCursorDigimonPreview(struct LinkSetupTask *task);
void arrangeLinkParty(struct LinkSetupTask *task);
void buildLinkPartyData(struct LinkSetupTask *task);
void drawPartySlotFrame(u8 slot);
void initLinkPartyScreen(struct LinkSetupTask *task);
u8 receiveLinkSetupPacket(struct LinkSetupTask *task);
void chooseLinkOption(struct LinkSetupTask *task);
void showOptionLinkLost(struct LinkSetupTask *task);
void showPartyLinkLost(struct LinkSetupTask *task);
void updateHeldDigimonFlash(struct LinkSetupTask *task);
void sendLinkSetupPacket(struct LinkSetupTask *task);

extern struct BattleBg data_ov002_022624d8;
extern struct LinkBg data_ov002_022626f4[4];
extern struct LinkBg data_ov002_02262f74[4];
extern struct LinkBgSource data_ov002_0225a5d4[2]; /* the party screen's, sub screen */
extern struct LinkBgSource data_ov002_0225a5ec[2]; /* the options screen's, main screen */
extern struct LinkBgSource data_ov002_0225a604[2]; /* the options screen's, sub screen */
extern struct LinkBgSource data_ov002_0225a63c[3]; /* the party screen's, main screen */
extern u8 data_ov002_0225a5c0; /* frames before the X button works again */
extern struct TouchRect data_ov002_0225a5c4[1];  /* the party screen's OK button */
extern struct TouchRect data_ov002_0225a710[10]; /* the party slots, the last two unused */
extern u8 LINK_SETUP_RESULT;
extern struct TouchRect data_ov002_0225a5cc[1];
extern struct TouchRect data_ov002_0225a61c[4];
extern struct WindowLayout data_ov002_0225a660;
extern struct WindowLayout data_ov002_0225a68c;
extern struct WindowLayout data_ov002_0225a6b8;
extern struct WindowLayout data_ov002_0225a6e4;

#endif /* BATTLE_BATTLE_MODE_LINK_SETUP_H */
