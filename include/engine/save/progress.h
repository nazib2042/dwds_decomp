#ifndef ENGINE_SAVE_PROGRESS_H
#define ENGINE_SAVE_PROGRESS_H

/* Save progress: the play time, the link battle records and the family
 * trees. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021da770;
extern s16 data_021da774;
extern struct LinkRecords data_021e0af8;
extern u8 data_02127030[];
extern struct PlayTime PLAY_TIME;

struct Digimon;
struct DigimonAncestor;

void func_0209f9c4(s32 flag);
void func_0209fa00(void);
void func_0209fdf0(struct DigimonAncestor *ancestors);
void func_0209fe44(struct Digimon *digimon);
s16 addLinkLosses(s32 count);
s16 addLinkWins(s32 count);
BOOL func_0209fedc(s32 id);
s16 func_020a000c(void);
s32 func_020a001c(s32 *hours, s32 *minutes, s32 *seconds);
void setPlayTime(s32 hours, s32 minutes, s32 seconds);
void func_020a0130(void);
void func_0209f980(s32 unk20);
void func_0209fc4c(u16 *dest, u8 *src);
void func_0209fc80(u8 *dest, u16 *src);
void func_0209fcb8(struct Digimon *egg, struct Digimon *parentA, u16 *tamerA, struct Digimon *parentB, u16 *tamerB);
void *func_0209fc30(s32 id);
s32 func_0209ff28(void);
s32 func_0209ff8c();

#endif /* ENGINE_SAVE_PROGRESS_H */
