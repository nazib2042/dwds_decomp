#ifndef MENUS_WIDGETS_DIGIMON_DETAIL_H
#define MENUS_WIDGETS_DIGIMON_DETAIL_H

#include "engine/data.h"
#include "types.h"

extern struct DigimonDetail DIGIMON_DETAILS[DIGIMON_DETAIL_COUNT];

/* The Digimon details displays (struct DigimonDetail). */

struct Digimon;
struct Params02059d8c;

void func_02059c50(s16 index);
s32 func_02059d84(void);
void func_02059acc(s16 index, s16 unkCC, s16 unkCE, s16 unkD0, u16 unkD2, u16 unkD4);
void drawDigimonDetail(s16 index, struct Params02059d8c *params);
void setDigimonDetailDigimon(s16 index, struct Digimon *digimon);
void freeDigimonDetailSprites(s16 index);

#endif /* MENUS_WIDGETS_DIGIMON_DETAIL_H */
