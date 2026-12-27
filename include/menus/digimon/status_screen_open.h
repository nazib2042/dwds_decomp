#ifndef MENUS_DIGIMON_STATUS_SCREEN_OPEN_H
#define MENUS_DIGIMON_STATUS_SCREEN_OPEN_H

/* The status screen's opening and end, and the trait learning menu's questions
 * (FARM_TEXTS's 0x74 to 0x77) and the callback of its buttons. */

#include "types.h"

struct ButtonGroup;
struct LearnTraitMenu;
struct StatusScreen;
struct TextWindow;

u8 isStatusScreenClosed(void);
void onStatusScreenEnd(void);
void func_ov006_0228e550(struct LearnTraitMenu *menu, s16 state0, s16 state1);
void func_ov006_0228e690(void);
void func_ov006_0228e590(struct LearnTraitMenu *menu);
void func_ov006_0228e648(struct LearnTraitMenu *menu);
void func_ov006_0228e5d8(struct LearnTraitMenu *menu);
void openStatusScreen(s32 species);
void func_ov006_0228e290(struct StatusScreen *screen);
void func_ov006_0228e418(struct TextWindow *text, s16 ability, u8 window, s16 x, s16 y, u16 tiles, u16 bg, u16 flags);
void func_ov006_0228e6c4(s16 touched, s16 cursor, struct ButtonGroup *group);

extern struct StatusScreen *STATUS_SCREEN;
extern s32 STATUS_SCREEN_TASK_ID;

#endif /* MENUS_DIGIMON_STATUS_SCREEN_OPEN_H */
