#ifndef MENUS_DIGIMON_LEARN_TRAIT_MENU_OPEN_H
#define MENUS_DIGIMON_LEARN_TRAIT_MENU_OPEN_H

/* The trait learning menu's opening and closing; for the digivolution screen,
 * the m_win00 window frames, the text drawing flags, its windows
 * (func_ov006_022903a8) and the drawing of func_ov006_022905dc. */

#include "types.h"

struct Digimon;
struct LearnTraitMenu;

u8 isLearnTraitMenuClosed(void);
void closeLearnTraitMenu(struct LearnTraitMenu *menu);
void onLearnTraitMenuEnd(void);
void func_ov006_02290300(s32 mode);
void func_ov006_02290354(s32 mode);
u8 func_ov006_022903a8(s32 index, s32 flags, s16 x, s16 y);
void func_ov006_022905bc(void);
void func_ov006_022905dc(void);
s32 loadSubWindowFrame00InSlot(s8 slot, s32 palette);
s32 loadMainWindowFrame00InSlot(s8 slot, s32 palette);
void unloadSubWindowFrame00(void);
void unloadMainWindowFrame00(void);
void openLearnTraitMenu(struct Digimon *digimon, s16 id);

extern s8 SUB_WINDOW_FRAME00_SLOT; /* the slot of the sub screen's m_win00 window frame, -1 for none */
extern s8 MAIN_WINDOW_FRAME00_SLOT; /* and the main screen's */
extern s16 data_ov006_0229f288[]; /* four s16 per window layout: x, y offset, width and height in tiles */

extern struct LearnTraitMenu *LEARN_TRAIT_MENU;

#endif /* MENUS_DIGIMON_LEARN_TRAIT_MENU_OPEN_H */
