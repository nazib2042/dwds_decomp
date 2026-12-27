#ifndef MENUS_DIGIMON_TAMER_SCREEN_H
#define MENUS_DIGIMON_TAMER_SCREEN_H

/* The Tamer screen, the field menu's "Check info for <name>": its task, its
 * three buttons and its backgrounds. */

#include "types.h"

struct TamerScreen;
struct ButtonGroup;

extern s32 TAMER_SCREEN_TASK_ID;
extern const s16 data_ov006_0229ef60[3 * 4];

void func_ov006_0227bd1c(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0227befc(struct TamerScreen *screen);
void func_ov006_0227c088(void);
void func_ov006_0227c19c(struct TamerScreen *screen);
void freeTamerScreenBgs(struct TamerScreen *screen);
void tickTamerScreen(void);
void openTamerScreen(void);
u8 isTamerScreenClosed(void);
void func_ov006_0227cb7c(struct TamerScreen *screen);
void func_ov006_0227bebc(struct TamerScreen *screen);

extern struct TamerScreen *TAMER_SCREEN;
extern struct BgGraphics data_ov006_0229f428;
extern struct BgGraphics data_ov006_0229f440;
extern struct BgGraphics data_ov006_0229f470;
extern struct BgGraphics data_ov006_0229f4a0;
extern struct BgGraphics data_ov006_0229f458;
extern struct BgGraphics data_ov006_0229f488;

#endif /* MENUS_DIGIMON_TAMER_SCREEN_H */
