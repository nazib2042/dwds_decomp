#ifndef MENUS_WIDGETS_SKILL_DISPLAYS_H
#define MENUS_WIDGETS_SKILL_DISPLAYS_H

#include "engine/data.h"
#include "types.h"

extern struct AbilityDisplay ABILITY_DISPLAY[1];
extern struct MoveListDisplay MOVE_LIST_DISPLAY[1];
extern struct MoveDisplay MOVE_DISPLAY[1];
extern struct AbilityListDisplay ABILITY_LIST_DISPLAY[1];

/* The skill displays: the moves and the abilities, each as a list and as one. */

struct Digimon;

#ifdef SKILL_DISPLAYS_SOURCE
struct Params02053200;
struct Params020539ac;
struct Params02054e00;
struct Params02056940;

void openAbilityDisplay(s16 index, struct Params02056940 *params);
void closeAbilityDisplay(s16 index);
void freeAbilityDisplaySprites(s16 index);
void setAbilityDisplayItem(s16 index, u16 value);
void redrawAbilityDisplay(void);
void openAbilityListDisplay(s16 index, struct Params02054e00 *params);
void closeAbilityListDisplay(s16 index);
void freeAbilityListDisplaySprites(s16 index);
void fillAbilityListDisplay(s16 index, struct Digimon *digimon);
void toggleAbilityListDisplay(s16 index, struct Digimon *digimon);
void redrawAbilityListDisplay(void);
void openMoveDisplay(s16 index, struct Params020539ac *params);
void closeMoveDisplay(s16 index);
void freeMoveDisplaySprite(s16 index);
void setMoveDisplayMoveAndSpecies(s16 index, u16 value, s32 source);
void redrawMoveDisplay(void);
void openMoveListDisplay(s16 index, struct Params02053200 *params);
void closeMoveListDisplay(s16 index);
void freeMoveListDisplaySprite(s16 index);
void fillMoveListDisplay(s16 index, struct Digimon *digimon);
#else
s32 redrawMoveDisplay();
s32 redrawAbilityListDisplay();
s32 freeAbilityListDisplaySprites();
s32 redrawAbilityDisplay();
void setMoveDisplayMoveAndSpecies(s16 index, u16 arg1, s32 arg2);
void closeMoveListDisplay(s16 index);
void openMoveListDisplay();
void openMoveDisplay();
void toggleAbilityListDisplay(s32 index, struct Digimon *digimon);
void setAbilityDisplayItem(s16 index, u16 value);
void fillMoveListDisplay();
void freeMoveListDisplaySprite(s16 index);
void freeMoveDisplaySprite(s16 index);
void closeAbilityListDisplay(s16 index);
void openAbilityListDisplay();
void openAbilityDisplay();
void closeMoveDisplay(s16 index);
void freeAbilityDisplaySprites(s16 index);
void closeAbilityDisplay(s16 index);
void fillAbilityListDisplay(s32 index, struct Digimon *digimon);
#endif

#endif /* MENUS_WIDGETS_SKILL_DISPLAYS_H */
