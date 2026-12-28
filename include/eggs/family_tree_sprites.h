#ifndef EGGS_FAMILY_TREE_SPRITES_H
#define EGGS_FAMILY_TREE_SPRITES_H

/* Opening the list of DigiEggs, and closing the family tree. */

#include "types.h"

struct Digimon;

void freeFamilyTreeGfx(void);
void initFamilyTreeGfx(void);
BOOL isFamilyTreeActive(void);
void createFamilyTreeSprites(u8 window, struct Digimon *digimon, u16 *sprites, s8 unk2D);
void openEggList(s8 palette, s8 unk28, s16 unk2A);
void closeFamilyTree(void);

#endif /* EGGS_FAMILY_TREE_SPRITES_H */
