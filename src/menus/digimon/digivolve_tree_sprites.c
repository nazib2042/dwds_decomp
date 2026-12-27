#include "menus/digimon/digivolve_tree_sprites.h"
#include "engine/data.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "menus/digimon/data.h"

/* Makes the tree's next-form sprites of one look: 0x1FF in the selected
 * form's column and 0x200 in the columns after. */
void func_ov006_02294510(struct DigivolveScreen *screen) {
    s32 i;

    for (i = 1; i < 5; i++) {
        screen->work->unk74[i * 3] = createMainSprite(0x1FF, 0, 0, 0xA, 0);
        addMainSpriteFlags(screen->work->unk74[i * 3], SPRITE_HIDDEN);
        screen->work->unk74[i * 3 + 1] = createMainSprite(0x200, 0, 0, 0xA, 0);
        addMainSpriteFlags(screen->work->unk74[i * 3 + 1], SPRITE_HIDDEN);
        screen->work->unk74[i * 3 + 2] = createMainSprite(0x200, 0, 0, 0xA, 0);
        addMainSpriteFlags(screen->work->unk74[i * 3 + 2], SPRITE_HIDDEN);
    }
}

/* Makes the tree's stage sprites, one for each column: the look of 0x1FA for
 * the digimon's own stage, that of 0x1FB for the others. */
void func_ov006_02294440(struct DigivolveScreen *screen) {
    s32 i;
    s32 stage;

    stage = func_020a30d4(getSpeciesStage(screen->digimon->species));
    for (i = 0; i < 5; i++) {
        if (stage == i) {
            screen->work->stageSprites[i] = createMainSprite(0x1FA, 0, 0, 11, 0);
            addMainSpriteFlags(screen->work->stageSprites[i], SPRITE_HIDDEN);
        } else {
            screen->work->stageSprites[i] = createMainSprite(0x1FB, 0, 0, 11, 0);
            addMainSpriteFlags(screen->work->stageSprites[i], SPRITE_HIDDEN);
        }
    }
}

/* Makes the tree's next-form icon sprites, one for each form the selected
 * one can take next. */
void func_ov006_0229434c(struct DigivolveScreen *screen) {
    s32 i;

    for (i = 1; i < 5; i++) {
        screen->work->unkC4[i * 3] = createMainSprite(0x1F9, 0, 0, 0xB, 0);
        addMainSpriteFlags(screen->work->unkC4[i * 3], SPRITE_HIDDEN);
        screen->work->unkC4[i * 3 + 1] = createMainSprite(0x1F9, 0, 0, 0xB, 0);
        addMainSpriteFlags(screen->work->unkC4[i * 3 + 1], SPRITE_HIDDEN);
        screen->work->unkC4[i * 3 + 2] = createMainSprite(0x1F9, 0, 0, 0xB, 0);
        addMainSpriteFlags(screen->work->unkC4[i * 3 + 2], SPRITE_HIDDEN);
    }
}

/* Lays out the digimon's forms: makes their actors, hidden their links from
 * the second form on, and shows the icons of the forms it has had. */
void func_ov006_022941ac(struct DigivolveScreen *screen, s32 resetSelection) {
    /* match depends on the declaration order: it gives the original's
     * registers. */
    struct DigivolveOffsets offsets = data_ov006_0229f274;
    s32 i;
    s16 cursor;
    u16 kind;
    s16 x;
    s16 y;

    cursor = 0;
    for (i = 0; i < 5; i++) {
        screen->work->historyX[i] = offsets.values[i * 2];
        screen->work->historyY[i] = offsets.values[i * 2 + 1];
        if (screen->work->history[i] != -1) {
            kind                           = (u16) func_020a3224(screen->work->history[i]);
            x                              = screen->work->scrollX + screen->work->historyX[i];
            y                              = screen->work->scrollY + screen->work->historyY[i];
            screen->work->historyActors[i] = func_020c8410(kind, x, y, (u16) i);
            if (i > 0) {
                clearMainSpriteFlags(screen->work->historyLinks[i], SPRITE_HIDDEN);
            }
            clearMainSpriteFlags(screen->work->stageSprites[i], SPRITE_HIDDEN);
            if (resetSelection == 0) {
                screen->currentActor = screen->work->historyActors[i];
                screen->selected     = screen->work->historyActors[i];
                screen->species      = screen->work->history[i];
                screen->tree->cursor = cursor;
                cursor++;
            }
        } else {
            screen->work->historyActors[i] = 0xFFFF;
        }
    }
}

/* Lays out the forms selected's column can take next: removes the old actors
 * and shows the new ones. */
void func_ov006_02293f48(struct DigivolveScreen *screen) {
    /* match depends on the declaration order: it gives the original's
     * registers. */
    struct DigivolveNextOffsets offsets = data_ov006_0229f254;
    s32 column;
    struct Actor *actor;
    s32 relation;
    s32 stage;
    s32 base;
    s32 i;
    s32 index;
    s32 kind;

    stage    = screen->species;
    relation = func_ov006_0229376c(screen);
    stage    = getSpeciesStage(stage);
    column   = func_020a30d4(stage) + 1;
    if (column >= 5) {
        return;
    }
    if (relation == 0) {
        func_ov006_02293ea0(screen);
    } else if (relation == 1) {
        func_ov006_02293dd8(screen, stage);
    }
    actor = getMainActor(screen->selected);
    base  = column * 3;
    index = base;
    for (i = 0; i < 3; i++) {
        if (screen->work->next[index] != -1) {
            kind                       = func_020a3224(screen->work->next[index]);
            screen->work->nextX[index] = actor->x - screen->work->scrollX + offsets.values[i * 2];
            screen->work->nextY[index] = actor->y - screen->work->scrollY + offsets.values[i * 2 + 1];
            /* The game passes nextX for the actor's y as well. */
            screen->work->nextActors[index] =
                func_020c8410((u16) kind, (s16) (screen->work->scrollX + screen->work->nextX[index]),
                              (s16) (screen->work->scrollY + screen->work->nextX[index]), (u16) (index + 5));
            screen->work->nextFrom[column] = screen->selected;
            if (column > 0) {
                clearMainSpriteFlags(screen->work->unk74[index], SPRITE_HIDDEN);
                clearMainSpriteFlags(screen->work->unkC4[index], SPRITE_HIDDEN);
            }
        } else {
            screen->work->nextActors[index] = 0xFFFF;
        }
        index++;
    }
    if (screen->work->nextActors[base] == 0xFFFF && screen->work->nextActors[base + 1] == 0xFFFF &&
        screen->work->nextActors[base + 2] == 0xFFFF) {
        screen->work->nextFrom[column] = 0xFFFF;
    }
}

/* Takes down every next form's actor and hides its sprites. */
void func_ov006_02293ea0(struct DigivolveScreen *screen) {
    s32 i;
    s32 j;
    s32 index;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            index = i * 3 + j;
            if (screen->work->nextActors[index] != 0xFFFF) {
                func_020c7060(screen->work->nextActors[index]);
                screen->work->nextActors[index] = 0xFFFF;
                addMainSpriteFlags(screen->work->unk74[index], SPRITE_HIDDEN);
                addMainSpriteFlags(screen->work->unkC4[index], SPRITE_HIDDEN);
            }
        }
        screen->work->nextFrom[i] = 0xFFFF;
    }
}

/* Takes down the next form actors from the column after stage down and hides
 * their sprites. */
void func_ov006_02293dd8(struct DigivolveScreen *screen, s32 stage) {
    s16 first;
    s32 i;
    s32 j;
    s32 index;

    first = func_020a30d4(stage) + 1;
    for (i = first; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            index = i * 3 + j;
            if (screen->work->nextActors[index] != 0xFFFF) {
                func_020c7060(screen->work->nextActors[index]);
                screen->work->nextActors[index] = 0xFFFF;
                addMainSpriteFlags(screen->work->unk74[index], SPRITE_HIDDEN);
                addMainSpriteFlags(screen->work->unkC4[index], SPRITE_HIDDEN);
            }
        }
        screen->work->nextFrom[i] = 0xFFFF;
    }
}
