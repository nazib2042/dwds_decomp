#ifndef MENUS_DIGIMON_GUIDE_LIST_H
#define MENUS_DIGIMON_GUIDE_LIST_H

/* The Digimon guide's list: its rows and their buttons, and the arrows and
 * page buttons that scroll it. */

#include "types.h"

struct ButtonGroup;
struct DigimonGuide;

void func_ov006_0229ac6c(struct DigimonGuide *guide);
void func_ov006_0229b2ec(struct DigimonGuide *guide);
void func_ov006_0229ae8c(struct DigimonGuide *guide);
void func_ov006_0229b1c8(struct DigimonGuide *guide);
void func_ov006_0229ad58(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0229afb4(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0229b29c(struct DigimonGuide *guide);
void func_ov006_0229ac94(struct DigimonGuide *guide);
void func_ov006_0229aec4(struct DigimonGuide *guide);
void func_ov006_0229b1f0(struct DigimonGuide *guide);

extern s16 data_ov006_0229f2ec[2 * 4]; /* x, y, width and height of each button */
extern s16 data_ov006_0229f2fc[2 * 4]; /* x, y, width and height of each button */
extern s16 data_ov006_0229f32c[]; /* the guide list's text positions */

extern u32 data_ov006_0229f610[8]; /* the sprites of the guide's rows */
extern struct WindowImage data_ov006_0229f810[8]; /* the guide list's rows' images */
extern s16 data_ov006_0229f3ac[8 * 4]; /* x, y, width and height of each button */

#endif /* MENUS_DIGIMON_GUIDE_LIST_H */
