#ifndef LINK_LINK_STATUS_H
#define LINK_LINK_STATUS_H

/* The link session's status rows and partner rows, and its exchange and
 * save messages. */

#include "link/link_session.h"
#include "types.h"

/* The last drawn names of the partner rows: the first twelve bytes of the
 * row of each mode, cached so a row is redrawn only when its name changes. */
extern u16 data_0213574c[6]; /* battle */
extern u16 data_02135758[6]; /* Wi-Fi */
extern u16 data_02135764[6]; /* trade */
extern u16 data_02135770[6]; /* training */
extern u16 data_0213577c[6]; /* matching */

/* The placeholder text of the empty battle row's third column. */
extern u16 data_02116974[];

void drawBattleStatusRow(struct LinkSession *session, s32 index, s32 *state);
void drawMatchingStatusRow(struct LinkSession *session, s32 index, s32 *state);
void drawTrainingStatusRow(struct LinkSession *session, s32 index, s32 *state);
void drawTradeStatusRow(struct LinkSession *session, s32 index, s32 *state);
void drawWifiPartnerRow(struct LinkSession *session, s32 index, s32 *state);
void drawBattlePartnerRow(struct LinkSession *session, s32 index, s32 *state);
void drawMatchingPartnerRow(struct LinkSession *session, s32 index, s32 *state);
void drawTrainingPartnerRow(struct LinkSession *session, s32 index, s32 *state);
void drawTradePartnerRow(struct LinkSession *session, s32 index, s32 *state);
void stepBattleLinkExchange(struct LinkSession *session);
void stepLinkSaveAndLeavePrompt(struct LinkSession *session);

#endif /* LINK_LINK_STATUS_H */
