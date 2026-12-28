#ifndef MENUS_DIGICONVERT_DIGICONVERT_VIEW_H
#define MENUS_DIGICONVERT_DIGICONVERT_VIEW_H

/* The Digiconvert screen's windows, scroll bar and lists. */

#include "engine/data.h"
#include "types.h"

extern u8 data_021168a0[];
extern u8 data_021168c0[];

struct Digiconvert;

void updateConvertPreviewStatus(struct Digiconvert *digiconvert);
void drawConvertStatusPreview(struct Digiconvert *digiconvert);
void drawConvertPreviewRect(struct Digiconvert *digiconvert, s32 mode);

void freeDigiconvertLists(struct Digiconvert *digiconvert);
void freeDigiconvertScrollBar(struct Digiconvert *digiconvert);
void freeDigiconvertFonts(void);
void loadDigiconvertFonts(void);
void freeConvertDial(struct Digiconvert *digiconvert);
void createDigiconvertScrollBar(struct Digiconvert *digiconvert);
void createConvertDial(struct Digiconvert *digiconvert);
void openConvertPromptWindow(s16 x, s16 y);
void openConvertMessageWindow(s16 x, s16 y);
void openConvertListWindow(s16 x, s16 y);
void createDigiconvertLists(struct Digiconvert *digiconvert);

#endif /* MENUS_DIGICONVERT_DIGICONVERT_VIEW_H */
