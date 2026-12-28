#include "engine/window/popup.h"
#include "engine/bg/bg_layers.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_buffers.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"

/* The message window's button callback, defined in message_box.c. */
void messageWindowButtonCallback(s16 touched, s16 cursor, struct ButtonGroup *group);

/* The message window's task: opens its window above the text it shows, sets
 * up its buttons and cursor rectangle, and waits for a choice. */
void runMessageWindowTask(void) {
    struct Menu *menu;
    struct Window *window;
    struct WindowParams params;
    struct Rect rect;
    u16 pressed;
    s8 palette;

    menu    = (struct Menu *) getCurrentTask();
    pressed = getPadPressed();
    if (menu->wait > 0) {
        menu->wait--;
        return;
    }
    switch (menu->state) {
        case 0:
            if (menu->flags & 0x800) {
                menu->unk40[8]   = 0;
                menu->unk40[9]   = 0;
                menu->unk50[0]   = 3;
                menu->unk50[1]   = 0x13;
                menu->unk50[2]   = 0x1A;
                menu->unk50[3]   = 5;
                menu->textX      = 1;
                menu->textY      = 1;
                menu->textWidth  = 0x1E;
                menu->textHeight = 0x10;
                menu->unk58[0]   = 0x1E;
                menu->unk58[1]   = 0x11;
                params.unk8      = 0x20;
                params.unkA      = 1;
                params.width     = 0x20;
                params.height    = 0x18;
                params.unk14     = 0x1E0;
            } else {
                if (menu->flags & 0x200) {
                    menu->unk40[8] = 3;
                    menu->unk40[9] = 3;
                } else if (menu->flags & 0x400) {
                    menu->unk40[8] = 3;
                    menu->unk40[9] = 7;
                } else {
                    menu->unk40[8] = 3;
                    menu->unk40[9] = 5;
                }
                menu->unk50[0] = 0;
                menu->unk50[1] = 0xB;
                menu->unk50[2] = 0x1A;
                menu->unk50[3] = 5;
                if (menu->flags & 0x4000) {
                    menu->textX      = 1;
                    menu->textY      = 2;
                    menu->textWidth  = 0x18;
                    menu->textHeight = 6;
                    params.unk14     = 0xCE;
                } else {
                    menu->textX      = 3;
                    menu->textY      = 2;
                    menu->textWidth  = 0x14;
                    menu->textHeight = 6;
                    params.unk14     = 0x86;
                }
                menu->unk58[0] = 0x17;
                menu->unk58[1] = 8;
                params.unk8    = 1;
                params.unkA    = 0;
                params.width   = 0x1A;
                params.height  = 0x10;
            }
            if (menu->flags & 8) {
                palette = -menu->palette;
            } else {
                palette = menu->palette;
            }
            if (menu->flags & 4) {
                menu->gfxSlot = loadMainFontFileBgA(0x5E, -1, palette);
                params.flags  = 0xC;
            } else {
                menu->gfxSlot = loadSubFontFileBgA(0x5E, -1, palette);
                params.flags  = 0xD;
            }
            if (menu->flags & 0x400) {
                params.x      = (s8) menu->unk40[8] - 0x20;
                params.y      = (s8) menu->unk40[9];
                params.height = 9;
            } else {
                params.x = (s8) menu->unk40[8];
                params.y = (s8) menu->unk40[9] + 0x18;
            }
            params.gfxSlot  = (s8) menu->gfxSlot;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            menu->window    = createWindow(&params);
            window          = getWindow(menu->window);
            if (!(menu->flags & 0x400)) {
                fillWindowMap24(menu->window, menu->unk50[0], menu->unk50[1], menu->unk50[2], menu->unk50[3], window->unk4);
            }
            drawWindowTextBg2(menu->window, menu->textX, menu->textY, menu->textWidth, menu->textHeight, menu->text, 0,
                              (u8) menu->palette, 3, 2, 0);
            setWindowRedrawRectWithSize(menu->window, (s8) menu->unk40[8], (s8) menu->unk40[9], 4, 2);
            menu->state++;
            break;
        case 1:
            if (hasWindowFlag200(menu->window) == 0) {
                menu->state = 0xC8;
            }
            break;
        case 0xC8:
            window = getWindow(menu->window);
            createWindowSprite(0x21A, 0x3E7, 0x3E7, (u16) menu->unk3D, 0, 0, 0, 0, menu->window, 0);
            if (menu->flags & 0x400) {
                menu->wait  = 0x78;
                menu->unk3E = -1;
                menu->state = 0x320;
                return;
            }
            if ((menu->flags & 2) == 0) {
                if (menu->flags & 0x100) {
                    menu->count    = 1;
                    menu->buttons  = createButtonGroup(7, menu->cursor, messageWindowButtonCallback);
                    menu->unk40[0] = addRectButton((s16) ((window->x * 8) + 0x78), (s16) ((window->y * 8) + 0x60), 0x58, 0x20,
                                                   0, menu->buttons);
                    rect.x         = 1;
                    rect.y         = 0x15;
                    rect.width     = 0x1A;
                    rect.height    = 5;
                    drawWindowFrame24(menu->window, (s8) menu->gfxSlot, rect, 0, 0xB);
                    redrawWindow(menu->window);
                } else {
                    menu->count    = 2;
                    menu->buttons  = createButtonGroup(7, menu->cursor, messageWindowButtonCallback);
                    menu->unk40[0] = addRectButton((s16) ((window->x + menu->unk50[0]) * 8),
                                                   (s16) ((window->y + menu->unk50[1]) * 8), 0x60, 0x20, 0, menu->buttons);
                    menu->unk40[1] = addRectButton((s16) ((window->x + menu->unk50[0]) * 8 + 0x70),
                                                   (s16) ((window->y + menu->unk50[1]) * 8), 0x60, 0x20, 0, menu->buttons);
                    rect.x         = 1;
                    rect.y         = menu->cursor * 5 + 0xB;
                    rect.width     = 0x1A;
                    rect.height    = 5;
                    drawWindowFrame24(menu->window, (s8) menu->gfxSlot, rect, menu->unk50[0], menu->unk50[1]);
                    redrawWindow(menu->window);
                }
                if (menu->flags & 4) {
                    /* match depends on the returning function pointer call: the game's
                     * startMainPaletteBlink returns the effect index, though the
                     * prototype in palette_buffers.h says void. */
                    menu->unk3E = ((s32(*)(s32, s32, s32, s32, s16, s16, s16)) startMainPaletteBlink)(
                        (s16) ((menu->palette * 0x10) + 0xF), 1, 0x7FFF, 0x64, 0, 2, 0x2710);
                } else {
                    menu->unk3E = startSubPaletteBlink((s16) ((menu->palette * 0x10) + 0xF), 1, 0x7FFF, 0x64, 0, 2, 0x2710);
                }
                menu->state = 0x1F4;
                return;
            }
            if (menu->flags & 0x40) {
                menu->state = 0x2BC;
                return;
            }
            setWindowSpritePosition(menu->window, 0, (s16) ((window->x + menu->unk58[0]) * 8),
                                    (s16) ((window->y + menu->unk58[1]) * 8));
            menu->state = 0x258;
            menu->unk3E = -1;
            break;
        case 0x1F4:
            if (menu->result > -1) {
                menu->state = 0x2BC;
            }
            break;
        case 0x258:
            if ((pressed & 3) == 0 && getTouchPressed() == 0) {
                return;
            }
            playSound(1);
            menu->result = 0;
            menu->state  = 0x2BC;
            break;
        case 0x2BC:
            break;
        case 0x320:
            setWindowRedrawRectWithSize(menu->window, (s16) ((s8) menu->unk40[8] + 0x1E), (s8) menu->unk40[9], 4, 0);
            menu->state++;
            break;
        case 0x321:
            if (hasWindowFlag200(menu->window) != 0) {
                return;
            }
            /* fall through */
        case 0x2710:
            closeMessageWindow();
            break;
    }
}
