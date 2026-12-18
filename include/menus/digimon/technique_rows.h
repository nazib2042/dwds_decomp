#ifndef MENUS_DIGIMON_TECHNIQUE_ROWS_H
#define MENUS_DIGIMON_TECHNIQUE_ROWS_H

/* The Digimon menu's rows of techniques. */

#include "types.h"

struct ButtonGroup;
struct DigimonMenu;

void func_ov006_022859a4(s16 button, s16 cursor, struct ButtonGroup *group);
void openTechniqueRows(struct DigimonMenu *menu);
void closeTechniqueRows(struct DigimonMenu *menu);

#endif /* MENUS_DIGIMON_TECHNIQUE_ROWS_H */
