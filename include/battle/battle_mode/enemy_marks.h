#ifndef BATTLE_BATTLE_MODE_ENEMY_MARKS_H
#define BATTLE_BATTLE_MODE_ENEMY_MARKS_H

/* The numbers over the enemies, the five marks of a skill's or an item's
 * range, and the clearing of parts of the battle's screens. */

#include "types.h"

struct BattleTask;
struct Rect;
struct TouchRect;
struct UnitNumber;

void buildActionResultDisplay(void);
s32 tickEnemyAction(struct BattleTask *task);
void positionEnemyUnitNumber(struct UnitNumber *number);
void hideEnemyUnitNumbers(void);
void initEnemyUnitNumbers(void);
void updateEnemyUnitNumbers(void);
void handleRangeMarkButtons(s32 state);
s32 tickRangeMarkWindows(void);
void refreshRangeMarks(u32 units, s32 turn);
void clearRangeMarks(void);
void drawRangeMarks(u8 units, u8 slots);
void releaseAdjacentAbilitySprites(void);
void placeAdjacentAbilitySprites(s8 unit);
void clearSubInfoWindows(void);
void showSubItemDetail(u16 item);
void showSubSkillDetail(u16 skillId);
void clearMainInfoWindow(void);
void showMainItemQuantity(u8 value);
void setItemRangeColors(u32 id);
void showMainSkillCost(u16 skillId);
void setSkillRangeColors(u32 id);
void tickBattleActionSelect(struct BattleTask *task);

extern struct Rect data_ov002_02258be4[4];
extern s16 data_ov002_02258b94[6][2];
extern s16 data_ov002_02258bac[6][2];
extern s16 data_ov002_02258bc4[16];
extern struct TouchRect data_ov002_02258c04[5];
extern s16 data_ov002_02258c2c[14][2];

#endif /* BATTLE_BATTLE_MODE_ENEMY_MARKS_H */
