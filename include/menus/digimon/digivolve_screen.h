#ifndef MENUS_DIGIMON_DIGIVOLVE_SCREEN_H
#define MENUS_DIGIMON_DIGIVOLVE_SCREEN_H

/* The trait learning and digivolution screens: the trait learning menu, the
 * digivolution screen's tree, preview, texts, task and data. */

#include "engine/data.h"
#include "types.h"

struct LearnTraitMenu;
struct Digimon;
struct DigivolveScreen;
struct DigivolveStatViewParams;
struct DigivolvePanelParams;
struct ButtonGroup;
struct DigimonHistory;

void uploadLearnTraitBackgrounds(struct LearnTraitMenu *menu);
void showLearnTraitChoiceDisplays(struct LearnTraitMenu *menu);
void closeLearnTraitChoiceDisplays(struct LearnTraitMenu *menu);
void openLearnTraitSlotButtons(struct LearnTraitMenu *menu);
void clearLearnTraitScreenBuffers(void);
void unloadLearnTraitMenuFonts(void);
void loadLearnTraitMenuFonts(void);
void freeLearnTraitMenuBgs(struct LearnTraitMenu *menu);
void loadLearnTraitMenuBgs(struct LearnTraitMenu *menu);
void closeLearnTraitSlotButtons(struct LearnTraitMenu *menu);
void resumeLearnTraitChoice(struct LearnTraitMenu *menu);
void pauseLearnTraitChoiceForMessage(struct LearnTraitMenu *menu);
void tickLearnTraitMenu(void);

extern const s16 data_ov006_0229f2a0[5 * 4]; /* x, y, width and height of each of the five slot buttons */

u8 isLearnTraitMenuClosed(void);
void closeLearnTraitMenu(struct LearnTraitMenu *menu);
void onLearnTraitMenuEnd(void);
void clearDigivolveTextModeFlag(s32 mode);
void setDigivolveTextModeFlag(s32 mode);
u8 createDigivolveScreenWindow(s32 index, s32 flags, s16 x, s16 y);
void resetDigivolveWindowFrames(void);
void drawDigivolveStatPanels(void);
s32 loadSubWindowFrame00InSlot(s8 slot, s32 palette);
s32 loadMainWindowFrame00InSlot(s8 slot, s32 palette);
void unloadSubWindowFrame00(void);
void unloadMainWindowFrame00(void);
void openLearnTraitMenu(struct Digimon *digimon, s16 id);
void freeDigivolvePanelSprite(s16 index);
void redrawDigivolvePanelWindow(s16 index);
void showDigivolvePanel(s32 index, struct DigivolvePanelParams *params);
void updateDigivolveStatViews(void);

extern s8 SUB_WINDOW_FRAME00_SLOT; /* the slot of the sub screen's m_win00 window frame, -1 for none */
extern s8 MAIN_WINDOW_FRAME00_SLOT; /* and the main screen's */
extern const s16 data_ov006_0229f288[3 * 4]; /* four s16 per window layout: x, y offset, width and height in tiles */

extern struct LearnTraitMenu *LEARN_TRAIT_MENU;

void drawDigivolveConditions(struct DigivolveScreen *screen);
u16 *formatDigivolveConditionText(struct DigivolveScreen *screen, s32 index);
void clearDigivolvePreviewText(struct DigivolveScreen *screen);
void drawDigivolveHeaderText(void);
void setupDigivolveStatView(s32 index, struct DigivolveStatViewParams *params);
void updateDigivolveStatNumbers(s16 index, struct Digimon *digimon);

void setupDigivolveStatusViews(struct DigivolveScreen *screen);
void showDigivolveSelectedForm(struct DigivolveScreen *screen);
void updateDigivolvePanelAttachments(struct DigivolveScreen *screen);
void showDigivolveComparisonPanels(struct DigivolveScreen *screen, s32 degenerate);

void layoutDigivolveTree(struct DigivolveScreen *screen);
s32 meetsDigivolveCondition(struct DigivolveScreen *screen, s16 index);
s32 meetsAllDigivolveConditions(struct DigivolveScreen *screen);
u8 canDigivolveToSelectedForm(struct DigivolveScreen *screen);
void redrawDigivolveSelectedName(struct DigivolveScreen *screen);
void hideDigivolveSelectedName(struct DigivolveScreen *screen);
void drawDigivolveSelectedName(struct DigivolveScreen *screen);
s32 canDigivolveBack(struct DigivolveScreen *screen);
void scrollDigivolveTreeToSelection(struct DigivolveScreen *screen);
s32 getDigivolveSelectedActorGroup(struct DigivolveScreen *screen);

extern const struct DigivolveOffsets data_ov006_0229f260;

void createDigivolveNextSprites(struct DigivolveScreen *screen);
void createDigivolveStageSprites(struct DigivolveScreen *screen);
void createDigivolveNextIconSprites(struct DigivolveScreen *screen);
void layoutDigivolveHistoryForms(struct DigivolveScreen *screen, s32 resetSelection);
void layoutDigivolveNextColumn(struct DigivolveScreen *screen);
void removeAllDigivolveNextActors(struct DigivolveScreen *screen);
void removeDigivolveNextActorsAfterStage(struct DigivolveScreen *screen, s32 stage);

extern const struct DigivolveNextOffsets data_ov006_0229f254;
extern const struct DigivolveOffsets data_ov006_0229f274;

struct DigimonHistory *getDigivolveHistoryRecord(struct DigivolveScreen *screen);
void handleDegenerateAnswer(struct DigivolveScreen *screen);
void askDegenerate(struct DigivolveScreen *screen);
void handleDigivolveAnswer(struct DigivolveScreen *screen);
void askDigivolve(struct DigivolveScreen *screen);
void handleDigivolveMenuButtons(s16 touched, s16 cursor, struct ButtonGroup *group);
void rebuildDigivolveMenuButtons(struct DigivolveScreen *screen);
void closeDigivolveMenuButtons(struct DigivolveScreen *screen);
void createDigivolveMenuSprites(struct DigivolveScreen *screen);
void handleDigivolveTreeButtons(s16 touched, s16 cursor, struct ButtonGroup *group);
void resumeDigivolveTreeButtons(struct DigivolveScreen *screen);
void pauseDigivolveTreeButtons(struct DigivolveScreen *screen);
void rebuildDigivolveTreeButtons(struct DigivolveScreen *screen);
void closeDigivolveTreeButtons(struct DigivolveScreen *screen);
u8 canPickDigivolveForm(struct DigivolveScreen *screen);
void freeDigivolveMenuSprites(struct DigivolveScreen *screen);
void createDigivolveHistoryLinks(struct DigivolveScreen *screen);
void updateDigivolveNextForms(struct DigivolveScreen *screen);
void showDigivolveNextColumnForms(struct DigivolveScreen *screen);
void copyDigivolveHistoryForms(struct DigivolveScreen *screen);
void copyDigivolveNextForms(s32 *next, s32 species);
void layoutDigivolveMenuChoices(struct DigivolveScreen *screen);
void tickDigivolveScreen(void);

extern const struct DigivolveMenuKinds data_ov006_0229f240;
extern const u16 data_ov006_0229f248[5];

void uploadDigivolveBackgrounds(struct DigivolveScreen *screen);
void clearDigivolveMainScreen(void);
void clearDigivolveScreens(void);
void unloadDigivolveScreenFonts(void);
void loadDigivolveScreenFonts(void);
void loadDigivolveScreenBgs(struct DigivolveScreen *screen);
void onDigivolveScreenEnd(void);
u8 isDigivolveScreenClosed(void);
void freeDigivolveMainBgs(struct DigivolveScreen *screen);
void freeDigivolveScreenBgs(struct DigivolveScreen *screen);
void freeDigivolveScreenKeepingTree(struct DigivolveScreen *screen);
void closeDigivolveScreen(struct DigivolveScreen *screen);
void restoreDigivolveScreen(void);
void openDigivolveScreen(struct Digimon *digimon);

extern struct DigivolveScreen *DIGIVOLVE_SCREEN;

#endif /* MENUS_DIGIMON_DIGIVOLVE_SCREEN_H */
