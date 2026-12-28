#ifndef MENUS_WIDGETS_UNIT_PANEL_SLOTS_H
#define MENUS_WIDGETS_UNIT_PANEL_SLOTS_H

/* The unit panel slots (struct UnitPanelSlots), and the count of a number's
 * digits. */

#include "engine/data.h"
#include "types.h"

extern struct UnitPanelSlots UNIT_PANEL_SLOTS;
extern s16 UNIT_PANEL_OFFSETS[UNIT_PANEL_SLOT_COUNT * 2]; /* each unit panel slot's offset: x, y */

u16 getSlotUnitPanel(s32 index);
s32 countDigits(s32 value);
void collectUnitPanelSlots(u32 *slots, u8 flags, s32 mode);
void moveUnitPanelSprites(s16 x, s16 y);
void createUnitPanelSprites(s16 x, s16 y, s32 palette);
void setupUnitPanelFromSlot(s32 id, s16 unk1, s16 unk2);
s32 findUnitPanelSlot(s32 id);
void setUnitPanelValue(s32 id, s32 value);
void moveUnitPanel(s32 id, s16 x, s16 y);
void freeUnitPanel(s32 id);
void freeUnitPanels(void);
void swapUnitPanels(s32 a, s32 b);

#endif /* MENUS_WIDGETS_UNIT_PANEL_SLOTS_H */
