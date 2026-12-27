#include "eggs/family_tree_sprites.h"
#include "eggs/egg_list.h"
#include "eggs/family_tree.h"
#include "engine/data.h"
#include "engine/script/interpreter.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/buttons.h"
#include "engine/ui/dial.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_save_flash.h"

#define UI_FLAG_EGG_LIST 0xD
#define KEEP_GRAPHICS 1 /* a FamilyTree flag */

/* Makes the family tree's actors and window sprites from the Digimon and its
 * ancestors. */
void func_02097f0c(u8 window, struct Digimon *digimon, u16 *sprites, s8 unk2D) {
    struct Window *win;
    struct Actor *actor;
    union Fixed16 mapX;
    union Fixed16 mapY;
    s16 x;
    s16 y;
    u16 palette;
    s32 i;

    getSubMapView(&mapX.value, &mapY.value, NULL, NULL);
    win             = getWindow(window);
    x               = (s16) (mapX.part.whole + win->x * 8);
    y               = (s16) (mapY.part.whole + win->y * 8);
    sprites[0]      = func_020c7ed8((u16) func_020a3224(digimon->species), (s16) (x + 0xE7), (s16) (y + 0x68), 0x20);
    palette         = (u16) unk2D;
    win->sprites[0] = createLoopingMainSprite(0x157, (s16) (win->x * 8 + 0xCF), (s16) (win->y * 8 + 0x6C), palette, 0, 0x40, 1,
                                              digimon->unk1A);
    if (digimon->parents[0].species != -1) {
        sprites[1] = func_020c7ed8((u16) func_020a3224(digimon->parents[0].species), (s16) (x + 0xA8), (s16) (y + 0x40), 0x21);
        win->sprites[1] = createLoopingMainSprite(0x157, (s16) (win->x * 8 + 0x8F), (s16) (win->y * 8 + 0x44), palette, 0,
                                                  0x40, 1, (s16) func_020a3098(digimon->parents[0].species));
        sprites[2] = func_020c7ed8((u16) func_020a3224(digimon->parents[1].species), (s16) (x + 0x88), (s16) (y + 0x90), 0x22);
        win->sprites[2] = createLoopingMainSprite(0x157, (s16) (win->x * 8 + 0x6F), (s16) (win->y * 8 + 0x94), palette, 0,
                                                  0x40, 1, (s16) func_020a3098(digimon->parents[1].species));
        win->sprites[7] = createLoopingMainSprite(0x415, 0xD8, 0x60, (u16) (unk2D + 1), 0, 0x42, 1, 1);
    }
    if (digimon->grandparents[0].species != -1) {
        sprites[3] =
            func_020c7ed8((u16) func_020a3224(digimon->grandparents[0].species), (s16) (x + 0x60), (s16) (y + 0x30), 0x23);
        win->sprites[3] = createLoopingMainSprite(0x157, (s16) (win->x * 8 + 0x47), (s16) (win->y * 8 + 0x34), palette, 0,
                                                  0x40, 1, (s16) func_020a3098(digimon->grandparents[0].species));
        sprites[4] =
            func_020c7ed8((u16) func_020a3224(digimon->grandparents[1].species), (s16) (x + 0x40), (s16) (y + 0x50), 0x24);
        win->sprites[4] = createLoopingMainSprite(0x157, (s16) (win->x * 8 + 0x27), (s16) (win->y * 8 + 0x54), palette, 0,
                                                  0x40, 1, (s16) func_020a3098(digimon->grandparents[1].species));
        win->sprites[8] = createLoopingMainSprite(0x415, 0x98, 0x38, (u16) (unk2D + 1), 0, 0x42, 1, 0);
    }
    if (digimon->grandparents[2].species != -1) {
        sprites[5] =
            func_020c7ed8((u16) func_020a3224(digimon->grandparents[2].species), (s16) (x + 0x40), (s16) (y + 0x80), 0x25);
        win->sprites[5] = createLoopingMainSprite(0x157, (s16) (win->x * 8 + 0x27), (s16) (win->y * 8 + 0x84), palette, 0,
                                                  0x40, 1, (s16) func_020a3098(digimon->grandparents[2].species));
        sprites[6] =
            func_020c7ed8((u16) func_020a3224(digimon->grandparents[3].species), (s16) (x + 0x20), (s16) (y + 0xA0), 0x26);
        win->sprites[6] = createLoopingMainSprite(0x157, (s16) (win->x * 8 + 7), (s16) (win->y * 8 + 0xA4), palette, 0, 0x40,
                                                  1, (s16) func_020a3098(digimon->grandparents[3].species));
        win->sprites[9] = createLoopingMainSprite(0x415, 0x78, 0x88, (u16) (unk2D + 1), 0, 0x42, 1, 0);
    }
    for (i = 0; i < FAMILY_TREE_SPRITES; i++) {
        if (sprites[i] != 0xFFFF) {
            actor        = (struct Actor *) getSubActor(sprites[i]);
            actor->unk80 = 1;
            actor->unk82 = 0x41;
        }
    }
    win->sprites[10] = createLoopingMainSprite(0x416, 0xA0, 8, (u16) (unk2D + 2), 0, 0x42, 1, 0);
    win->sprites[11] = createLoopingMainSprite(0x1F7, 0x10, 0xA8, (u16) (unk2D + 3), 0, 0, 0, 0);
    win->sprites[12] = createLoopingMainSprite(0x1CF, 0x3E7, 0x3E7, (u16) (unk2D + 4), 0, 0, 0, 0);
    win->sprites[13] = createLoopingMainSprite(0x22A, 0xA0, 0xB0, (u16) (unk2D + 5), 0, 0, 0, 0);
}

/* Returns whether the family tree, or the menu around the DigiEgg panel
 * (both kept in data_021da400), is open. */
BOOL func_02097ef0(void) {
    if (data_021da400 != 0) {
        return TRUE;
    }
    return FALSE;
}

/* Closes the family tree. */
void closeFamilyTree(void) {
    struct FamilyTree *tree;
    s32 i;

    tree = findTask(data_021da400);
    closeButtonGroup(tree->buttons);
    for (i = 0; i < FAMILY_TREE_SPRITES; i++) {
        if (tree->sprites[i] != 0xFFFF) {
            func_020c6fb8(tree->sprites[i]);
        }
    }
    func_020c2b64(tree->sprites[tree->selected]);
    closeWindow(tree->windows[0]);
    closeWindow(tree->windows[1]);
    closeWindow(tree->windows[2]);
    releaseGfxSlot(tree->gfxSlots[0]);
    releaseGfxSlot(tree->gfxSlots[1]);
    releaseGfxSlot(tree->gfxSlots[2]);
    if (!(tree->flags & KEEP_GRAPHICS)) {
        func_02097d2c();
    }
    endTask(tree);
    data_021da400 = 0;
}

/* Sets up the graphics of slots 4, 5, 0, 1 and 2 for the family tree. */
void func_02097d8c(void) {
    func_020a9c40(4, -1, 0x1F);
    func_020a9c40(5, -1, 0xF);
    func_020a9c40(0, -1, 0xF);
    func_020a9c40(1, -1, 0xF);
    func_020a9c40(2, -1, 0xF);
    func_020a9ae0(4, -1, 0x1F);
    func_020a9ae0(5, -1, 0xF);
    func_020a9ae0(0, -1, 0xF);
    func_020a9ae0(1, -1, 0xF);
    func_020a9ae0(2, -1, 0xF);
}

/* Undoes func_02097d8c. */
void func_02097d2c(void) {
    func_020a98a8(4);
    func_020a98a8(5);
    func_020a98a8(0);
    func_020a98a8(1);
    func_020a98a8(2);
    func_020a9844(4);
    func_020a9844(5);
    func_020a9844(0);
    func_020a9844(1);
    func_020a9844(2);
}

/* Opens the list of DigiEggs, unless it is open. */
void openEggList(s8 palette, s8 unk28, s16 unk2A) {
    struct EggList *list;

    if (getUiFlag(UI_FLAG_EGG_LIST) == TRUE) {
        return;
    }
    list          = createTask(func_02097810, 0x113);
    list->state   = 0;
    list->wait    = 0;
    list->palette = palette;
    list->unk28   = unk28;
    list->unk2A   = unk2A;
    data_021da404 = getTaskId(list);
    setUiFlag(UI_FLAG_EGG_LIST);
}
