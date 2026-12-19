#ifndef MENUS_DIGIMON_DIGIVOLVE_PREVIEW_H
#define MENUS_DIGIMON_DIGIVOLVE_PREVIEW_H

/* The digivolution screen's status windows: the preview of the form selected,
 * and the sprites and actors kept on the windows. */

#include "types.h"

struct DigivolveScreen;

void func_ov006_02292ff8(struct DigivolveScreen *screen);
void func_ov006_02292dcc(struct DigivolveScreen *screen);
void func_ov006_02292be4(struct DigivolveScreen *screen);
void func_ov006_022928f0(struct DigivolveScreen *screen, s32 degenerate);

#endif /* MENUS_DIGIMON_DIGIVOLVE_PREVIEW_H */
