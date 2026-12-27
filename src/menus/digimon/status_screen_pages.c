#include "menus/digimon/status_screen_pages.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "menus/digimon/data.h"
#include "menus/digimon/status_screen_techniques.h"
#include "menus/widgets/skill_displays.h"
#include "menus/widgets/status_window.h"

/* Shows the Digimon's status in window 2, with the stat texts at tile 7,
 * their backgrounds at 8 and 9 and the tile base 0x30. */
void func_ov006_0228ca34(struct StatusScreen *screen) {
    struct StatusParams status;

    func_020e23c0(&status, 0, sizeof(status));
    func_020a29c4(screen->species, &screen->work->digimon);
    screen->work->digimon.expCurve = 0xFF;
    screen->work->digimon.unk1D    = 0xFF;
    status.digimon                 = &screen->work->digimon;
    status.window                  = screen->windows[2];
    status.x                       = 1;
    status.y                       = 5;
    status.unk6                    = 1;
    status.unk8                    = 1;
    status.unk10                   = 7;
    status.unk12                   = 8;
    status.unk14                   = 9;
    status.unk16                   = 0xE;
    status.unk24                   = 2;
    status.unk26                   = 0x30;
    status.unk28                   = 2;
    status.unk2A                   = 0;
    status.unk22                   = 1;
    status.unk2C                   = 0;
    drawStatusWindow(0, &status);
}

/* Closes the status window of func_ov006_0228ca34. */
void func_ov006_0228ca14(void) {
    freeStatusWindowSprites(0);
    func_020587fc(0);
}

/* Shows the Digimon's status in window 4. */
void func_ov006_0228c960(struct StatusScreen *screen) {
    struct StatusParams status;

    func_020e23c0(&status, 0, sizeof(status));
    func_020a29c4(screen->species, &screen->work->digimon);
    screen->work->digimon.expCurve = 0xFF;
    screen->work->digimon.unk1D    = 0xFF;
    status.digimon                 = &screen->work->digimon;
    status.window                  = screen->windows[4];
    status.x                       = 1;
    status.y                       = 5;
    status.unk6                    = 1;
    status.unk8                    = 1;
    status.unk10                   = 0;
    status.unk12                   = 1;
    status.unk14                   = 2;
    status.unk16                   = 0xE;
    status.unk24                   = 2;
    status.unk26                   = 0x50;
    status.unk28                   = 2;
    status.unk2A                   = 1;
    status.unk22                   = 2;
    status.unk2C                   = 1;
    drawStatusWindow(0, &status);
}

/* Closes the status window of func_ov006_0228c960. */
void func_ov006_0228c940(void) {
    freeStatusWindowSprites(0);
    func_020587fc(0);
}

/* Shows the Digimon in func_02054e00's display in window 8, its first skill in
 * func_02056940's in window 7 once it has its species' level for it, and its
 * status in window 2. */
void func_ov006_0228c780(struct StatusScreen *screen) {
    struct StatusParams status;
    struct Params02056940 skill;
    struct Params02054e00 params;
    struct SpeciesData *species;

    func_020a29c4(screen->species, &screen->work->digimon);
    screen->work->digimon.expCurve = 0xFF;
    screen->work->digimon.unk1D    = 0xFF;
    params.digimon                 = &screen->work->digimon;
    species                        = loadSpeciesData(params.digimon->species);
    params.window                  = screen->windows[8];
    params.x                       = 1;
    params.y                       = 0;
    params.unkC                    = 7;
    params.unk10                   = 8;
    params.unkE                    = 9;
    params.unk12                   = 0;
    params.unk14[0]                = 1;
    params.unk14[1]                = 2;
    params.unk14[2]                = 3;
    params.unk14[3]                = 4;
    params.unk14[4]                = 5;
    params.unk14[5]                = 6;
    params.unk20                   = 2;
    params.unk22                   = 1;
    params.unk24                   = 2;
    params.unk26                   = 0;
    func_02054e00(0, &params);
    if (params.digimon->level >= species->unk34) {
        skill.item = params.digimon->skills[0];
    } else {
        skill.item = 0xFFFF;
    }
    skill.window = screen->windows[7];
    skill.x      = 0;
    skill.y      = 4;
    skill.unk6   = 1;
    skill.unk8   = 1;
    skill.unkC   = 3;
    skill.unk10  = 4;
    skill.unkE   = 5;
    skill.unk12  = 2;
    skill.unk14  = 0x50;
    skill.unk16  = 2;
    skill.unk18  = 1;
    func_02056940(0, &skill);
    func_020e23c0(&status, 0, sizeof(status));
    status.digimon = &screen->work->digimon;
    status.window  = screen->windows[2];
    status.x       = 1;
    status.y       = 5;
    status.unk6    = 1;
    status.unk8    = 1;
    status.unk10   = 0;
    status.unk12   = 1;
    status.unk14   = 2;
    status.unk16   = 0xE;
    status.unk24   = 2;
    status.unk26   = 0xC2;
    status.unk28   = 2;
    status.unk2A   = 1;
    status.unk22   = 2;
    status.unk2C   = 0;
    drawStatusWindow(0, &status);
}

/* Closes the status window and the trait displays of func_ov006_0228c780. */
void func_ov006_0228c740(void) {
    freeStatusWindowSprites(0);
    func_020587fc(0);
    freeAbilityDisplaySprites(0);
    closeAbilityDisplay(0);
    func_02054cb8(0);
    closeAbilityListDisplay(0);
}

/* Shows func_02053200's display of the Digimon in window 6 and its first
 * ability in func_020539ac's in window 5. */
void func_ov006_0228c660(struct StatusScreen *screen) {
    struct Params020539ac ability;
    struct Params02053200 params;

    params.window = screen->windows[6];
    params.x      = 0;
    params.y      = 0;
    func_020a29c4(screen->species, &screen->work->digimon);
    screen->work->digimon.expCurve = 0xFF;
    screen->work->digimon.unk1D    = 0xFF;
    params.digimon                 = &screen->work->digimon;
    params.unkC                    = 1;
    params.unkE                    = 2;
    params.unk10                   = 0xD0;
    params.unk12                   = 2;
    params.unk14                   = 0;
    func_02053200(0, &params);
    ability.unkA   = params.digimon->abilities[0];
    ability.unkC   = params.digimon->unk2C[0];
    ability.window = screen->windows[5];
    ability.x      = 1;
    ability.y      = 4;
    ability.unk6   = 1;
    ability.unk8   = 1;
    ability.unk10  = 0;
    ability.unk12  = 1;
    ability.unk14  = 2;
    ability.unk16  = 0;
    ability.unk18  = 2;
    ability.unk1A  = 0;
    func_020539ac(0, &ability);
}

/* Closes the technique displays of func_ov006_0228c660. */
void func_ov006_0228c630(void) {
    freeMoveListDisplaySprite(0);
    closeMoveListDisplay(0);
    freeMoveDisplaySprite(0);
    closeMoveDisplay(0);
}

/* Makes the technique menu: the five sprites around the circle, its button
 * group and the sprites' priorities, flags, animations and colors. */
void func_ov006_0228c378(struct StatusScreen *screen) {
    struct ButtonGroup *group;
    s32 i;

    createMainSpriteAt(0x3BF, 0xA4, 0x32, 0, 0, 5);
    createMainSpriteAt(0x3BF, 0xB0, 0x54, 0, 0, 4);
    createMainSpriteAt(0x3BF, 0xD8, 0x54, 0, 0, 3);
    createMainSpriteAt(0x3BF, 0xE4, 0x32, 0, 0, 2);
    createMainSpriteAt(0x3BF, 0xC4, 0x1C, 0, 0, 1);
    addMainSpriteFlags(1, 0x10);
    addMainSpriteFlags(2, 0x10);
    addMainSpriteFlags(3, 0x10);
    addMainSpriteFlags(4, 0x10);
    addMainSpriteFlags(5, 0x10);
    setMainSpriteBgPriority(1, 0);
    setMainSpriteBgPriority(2, 0);
    setMainSpriteBgPriority(3, 0);
    setMainSpriteBgPriority(4, 0);
    setMainSpriteBgPriority(5, 0);
    setMainSpriteAnim(1, 0, -1);
    setMainSpriteAnim(2, 6, -1);
    setMainSpriteAnim(3, 0xE, -1);
    setMainSpriteAnim(4, 0xB, -1);
    setMainSpriteAnim(5, 5, -1);
    screen->buttons = createButtonGroup(0x38, screen->unk4C, func_ov006_0228b8bc);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229f1e8[i * 4], data_ov006_0229f1e8[i * 4 + 1], data_ov006_0229f1e8[i * 4 + 2],
                      data_ov006_0229f1e8[i * 4 + 3], 0, screen->buttons);
    }
    group          = findTask(screen->buttons);
    group->work[0] = 0;
    group->work[1] = 1;
    group->work[2] = 2;
    group->work[3] = 3;
    group->work[4] = 4;
    func_0203e878(1, (u16) (group->work[0] + 0x40));
    func_0203e878(2, (u16) (group->work[1] + 0x40));
    func_0203e878(3, (u16) (group->work[2] + 0x40));
    func_0203e878(4, (u16) (group->work[3] + 0x40));
    func_0203e878(5, (u16) (group->work[4] + 0x40));
    group->work[5] = 0;
    group->work[6] = 0;
}

/* Sets work[6] of the page's button group to 20. */
void func_ov006_0228c358(struct StatusScreen *screen) {
    struct ButtonGroup *group = findTask(screen->buttons);

    group->work[6] = 20;
}

/* Frees main screen sprites 1 to 5 and closes the button group of
 * func_ov006_0228c378. */
void func_ov006_0228c308(struct StatusScreen *screen) {
    freeMainSprite(1);
    freeMainSprite(2);
    freeMainSprite(3);
    freeMainSprite(4);
    freeMainSprite(5);
    if (screen->buttons == -1) {
        return;
    }
    closeButtonGroup(screen->buttons);
    screen->buttons = -1;
}

/* Whether the page has no button group. */
u8 func_ov006_0228c2ec(struct StatusScreen *screen) {
    return screen->buttons == -1;
}
