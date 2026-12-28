#include "menus/name_entry/name_entry.h"
#include "battle/exp_level_up.h"
#define queueSlotSprite queueSlotSprite_s16
#include "battle/sprite_slots.h"
#undef queueSlotSprite
#include "engine/bg/bg_layers.h"
#include "engine/digimon/game_data.h"
#include "engine/palette/palette_buffers.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "farm/farm_screen.h"
#include "link/link_start.h"
#include "menus/experience/experience_screen.h"
#include "title/title_menu.h"

/* match depends on u16 sprite ids and palettes: sprite_slots.h's s16
 * declaration would sign-extend them instead. */
s32 queueSlotSprite(u16 spriteId, s16 x, s16 y, u16 palette, u16 unk12, s32 handle);

/* Updates the name entry's current state. */
void tickNameEntry(void) {
    struct NameEntry *entry = (struct NameEntry *) getCurrentTask();

    switch (entry->state) {
        case NAME_ENTRY_OPEN:
            initNameEntryLayout(entry);
            break;
        case NAME_ENTRY_STATE_1:
            finishNameEntrySetup(entry);
            break;
        case NAME_ENTRY_INPUT:
            handleNameEntryInput(entry);
            break;
        case NAME_ENTRY_CONFIRM:
            handleNameEntryConfirm(entry);
            break;
        case NAME_ENTRY_MESSAGE:
            handleNameEntryMessage(entry);
            break;
        case NAME_ENTRY_CLOSE:
            finishNameEntry(entry);
            break;
        case NAME_ENTRY_CLOSED:
            break;
    }
    updateSpriteSlots();
}

/* Writes text 0x34 + unk21 of getSystemText's table with drawWindowTextBg3. */
void drawNameEntryPromptText(struct NameEntry *entry) {
    void *text = getSystemText(entry->unk21 + 0x34);

    drawWindowTextBg3(entry->unk25, 1, 0, 0xE, 2, text, 0, entry->unk22, 4, 0, 0);
}

/* Draws the name's text window. */
void drawNameEntryName(struct NameEntry *entry) {
    u16 text[16];
    s32 i;

    for (i = 0; i < 0xD; i++) {
        text[i] = entry->name[i];
    }
    if (entry->unk21 == 2) {
        /* match depends on the repeated condition: the compiler tests it twice. */
        for (i = 0; i < entry->maxLength; i++) {
            if (text[i] == 0xFFFF || text[i] == 0xFFFF) {
                text[i] = 0;
            }
        }
        text[entry->maxLength]     = 0;
        text[entry->maxLength + 1] = 0x55;
        text[entry->maxLength + 2] = 0x6A;
        text[entry->maxLength + 3] = 0x7B;
        text[entry->maxLength + 4] = 0x76;
        text[entry->maxLength + 5] = 0xFFFF;
    }
    drawWindowTextBg3(entry->unk25, 0x11, 1, 0xC, 2, text, 0x1C, (u8) (entry->unk22 + 2), 3, 2, 0x82);
}

/* Draws the keyboard's labels into the windows. */
void drawNameEntryKeyboard(struct NameEntry *entry) {
    u16 text[22];
    u16 *table;
    u8 palette;
    s32 i;
    s32 j;
    u8 index;
    s32 tiles;
    s32 y;

    /* match depends on the u8 index and palette and the hand-updated loop
     * variables: they give the original's truncation masks and scheduling. */
    if (entry->unk29 == 0) {
        table = data_021362d0;
    } else if (entry->unk29 == 1) {
        table = data_02136354;
    } else if (entry->unk29 == 2) {
        table = data_021363d8;
    }
    if (entry->unk21 <= 2) {
        palette = (entry->unk22 + 1) & 0xFF;
    } else {
        palette = (entry->unk22 + 2) & 0xFF;
    }
    for (i = 0, tiles = 0, y = 1; i < 7;) {
        index = 0;
        for (j = 0; j < 11; j++) {
            text[index++] = *table;
            if (j != 5) {
                text[index++] = 0;
            }
            table++;
        }
        text[index] = 0xFFFF;
        drawWindowTextBg3(entry->unk26, 1, (s16) y, 0x14, 2, text, (u16) tiles, palette, 3, 2, 2);
        tiles += 0x2A;
        y += 2;
        i++;
    }
    if (entry->unk29 == 2) {
        table = data_02135ff0;
    } else {
        table = data_02136008;
    }
    for (i = 0, tiles = 0x126, y = 1; i < 4; i++, tiles += 0xA, y += 2) {
        index = 0;
        for (j = 0; j < 3; j++) {
            text[index] = *table;
            index++;
            text[index] = 0;
            index++;
            table++;
        }
        text[index] = 0xFFFF;
        drawWindowTextBg3(entry->unk26, 0x17, (s16) y, 5, 2, text, (u16) tiles, (u8) (entry->unk22 + 1), 3, 2, 2);
    }
}

/* Sets up the name entry's sprites, fonts and windows. */
void initNameEntryLayout(struct NameEntry *entry) {
    struct WindowParams params;
    s32 i;
    u32 j;
    struct NameEntrySprite *sprite;
    s32 handle;

    handle = (entry->unk1C & 1) ? -2 : -1;
    /* match depends on advancing sprite in the body (and before continue):
     * the for-increment form orders the counter and pointer updates differently. */
    for (j = 0, sprite = data_02136474; j < 0x11; j++) {
        if (entry->unk21 >= 3 && sprite->index >= 5 && sprite->index <= 7) {
            sprite++;
            continue;
        }
        entry->unk30[sprite->index] =
            queueSlotSprite(sprite->spriteId, sprite->x, sprite->y, entry->unk23[0] + sprite->palette, sprite->unkC, handle);
        if (sprite->animation != 0) {
            setSlotSpriteAnimationByIndex(entry->unk30[sprite->index], sprite->animation);
        }
        if (sprite->priority != 0) {
            setSlotSpritePriorityByIndex(entry->unk30[sprite->index], sprite->priority);
        }
        if (sprite->show == 1) {
            showSlotSpriteByIndex(entry->unk30[sprite->index]);
        }
        sprite++;
    }
    for (i = 0; i < entry->maxLength; i++) {
        showSlotSpriteByIndex(*(entry->unk30 + 8 + i));
        if (entry->unk2B == i) {
            setSlotSpriteUnk29ByIndex(*(entry->unk30 + 8 + i), 0);
        } else {
            setSlotSpriteUnk29ByIndex(*(entry->unk30 + 8 + i), 1);
        }
    }
    if (entry->unk1C & 1) {
        setSubBgOffset(0, 0, 0);
        setSubBgOffset(1, 0, 0);
        entry->unk27 = loadSubFontEntry(2, -1, (s8) (entry->unk22 + 3));
        entry->unk28 = loadSubFontEntry(0, -1, (s8) (entry->unk22 + 4));
        setSubWindowBackgrounds(0, 1);
        entry->unk23[1] = loadSubFontFileSlot(0x73, -1, (s8) entry->unk22);
        params.flags    = 1;
    } else {
        setMainBgOffset(0, 0, 0);
        setMainBgOffset(1, 0, 0);
        entry->unk27 = loadMainFontEntry(2, -1, (s8) (entry->unk22 + 3));
        entry->unk28 = loadMainFontEntry(0, -1, (s8) (entry->unk22 + 4));
        setMainWindowBackgrounds(0, 1);
        entry->unk23[1] = loadMainFontFileSlot(0x73, -1, (s8) entry->unk22);
        params.flags    = 0;
    }
    params.x        = 0;
    params.y        = 1;
    params.gfxSlot  = (s8) entry->unk23[1];
    params.unk8     = 0;
    params.unkA     = 1;
    params.width    = 0x20;
    params.height   = 4;
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0x36;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    entry->unk25    = createWindow(&params);

    params.x       = 1;
    params.y       = 5;
    params.gfxSlot = (s8) entry->unk23[1];
    params.unk8    = 1;
    if (entry->unk21 <= 2) {
        params.unkA = 5;
    } else {
        params.unkA = 0x16;
    }
    params.width    = 0x1D;
    params.height   = 0x10;
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0x13E;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    entry->unk26    = createWindow(&params);
    entry->state    = NAME_ENTRY_STATE_1;
    entry->unk1E[0] = 0;
}

/* Waits for the keyboard sprites to be created and draws the keyboard. */
void finishNameEntrySetup(struct NameEntry *entry) {
    struct SpriteSlot *slot;
    s32 i;

    switch (entry->unk1E[0]) {
        case 0:
            entry->unk78 = 0x1E;
            entry->unk1E[0]++;
            return;
        case 1:
            entry->unk78--;
            if (entry->unk78 == 0x1D) {
                for (i = 0; i < 20; i++) {
                    if (entry->unk30[i] != 0xFF) {
                        slot            = getSpriteSlot(entry->unk30[i]);
                        entry->unk30[i] = slot->handle;
                    }
                }
                drawNameEntryKeyboard(entry);
                drawNameEntryPromptText(entry);
                drawNameEntryName(entry);
                if (entry->unk21 >= 3) {
                    setSlotSpritePosition(entry->unk30[0], 0xC0, 0x30);
                    entry->unk2D = 0xA;
                    entry->unk2E = 0;
                }
            }
            if (entry->unk78 <= 0) {
                entry->state = NAME_ENTRY_INPUT;
            }
            return;
        default:
            return;
    }
}

/* Handles the keyboard's touch and button input and the name being edited. */
void handleNameEntryInput(struct NameEntry *entry) {
    s32 action;
    s32 move;
    s32 oldCol;
    s32 oldRow;
    s32 oldIndex;
    u16 rect;
    s32 i;
    u8 zeros;
    struct Digimon *digimon;
    u16 *table;
    s32 flags;
    s32 textId;
    s32 index;
    s32 flag;
    s32 pos;
    u8 col;
    s16 x;
    s16 y;

    /* match depends on the declaration order: it gives the original's registers. */
    oldCol   = entry->unk2D;
    oldRow   = entry->unk2E;
    oldIndex = entry->unk2B;
    action   = 0;
    move     = 0;

    rect = getTouchedRects(data_02136130, 13);
    pos  = rect >> 8;
    if (pos != NO_RECT) {
        if (entry->unk21 <= 2 || pos >= 0xA) {
            entry->unk2D = pos;
            entry->unk2E = 0;
            action       = 1;
        }
    } else {
        pos = rect & 0xFF;
        if (pos != NO_RECT) {
            if (entry->unk21 <= 2 || pos >= 0xA) {
                entry->unk2D = pos;
                entry->unk2E = 0;
            }
        }
    }
    rect = getTouchedRects(data_02136198, 13);
    pos  = rect >> 8;
    if (pos != NO_RECT) {
        if (entry->unk21 <= 2 || pos >= 0xA) {
            entry->unk2D = pos;
            entry->unk2E = 1;
            action       = 1;
        }
    } else {
        pos = rect & 0xFF;
        if (pos != NO_RECT) {
            if (entry->unk21 <= 2 || pos >= 0xA) {
                entry->unk2D = pos;
                entry->unk2E = 1;
            }
        }
    }
    rect = getTouchedRects(data_02136200, 13);
    pos  = rect >> 8;
    if (pos != NO_RECT) {
        if (entry->unk21 <= 2 || pos >= 0xA) {
            entry->unk2D = pos;
            entry->unk2E = 2;
            action       = 1;
        }
    } else {
        pos = rect & 0xFF;
        if (pos != NO_RECT) {
            if (entry->unk21 <= 2 || pos >= 0xA) {
                entry->unk2D = pos;
                entry->unk2E = 2;
            }
        }
    }
    rect = getTouchedRects(data_02136268, 13);
    pos  = rect >> 8;
    if (pos != NO_RECT) {
        if (entry->unk21 <= 2 || pos >= 0xA) {
            entry->unk2D = pos;
            entry->unk2E = 3;
            action       = 1;
        }
    } else {
        pos = rect & 0xFF;
        if (pos != NO_RECT) {
            if (entry->unk21 <= 2 || pos >= 0xA) {
                entry->unk2D = pos;
                entry->unk2E = 3;
            }
        }
    }
    rect = getTouchedRects(data_021360d0, 12);
    pos  = rect >> 8;
    if (pos != NO_RECT) {
        if (entry->unk21 <= 2 || pos >= 0xA) {
            entry->unk2D = pos;
            entry->unk2E = 4;
            if (entry->unk2D == 0xA) {
                move = 1;
            } else if (entry->unk2D == 0xB) {
                move = 2;
            } else {
                action = 1;
            }
        }
    } else {
        pos = rect & 0xFF;
        if (pos != NO_RECT) {
            if (entry->unk21 <= 2 || pos >= 0xA) {
                entry->unk2D = pos;
                entry->unk2E = 4;
            }
        }
    }
    rect = getTouchedRects(data_02136020, 11);
    pos  = rect >> 8;
    if (pos != NO_RECT) {
        if (entry->unk21 <= 2 || pos >= 0xA) {
            entry->unk2D = pos;
            entry->unk2E = 5;
            if (entry->unk2D == 0xA) {
                action = 2;
            } else {
                action = 1;
            }
        }
    } else {
        pos = rect & 0xFF;
        if (pos != NO_RECT) {
            if (entry->unk21 <= 2 || pos >= 0xA) {
                entry->unk2D = pos;
                entry->unk2E = 5;
            }
        }
    }
    rect = getTouchedRects(data_02136078, 11);
    pos  = rect >> 8;
    if (pos != NO_RECT) {
        if (entry->unk21 <= 2 || pos >= 0xA) {
            entry->unk2D = pos;
            entry->unk2E = 6;
            action       = 1;
        }
    } else {
        pos = rect & 0xFF;
        if (pos != NO_RECT) {
            if (entry->unk21 <= 2 || pos >= 0xA) {
                entry->unk2D = pos;
                entry->unk2E = 6;
            }
        }
    }

    if (action == 0 && entry->unk2D == oldCol && entry->unk2E == oldRow) {
        if (getPadPressed() & 1) {
            if (entry->unk2D == 0xA && entry->unk2E == 5) {
                action = 2;
            } else if (entry->unk2D == 0xA && entry->unk2E == 4) {
                move = 1;
            } else if (entry->unk2D == 0xB && entry->unk2E == 4) {
                move = 2;
            } else {
                action = 1;
            }
        } else if (getPadPressed() & 2) {
            action = 2;
        } else if (getPadRepeat() & 0x40) {
            if (entry->unk2E > 0) {
                entry->unk2E--;
            }
        } else if (getPadRepeat() & 0x80) {
            if (entry->unk2E < 6) {
                if (entry->unk2E == 4) {
                    if (entry->unk2D == 0xB) {
                        entry->unk2D = 0xA;
                    }
                } else if (entry->unk2E == 3) {
                    if (entry->unk2D == 0xC) {
                        entry->unk2D = 0xB;
                    }
                }
                entry->unk2E++;
            }
        } else if (getPadRepeat() & 0x20) {
            if (entry->unk21 <= 2) {
                if (entry->unk2D > 0) {
                    entry->unk2D--;
                }
            } else if (entry->unk2E < 5 && entry->unk2D > 0xA) {
                entry->unk2D--;
            }
        } else if (getPadRepeat() & 0x10) {
            if (entry->unk21 <= 2) {
                if (entry->unk2E <= 3) {
                    if (entry->unk2D < 0xC) {
                        entry->unk2D++;
                    }
                } else if (entry->unk2E == 4) {
                    if (entry->unk2D < 0xB) {
                        entry->unk2D++;
                    }
                } else if (entry->unk2E >= 5) {
                    if (entry->unk2D < 0xA) {
                        entry->unk2D++;
                    }
                }
            } else if (entry->unk2E == 4) {
                if (entry->unk2D == 0xA) {
                    entry->unk2D++;
                }
            } else if (entry->unk2E < 4) {
                if (entry->unk2D < 0xC) {
                    entry->unk2D++;
                }
            }
        }
        if ((getPadPressed() & 0x200) || move == 1) {
            if (entry->unk2B > 0) {
                entry->unk2B--;
            }
        }
        if ((getPadPressed() & 0x100) || move == 2) {
            if (entry->unk2B < entry->maxLength - 1 && entry->unk2B < entry->unk2A) {
                entry->unk2B++;
            }
        }
        if (getPadPressed() & 8) {
            entry->unk2D = 0xA;
            entry->unk2E = 6;
        }
    }

    if (action == 1) {
        if (entry->unk2E == 6 && entry->unk2D == 0xA) {
            flags = (entry->unk1C & 1) ? 0 : 4;
            zeros = 0;
            for (i = 0; i < entry->unk2A; i++) {
                if (entry->name[i] == 0) {
                    zeros++;
                }
            }
            if (entry->unk2A != 0 && zeros != entry->unk2A && entry->unk21 <= 2) {
                clearTextArgs();
                setTextArg(0, entry->name);
                switch (entry->unk21) {
                    case 0:
                        textId = 0xF0;
                        break;
                    case 1:
                        digimon = (struct Digimon *) getDigimon(getNameEntryDigimon());
                        setTextArg(1, getSpeciesShortName((s16) digimon->species));
                        textId = 0xF1;
                        break;
                    case 2:
                        textId = 0xF2;
                        break;
                }
                openFarmMessage(textId, 1, -1, (s8) (entry->unk22 + 5), (s8) (entry->unk23[0] + 3), flags);
                entry->state = NAME_ENTRY_CONFIRM;
                playSound(1);
            } else if (entry->unk21 == 3) {
                if (entry->unk2A == entry->maxLength && zeros != entry->unk2A) {
                    switch (registerFriendFromCodeText(entry->name)) {
                        case 0:
                            textId = 0xF3;
                            playSound(1);
                            break;
                        case 1:
                            textId = 0xF5;
                            playSound(4);
                            break;
                        case 2:
                            textId = 0xF6;
                            playSound(4);
                            break;
                        case 3:
                            textId = 0xF4;
                            playSound(4);
                            break;
                    }
                } else {
                    textId = 0xF4;
                }
                openFarmMessage(textId, 1, -1, (s8) (entry->unk22 + 5), (s8) (entry->unk23[0] + 3), (u16) (flags | 2));
                entry->state = NAME_ENTRY_MESSAGE;
            } else if (entry->unk21 == 4) {
                index = -1;
                if (entry->unk2A == entry->maxLength && zeros != entry->unk2A) {
                    index = findNameEntrySpecialCode(entry);
                }
                if (index >= 0) {
                    flag = 0x302 + index;
                    if (getGameFlag(flag) == 0) {
                        playSound(0x8C);
                        setGameFlag(flag);
                        textId = 0xF7;
                    } else {
                        textId = 0xF8;
                        playSound(4);
                    }
                } else {
                    textId = 0xF9;
                    playSound(4);
                }
                openFarmMessage(textId, 1, -1, (s8) (entry->unk22 + 5), (s8) (entry->unk23[0] + 3), (u16) (flags | 2));
                entry->state = NAME_ENTRY_MESSAGE;
            } else {
                playSound(4);
            }
        } else {
            col = entry->unk2D;
            if (col <= 9) {
                if (entry->unk29 == 0) {
                    table = data_021362d0;
                } else if (entry->unk29 == 1) {
                    table = data_02136354;
                } else if (entry->unk29 == 2) {
                    table = data_021363d8;
                }
                if (col >= 5) {
                    col++;
                }
                entry->name[entry->unk2B] = table[entry->unk2E * 11 + col];
            } else {
                if (entry->unk29 == 2) {
                    table = data_02135ff0;
                } else {
                    table = data_02136008;
                }
                entry->name[entry->unk2B] = table[entry->unk2E * 3 + (col - 10)];
            }
            entry->unk2B++;
            if (entry->maxLength <= entry->unk2B) {
                entry->unk2B = entry->maxLength - 1;
            }
            for (i = 0; i < entry->maxLength; i++) {
                /* match depends on the repeated condition: the compiler tests it twice. */
                if (entry->name[i] == 0xFFFF || entry->name[i] == 0xFFFF) {
                    entry->unk2A   = i;
                    entry->name[i] = 0xFFFF;
                    break;
                }
            }
            if (i == entry->maxLength) {
                entry->unk2A              = entry->maxLength;
                entry->name[entry->unk2A] = 0xFFFF;
            }
            drawNameEntryName(entry);
            /* match depends on pointer addition for the sprite handles, which
             * keeps the + 8 as an offset instead of an index step. */
            for (i = 0; i < entry->maxLength; i++) {
                if (i == entry->unk2B) {
                    setSlotSpriteAnimation(*(entry->unk30 + 8 + i), 0);
                    setSlotSpriteUnk29(*(entry->unk30 + 8 + i), 0);
                } else {
                    setSlotSpriteAnimation(*(entry->unk30 + 8 + i), 1);
                    setSlotSpriteUnk29(*(entry->unk30 + 8 + i), 1);
                }
            }
            playSound(1);
        }
    } else if (action == 2) {
        /* match depends on the repeated condition: the compiler tests it twice. */
        if (entry->name[entry->unk2B] == 0xFFFF || entry->name[entry->unk2B] == 0xFFFF) {
            if (entry->unk2B != 0) {
                entry->name[entry->unk2B] = 0xFFFF;
                entry->unk2B--;
                entry->name[entry->unk2B] = 0xFFFF;
            }
        } else {
            for (i = entry->unk2B; i < entry->maxLength; i++) {
                /* match depends on pointer addition: (i + 1) would be scaled before adding. */
                entry->name[i] = *(entry->name + i + 1);
            }
            /* match depends on the repeated condition: the compiler tests it twice. */
            if (entry->name[i] != 0xFFFF && entry->name[i] != 0xFFFF) {
                entry->name[i] = 0xFFFF;
            }
        }
        drawNameEntryName(entry);
        for (i = 0; i < entry->maxLength; i++) {
            if (i == entry->unk2B) {
                setSlotSpriteAnimation(*(entry->unk30 + 8 + i), 0);
                setSlotSpriteUnk29(*(entry->unk30 + 8 + i), 0);
            } else {
                setSlotSpriteAnimation(*(entry->unk30 + 8 + i), 1);
                setSlotSpriteUnk29(*(entry->unk30 + 8 + i), 1);
            }
        }
        if (entry->unk2A > 0) {
            entry->unk2A--;
        }
        playSound(3);
    }

    if (entry->unk2D != oldCol || entry->unk2E != oldRow) {
        y = -1;
        x = -1;
        if (entry->unk2D <= 4) {
            x = (entry->unk2D << 4) + 0x10;
            y = (entry->unk2E << 4) + 0x30;
        } else if (entry->unk2D <= 9) {
            x = ((entry->unk2D - 5) << 4) + 0x68;
            y = (entry->unk2E << 4) + 0x30;
        } else if (entry->unk2E <= 3) {
            x = ((entry->unk2D - 10) << 4) + 0xC0;
            y = (entry->unk2E << 4) + 0x30;
        } else if (entry->unk2E == 4) {
            if (entry->unk2D == 0xA) {
                setSlotSpriteAnimation(entry->unk30[1], 1);
            } else {
                setSlotSpriteAnimation(entry->unk30[2], 3);
            }
        } else if (entry->unk2E == 5 && entry->unk2D == 0xA) {
            setSlotSpriteAnimation(entry->unk30[3], 1);
        } else if (entry->unk2E == 6 && entry->unk2D == 0xA) {
            setSlotSpriteAnimation(entry->unk30[4], 3);
        }
        if (oldRow == 4) {
            if (oldCol == 0xA) {
                setSlotSpriteAnimation(entry->unk30[1], 0);
            } else if (oldCol == 0xB) {
                setSlotSpriteAnimation(entry->unk30[2], 2);
            }
        } else if (oldCol == 0xA && oldRow == 5) {
            setSlotSpriteAnimation(entry->unk30[3], 0);
        } else if (oldCol == 0xA && oldRow == 6) {
            setSlotSpriteAnimation(entry->unk30[4], 2);
        }
        if (action == 0) {
            playSound(0);
        }
        if (x != -1 && y != -1) {
            setSlotSpritePosition(entry->unk30[0], x, y);
            showSlotSprite(entry->unk30[0]);
        } else {
            hideSlotSprite(entry->unk30[0]);
        }
    } else if (entry->unk2B != oldIndex) {
        for (i = 0; i < entry->maxLength; i++) {
            if (i == entry->unk2B) {
                setSlotSpriteAnimation(*(entry->unk30 + 8 + i), 0);
                setSlotSpriteUnk29(*(entry->unk30 + 8 + i), 0);
            } else {
                setSlotSpriteAnimation(*(entry->unk30 + 8 + i), 1);
                setSlotSpriteUnk29(*(entry->unk30 + 8 + i), 1);
            }
        }
        if (action == 0) {
            playSound(0);
        }
    }
}

/* Checks the name against the three special codes and returns its index, or -1. */
s32 findNameEntrySpecialCode(struct NameEntry *entry) {
    s32 i;
    u32 value;
    u32 multiplier;
    u32 j;

    value      = 0;
    multiplier = 10000000;
    for (i = 0; i < entry->maxLength; i++) {
        value += (entry->name[i] - 1) * multiplier;
        multiplier /= 10;
    }
    for (j = 0; j < 3; j++) {
        if (data_02135fe4[j] == value) {
            return j;
        }
    }
    return -1;
}

/* Waits for the answer to the confirmation: yes closes the name entry, no or
 * a cancel goes back to typing. */
void handleNameEntryConfirm(struct NameEntry *entry) {
    switch (getMessageWindowResult()) {
        case 0:
            playSound(1);
            closeMessageWindow();
            entry->state = NAME_ENTRY_CLOSE;
            return;
        case 1:
        case 9999: /* cancelled */
            closeMessageWindow();
            entry->state = NAME_ENTRY_INPUT;
            return;
    }
}

/* Waits for the message to be closed, then closes the name entry. */
void handleNameEntryMessage(struct NameEntry *entry) {
    if (getMessageWindowResult() != 0) {
        return;
    }
    closeMessageWindow();
    entry->state = NAME_ENTRY_CLOSE;
}

/* Waits a frame then frees the name entry's resources and ends its task. */
void finishNameEntry(struct NameEntry *entry) {
    s32 i;

    switch (entry->unk1E[0]) {
        case 0:
            entry->unk78 = 0x1E;
            entry->unk1E[0]++;
            return;
        case 1:
            entry->unk78--;
            if (entry->unk78 > 0) {
                return;
            }
            break;
        default:
            return;
    }
    releaseGfxSlot((s8) entry->unk23[1]);
    closeWindow(entry->unk25);
    closeWindow(entry->unk26);
    for (i = 0xFF; i >= 0; i--) {
        releaseSlotSprite(i);
    }
    if (entry->unk1C & 1) {
        releaseSubGfxSlot(entry->unk27);
        releaseSubGfxSlot(entry->unk28);
    } else {
        releaseMainGfxSlot(entry->unk27);
        releaseMainGfxSlot(entry->unk28);
    }
    if (entry->unk21 == 2) {
        for (i = 0; i < entry->maxLength; i++) {
            if (entry->name[i] == 0xFFFF) {
                break;
            }
        }
        /* match depends on pointer addition: entry->name[i + 1] scales the sum. */
        *(entry->name + i)     = 0x55;
        *(entry->name + i + 1) = 0x6A;
        *(entry->name + i + 2) = 0x7B;
        *(entry->name + i + 3) = 0x76;
        *(entry->name + i + 4) = 0xFFFF;
        drawFarmName();
    }
    setNameEntryScriptValue(1);
    endTask(getCurrentTask());
    entry->state = NAME_ENTRY_CLOSED;
}
