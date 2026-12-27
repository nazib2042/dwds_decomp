#include "menus/digimon/digimon_menu_open.h"
#include "battle/ability_bonus.h"
#include "battle/battle_mode/battle_bg.h"
#include "battle/characters/chr_system.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digimon_menu.h"
#include "menus/digimon/digimon_menu_status.h"
#include "menus/widgets/window_anim.h"
#include "title/title_menu.h"

/* Opens the Digimon menu: loads its overlays, makes its task, its work block
 * and its scroll lists, and shows its backgrounds, fonts, window frame and
 * sprites. */
void openDigimonMenu(void) {
    struct DigimonMenu *menu;
    s32 i;

    clearItemCache();
    loadOverlay(0);
    loadOverlay(3);
    func_020a3454(9);
    menu                 = (struct DigimonMenu *) createTask(tickDigimonMenu, 0x11A);
    DIGIMON_MENU_TASK_ID = getTaskId(menu);
    DIGIMON_MENU         = menu;
    menu->task.onEnd     = onDigimonMenuEnd;
    menu->unk20          = &data_021db5f8;

    menu->work = heapAlloc(sizeof(struct DigimonMenuWork), 4);
    func_02030f18(menu->work, 0, sizeof(struct DigimonMenuWork));
    for (i = 0; i < 6; i++) {
        menu->work->rowSprites[i] = -1;
    }
    menu->unk28 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->unk28, sizeof(struct ScrollList));
    menu->unk2C = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->unk2C, sizeof(struct ScrollList));
    menu->techniques = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->techniques, sizeof(struct ScrollList));
    menu->traits = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->traits, sizeof(struct ScrollList));
    menu->equipSlots = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->equipSlots, sizeof(struct ScrollList));
    menu->popup = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->popup, sizeof(struct ScrollList));
    menu->tab = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->tab, sizeof(struct ScrollList));
    menu->list0 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->list0, sizeof(struct ScrollList));
    menu->list1 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->list1, sizeof(struct ScrollList));
    menu->list2 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->list2, sizeof(struct ScrollList));
    menu->unk50 = heapAlloc(sizeof(struct ScrollList), 4);
    CLEAR(menu->unk50, sizeof(struct ScrollList));

    initMainBattleChrs(0x100);
    initSubBattleChrs(0x100);

    menu->state            = 0;
    menu->scrollBar        = -1;
    menu->unk58            = -1;
    menu->unk5C            = -1;
    menu->rowButtons       = -1;
    menu->equipSlotButtons = -1;
    menu->popupButtons     = -1;
    menu->tabButtons       = -1;
    menu->list0Buttons     = -1;
    menu->list1Buttons     = -1;
    menu->list2Buttons     = -1;
    menu->windows[0]       = 0xFF;
    menu->windows[1]       = 0xFF;
    menu->windows[2]       = 0xFF;
    menu->windows[3]       = 0xFF;
    menu->windows[4]       = 0xFF;
    menu->windows[5]       = 0xFF;
    menu->windows[6]       = 0xFF;
    menu->redraw           = 0;
    menu->hidden           = 0;

    loadDigimonMenuBgs(menu);
    func_ov006_022880d0(menu);
    func_020aa340(2, 1);
    func_020aa308(2, 1);
    loadDigimonMenuFonts();
    loadMainWindowFrameInSlot(1, 2);
    loadSubWindowFrameInSlot(0, 2);
    menu->windows[0]   = createMenuWindow(10, 1, 0, 0);
    menu->work->unk328 = createSubSprite(0x3A9, 0, 0, 0xF, 0);
    menu->work->unk324 = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
    menu->work->unk32C = createMainSprite(0x21E, 0xA4, 0xB0, 0xE, 0);
    func_ov002_0224b80c();
    func_ov002_0224b824();
}

/* Sets the Digimon menu's screens up again, as openDigimonMenu first did,
 * once a screen its run function opened over them has closed: the battle
 * characters' overlay (ov001), the backgrounds, fonts, window frames and
 * sprites. */
void restoreDigimonMenu(void) {
    struct DigimonMenu *menu;

    loadOverlay(3);
    func_020a3454(9);
    initMainBattleChrs(0x100);
    initSubBattleChrs(0x100);
    menu = findTask(DIGIMON_MENU_TASK_ID);
    loadDigimonMenuBgs(menu);
    func_ov006_022880d0(menu);
    func_020aa340(2, 1);
    func_020aa308(2, 1);
    loadDigimonMenuFonts();
    loadMainWindowFrameInSlot(1, 2);
    loadSubWindowFrameInSlot(0, 2);
    menu->windows[0]   = createMenuWindow(10, 1, 0, 0);
    menu->work->unk328 = createSubSprite(0x3A9, 0, 0, 0xF, 0);
    menu->work->unk324 = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
    menu->work->unk32C = createMainSprite(0x21E, 0xA4, 0xB0, 0xE, 0);
    func_ov002_0224b80c();
    func_ov002_0224b824();
}

/* The Digimon menu task's onEnd: frees its blocks and forgets the task. */
void onDigimonMenuEnd(void) {
    struct DigimonMenu *menu = (struct DigimonMenu *) getCurrentTask();

    heapFree(menu->work);
    heapFree(menu->unk28);
    heapFree(menu->unk2C);
    heapFree(menu->techniques);
    heapFree(menu->traits);
    heapFree(menu->equipSlots);
    heapFree(menu->popup);
    heapFree(menu->tab);
    heapFree(menu->list0);
    heapFree(menu->list1);
    heapFree(menu->list2);
    heapFree(menu->unk50);
    DIGIMON_MENU_TASK_ID = -1;
    DIGIMON_MENU         = NULL;
    freeTextBank();
}
