#ifndef MENUS_DIGIMON_GUIDE_H
#define MENUS_DIGIMON_GUIDE_H

/* The Digimon guide: its task, lists, tabs, windows, graphics, texts, opening
 * and closing, and their data. */

#include "engine/data.h"
#include "types.h"

struct DigimonGuide;
struct SpeciesData;
struct ButtonGroup;

void startGuideActorWalkOut(void);
void startGuideActorWalkIn(void);
void markGuideCharacterChanged(void);
void placeGuideBattleCharacters(void);
void layoutGuideOrderSprites(struct DigimonGuide *guide);
void updateGuideOrderDial(struct DigimonGuide *guide);
void updateGuideBattleCharacters(struct DigimonGuide *guide);
void tickDigimonGuide(void);

u8 isDigimonGuideClosed(void);
void closeDigimonGuide(struct DigimonGuide *guide);

void freeGuideTexts(void);
void loadGuideTexts(void);
struct SpeciesData *getGuideSpeciesData(s32 species);
void clearGuideSpeciesList(u16 *list);
void clearGuideFontSlots(void);
void copyGuideSpeciesData(struct DigimonGuide *guide);
void sortGuideSpeciesByUnk3(u16 *list);
void sortGuideSpeciesByMeetCount(u16 *list);
void loadGuideFonts(void);
void freeGuideHelpText(void);
void showGuideHelpText(struct DigimonGuide *guide);
void freeGuideShortNameText(void);
void showGuideShortName(struct DigimonGuide *guide);
void freeGuideNameText(void);
void showGuideName(struct DigimonGuide *guide);

extern struct TextWindow data_ov006_0229f630;
extern struct TextWindow data_ov006_0229f658;
extern struct TextWindow data_ov006_0229f680;

void freeGuideDialGraphics(void);
void loadGuideDialGraphics(void);
void clearGuideScreenBuffers(void);
void uploadGuideBackgrounds(void);
void freeGuideBackgroundFiles(void);
void loadGuideBackgroundFiles(void);
void placeGuideScrollAndRowSprites(struct DigimonGuide *guide);
void tickGuideCursorActor(struct DigimonGuide *guide);

extern struct BgGraphics data_ov006_0229f5a0;
extern struct BgGraphics data_ov006_0229f5b8;
extern struct BgGraphics data_ov006_0229f588;
extern s32 GUIDE_MAIN_PALETTE_EFFECT; /* the guide's main screen palette effect */
extern s32 GUIDE_SUB_PALETTE_EFFECT; /* and its sub screen one */

void closeGuideRowButtons(struct DigimonGuide *guide);
void createGuideList(struct DigimonGuide *guide);
void closeGuideScrollArrows(struct DigimonGuide *guide);
void closeGuidePageButtons(struct DigimonGuide *guide);
void handleGuideScrollArrows(s16 button, s16 cursor, struct ButtonGroup *group);
void handleGuidePageButtons(s16 button, s16 cursor, struct ButtonGroup *group);
void freeGuideListRows(struct DigimonGuide *guide);
void createGuideRowButtons(struct DigimonGuide *guide);
void createGuideScrollArrows(struct DigimonGuide *guide);
void createGuidePageButtons(struct DigimonGuide *guide);

extern const s16 data_ov006_0229f2ec[2 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229f2fc[2 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229f32c[8 * 2]; /* the guide list's text positions */

extern u32 data_ov006_0229f610[8]; /* the sprites of the guide's rows */
extern struct WindowImage data_ov006_0229f810[8]; /* the guide list's rows' images */
extern const s16 data_ov006_0229f3ac[8 * 4]; /* x, y, width and height of each button */

void freeGuideBeforeStatusScreen(struct DigimonGuide *guide);
void restoreDigimonGuide(void);
void openDigimonGuide(void);

extern u32 data_ov006_0229f570[6]; /* cleared by openDigimonGuide */

extern struct DigimonGuide *DIGIMON_GUIDE;
extern s16 data_ov006_0229f524; /* the guide's BG3 scroll, read by layoutGuideOrderSprites and setupGuideSlide */
extern s16 data_ov006_0229f52c; /* the guide's BG3 scroll x */
extern s16 data_ov006_0229f528; /* positions the guide places sprites by, slid by setupGuideSlide */
extern s16 data_ov006_0229f530;
extern s16 data_ov006_0229f534;
extern s16 data_ov006_0229f538;
extern u16 *data_ov006_0229f548;

void handleGuideBattleCharacterButton(s16 touched, s16 cursor, struct ButtonGroup *group);
void createGuideBattleCharacterButton(struct DigimonGuide *guide);
s32 isGuideRectTouched(s16 *rects, s32 count);
void closeGuideBattleCharacterButton(struct DigimonGuide *guide);
s16 countGuideListedSpecies(void);
void handleGuideCursorStepButtons(s16 touched, s16 cursor, struct ButtonGroup *group);
void fillGuideSpeciesListById(u16 *list);
void fillGuideSpeciesListByTableOrder(u16 *list);

extern const struct Rect data_ov006_0229f2c8;
extern const s16 data_ov006_0229f30c[2 * 4]; /* x, y, width and height of each button */

void closeGuideCursorStepButtons(struct DigimonGuide *guide);
void closeGuideTabButtons(struct DigimonGuide *guide);
void createGuideCursorStepButtons(struct DigimonGuide *guide);
void handleGuideTabButtons(s16 touched, s16 cursor, struct ButtonGroup *group);
void createGuideTabButtons(struct DigimonGuide *guide);
void handleGuideRowButtons(s16 touched, s16 cursor, struct ButtonGroup *group);

extern const u32 data_ov006_0229f31c[4]; /* the sprites of the guide's tabs */
extern const s16 data_ov006_0229f34c[4 * 4]; /* x, y, width and height of each button */

void closeGuideScrollBar(struct DigimonGuide *guide);
void closeGuideUnk61Window(struct DigimonGuide *guide);
void closeGuideUnk5FWindow(struct DigimonGuide *guide);
void closeGuideListWindow(struct DigimonGuide *guide);
void removeGuideCursorSprite(void);
void refreshGuideCursorSprite(struct DigimonGuide *guide);
void showGuideDialBackground(void);
void doNothingGuideCallback(void);
void freeGuideCursorSprite(void);
void closeGuideOrderDial(struct DigimonGuide *guide);
s32 slideGuideTabWindowIn(struct DigimonGuide *guide);
s32 slideGuideNameWindowDown(struct DigimonGuide *guide);
s32 slideGuideUnk61WindowDown(struct DigimonGuide *guide);
s32 slideGuideUnk5FWindowLeft(struct DigimonGuide *guide);
s32 slideGuideListWindowOut(struct DigimonGuide *guide);
s32 slideGuideListWindowIn(struct DigimonGuide *guide);
void createGuideScrollBar(struct DigimonGuide *guide);
void createGuideOrderDial(struct DigimonGuide *guide);
void clearGuideTabWindow(struct DigimonGuide *guide);
void createGuideTabWindow(struct DigimonGuide *guide);
void createGuideNameWindow(struct DigimonGuide *guide);
void createGuideUnk61Window(struct DigimonGuide *guide);
void createGuideUnk5FWindow(struct DigimonGuide *guide);
void createGuideListWindow(struct DigimonGuide *guide);
void loadGuideListWindowFrame(void);

extern const u16 data_ov006_0229f36c[31]; /* sprite kinds of the guide's cursor Digimon */

extern s32 data_ov006_0229f540; /* a sub screen sprite of refreshGuideCursorSprite, -1 for none */
extern s32 data_0210af2c[];
extern s32 data_0210afa4[];

void freeGuideProfileTexts(void);
void createGuideProfileTexts(struct DigimonGuide *guide);
void freeGuideRecordTexts(void);
void createGuideRecordTexts(struct DigimonGuide *guide);
void freeGuideRecordLabelText(void);
void createGuideRecordLabelText(struct DigimonGuide *guide);
void createGuideSlideSprites(void);

extern const u16 data_ov006_0229f2d0[4];
extern const u16 data_ov006_0229f2d8[4];
extern const u16 data_ov006_0229f2e0[5];
extern u16 data_ov006_0229f5f0[4];
extern u16 data_ov006_0229f5f8[4];
extern u16 data_ov006_0229f600[4];
extern u16 data_ov006_0229f608[4];
extern struct TextWindow data_ov006_0229f6f8;
extern struct TextWindow data_ov006_0229f748;
extern struct TextWindow data_ov006_0229f770[4];
extern struct TextWindow data_ov006_0229f6a8;
extern struct TextWindow data_ov006_0229f6d0;
extern struct TextWindow data_ov006_0229f720;

#endif /* MENUS_DIGIMON_GUIDE_H */
