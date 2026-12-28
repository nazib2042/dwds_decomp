#include "engine/text/text_banks.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/libs.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/text/expand_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_object.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/farm_groups.h"

#define TEXT_BANK_FARM_GOODS_HELP 0x10 /* fghelp.sdb */
#define TEXT_BANK_FARM_GOODS_INFO 0x11 /* fginfo.sdb */
#define TEXT_BANK_FP_INFO 0x12 /* fpinfo.sdb */
#define TEXT_BANK_SKILL_HELP 0x13 /* skill_help.sdb */
#define TEXT_BANK_ABILITY_HELP 0x14 /* abi_help.sdb */
#define TEXT_BANK_ITEM_DIK_HELP 0x15 /* item_dik_hlp.sdb */
#define TEXT_BANK_ITEM_WEAPON_HELP 0x16 /* item_wep_hlp.sdb */
#define TEXT_BANK_ITEM_ARMOR_HELP 0x17 /* item_arm_hlp.sdb */
#define TEXT_BANK_ITEM_ACC_HELP 0x18 /* item_acc_hlp.sdb */
#define TEXT_BANK_ITEM_DIJ_HELP 0x19 /* item_dij_hlp.sdb */
#define TEXT_BANK_SNK_HELP 0x22 /* snk_hlp.sdb */

#define ITEMS_WEAPONS 50  /* the first weapon */
#define ITEMS_ARMOR 187
#define ITEMS_ACCESSORIES 355
#define ITEMS_DIJ 429
#define ITEMS_END 499

/* Draws the sprites of the current sprite text, positioning each one from its
 * text's fixed position and the screen bounds and adding its OAM entry. */
void drawSubSpriteText(void) {
    s32 i;
    struct SpriteText *text = (struct SpriteText *) getCurrentTask();
    struct SpriteTextSprite *entry;
    s16 x;
    s16 y;
    union OamAttr *attr;

    for (i = 0; i < text->count; i++) {
        entry = &text->sprites[i];
        if ((u16) entry->attr.attr[3] == 0xFFFF) {
            continue;
        }
        x = text->x.part.whole + entry->x;
        y = text->y.part.whole + entry->y;
        if (x < -0x40) {
            x = -0x40;
        } else if (x > 0x100) {
            x = 0x100;
        }
        if (y < -0x40) {
            y = -0x40;
        } else if (y > 0xC0) {
            y = 0xC0;
        }
        attr             = &entry->attr;
        attr->words[0]   = (attr->words[0] & 0xFE00FFFF) | (((u32) x & 0x1FF) << 16);
        ((u8 *) attr)[0] = (u8) y;
        addSubOamEntry(attr, text->unk28);
    }
}

/* Sets sprite text id's x and y positions. */
void setSpriteTextPosition(s32 id, union Fixed16 x, union Fixed16 y) {
    struct SpriteText *text = findTask(id);

    text->x = x;
    text->y = y;
}

/* Ends a sprite text, giving its tiles back with popMainVramTopToMark. */
void freeMainSpriteText(s32 id) {
    struct SpriteText *text;
    void *sprites;

    text = findTask(id);
    popMainVramTopToMark(4, text->tiles);
    sprites = text->sprites;
    heapFree(sprites);
    endTaskById(id);
}

/* The same as freeMainSpriteText, with popSubVramTopToMark. */
void freeSubSpriteText(s32 id) {
    struct SpriteText *text;
    void *sprites;

    text = findTask(id);
    popSubVramTopToMark(4, text->tiles);
    sprites = text->sprites;
    heapFree(sprites);
    endTaskById(id);
}

/* Returns a sprite text's unk3C. */
s16 getSpriteTextUnk3C(s32 id) {
    struct SpriteText *text = findTask(id);

    return text->unk3C;
}

/* Returns whether a task runs. */
BOOL isTaskRunning(s32 id) {
    if (findTask(id) != NULL) {
        return TRUE;
    }
    return FALSE;
}

/* Takes down the window picture task id after updating its picture. */
void closeTextPictureTask(s32 id) {
    struct TextPictureTask *task = findTask(id);
    struct WindowImage *image;

    if (task == NULL) {
        return;
    }
    getWindow(task->window);
    image = &task->image;
    if (task->flags & 2) {
        copyTilesToWindowMap20(task->window, task->x, task->y, image->width, image->height, task->unk6C);
    } else {
        copyTilesToWindowMap24(task->window, task->x, task->y, image->width, image->height, task->unk6C);
    }
    redrawWindow(task->window);
    if (task->sprite != 0xFFFF) {
        if (task->flags & 1) {
            freeSubSprite(task->sprite);
        } else {
            freeMainSprite(task->sprite);
        }
    }
    if (task->buttons != 0) {
        closeButtonGroup(task->buttons);
    }
    freeWindowImage(&task->image);
    heapFree(task->unk6C);
    endTask(task);
}

/* Loads the text bank into memory unless it is already loaded, and returns
 * it. */
s32 loadTextBank(s32 bank) {
    if (data_021da418 != bank) {
        if (data_021da41c != NULL) {
            freeTextBank();
        }
        data_021da418 = bank;
        data_021da41c = loadFile(data_021374e8[bank]);
    }
    return (s32) data_021da41c;
}

/* Frees the loaded text bank (loadTextBank). */
void freeTextBank(void) {
    void *buffer;

    buffer = data_021da41c;
    if (buffer == 0) {
        return;
    }
    heapFree(buffer);
    data_021da41c = 0;
    data_021da418 = 0xFFFF;
}

/* Returns text index of the loaded text bank. */
void *getTextBankText(s32 index) {
    return (u8 *) data_021da41c + ((s32 *) data_021da41c)[index];
}

/* Returns the name of an item, from the table of its kind, or NULL. */
void *getItemName(s32 item) {
    if (item >= 0 && item < ITEMS_WEAPONS) {
        return getTableString(data_0210b388, item);
    }
    if (item >= ITEMS_WEAPONS && item < ITEMS_ARMOR) {
        return getTableString(data_0210dbd8, item - ITEMS_WEAPONS);
    }
    if (item >= ITEMS_ARMOR && item < ITEMS_ACCESSORIES) {
        return getTableString(data_0210f82c, item - ITEMS_ARMOR);
    }
    if (item >= ITEMS_ACCESSORIES && item < ITEMS_DIJ) {
        return getTableString(data_0210d3cc, item - ITEMS_ACCESSORIES);
    }
    if (item >= ITEMS_DIJ && item < ITEMS_END) {
        return getTableString(data_0210cce0, item - ITEMS_DIJ);
    }
    return NULL;
}

/* Returns the help text of an item, from the bank of its kind, or NULL. */
void *getItemHelp(s32 item) {
    if (item >= 0 && item < ITEMS_WEAPONS) {
        loadTextBank(TEXT_BANK_ITEM_DIK_HELP);
        return getTextBankText(item);
    }
    if (item >= ITEMS_WEAPONS && item < ITEMS_ARMOR) {
        loadTextBank(TEXT_BANK_ITEM_WEAPON_HELP);
        return getTextBankText(item - ITEMS_WEAPONS);
    }
    if (item >= ITEMS_ARMOR && item < ITEMS_ACCESSORIES) {
        loadTextBank(TEXT_BANK_ITEM_ARMOR_HELP);
        return getTextBankText(item - ITEMS_ARMOR);
    }
    if (item >= ITEMS_ACCESSORIES && item < ITEMS_DIJ) {
        loadTextBank(TEXT_BANK_ITEM_ACC_HELP);
        return getTextBankText(item - ITEMS_ACCESSORIES);
    }
    if (item >= ITEMS_DIJ && item < ITEMS_END) {
        loadTextBank(TEXT_BANK_ITEM_DIJ_HELP);
        return getTextBankText(item - ITEMS_DIJ);
    }
    return NULL;
}

/* Returns the name of a farm (getFarmById). */
void *getFarmNameById(s32 id) {
    struct Farm *group = getFarmById(id);

    return group->name;
}

/* Returns one of the 24 texts of snk_hlp.sdb, filled with up to three text
 * arguments, or NULL. */
void *getFormattedSkillHelpText(s32 index, void *text0, void *text1, void *text2) {
    if (index < 0 || index >= 24) {
        return NULL;
    }
    if (text0 != NULL) {
        setTextArg(0, text0);
    }
    if (text1 != NULL) {
        setTextArg(1, text1);
    }
    if (text2 != NULL) {
        setTextArg(2, text2);
    }
    loadTextBank(TEXT_BANK_SNK_HELP);
    return expandText(getTextBankText(index));
}

/* Returns the string at table[index]'s offset from the table. */
void *getTableString(s32 *table, s32 index) {
    return (u8 *) table + table[index];
}

/* Returns the short name of a species (data_0211a688: "Armadillomn"). */
void *getSpeciesShortName(s16 index) {
    return (u8 *) data_0211a688 + data_0211a688[index];
}

/* Returns the full name of a species (data_0211f4e0: "Armadillomon"). */
void *getSpeciesName(s32 index) {
    return (u8 *) data_0211f4e0 + data_0211f4e0[index];
}

/* Returns the name of a character (data_02117c40: "PC-MALE", "Yuji"). */
void *getCharacterName(s16 index) {
    return (u8 *) data_02117c40 + data_02117c40[index];
}

/* Returns a Digimon's name field. */
void *getDigimonRecordName(s16 id) {
    return (u8 *) getDigimonAt(id) + 8;
}

/* Returns the name of a Digimon kept. */
void *getDigimonName(s32 id) {
    struct Digimon *digimon = getDigimon(id);

    return digimon->name;
}

/* Returns the name of a skill (data_0211cbd0). */
void *getSkillName(s32 index) {
    return getTableString(data_0211cbd0, index);
}

/* Returns the help text of a skill. */
void *getSkillHelp(s32 index) {
    loadTextBank(TEXT_BANK_SKILL_HELP);
    return getTextBankText(index);
}

/* Returns the name of an ability (data_02110974). */
void *getAbilityName(s32 index) {
    return getTableString(data_02110974, index);
}

/* Returns the help text of an ability. */
void *getAbilityHelp(s32 index) {
    loadTextBank(TEXT_BANK_ABILITY_HELP);
    return getTextBankText(index);
}

/* Returns the name of farm goods, three levels to a name (data_02118a78). */
u8 *getFarmGoodsName(s32 value) {
    return (u8 *) data_02118a78 + data_02118a78[value / 3];
}

/* Returns the description of farm goods, three levels to one. */
void *getFarmGoodsDescription(s32 value) {
    loadTextBank(TEXT_BANK_FARM_GOODS_INFO);
    return getTextBankText(value / 3);
}

/* Returns the help text of farm goods at one level. */
void *getFarmGoodsHelp(s32 index) {
    loadTextBank(TEXT_BANK_FARM_GOODS_HELP);
    return getTextBankText(index);
}

/* Returns one of the names of data_0211809c ("Water Gun", "Volcano"). */
void *getFarmEventName(s32 index) {
    return (u8 *) data_0211809c + data_0211809c[index];
}

/* Returns the text of fpinfo.sdb that goes with them. */
void *getFarmEventDescription(s32 index) {
    loadTextBank(TEXT_BANK_FP_INFO);
    return getTextBankText(index);
}

/* Copies a terminated UTF-16 text, ending at 0xFFFE or 0xFFFF, and returns a
 * pointer to its terminator. */
u16 *copyText(const u16 *src, u16 *dst) {
    do {
        *dst++ = *src++;
    } while (dst[-1] != 0xFFFF && dst[-1] != 0xFFFE);
    return dst - 1;
}

/* Writes a number as text (formatNumber64). */
u16 *formatNumber(s32 value, s32 digits, u16 *buffer, s32 flags) {
    return formatNumber64((u64) (u32) value, digits, buffer, flags);
}
