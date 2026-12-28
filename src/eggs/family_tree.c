#include "eggs/family_tree.h"
#include "eggs/family_tree_sprites.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/save/progress.h"
#include "engine/save/save_data.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/actors/actor_save_flash.h"
#include "link/exchange_data.h"
#include "link/farm_visit.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

void drawFamilyTreeAncestor(u8 window, struct Digimon *digimon, s32 index);

/* Opens a Digimon's family tree. */
void openFamilyTree(struct Digimon *digimon, s8 palette, s8 palette2, u8 unk2C, u8 unk2D, u16 flags) {
    struct FamilyTree *tree;

    tree           = createTask(&runFamilyTree, 0x113);
    tree->state    = 0;
    tree->wait     = 0;
    tree->digimon  = digimon;
    tree->palette  = palette;
    tree->palette2 = palette2;
    tree->unk2C    = unk2C;
    tree->unk2D    = unk2D;
    tree->flags    = flags;
    data_021da400  = getTaskId(tree);
}

/* The family tree's task: sets up its graphics, windows and ancestors, then
 * waits for a button to close it. */
void runFamilyTree(void) {
    struct FamilyTree *tree;
    struct Window *window;
    struct WindowParams params;
    s32 i;

    findTask(data_021da408);
    tree = (struct FamilyTree *) getCurrentTask();
    getPadPressed();
    switch (tree->state) {
        case 0:
            setSubWindowBackgrounds(0, 1);
            if (!(tree->flags & 1)) {
                initFamilyTreeGfx();
            }
            tree->gfxSlots[0] = loadMainFontFileSlot(0x78, -1, tree->palette);
            tree->gfxSlots[1] = loadSubFontFileSlot(0x78, -1, tree->palette2);
            tree->gfxSlots[2] = loadSubFontFileSlot(0xC, -1, (s8) ((u8) tree->palette2 + 2));
            tree->unk20       = 0;
            tree->selected    = -1;
            tree->unk34       = 0xFFFF;
            for (i = 0; i < FAMILY_TREE_SPRITES; i++) {
                tree->sprites[i] = 0xFFFF;
                tree->unk4A[i]   = 0xFFFF;
            }
            tree->state++;
            break;
        case 1:
            params.flags       = 0;
            params.x           = 0x26;
            params.y           = 5;
            params.gfxSlot     = tree->gfxSlots[0];
            params.unk8        = 0x20;
            params.unkA        = 0;
            params.width       = 0x14;
            params.height      = 9;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0x42;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            tree->windows[0]   = createWindow(&params);
            window             = getWindow(tree->windows[0]);
            window->sprites[0] = createLoopingSubSprite(0x157, (s16) (window->x * 8 + 0x20), (s16) (window->y * 8 + 0x40F),
                                                        tree->unk2C, 0, 0x40, 1, 0);

            params.flags     = 1;
            params.x         = -0x20;
            params.y         = 0;
            params.gfxSlot   = tree->gfxSlots[1];
            params.unk8      = 0;
            params.unkA      = 0;
            params.width     = 0x1F;
            params.height    = 0x15;
            params.unk10     = 0;
            params.unk12     = 0;
            params.unk14     = 0xFFFF;
            params.unk16     = 0xFFFF;
            params.unk18     = 0xFFFF;
            params.callback  = NULL;
            tree->windows[1] = createWindow(&params);

            params.flags     = 1;
            params.x         = 0;
            params.y         = 0x14;
            params.gfxSlot   = tree->gfxSlots[2];
            params.unk8      = 0;
            params.unkA      = 0x14;
            params.width     = 0x20;
            params.height    = 4;
            params.unk10     = 0;
            params.unk12     = 0;
            params.unk14     = 0xFFFF;
            params.unk16     = 0xFFFF;
            params.unk18     = 0xFFFF;
            params.callback  = NULL;
            tree->windows[2] = createWindow(&params);
            tree->state++;
            break;
        case 2:
            if (tree->flags & 1) {
                startSubMapFadeOut();
            }
            tree->state++;
            break;
        case 3:
            if ((tree->flags & 1) && isMainPaletteFadeRunning() == 1) {
                return;
            }
            setWindowRedrawRectWithSize(tree->windows[0], 6, 5, 2, 0);
            setWindowRedrawRectWithSize(tree->windows[1], 0, 0, 2, 0);
            tree->state++;
            break;
        case 4:
            if (hasWindowFlag200(tree->windows[0]) != FALSE) {
                return;
            }
            if (hasWindowFlag200(tree->windows[1]) != FALSE) {
                return;
            }
            drawFamilyTreeAncestor(tree->windows[0], tree->digimon, 0);
            createFamilyTreeSprites(tree->windows[1], tree->digimon, tree->sprites, tree->unk2D);
            tree->buttons = createButtonGroup(0x30, 0, handleFamilyTreeButtons);
            for (i = 0; i < FAMILY_TREE_SPRITES; i++) {
                if (tree->sprites[i] != 0xFFFF) {
                    tree->buttonSprites[addObjectButton(tree->sprites[i], 0, tree->buttons)] = i;
                }
            }
            tree->state = 0x1F4;
            break;
        case 0x1F4:
            if (tree->unk20 != 0) {
                tree->state = 0x2710;
            }
            break;
        case 0x2710:
            if (tree->flags & 1) {
                startSubMapFadeIn();
            }
            tree->state++;
            break;
        case 0x2711:
            if ((tree->flags & 1) && isMainPaletteFadeRunning() == 1) {
                return;
            }
            closeFamilyTree();
            break;
    }
}

/* The family tree's touch buttons callback: switches the selected
 * ancestor, and leaves the tree on B or a tap. */
void handleFamilyTreeButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct FamilyTree *tree;
    u16 held;
    struct Window *window;
    struct Rect rect;

    tree = findTask(data_021da400);
    held = getPadPressed();
    getPadRepeat();
    window = getWindow(tree->windows[1]);
    if (tree->selected != cursor) {
        if (tree->selected != -1) {
            clearSubActorFlash(tree->sprites[tree->buttonSprites[tree->selected]]);
        }
        startSubActorFlash(tree->sprites[tree->buttonSprites[cursor]], 0x421);
        drawFamilyTreeAncestor(tree->windows[0], tree->digimon, tree->buttonSprites[cursor]);
        getSubActorRect(&rect, tree->sprites[tree->buttonSprites[cursor]]);
        setSubSpritePos(window->sprites[12], (u16) (rect.x + rect.width / 2 + 8), (u16) rect.y);
        tree->selected = cursor;
    }
    if ((held & PAD_BUTTON_B) || isSpriteTapped(window->sprites[11]) != 0) {
        playSound(3);
        tree->unk20 = 1;
    }
}

/* Fills a family tree window's text and sprite with an ancestor's data:
 * index 0 is the Digimon itself, 1 to 2 its parents and 3 to 6 its
 * grandparents. */
void drawFamilyTreeAncestor(u8 window, struct Digimon *digimon, s32 index) {
    struct Window *win;
    u16 *tamer;
    struct DigimonAncestor *ancestor;
    u16 tamerName[0x10];
    u16 name[0x10];
    u16 *displayName;
    struct Rect rect;
    s32 species;

    win = getWindow(window);
    switch (index) {
        case 0:
            if (digimon->unk108 & 0x20) {
                tamer = (u16 *) data_021da40c->playerName.text;
            } else {
                tamer = (u16 *) PLAYER_NAME.text;
            }
            displayName = (u16 *) digimon->name;
            species     = (u16) digimon->species;
            break;
        case 1:
            ancestor = &digimon->parents[0];
            break;
        case 2:
            ancestor = &digimon->parents[1];
            break;
        case 3:
            ancestor = &digimon->grandparents[0];
            break;
        case 4:
            ancestor = &digimon->grandparents[1];
            break;
        case 5:
            ancestor = &digimon->grandparents[2];
            break;
        case 6:
            ancestor = &digimon->grandparents[3];
            break;
    }
    if (index != 0) {
        bytesToWideText(tamerName, ancestor->tamerName);
        bytesToWideText(name, ancestor->name);
        species     = (u16) ancestor->species;
        tamer       = tamerName;
        displayName = name;
    }
    rect.x = 0x20;
    if (index < 1) {
        rect.y = 0;
    } else if (index < 3) {
        rect.y = 9;
    } else {
        rect.y = 12;
    }
    rect.width  = 0x14;
    rect.height = 2;
    drawWindowFrame20(window, -1, rect, 0, 0);
    drawWindowText(window, 10, 3, 5, 2, tamer, 0, 2, 0x80);
    drawWindowText(window, 7, 5, 8, 2, displayName, 10, 1, 0);
    setMainSpritePos(win->sprites[0], (u16) (win->x * 8 + 0x20), (u16) (win->y * 8 + 0x38));
    setMainSpriteAnim(win->sprites[0], (s16) getSpeciesRecordByte3(species), -1);
}
