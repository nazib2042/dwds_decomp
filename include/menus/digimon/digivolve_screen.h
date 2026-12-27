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

void func_ov006_0228ee50(struct LearnTraitMenu *menu);
void func_ov006_0228ec38(struct LearnTraitMenu *menu);
void func_ov006_0228eb90(struct LearnTraitMenu *menu);
void func_ov006_0228eac0(struct LearnTraitMenu *menu);
void func_ov006_0228eda0(void);
void unloadLearnTraitMenuFonts(void);
void loadLearnTraitMenuFonts(void);
void freeLearnTraitMenuBgs(struct LearnTraitMenu *menu);
void loadLearnTraitMenuBgs(struct LearnTraitMenu *menu);
void func_ov006_0228ea88(struct LearnTraitMenu *menu);
void func_ov006_0228e900(struct LearnTraitMenu *menu);
void func_ov006_0228e9bc(struct LearnTraitMenu *menu);
void tickLearnTraitMenu(void);

extern const s16 data_ov006_0229f2a0[5 * 4]; /* x, y, width and height of each of the five slot buttons */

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
void func_ov006_02290ccc(s16 index);
void func_ov006_02290d38(s16 index);
void func_ov006_02290eac(s32 index, struct DigivolvePanelParams *params);
void func_ov006_02291090(void);

extern s8 SUB_WINDOW_FRAME00_SLOT; /* the slot of the sub screen's m_win00 window frame, -1 for none */
extern s8 MAIN_WINDOW_FRAME00_SLOT; /* and the main screen's */
extern const s16 data_ov006_0229f288[3 * 4]; /* four s16 per window layout: x, y offset, width and height in tiles */

extern struct LearnTraitMenu *LEARN_TRAIT_MENU;

void func_ov006_02292494(struct DigivolveScreen *screen);
u16 *func_ov006_02291e78(struct DigivolveScreen *screen, s32 index);
void func_ov006_02291d78(struct DigivolveScreen *screen);
void func_ov006_02291c84(void);
void func_ov006_02291910(s32 index, struct DigivolveStatViewParams *params);
void func_ov006_02291814(s16 index, struct Digimon *digimon);

void func_ov006_02292ff8(struct DigivolveScreen *screen);
void func_ov006_02292dcc(struct DigivolveScreen *screen);
void func_ov006_02292be4(struct DigivolveScreen *screen);
void func_ov006_022928f0(struct DigivolveScreen *screen, s32 degenerate);

void func_ov006_0229393c(struct DigivolveScreen *screen);
s32 func_ov006_022933fc(struct DigivolveScreen *screen, s16 index);
s32 func_ov006_02293418(struct DigivolveScreen *screen);
u8 func_ov006_02293484(struct DigivolveScreen *screen);
void func_ov006_02293920(struct DigivolveScreen *screen);
void func_ov006_022938f0(struct DigivolveScreen *screen);
void func_ov006_022937ec(struct DigivolveScreen *screen);
s32 func_ov006_0229336c(struct DigivolveScreen *screen);
void func_ov006_022934ec(struct DigivolveScreen *screen);
s32 func_ov006_0229376c(struct DigivolveScreen *screen);

extern const struct DigivolveOffsets data_ov006_0229f260;

void func_ov006_02294510(struct DigivolveScreen *screen);
void func_ov006_02294440(struct DigivolveScreen *screen);
void func_ov006_0229434c(struct DigivolveScreen *screen);
void func_ov006_022941ac(struct DigivolveScreen *screen, s32 resetSelection);
void func_ov006_02293f48(struct DigivolveScreen *screen);
void func_ov006_02293ea0(struct DigivolveScreen *screen);
void func_ov006_02293dd8(struct DigivolveScreen *screen, s32 stage);

extern const struct DigivolveNextOffsets data_ov006_0229f254;
extern const struct DigivolveOffsets data_ov006_0229f274;

struct DigimonHistory *func_ov006_02294684(struct DigivolveScreen *screen);
void func_ov006_022948f4(struct DigivolveScreen *screen);
void askDegenerate(struct DigivolveScreen *screen);
void func_ov006_022949ac(struct DigivolveScreen *screen);
void askDigivolve(struct DigivolveScreen *screen);
void func_ov006_02294a68(s16 touched, s16 cursor, struct ButtonGroup *group);
void func_ov006_02294da0(struct DigivolveScreen *screen);
void func_ov006_02294d78(struct DigivolveScreen *screen);
void func_ov006_02295068(struct DigivolveScreen *screen);
void func_ov006_022951f4(s16 touched, s16 cursor, struct ButtonGroup *group);
void func_ov006_022953e4(struct DigivolveScreen *screen);
void func_ov006_022953f4(struct DigivolveScreen *screen);
void func_ov006_0229542c(struct DigivolveScreen *screen);
void func_ov006_02295404(struct DigivolveScreen *screen);
u8 func_ov006_02295378(struct DigivolveScreen *screen);
void func_ov006_02295034(struct DigivolveScreen *screen);
void func_ov006_02294614(struct DigivolveScreen *screen);
void func_ov006_02294690(struct DigivolveScreen *screen);
void func_ov006_02294830(struct DigivolveScreen *screen);
void func_ov006_02294894(struct DigivolveScreen *screen);
void func_ov006_022948c8(s32 *next, s32 species);
void func_ov006_02294fb8(struct DigivolveScreen *screen);
void tickDigivolveScreen(void);

extern const struct DigivolveMenuKinds data_ov006_0229f240;
extern const u16 data_ov006_0229f248[5];

void func_ov006_02296c3c(struct DigivolveScreen *screen);
void func_ov006_02296dbc(void);
void func_ov006_02296e1c(void);
void unloadDigivolveScreenFonts(void);
void loadDigivolveScreenFonts(void);
void loadDigivolveScreenBgs(struct DigivolveScreen *screen);
void onDigivolveScreenEnd(void);
u8 isDigivolveScreenClosed(void);
void func_ov006_02296fbc(struct DigivolveScreen *screen);
void freeDigivolveScreenBgs(struct DigivolveScreen *screen);
void func_ov006_022974fc(struct DigivolveScreen *screen);
void closeDigivolveScreen(struct DigivolveScreen *screen);
void func_ov006_02297714(void);
void openDigivolveScreen(struct Digimon *digimon);

extern struct DigivolveScreen *DIGIVOLVE_SCREEN;

#endif /* MENUS_DIGIMON_DIGIVOLVE_SCREEN_H */
