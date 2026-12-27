#ifndef BATTLE_BATTLE_MODE_PANELS_H
#define BATTLE_BATTLE_MODE_PANELS_H

/* The panels of the battle's screens about the party's units, and the packets
 * from the other DS in a link battle. */

#include "types.h"

struct BattlePanel;
struct BattleTask;
struct TextWindow;
union Fixed16;

void func_ov002_02242e0c(struct BattleTask *task);
void func_ov002_02242fac(struct BattleTask *task);
void func_ov002_02244e3c(struct BattleTask *task);
void func_ov002_02245408(struct BattleTask *task);
void receiveBattlePacket(struct BattleTask *task);
void func_ov002_02245688(void);
void func_ov002_02245730(void);
void func_ov002_02245b60(struct TextWindow *window, u16 value, u16 max);
void func_ov002_02245cb0(struct BattlePanel *panel);
void func_ov002_02245d48(void);
void func_ov002_02245ef0(void);
void func_ov002_02245f60();
void func_ov002_02246128(s8 unit, s32 flag, s32 value);
void func_ov002_02246314(s8 unit, s32 flag, s32 value);
void func_ov002_02246520(s8 unit, s32 value);
void func_ov002_022466d4(s32 index, u16 palette, u16 unk12);
BOOL func_ov002_022466fc(s32 index);
void func_ov002_02246720(s32 closeAfterMove, s32 index, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay);
void func_ov002_02246788(s32 closeAfterMove, union Fixed16 dx, union Fixed16 dy, u16 frames, u16 delay);
void func_ov002_022468c4(u8 index, s16 x, s16 y);
void func_ov002_02246ca4(s16 x, s16 y);
void closeUnitPanel(s32 index);
void closeFirstUnitPanel(void);

extern struct UnitPanel data_ov002_0225a9e8[5]; /* the panels after the first */
extern struct UnitPanel data_ov002_0225a7c8; /* the first unit's panel */

#endif /* BATTLE_BATTLE_MODE_PANELS_H */
