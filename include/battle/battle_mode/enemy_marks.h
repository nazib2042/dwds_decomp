#ifndef BATTLE_BATTLE_MODE_ENEMY_MARKS_H
#define BATTLE_BATTLE_MODE_ENEMY_MARKS_H

/* The numbers over the enemies, the five marks of a skill's or an item's
 * range, and the clearing of parts of the battle's screens. */

#include "types.h"

struct BattleTask;
struct UnitNumber;

void func_ov002_0223764c(void);
s32 func_ov002_022394b8(struct BattleTask *task);
void func_ov002_02239a9c(struct UnitNumber *number);
void func_ov002_02239b28(void);
void func_ov002_02239b84(void);
void func_ov002_02239d04(void);
void func_ov002_02239d80(s32 state);
s32 func_ov002_0223a000(void);
void func_ov002_0223a164(u32 units, s32 turn);
void func_ov002_0223a454(void);
void func_ov002_0223a4ac(u8 units, u8 slots);
void func_ov002_0223a6f0(void);
void func_ov002_0223a720(s8 unit);
void func_ov002_0223a840(void);
void func_ov002_0223a8dc(u16 item);
void func_ov002_0223ab54(u16 skillId);
void func_ov002_0223af00(void);
void func_ov002_0223af44(u8 value);
void setItemRangeColors(u32 id);
void func_ov002_0223b27c(u16 skillId);
void setSkillRangeColors(u32 id);
void func_ov002_0223b64c(struct BattleTask *task);

#endif /* BATTLE_BATTLE_MODE_ENEMY_MARKS_H */
