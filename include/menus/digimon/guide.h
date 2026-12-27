#ifndef MENUS_DIGIMON_GUIDE_H
#define MENUS_DIGIMON_GUIDE_H

/* The Digimon guide: its task, lists, tabs, windows, graphics, texts, opening
 * and closing, and their data. */

#include "engine/data.h"
#include "types.h"

struct DigimonGuide;
struct SpeciesData;
struct ButtonGroup;

void func_ov006_0229c9fc(void);
void func_ov006_0229ca1c(void);
void func_ov006_0229ccc0(void);
void func_ov006_0229ca38(void);
void func_ov006_0229ccdc(struct DigimonGuide *guide);
void func_ov006_0229d254(struct DigimonGuide *guide);
void func_ov006_0229cb68(struct DigimonGuide *guide);
void tickDigimonGuide(void);

u8 isDigimonGuideClosed(void);
void closeDigimonGuide(struct DigimonGuide *guide);

void freeGuideTexts(void);
void loadGuideTexts(void);
struct SpeciesData *func_ov006_02299818(s32 species);
void func_ov006_02299840(u16 *list);
void func_ov006_0229972c(void);
void func_ov006_022997bc(struct DigimonGuide *guide);
void func_ov006_0229992c(u16 *list);
void func_ov006_02299854(u16 *list);
void loadGuideFonts(void);
void func_ov006_0229914c(void);
void func_ov006_022991a8(struct DigimonGuide *guide);
void func_ov006_02299364(void);
void func_ov006_022993c0(struct DigimonGuide *guide);
void func_ov006_02299548(void);
void func_ov006_022995a4(struct DigimonGuide *guide);

extern struct TextWindow data_ov006_0229f630;
extern struct TextWindow data_ov006_0229f658;
extern struct TextWindow data_ov006_0229f680;

void func_ov006_0229c04c(void);
void func_ov006_0229c104(void);
void func_ov006_0229c164(void);
void func_ov006_0229c214(void);
void func_ov006_0229c4d4(void);
void func_ov006_0229c638(void);
void func_ov006_0229c6f4(struct DigimonGuide *guide);
void func_ov006_0229c7bc(struct DigimonGuide *guide);

extern struct BgGraphics data_ov006_0229f5a0;
extern struct BgGraphics data_ov006_0229f5b8;
extern struct BgGraphics data_ov006_0229f588;
extern s32 GUIDE_MAIN_PALETTE_EFFECT; /* the guide's main screen palette effect */
extern s32 GUIDE_SUB_PALETTE_EFFECT; /* and its sub screen one */

void func_ov006_0229ac6c(struct DigimonGuide *guide);
void func_ov006_0229b2ec(struct DigimonGuide *guide);
void func_ov006_0229ae8c(struct DigimonGuide *guide);
void func_ov006_0229b1c8(struct DigimonGuide *guide);
void func_ov006_0229ad58(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0229afb4(s16 button, s16 cursor, struct ButtonGroup *group);
void func_ov006_0229b29c(struct DigimonGuide *guide);
void func_ov006_0229ac94(struct DigimonGuide *guide);
void func_ov006_0229aec4(struct DigimonGuide *guide);
void func_ov006_0229b1f0(struct DigimonGuide *guide);

extern const s16 data_ov006_0229f2ec[2 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229f2fc[2 * 4]; /* x, y, width and height of each button */
extern const s16 data_ov006_0229f32c[8 * 2]; /* the guide list's text positions */

extern u32 data_ov006_0229f610[8]; /* the sprites of the guide's rows */
extern struct WindowImage data_ov006_0229f810[8]; /* the guide list's rows' images */
extern const s16 data_ov006_0229f3ac[8 * 4]; /* x, y, width and height of each button */

void func_ov006_0229e2d0(struct DigimonGuide *guide);
void restoreDigimonGuide(void);
void openDigimonGuide(void);

extern u32 data_ov006_0229f570[6]; /* cleared by openDigimonGuide */

extern struct DigimonGuide *DIGIMON_GUIDE;
extern s16 data_ov006_0229f524; /* the guide's BG3 scroll, read by func_ov006_0229ccdc and func_ov006_0229801c */
extern s16 data_ov006_0229f52c; /* the guide's BG3 scroll x */
extern s16 data_ov006_0229f528; /* positions the guide places sprites by, slid by func_ov006_0229801c */
extern s16 data_ov006_0229f530;
extern s16 data_ov006_0229f534;
extern s16 data_ov006_0229f538;
extern u16 *data_ov006_0229f548;

void func_ov006_02299c34(s16 touched, s16 cursor, struct ButtonGroup *group);
void func_ov006_02299cd0(struct DigimonGuide *guide);
s32 func_ov006_02299b64(s16 *rects, s32 count);
void func_ov006_02299c98(struct DigimonGuide *guide);
s16 func_ov006_02299b24(void);
void func_ov006_02299d3c(s16 touched, s16 cursor, struct ButtonGroup *group);
void func_ov006_02299a90(u16 *list);
void func_ov006_022999f8(u16 *list);

extern const struct Rect data_ov006_0229f2c8;
extern const s16 data_ov006_0229f30c[2 * 4]; /* x, y, width and height of each button */

void func_ov006_0229a228(struct DigimonGuide *guide);
void func_ov006_0229a5d8(struct DigimonGuide *guide);
void func_ov006_0229a260(struct DigimonGuide *guide);
void func_ov006_0229a3b0(s16 touched, s16 cursor, struct ButtonGroup *group);
void func_ov006_0229a600(struct DigimonGuide *guide);
void func_ov006_0229a6d4(s16 touched, s16 cursor, struct ButtonGroup *group);

extern const u32 data_ov006_0229f31c[4]; /* the sprites of the guide's tabs */
extern const s16 data_ov006_0229f34c[4 * 4]; /* x, y, width and height of each button */

void func_ov006_0229b75c(struct DigimonGuide *guide);
void func_ov006_0229baf0(struct DigimonGuide *guide);
void func_ov006_0229bbec(struct DigimonGuide *guide);
void func_ov006_0229bd40(struct DigimonGuide *guide);
void func_ov006_0229be38(void);
void func_ov006_0229be94(struct DigimonGuide *guide);
void func_ov006_0229bf20(void);
void func_ov006_0229be64(void);
void func_ov006_0229be68(void);
void func_ov006_0229b814(struct DigimonGuide *guide);
s32 func_ov006_0229b8c4(struct DigimonGuide *guide);
s32 func_ov006_0229b9bc(struct DigimonGuide *guide);
s32 func_ov006_0229ba94(struct DigimonGuide *guide);
s32 func_ov006_0229bb90(struct DigimonGuide *guide);
s32 func_ov006_0229bc88(struct DigimonGuide *guide);
s32 func_ov006_0229bce4(struct DigimonGuide *guide);
void func_ov006_0229b780(struct DigimonGuide *guide);
void func_ov006_0229b830(struct DigimonGuide *guide);
void func_ov006_0229b884(struct DigimonGuide *guide);
void func_ov006_0229b940(struct DigimonGuide *guide);
void func_ov006_0229ba18(struct DigimonGuide *guide);
void func_ov006_0229bb14(struct DigimonGuide *guide);
void func_ov006_0229bc10(struct DigimonGuide *guide);
void func_ov006_0229bd64(struct DigimonGuide *guide);
void func_ov006_0229bdd4(void);

extern const u16 data_ov006_0229f36c[31]; /* sprite kinds of the guide's cursor Digimon */

extern s32 data_ov006_0229f540; /* a sub screen sprite of func_ov006_0229be94, -1 for none */
extern s32 data_0210af2c[];
extern s32 data_0210afa4[];

void func_ov006_02298640(void);
void func_ov006_02298768(struct DigimonGuide *guide);
void func_ov006_02298cc4(void);
void func_ov006_02298d2c(struct DigimonGuide *guide);
void func_ov006_02298fb8(void);
void func_ov006_02299014(struct DigimonGuide *guide);
void func_ov006_02298598(void);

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
