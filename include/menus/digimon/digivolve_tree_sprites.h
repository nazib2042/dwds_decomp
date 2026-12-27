#ifndef MENUS_DIGIMON_DIGIVOLVE_TREE_SPRITES_H
#define MENUS_DIGIMON_DIGIVOLVE_TREE_SPRITES_H

/* The digivolution screen's tree actors and sprites: the forms' actors and the
 * stage sprites. */

#include "types.h"

struct DigivolveScreen;

void func_ov006_02294510(struct DigivolveScreen *screen);
void func_ov006_02294440(struct DigivolveScreen *screen);
void func_ov006_0229434c(struct DigivolveScreen *screen);
void func_ov006_022941ac(struct DigivolveScreen *screen, s32 resetSelection);
void func_ov006_02293f48(struct DigivolveScreen *screen);
void func_ov006_02293ea0(struct DigivolveScreen *screen);
void func_ov006_02293dd8(struct DigivolveScreen *screen, s32 stage);

extern struct DigivolveNextOffsets data_ov006_0229f254;
extern struct DigivolveOffsets data_ov006_0229f274;

#endif /* MENUS_DIGIMON_DIGIVOLVE_TREE_SPRITES_H */
