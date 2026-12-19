#ifndef MENUS_DIGIMON_DIGIVOLVE_TEXTS_H
#define MENUS_DIGIMON_DIGIVOLVE_TEXTS_H

/* The digivolution screen's texts: its help line and what its status windows
 * show. */

#include "types.h"

struct Digimon;
struct DigivolveScreen;
struct DigivolveStatViewParams;

void func_ov006_02292494(struct DigivolveScreen *screen);
u16 *func_ov006_02291e78(struct DigivolveScreen *screen, s32 index);
void func_ov006_02291d78(struct DigivolveScreen *screen);
void func_ov006_02291c84(void);
void func_ov006_02291910(s32 index, struct DigivolveStatViewParams *params);
void func_ov006_02291814(s16 index, struct Digimon *digimon);

#endif /* MENUS_DIGIMON_DIGIVOLVE_TEXTS_H */
