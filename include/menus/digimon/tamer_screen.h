#ifndef MENUS_DIGIMON_TAMER_SCREEN_H
#define MENUS_DIGIMON_TAMER_SCREEN_H

/* The Tamer screen, the field menu's "Check info for <name>": its task, its
 * three buttons and its backgrounds. */

#include "types.h"

struct TamerScreen;
struct ButtonGroup;

extern s32 TAMER_SCREEN_TASK_ID;
extern const s16 data_ov006_0229ef60[3 * 4];

void handleTamerButtonChoice(s16 button, s16 cursor, struct ButtonGroup *group);
void createTamerButtons(struct TamerScreen *screen);
void clearTamerScreenBuffers(void);
void setupTamerScreenGraphics(struct TamerScreen *screen);
void freeTamerScreenBgs(struct TamerScreen *screen);
void tickTamerScreen(void);
void openTamerScreen(void);
u8 isTamerScreenClosed(void);
void closeTamerScreen(struct TamerScreen *screen);
void removeTamerButtons(struct TamerScreen *screen);

extern struct TamerScreen *TAMER_SCREEN;
extern struct BgGraphics data_ov006_0229f428;
extern struct BgGraphics data_ov006_0229f440;
extern struct BgGraphics data_ov006_0229f470;
extern struct BgGraphics data_ov006_0229f4a0;
extern struct BgGraphics data_ov006_0229f458;
extern struct BgGraphics data_ov006_0229f488;

#endif /* MENUS_DIGIMON_TAMER_SCREEN_H */
