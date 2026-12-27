#ifndef MENUS_FIELD_MENU_PARTY_PANEL_H
#define MENUS_FIELD_MENU_PARTY_PANEL_H

#include "engine/data.h"
#include "types.h"

extern s16 data_021167c4[];
extern s8 data_021b4a08;
extern s8 data_021b4a0c;
extern struct PartyPanel PARTY_PANELS[PANEL_COUNT];

/* The party panels (one for each Digimon of the party), and the freeing of
 * both kinds of panel. */

struct FieldMenuTask;
struct Params020499b4;

#define PARTY_PANEL_WIDTH 13 /* in tiles */
#define PARTY_PANEL_HEIGHT 4

void func_02049fc4(struct FieldMenuTask *task);
void closePanels(void);
void func_02049f18(s8 slot, s32 unk1);
void func_02049edc(void);
u8 func_02049de8(s32 index, u16 flags, s16 x, s16 y);
void func_020499b4(s32 index, struct Params020499b4 *params);
void freePartyPanelSprites(s16 index);
void closePartyPanel(s16 index);

#endif /* MENUS_FIELD_MENU_PARTY_PANEL_H */
