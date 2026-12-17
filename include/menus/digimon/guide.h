#ifndef MENUS_DIGIMON_GUIDE_H
#define MENUS_DIGIMON_GUIDE_H

/* The Digimon guide's battle characters and actor, and its task's per-frame
 * update. */

#include "types.h"

struct DigimonGuide;

void func_ov006_0229c9fc(void);
void func_ov006_0229ca1c(void);
void func_ov006_0229ccc0(void);
void func_ov006_0229ca38(void);
void func_ov006_0229ccdc(struct DigimonGuide *guide);
void func_ov006_0229d254(struct DigimonGuide *guide);
void func_ov006_0229cb68(struct DigimonGuide *guide);
void tickDigimonGuide(void);

#endif /* MENUS_DIGIMON_GUIDE_H */
