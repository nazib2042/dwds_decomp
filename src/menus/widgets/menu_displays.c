#include "menus/widgets/menu_displays.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "menus/widgets/digimon_detail.h"
#include "menus/widgets/icon_display.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/item_menu_panel.h"
#include "menus/widgets/number_display.h"
#include "menus/widgets/skill_displays.h"
#include "menus/widgets/status_window.h"
#include "menus/widgets/unit_panel_slots.h"
#include "menus/widgets/window_anim.h"

/* Frees the back button's group. Written out three times: twice inside
 * another test of the same id, so the original had an inline function. */
static inline void freeBackButtonGroup(void) {
    if (BACK_BUTTON_GROUP == -1) {
        return;
    }
    closeButtonGroup(BACK_BUTTON_GROUP);
    BACK_BUTTON_GROUP = -1;
}

/* Clears a text window and makes it a 20 by 4 tile window on bg. */
void createWideTextWindow(s32 text, struct TextWindow *window, u8 bg, s16 unkA, u16 font, u16 flags) {
    struct ScreenCopy copy;
    void *message;

    if (window->width != 0 && window->height != 0) {
        freeWindowImage(window);
        memset(window, 0, sizeof(struct TextWindow));
    }
    copy.bg        = bg;
    copy.unk2      = 0;
    copy.unk4      = 0;
    copy.x         = 9;
    copy.y         = 2;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 0x14;
    copy.height    = 4;
    copy.src       = NULL;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    if (flags & 1) {
        copySubBgScreenAndFlush((u8 *) &copy);
    } else {
        copyMainBgScreenAndFlush((u8 *) &copy);
    }
    setTextFlag80();
    message        = getMenuHelpText(text);
    window->unk4   = bg;
    window->unkA   = unkA + 1;
    window->font   = font;
    window->width  = 0x14;
    window->height = 4;
    window->unk1C  = allocVramTransferData(0xA00);
    window->unk20  = allocVramTransferData(0xA0);
    window->flags  = flags;
    initTextCanvas(window);
    printTextToCanvas(window, message, 0, 0x270F);
    drawWindowImage(9, 2, window);
    clearTextFlag80();
}

/* Clears a text window and makes it a 12 by 4 tile window on bg. */
void createNarrowTextWindow(s32 text, struct TextWindow *window, u8 bg, s16 unkA, u16 font, u16 flags) {
    struct ScreenCopy copy;
    void *message;

    if (window->width != 0 && window->height != 0) {
        freeWindowImage(window);
        memset(window, 0, sizeof(struct TextWindow));
    }
    copy.bg        = bg;
    copy.unk2      = 0;
    copy.unk4      = 0;
    copy.x         = 0x12;
    copy.y         = 0xF;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 0xC;
    copy.height    = 4;
    copy.src       = NULL;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    if (flags & 1) {
        copySubBgScreenAndFlush((u8 *) &copy);
    } else {
        copyMainBgScreenAndFlush((u8 *) &copy);
    }
    setTextFlag80();
    message        = getMenuHelpText(text);
    window->unk4   = bg;
    window->unkA   = unkA + 1;
    window->font   = font;
    window->width  = 0xC;
    window->height = 4;
    window->unk1C  = allocVramTransferData(0x600);
    window->unk20  = allocVramTransferData(0x60);
    window->flags  = flags;
    initTextCanvas(window);
    printTextToCanvas(window, message, 0, 0x270F);
    drawWindowImage(0x12, 0xF, window);
    clearTextFlag80();
}

/* Copies a background strip to the main screen, or to the sub screen when
 * flags bit 0 is set. */
void copyMenuBackgroundStrip(u8 bg, s32 flags) {
    struct ScreenCopy copy;

    copy.bg        = bg;
    copy.unk2      = 0;
    copy.unk4      = 0;
    copy.x         = 0x12;
    copy.y         = 0xF;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 0xC;
    copy.height    = 4;
    copy.src       = NULL;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    if (flags & 1) {
        copySubBgScreenAndFlush((u8 *) &copy);
    } else {
        copyMainBgScreenAndFlush((u8 *) &copy);
    }
}

/* Makes a back button: touching the rect or pressing one of the keys sets
 * *state to nextState and frees the button. */
void createBackButton(s16 *state, s16 nextState, s16 x, s16 y, s16 width, s16 height, s32 keys) {
    struct ButtonGroup *group;
    struct BackButton *button;

    if (BACK_BUTTON_GROUP != -1) {
        freeBackButtonGroup();
    }
    BACK_BUTTON_GROUP = createButtonGroup(0x38, 0, onBackButton);
    addRectButton(x, y, width, height, 0, BACK_BUTTON_GROUP);
    group             = findTask(BACK_BUTTON_GROUP);
    button            = (struct BackButton *) group->work;
    button->state     = state;
    button->nextState = nextState;
    button->keys      = keys;
}

/* The back button's callback. */
void onBackButton(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct BackButton *button = (struct BackButton *) group->work;
    u16 keys                  = button->keys;

    if (!(keys & getPadPressed()) && takeButtonGroupTap(BACK_BUTTON_GROUP) == 0) {
        return;
    }
    *button->state = button->nextState;
    freeBackButtonGroup();
}

/* Frees the back button. */
void closeBackButton(void) {
    freeBackButtonGroup();
}

/* Forgets the menu displays' task without ending it. */
void resetMenuDisplays(void) {
    MENU_DISPLAYS_TASK  = NULL;
    MENU_DISPLAYS_USERS = 0;
}

/* Starts the menu displays' task, or adds a user when it is already running. */
void startMenuDisplaysTask(void) {
    s32 i;

    MENU_DISPLAYS_USERS += 1;
    if (MENU_DISPLAYS_TASK != NULL) {
        return;
    }
    memset(WINDOW_SLIDES, -1, sizeof(WINDOW_SLIDES));
    for (i = 0; i < 8; i++) {
        WINDOW_SLIDES[i].flags = 0;
    }
    memset(WINDOW_CLOSES, -1, sizeof(WINDOW_CLOSES));
    for (i = 0; i < 8; i++) {
        WINDOW_CLOSES[i].flags = 0;
    }
    CLEAR(DIGIMON_DETAILS, sizeof(DIGIMON_DETAILS));
    CLEAR(STATUS_WINDOWS, sizeof(STATUS_WINDOWS));
    CLEAR(NUMBER_DISPLAYS, sizeof(NUMBER_DISPLAYS));
    CLEAR(ABILITY_DISPLAY, sizeof(ABILITY_DISPLAY));
    CLEAR(ABILITY_LIST_DISPLAY, sizeof(ABILITY_LIST_DISPLAY));
    CLEAR(MOVE_DISPLAY, sizeof(MOVE_DISPLAY));
    CLEAR(MOVE_LIST_DISPLAY, sizeof(MOVE_LIST_DISPLAY));
    CLEAR(EQUIPMENT_DISPLAY, sizeof(EQUIPMENT_DISPLAY));
    CLEAR(EQUIPPED_DISPLAY, sizeof(EQUIPPED_DISPLAY));
    CLEAR(ITEM_RECORD_DISPLAY, sizeof(ITEM_RECORD_DISPLAY));
    CLEAR(BAG_DISPLAY, sizeof(BAG_DISPLAY));
    CLEAR(ITEM_NAME_DISPLAY, sizeof(ITEM_NAME_DISPLAY));
    CLEAR(KEY_ITEM_DISPLAY, sizeof(KEY_ITEM_DISPLAY));
    CLEAR(ITEM_MENU_PANELS, sizeof(ITEM_MENU_PANELS[0]));
    CLEAR(&ICON_DISPLAY, sizeof(ICON_DISPLAY));
    CLEAR(&UNIT_PANEL_SLOTS, sizeof(UNIT_PANEL_SLOTS));
    UNIT_PANEL_SLOTS.sprite = -1;
    for (i = 0; i < UNIT_PANEL_SPRITES; i++) {
        UNIT_PANEL_SLOTS.sprites[i] = -1;
    }
    for (i = 0; i < UNIT_PANEL_SLOT_COUNT; i++) {
        UNIT_PANEL_SLOTS.ids[i] = 0xFFFF;
    }
    MAIN_WINDOW_FRAME_SLOT    = -1;
    SUB_WINDOW_FRAME_SLOT     = -1;
    BACK_BUTTON_GROUP         = -1;
    MENU_DISPLAYS_TASK        = createTask(&tickMenuDisplays, 0x11B);
    MENU_DISPLAYS_TASK->onEnd = NULL;
}

/* Releases the menu displays: the last screen using them ends their task,
 * with every task of its priority. */
void releaseMenuDisplays(void) {
    MENU_DISPLAYS_USERS -= 1;
    if (MENU_DISPLAYS_USERS > 0) {
        return;
    }
    endTasksOfPriority(0x11B);
    MENU_DISPLAYS_TASK  = NULL;
    MENU_DISPLAYS_USERS = 0;
}
