#ifndef MENUS_DIGIMON_GUIDE_SLIDES_H
#define MENUS_DIGIMON_GUIDE_SLIDES_H

/* The Digimon guide's slides and sprites: the values stepGuideSlide
 * moves, the main screen's sprites 6 to 9 that slide in and the sub screen's
 * sprites 3 to 11. */

#include "types.h"

struct DigimonGuide;

void hideGuideSubSprites(void);
s32 stepGuideSlide(s32 index);
void drawGuideRowNumber(u16 number, s16 x, s16 y, s16 tile, u8 window);
void showGuideSubSprites(void);
void createGuideSubSprites(void);
void freeGuideSlideSprites(void);
void setGuideSpeciesCountDigits(struct DigimonGuide *guide);
void setupGuideSlide(s32 index, s16 *value, s16 end, s16 step);
u8 stepGuideSlideSprites(void);

extern s16 data_ov006_0229f550[8]; /* the slides of setupGuideSlide: where each ends */
extern s16 data_ov006_0229f560[8]; /* and its step */
extern s16 *data_ov006_0229f5d0[8]; /* and the value it moves */

#endif /* MENUS_DIGIMON_GUIDE_SLIDES_H */
