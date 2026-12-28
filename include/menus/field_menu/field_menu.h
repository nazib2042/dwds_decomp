#ifndef MENUS_FIELD_MENU_FIELD_MENU_H
#define MENUS_FIELD_MENU_FIELD_MENU_H

/* The field menu: its task (tickFieldMenu) picks one of six entries (the
 * Digimon, the items, the quests, the farm groups, the tamer and the save
 * screens). The setup and teardown of its backgrounds, text slots and VRAM. */

#include "engine/data.h"
#include "types.h"

extern struct FieldMenuTask *FIELD_MENU_TASK;

/* The menu's block of the heap. */
struct FieldMenuWork {
    /* 0x00 */ struct BgGraphics bg;  /* background 0xF, "m_bg02" */
    /* 0x18 */ struct BgGraphics bg2; /* background 4 */
    /* 0x30 */ s32 sprites[6];        /* the six entries' sprites */
    /* 0x48 */ s32 unk48;             /* createMainSprite's, kind 0x3E7 */
    /* 0x4C */ s32 unk4C;             /* createMainSprite's, kind 0x1F7 */
    /* 0x50 */ s32 unk50;             /* createMainSprite's, kind 0x21B */
    /* 0x54 */ struct TextWindow text; /* the entry's name canvas (initTextCanvas) */
    /* 0x7C */ struct WindowImage images[3];
};

struct FieldMenuEntries {
    /* 0x0 */ u16 entries[6]; /* the field menu's six entries, 0 to 5 */
};

extern struct FieldMenuEntries data_021167b8;

struct FieldMenuTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ struct FieldMenuWork *work;
    /* 0x20 */ u8 *unk20; /* a block of 0xE bytes */
    /* 0x24 */ u16 state;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ u8 unk28; /* 0xFF at the start */
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30; /* freed by stopSubPaletteEffectsButFades */
    /* 0x34 */ s32 unk34; /* freed by stopMainPaletteEffectsButFades */
};

void destroyFieldMenu(struct FieldMenuTask *task);
void hideFieldMenu(struct FieldMenuTask *task);
void tickFieldMenu();
void loadFieldMenuBgs(struct FieldMenuTask *task);
void freeFieldMenuBgs(struct FieldMenuTask *task);
void uploadFieldMenuBackgrounds(struct FieldMenuTask *task);
void clearBgAndSpriteVram(struct FieldMenuTask *task);
void initFieldMenuText(struct FieldMenuTask *task);
void freeFieldMenuText(struct FieldMenuTask *task);
void createFieldMenuEntrySprites(struct FieldMenuTask *task);
void createFieldMenuEntryButtons(struct FieldMenuTask *task);
void handleFieldMenuEntryButtons(s16 touched, s16 cursor, struct ButtonGroup *group);

#endif /* MENUS_FIELD_MENU_FIELD_MENU_H */
