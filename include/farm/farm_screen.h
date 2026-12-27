#ifndef FARM_FARM_SCREEN_H
#define FARM_FARM_SCREEN_H

/* The farm screen: its map, view and actors, the farm day and its events, the
 * food the farms gather and eat, and what the goods give the digimon. */

#include "engine/data.h"
#include "farm/data.h"
#include "types.h"

extern s8 data_021e5cd0[8];
extern u8 data_021e5c8c;

struct Digimon;
struct Farm;
struct FarmScreen;
struct FarmTask;
struct FarmDayTimer;
struct FarmEffect;

s32 func_ov005_02285034(void);
s16 func_ov005_02285050(s32 id, s32 digimon);
s16 func_ov005_02285644(s32 digimon, s32 farm);
s16 func_ov005_022853ec(s32 id, s32 digimon);
s32 func_ov005_022856f8(s32 x, s32 y);
s32 func_ov005_022857d0(s32 x, s32 y);
void func_ov005_0228586c(struct FarmTask *task, s32 flags);
void func_ov005_02286424(void);
struct FarmScreen *getFarmScreen(void);
s32 func_ov005_02286010(s32 id);
s32 func_ov005_022860ec(s32 slot, s32 id, s8 spot);
s32 rollFarmFoodProduced(s32 id);
s32 getFarmFoodProduced(s32 id);
s16 rollFarmEffect(struct FarmEffect *effect);
void func_ov005_02286198(s32 frames);
void closeFarmScreen(void);
void drawFarmName(void);
void func_ov005_02284fd4(u16 actor, s32 digimon, s32 farm, s16 event);
void tickFarmScreen(void);
void openFarmScreen(s32 id);
void func_ov005_02286488(u8 window);
void func_ov005_022865e0(struct FarmScreen *screen);
void func_ov005_02286888(void);
s32 func_ov005_02286fd0(s32 *digimon, s32 count);
void func_ov005_02287dc8(s32 type, s8 amount, s32 *rates);
void func_ov005_02287df0(s32 *rates, s32 id);
s32 func_ov005_02288340(s32 id);
s32 func_ov005_02288394(s32 chance, s32 type, s32 *rates);
void func_ov005_022880e0(s32 *rates, struct Farm *farm);
s32 func_ov005_02288750(s32 *exp, s32 id);
void func_ov005_02288b30(s32 *exp, s32 id, s32 digimon, s32 *rates);
void func_ov005_02288bf0(u16 slot, s16 x, s16 y);
void func_ov005_02288e20(void);
void func_ov005_022867bc(struct FarmScreen *screen);
void func_ov005_02288d08(u16 slot, s16 x, s16 y);
void func_ov005_02286514(s32 index);
void func_ov005_0228622c(struct FarmScreen *screen);
void func_ov005_022862d4(struct FarmScreen *screen);
s32 pickFarmGoods(struct Farm *farm);
void func_ov005_022863c4(s32 percent);
void func_ov005_022874f8(struct FarmDayTimer *timer);
void tickFarmDayTimer(void);
s32 getFoodProduced(void);
s32 func_ov005_02287070(s32 id, s32 *digimon);
u16 func_ov005_022871bc(s32 id, s32 item, s32 digimon, s32 owner);
void func_ov005_022872c0(struct FarmScreen *screen);
s32 getFoodConsumed(void);
s32 getFarmFoodConsumed(s32 id);
void func_ov005_022883e0(s32 digimon, s32 id, s32 item);
void giveFarmGoodsEffects(s32 id, s32 digimon);
void func_ov005_02288e40(s32 index);

extern const s8 data_ov005_02295090[9][5];
extern const u16 data_ov005_02295270[9 * 9][2];
extern const struct FarmGoodsScript data_ov005_022953b4[94];
extern const u32 data_ov005_0229953c[8596];

extern s32 data_ov005_022a1d0c;
extern s16 data_ov005_022a1d00;
extern s16 data_ov005_022a1d04;
extern u16 data_ov005_022a1bc8[9];
extern s8 data_ov005_022a1d34[8];
extern s32 data_ov005_022a1d7c[8];
extern u16 data_ov005_022a1dbc[8][2];
extern s32 data_ov005_022a1d1c;
extern s32 FARM_SCREEN_TASK_ID;
extern s32 data_ov005_022a1d2c;
extern s32 FARM_DAY_LENGTH;
extern s32 data_ov005_022a1d9c[8];
extern u16 FARM_DIGIMON_ACTORS[8];
extern u16 data_ov005_022a1d4c[8];
extern u16 data_ov005_022a1d5c[8][2];
extern s16 FOOD_PER_STAGE[6];

#endif /* FARM_FARM_SCREEN_H */
