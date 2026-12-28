#ifndef MENUS_DIGICONVERT_DIGICONVERT_H
#define MENUS_DIGICONVERT_DIGICONVERT_H

/* The Digiconvert screen's task and backgrounds. */

#include "types.h"

struct Digiconvert;

void clearDigiconvertScreens(void);
void freeDigiconvertBgs(struct Digiconvert *digiconvert);
void loadDigiconvertBgs(struct Digiconvert *digiconvert);
void tickDigiconvert(void);
void loadDigiconvertBackground(void);
void freeDigiconvertBackground(void);
void uploadDigiconvertBackgrounds(struct Digiconvert *digiconvert);
void layoutDialPreviewSprites(struct Digiconvert *digiconvert);
void updateDialListOrder(struct Digiconvert *digiconvert);

#endif /* MENUS_DIGICONVERT_DIGICONVERT_H */
