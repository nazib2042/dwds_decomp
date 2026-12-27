#ifndef MENUS_DIGIMON_GUIDE_SLIDES_H
#define MENUS_DIGIMON_GUIDE_SLIDES_H

/* The Digimon guide's slides and sprites: the values func_ov006_02297f58
 * moves, the main screen's sprites 6 to 9 that slide in and the sub screen's
 * sprites 3 to 11. */

#include "types.h"

struct DigimonGuide;

void func_ov006_02298298(void);
s32 func_ov006_02297f58(s32 index);
void func_ov006_02297d74(u16 number, s16 x, s16 y, s16 tile, u8 window);
void func_ov006_02298314(void);
void func_ov006_02298390(void);
void func_ov006_02298568(void);
void func_ov006_02298180(struct DigimonGuide *guide);
void func_ov006_0229801c(s32 index, s16 *value, s16 end, s16 step);
u8 func_ov006_02298054(void);

extern s16 data_ov006_0229f550[8]; /* the slides of func_ov006_0229801c: where each ends */
extern s16 data_ov006_0229f560[8]; /* and its step */
extern s16 *data_ov006_0229f5d0[8]; /* and the value it moves */

#endif /* MENUS_DIGIMON_GUIDE_SLIDES_H */
