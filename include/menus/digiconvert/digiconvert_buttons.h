#ifndef MENUS_DIGICONVERT_DIGICONVERT_BUTTONS_H
#define MENUS_DIGICONVERT_DIGICONVERT_BUTTONS_H

/* The Digiconvert screen's buttons and messages. */

#include "types.h"

struct ButtonGroup;
struct Digiconvert;

void hideConvertStatus(void);
void closeDigiconvertButtons(struct Digiconvert *digiconvert);
void freeDigiconvertArrows(struct Digiconvert *digiconvert);
void closeScanTooLowMessage(struct Digiconvert *digiconvert);
void closeBefriendLimitMessage(struct Digiconvert *digiconvert);
void closeDigiconvertPrompt(struct Digiconvert *digiconvert);
void handleConvertRowButtons(s16 button, s16 cursor, struct ButtonGroup *group);
void createConvertListButtons(struct Digiconvert *digiconvert);
void createDigiconvertArrows(struct Digiconvert *digiconvert);
void showScanTooLowMessage(struct Digiconvert *digiconvert);
void showBefriendLimitMessage(struct Digiconvert *digiconvert);
void showDigiconvertPrompt(struct Digiconvert *digiconvert);

#endif /* MENUS_DIGICONVERT_DIGICONVERT_BUTTONS_H */
