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

void func_0206b480(struct LinkSession *session, s32 index, s32 *state);
void func_0206b8a0(struct LinkSession *session, s32 index, s32 *state);
void func_0206bd24(struct LinkSession *session, s32 index, s32 *state);
void func_0206c0a4(struct LinkSession *session, s32 index, s32 *state);
void func_0206c590(struct LinkSession *session, s32 index, s32 *state);
void func_0206c8cc(struct LinkSession *session, s32 index, s32 *state);
void func_0206ccac(struct LinkSession *session, s32 index, s32 *state);
void func_0206d158(struct LinkSession *session, s32 index, s32 *state);
void func_0206d5d0(struct LinkSession *session, s32 index, s32 *state);
void func_0206da48(struct LinkSession *session);
void func_0206e160(struct LinkSession *session);

#endif /* LINK_LINK_STATUS_H */
