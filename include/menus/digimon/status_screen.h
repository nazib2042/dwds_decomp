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

void showStatusDigimonDetail(struct StatusScreen *screen);
void drawStatusBattleCharacter(struct StatusScreen *screen);
void closeStatusDigimonDetail(void);
void uploadStatusScreenBackgrounds(struct StatusScreen *screen);
void tickStatusScreen(void);
void redrawStatusBattleCharacter(void);
void unloadStatusScreenFonts(void);
void loadStatusScreenFonts(void);
void clearStatusScreenBuffers(void);
void freeStatusScreenBgs(struct StatusScreen *screen);
void loadStatusScreenBgs(void);

extern struct BgGraphics data_ov006_0229f4cc;
extern struct BgGraphics data_ov006_0229f4e4;
extern struct BgGraphics data_ov006_0229f4fc;

u8 isStatusButtonGroupClosed(struct StatusScreen *screen);
void showStatusSummaryStatus(struct StatusScreen *screen);
void closeStatusSummaryStatus(void);
void showStatusMovePageStatus(struct StatusScreen *screen);
void closeStatusMovePageStatus(void);
void showStatusAbilityWidgets(struct StatusScreen *screen);
void closeStatusAbilityWidgets(void);
void showStatusMoveWidgets(struct StatusScreen *screen);
void closeStatusMoveWidgets(void);
void createStatusTechniqueCircle(struct StatusScreen *screen);
void triggerStatusTechniqueCircleClose(struct StatusScreen *screen);
void closeStatusTechniqueCircle(struct StatusScreen *screen);

extern const s16 data_ov006_0229f1e8[5 * 4]; /* x, y, width and height of each button */

u8 isStatusScreenClosed(void);
void onStatusScreenEnd(void);
void finishLearnTraitMessage(struct LearnTraitMenu *menu, s16 state0, s16 state1);
void askDeleteTraitWhenFull(void);
void askCancelLearnTrait(struct LearnTraitMenu *menu);
void askUnableLearnTrait(struct LearnTraitMenu *menu);
void askReplaceTraitForLearn(struct LearnTraitMenu *menu);
void openStatusScreen(s32 species);
void destroyStatusScreen(struct StatusScreen *screen);
void drawStatusAbilityName(struct TextWindow *text, s16 ability, u8 window, s16 x, s16 y, u16 tiles, u16 bg, u16 flags);
void handleLearnTraitSlotButtons(s16 touched, s16 cursor, struct ButtonGroup *group);

extern struct StatusScreen *STATUS_SCREEN;
extern s32 STATUS_SCREEN_TASK_ID;
BOOL isRectTappedInclusive(s32 x, s32 y, s32 width, s32 height);
void closeStatusTechniqueButtons(struct StatusScreen *screen);
void handleStatusTechniqueButton(s16 touched, s16 cursor, struct ButtonGroup *group);
void openStatusTechniqueButtons(struct StatusScreen *screen);
void handleStatusTechniqueCircleButtons(s16 touched, s16 cursor, struct ButtonGroup *group);
extern const s16 data_ov006_0229f210[6 * 4]; /* x, y, width and height of each button */

#endif /* MENUS_DIGIMON_STATUS_SCREEN_H */
