#ifndef MENUS_DIGIMON_GUIDE_OPEN_H
#define MENUS_DIGIMON_GUIDE_OPEN_H

/* The Digimon guide's leaving for the status screen and coming back, and its
 * opening (openDigimonGuide). */

#include "types.h"

struct DigimonGuide;

void func_ov006_0229e2d0(struct DigimonGuide *guide);
void restoreDigimonGuide(void);
void openDigimonGuide(void);

extern u32 data_ov006_0229f570[6]; /* cleared by openDigimonGuide */

extern struct DigimonGuide *DIGIMON_GUIDE;
extern s16 data_ov006_0229f524; /* the guide's BG3 scroll, read by func_ov006_0229ccdc and func_ov006_0229801c */
extern s16 data_ov006_0229f52c; /* the guide's BG3 scroll x */
extern s16 data_ov006_0229f528; /* positions the guide places sprites by, slid by func_ov006_0229801c */
extern s16 data_ov006_0229f530;
extern s16 data_ov006_0229f534;
extern s16 data_ov006_0229f538;
extern u16 *data_ov006_0229f548;

#endif /* MENUS_DIGIMON_GUIDE_OPEN_H */
