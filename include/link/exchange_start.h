#ifndef LINK_EXCHANGE_START_H
#define LINK_EXCHANGE_START_H

/* Starting the trade exchange and drawing its Wi-Fi friend list rows. */

#include "engine/data.h"
#include "link/link_session.h"
#include "types.h"

extern u8 data_021b77dc[];
extern u16 data_0211695c[];
extern u16 data_02116968[];
extern u16 data_02116984[];

void drawExchangeFriendRow(struct LinkSession *session, s32 index, s32 *state);
s32 findPartnerFriendIndex();
void copyExchangePartnerRow(struct WifiData *wifi, s32 unk1, s32 unk2, s32 friendData, void *dest);
void resetExchangeGlobals(void);
void startTradeExchange(void);

#endif /* LINK_EXCHANGE_START_H */
