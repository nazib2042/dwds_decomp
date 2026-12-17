#include "menus/digimon/guide.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/data.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/species_flags.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display_modes.h"
#include "engine/ui/dial.h"
#include "menus/digimon/data.h"
#include "menus/digimon/guide_slides.h"
#include "menus/widgets/text_list.h"

/* Follows the order dial: when its order changes, points the guide at the new
 * order's list, redraws and flags the rows' numbers, and plays a sound. */
void func_ov006_0229d254(struct DigimonGuide *guide) {
    s32 order;
    s32 i;
    s32 number;

    order = getDialValue(guide->orderDial);
    if (order == guide->order) {
        return;
    }
    guide->order = order;
    switch (guide->order + 1) {
        case 1:
            data_ov006_0229f548 = guide->work->lists[0];
            func_0204bfd8(guide->list, (s32) data_ov006_0229f548);
            func_ov006_0229ccc0();
            break;
        case 4:
            data_ov006_0229f548 = guide->work->lists[1];
            func_0204bfd8(guide->list, (s32) data_ov006_0229f548);
            func_ov006_0229ccc0();
            break;
        case 3:
            data_ov006_0229f548 = guide->work->lists[2];
            func_0204bfd8(guide->list, (s32) data_ov006_0229f548);
            func_ov006_0229ccc0();
            break;
        case 2:
            data_ov006_0229f548 = guide->work->lists[3];
            func_0204bfd8(guide->list, (s32) data_ov006_0229f548);
            func_ov006_0229ccc0();
            break;
        case 0:
            data_ov006_0229f548 = guide->work->lists[4];
            func_0204bfd8(guide->list, (s32) data_ov006_0229f548);
            func_ov006_0229ccc0();
            break;
    }
    for (i = 0; i < 8; i++) {
        if (data_ov006_0229f548[guide->scroll + i] == 0xFFFE || data_ov006_0229f548[guide->scroll + i] == 0xFFFF ||
            func_020a0f98(data_ov006_0229f548[guide->scroll + i]) == 0) {
            addMainSpriteFlags(data_ov006_0229f610[i], 0x10);
        } else {
            clearMainSpriteFlags(data_ov006_0229f610[i], 0x10);
        }
        if (data_ov006_0229f548[guide->scroll + i] != 0xFFFE && data_ov006_0229f548[guide->scroll + i] != 0xFFFF) {
            if (guide->order == 0) {
                number = guide->scroll + i;
            } else if ((u16) (s16) (guide->order - 1) <= 2) {
                for (number = 0; number < SPECIES_COUNT; number++) {
                    if (guide->work->lists[0][number] == data_ov006_0229f548[guide->scroll + i]) {
                        break;
                    }
                }
            }
            number++;
        } else {
            number = data_ov006_0229f548[guide->scroll + i];
        }
        func_ov006_02297d74((u16) number, 0xC, (s16) (i * 2 + 1), (s16) (0x91 + i * 10), guide->listWindow);
    }
    if (guide->order != -1) {
        playSound(0xE);
    }
}

/* Lays out the four order sprites around the dial: each at its angle's place
 * on the circle, scaled down away from its angle's centre with its BG
 * priority 1. */
void func_ov006_0229ccdc(struct DigimonGuide *guide) {
    s16 angle;
    s16 scaleAngle;
    s16 x;
    s16 y;
    union Fixed16 scaleX;
    union Fixed16 scaleY;

    setMainSpriteBgPriority(guide->orderSprites[0], 1);
    angle = 0xe0 - guide->dialAngle;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += data_ov006_0229f52c + 0x64;
    y += data_ov006_0229f524 + 0x64;
    setMainSpritePos(guide->orderSprites[0], x, y);
    scaleAngle = 0x100 - guide->dialAngle;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xc0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xc0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    func_0203f7d8(guide->orderSprites[0], scaleX, scaleY);
    setMainSpriteBgPriority(guide->orderSprites[1], 1);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += data_ov006_0229f52c + 0x64;
    y += data_ov006_0229f524 + 0x64;
    setMainSpritePos(guide->orderSprites[1], x, y);
    scaleAngle -= 0x40;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xc0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xc0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    func_0203f7d8(guide->orderSprites[1], scaleX, scaleY);
    setMainSpriteBgPriority(guide->orderSprites[2], 1);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += data_ov006_0229f52c + 0x64;
    y += data_ov006_0229f524 + 0x64;
    setMainSpritePos(guide->orderSprites[2], x, y);
    scaleAngle -= 0x40;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xc0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xc0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    func_0203f7d8(guide->orderSprites[2], scaleX, scaleY);
    setMainSpriteBgPriority(guide->orderSprites[3], 1);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = (s16) ((COSINE_TABLE[angle] * 0x58) / 256);
    y = (s16) ((SINE_TABLE[angle] * 0x58) / 256);
    x += data_ov006_0229f52c + 0x64;
    y += data_ov006_0229f524 + 0x64;
    setMainSpritePos(guide->orderSprites[3], x, y);
    scaleAngle -= 0x40;
    if (scaleAngle < 0) {
        scaleAngle += 0x100;
    }
    scaleAngle %= 0x100;
    if (scaleAngle > 0xc0) {
        scaleX.value = scaleY.value = 0x8000 + (scaleAngle - 0xc0) * 0x400 / 2;
    } else if (scaleAngle < 0x40) {
        scaleX.value = scaleY.value = 0x8000 + (0x40 - scaleAngle) * 0x400 / 2;
    } else {
        scaleX.value = scaleY.value = 0x8000;
    }
    func_0203f7d8(guide->orderSprites[3], scaleX, scaleY);
}

/* Has func_ov006_0229cb68 show the Digimon of the cursor's row. */
void func_ov006_0229ccc0(void) {
    if (DIGIMON_GUIDE != NULL) {
        DIGIMON_GUIDE->chrChanged = 1;
    }
}

/* Once the cursor's Digimon changed, makes it battle character 0 of each
 * screen, above sub screen sprite 1 and main screen sprite 5 (see
 * func_ov006_0229ca38), or removes the character for an empty entry. */
void func_ov006_0229cb68(struct DigimonGuide *guide) {
    u16 id;
    s32 chr;
    struct SpriteOffset *offset;
    struct Sprite *sprite;

    if (guide->chrChanged == 0) {
        return;
    }
    guide->chrChanged = 0;
    id                = data_ov006_0229f548[guide->scroll + guide->cursor];
    if (id == 0xFFFE || id == 0xFFFF) {
        removeSubBattleChr(0);
        return;
    }
    chr    = func_020a31d8(id);
    offset = getSpriteOffset(chr);
    sprite = getSubSprite(1);
    startSubBattleChrPlaceTask(chr, sprite->x + offset->x, sprite->y + offset->y, 0, 0, 0, 0, 0, 4, guide->task.priority, 1);
    sprite = getMainSprite(5);
    startMainBattleChrPlaceTask(chr, sprite->x + offset->x, sprite->y + offset->y, 0, 0, 0, 0, 0, 8, guide->task.priority);
}

/* Places the Digimon's battle character on each screen above its sprite, sub
 * screen sprite 1 and main screen sprite 5, which follow the screens' scroll
 * (data_ov006_0229f530 and data_ov006_0229f534). */
void func_ov006_0229ca38(void) {
    struct Sprite *subSprite;
    struct Sprite *mainSprite;
    struct BattleChr *subChr;
    struct BattleChr *mainChr;
    struct SpriteOffset *offset;

    subChr     = getSubBattleChr(0);
    mainChr    = getMainBattleChr(0);
    subSprite  = getSubSprite(1);
    mainSprite = getMainSprite(5);
    if (subSprite != NULL) {
        subSprite->x = data_ov006_0229f530 + 0x48;
        subSprite->y = data_ov006_0229f534 + 0x90;
    }
    if (subChr != NULL) {
        offset    = getSpriteOffset(subChr->chr);
        subChr->x = subSprite->x + offset->x;
        subChr->y = subSprite->y - 0x60 + offset->y;
    }
    if (mainSprite != NULL) {
        mainSprite->x = data_ov006_0229f530 + 0x48;
        mainSprite->y = data_ov006_0229f534 - 0x90;
    }
    if (mainChr != NULL) {
        offset     = getSpriteOffset(mainChr->chr);
        mainChr->x = mainSprite->x + offset->x;
        mainChr->y = mainSprite->y - 0x60 + offset->y;
    }
    setSubSpriteBgPriority(1, 3);
    setMainSpriteBgPriority(5, 3);
    setSubBattleChrPriority(0, 3);
    setMainBattleChrPriority(0, 3);
}

/* Has func_ov006_0229c7bc walk the cursor's Digimon in. */
void func_ov006_0229ca1c(void) {
    if (DIGIMON_GUIDE != NULL) {
        DIGIMON_GUIDE->actorState = 1;
    }
}

/* Has func_ov006_0229c7bc walk it out. */
void func_ov006_0229c9fc(void) {
    if (DIGIMON_GUIDE != NULL) {
        DIGIMON_GUIDE->actorState = 1001;
    }
}
