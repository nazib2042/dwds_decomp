#ifndef MENUS_DIGIMON_GUIDE_DATA_H
#define MENUS_DIGIMON_GUIDE_DATA_H

/* The Digimon guide's data and texts: its copy of every species' data, the
 * texts of DigZknHelp.sdb, the fonts and its text windows. */

#include "types.h"

struct SpeciesData;
struct DigimonGuide;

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
void func_ov006_02299364(void);
void func_ov006_02299548(void);

extern struct TextWindow data_ov006_0229f630;
extern struct TextWindow data_ov006_0229f658;
extern struct TextWindow data_ov006_0229f680;

#endif /* MENUS_DIGIMON_GUIDE_DATA_H */
