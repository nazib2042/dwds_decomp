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

void func_02056940(s16 index, struct Params02056940 *params);
void closeAbilityDisplay(s16 index);
void freeAbilityDisplaySprites(s16 index);
void func_02056788(s16 index, u16 value);
void func_02055de4(void);
void func_02054e00(s16 index, struct Params02054e00 *params);
void closeAbilityListDisplay(s16 index);
void func_02054cb8(s16 index);
void func_020549a8(s16 index, struct Digimon *digimon);
void func_02054808(s16 index, struct Digimon *digimon);
void func_02053bf4(void);
void func_020539ac(s16 index, struct Params020539ac *params);
void closeMoveDisplay(s16 index);
void freeMoveDisplaySprite(s16 index);
void func_02053868(s16 index, u16 value, s32 source);
void func_020534b4(void);
void func_02053200(s16 index, struct Params02053200 *params);
void closeMoveListDisplay(s16 index);
void freeMoveListDisplaySprite(s16 index);
void func_020530ec(s16 index, struct Digimon *digimon);
#else
s32 func_020534b4();
s32 func_02053bf4();
s32 func_02054cb8();
s32 func_02055de4();
void func_02053868(s16 index, u16 arg1, s32 arg2);
void closeMoveListDisplay(s16 index);
void func_02053200();
void func_020539ac();
void func_02054808(s32 index, struct Digimon *digimon);
void func_02056788(s16 index, u16 value);
void func_020530ec();
void freeMoveListDisplaySprite(s16 index);
void freeMoveDisplaySprite(s16 index);
void closeAbilityListDisplay(s16 index);
void func_02054e00();
void func_02056940();
void closeMoveDisplay(s16 index);
void freeAbilityDisplaySprites(s16 index);
void closeAbilityDisplay(s16 index);
void func_020549a8(s32 index, struct Digimon *digimon);
#endif

#endif /* MENUS_WIDGETS_SKILL_DISPLAYS_H */
