#ifndef MENUS_DIGIMON_STATUS_SCREEN_H
#define MENUS_DIGIMON_STATUS_SCREEN_H

/* The status screen: its pages, technique buttons, graphics, fonts, task and
 * data. */

#include "engine/data.h"
#include "types.h"

struct StatusScreen;
struct ButtonGroup;
struct LearnTraitMenu;
struct TextWindow;

void func_ov006_0228cb14(struct StatusScreen *screen);
void func_ov006_0228cbc0(struct StatusScreen *screen);
void func_ov006_0228caf4(void);
void func_ov006_0228ce30(struct StatusScreen *screen);
void tickStatusScreen(void);
void func_ov006_0228cc70(void);
void unloadStatusScreenFonts(void);
void loadStatusScreenFonts(void);
void func_ov006_0228cd80(void);
void freeStatusScreenBgs(struct StatusScreen *screen);
void loadStatusScreenBgs(void);

extern struct BgGraphics data_ov006_0229f4cc;
extern struct BgGraphics data_ov006_0229f4e4;
extern struct BgGraphics data_ov006_0229f4fc;

u8 func_ov006_0228c2ec(struct StatusScreen *screen);
void func_ov006_0228ca34(struct StatusScreen *screen);
void func_ov006_0228ca14(void);
void func_ov006_0228c960(struct StatusScreen *screen);
void func_ov006_0228c940(void);
void func_ov006_0228c780(struct StatusScreen *screen);
void func_ov006_0228c740(void);
void func_ov006_0228c660(struct StatusScreen *screen);
void func_ov006_0228c630(void);
void func_ov006_0228c378(struct StatusScreen *screen);
void func_ov006_0228c358(struct StatusScreen *screen);
void func_ov006_0228c308(struct StatusScreen *screen);

extern const s16 data_ov006_0229f1e8[5 * 4]; /* x, y, width and height of each button */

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
BOOL isRectTappedInclusive(s32 x, s32 y, s32 width, s32 height);
void closeStatusTechniqueButtons(struct StatusScreen *screen);
void func_ov006_0228b468(s16 touched, s16 cursor, struct ButtonGroup *group);
void openStatusTechniqueButtons(struct StatusScreen *screen);
void func_ov006_0228b8bc(s16 touched, s16 cursor, struct ButtonGroup *group);
extern const s16 data_ov006_0229f210[6 * 4]; /* x, y, width and height of each button */

#endif /* MENUS_DIGIMON_STATUS_SCREEN_H */
