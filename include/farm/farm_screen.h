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

s32 isDigimonNameWindowOpen(void);
s16 getFlaggedFarmEvent(s32 id, s32 digimon);
s16 pickFarmDigimonEvent(s32 digimon, s32 farm);
s16 pickFarmInteractionEvent(s32 id, s32 digimon);
s32 findGoodsActorAtPoint(s32 x, s32 y);
s32 findDigimonActorAtPoint(s32 x, s32 y);
void handleFarmScreenInput(struct FarmTask *task, s32 flags);
void setDefaultFarmBlend(void);
struct FarmScreen *getFarmScreen(void);
s32 removeFarmGoodsFromFarm(s32 id);
s32 addFarmGoodsToFarm(s32 slot, s32 id, s8 spot);
s32 rollFarmFoodProduced(s32 id);
s32 getFarmFoodProduced(s32 id);
s16 rollFarmEffect(struct FarmEffect *effect);
void advanceFarmDayTimer(s32 frames);
void closeFarmScreen(void);
void drawFarmName(void);
void openDigimonNameWindow(u16 actor, s32 digimon, s32 farm, s16 event);
void tickFarmScreen(void);
void openFarmScreen(s32 id);
void redrawFarmScreenWindow(u8 window);
void setupFarmScreenWindow(struct FarmScreen *screen);
void tickFarmScreenEventTask(void);
s32 pickRandomActiveFarmDigimon(s32 *digimon, s32 count);
void addFarmGrowthRate(s32 type, s8 amount, s32 *rates);
void computeFarmGrowthRates(s32 *rates, s32 id);
s32 getDigimonFarmValue(s32 id);
s32 rollFarmEffectChance(s32 chance, s32 type, s32 *rates);
void addFarmItemGrowthRates(s32 *rates, struct Farm *farm);
s32 getFarmDailyExp(s32 *exp, s32 id);
void applyFarmGrowthRatesToExp(s32 *exp, s32 id, s32 digimon, s32 *rates);
void setupSubFarmMap(u16 slot, s16 x, s16 y);
void closeFarmEventInfo(void);
void setupFarmScreen(struct FarmScreen *screen);
void setupMainFarmMap(u16 slot, s16 x, s16 y);
void fillFarmScreenWindow(s32 index);
void focusNextFarmActor(struct FarmScreen *screen);
void shuffleFarmActors(struct FarmScreen *screen);
s32 pickFarmGoods(struct Farm *farm);
void setFarmBlendPercent(s32 percent);
void drawFarmDayTimerGauge(struct FarmDayTimer *timer);
void tickFarmDayTimer(void);
s32 getFoodProduced(void);
s32 pickFarmEventKind(s32 id, s32 *digimon);
u16 startFarmScreenEventForItem(s32 id, s32 item, s32 digimon, s32 owner);
void tryStartFarmEvent(struct FarmScreen *screen);
s32 getFoodConsumed(void);
s32 getFarmFoodConsumed(s32 id);
void applyFarmGoodsEffect(s32 digimon, s32 id, s32 item);
void giveFarmGoodsEffects(s32 id, s32 digimon);
void drawFarmEventInfo(s32 index);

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
