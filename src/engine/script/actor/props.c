#include "engine/script/actor/props.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/game_state.h"
#include "engine/save/progress.h"
#include "engine/script/operand.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/ui/gauge.h"
#include "farm/data.h"
#include "farm/farms.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_files.h"
#include "field/map/map_state.h"
#include "items/inventory.h"

/* Command 0x7E: sets flag 0x20000 of a sub actor and its unk28. */
s32 cmdEnableMainActorFlag20000(struct ScriptThread *thread) {
    enableMainActorFlag20000((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x7F: sets flag 0x20000 of a main actor and its unk28. */
s32 cmdEnableSubActorFlag20000(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        enableSubActorFlag20000((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc++;
    return 1;
}

/* Command 0x114: clears flag 0x40000 of a sub actor. */
s32 cmdShowMainActorExtra(struct ScriptThread *thread) {
    showMainActorExtra((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x115: clears flag 0x40000 of a main actor. */
s32 cmdShowSubActorExtra(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        showSubActorExtra((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc++;
    return 1;
}

/* Command 0x116: sets flag 0x40000 of a sub actor. */
s32 cmdHideMainActorExtra(struct ScriptThread *thread) {
    hideMainActorExtra((u16) resolveOperand(thread, *thread->pc));
    thread->pc++;
    return 1;
}

/* Command 0x117: sets flag 0x40000 of a main actor. */
s32 cmdHideSubActorExtra(struct ScriptThread *thread) {
    if (getGameFlag(0x3E9) == 0) {
        hideSubActorExtra((u16) resolveOperand(thread, *thread->pc));
    }
    thread->pc++;
    return 1;
}

/* Command 0x86: puts a color of red, green and blue operands (0-31 each) in
 * MAIN_MAP_STATE's halfword at 0x78 (data_021ab9e0) and loads it with
 * loadMainPalette. */
s32 cmdSetMainMapColor(struct ScriptThread *thread) {
    u16 red              = resolveOperand(thread, thread->pc[0]);
    u16 green            = resolveOperand(thread, thread->pc[1]);
    u16 blue             = resolveOperand(thread, thread->pc[2]);
    MAIN_MAP_STATE.color = red | (green << 5) | (blue << 10);
    loadMainPalette(0x4000, 1, (s32) data_021ab9e0);
    thread->pc += 3;
    return 1;
}

/* Command 0x87: the same with SUB_MAP_STATE and loadSubPalette. */
s32 cmdSetSubMapColor(struct ScriptThread *thread) {
    u16 red;
    u16 green;
    u16 blue;

    if (getGameFlag(0x3E9) == 0) {
        red                 = resolveOperand(thread, thread->pc[0]);
        green               = resolveOperand(thread, thread->pc[1]);
        blue                = resolveOperand(thread, thread->pc[2]);
        SUB_MAP_STATE.color = red | (green << 5) | (blue << 10);
        loadSubPalette(0x4000, 1, (s32) &SUB_MAP_STATE.color);
    }
    thread->pc += 3;
    return 1;
}

/* Command 0x88: setMainActorPriority on a sub actor with a value. */
s32 cmdSetMainActorPriority(struct ScriptThread *thread) {
    u16 index;

    index = resolveOperand(thread, thread->pc[0]);
    setMainActorPriority(index, (u16) resolveOperand(thread, thread->pc[1]));
    thread->pc += 2;
    return 1;
}

/* Command 0x89: setSubActorPriority on a main actor with a value. */
s32 cmdSetSubActorPriority(struct ScriptThread *thread) {
    u16 index;

    if (getGameFlag(0x3E9) == 0) {
        index = resolveOperand(thread, thread->pc[0]);
        setSubActorPriority(index, resolveOperand(thread, thread->pc[1]));
    }
    thread->pc += 2;
    return 1;
}

/* Command 0x143: sets the OAM priority of a sub actor's two sprites, at most 3. */
s32 cmdSetMainActorOamPriority(struct ScriptThread *thread) {
    u16 index;
    u16 level;
    struct Actor *actor;

    index = resolveOperand(thread, thread->pc[0]);
    level = resolveOperand(thread, thread->pc[1]);
    actor = getMainActor(index);
    if (actor != NULL) {
        actor->unk80          = level;
        actor->extra.priority = level;
        if (actor->unk80 > 3) {
            actor->unk80          = 3;
            actor->extra.priority = 3;
        }
    }
    thread->pc += 2;
    return 1;
}

/* Command 0x144: the same for a main actor. */
s32 cmdSetSubActorOamPriority(struct ScriptThread *thread) {
    u16 index;
    u16 level;
    struct Actor *actor;

    if (getGameFlag(0x3E9) == 0) {
        index = resolveOperand(thread, thread->pc[0]);
        level = resolveOperand(thread, thread->pc[1]);
        actor = getSubActor(index);
        if (actor != NULL) {
            actor->unk80          = level;
            actor->extra.priority = level;
            if (actor->unk80 > 3) {
                actor->unk80          = 3;
                actor->extra.priority = 3;
            }
        }
    }
    thread->pc += 2;
    return 1;
}

/* Command 0x8A: setMainActorUnk82 on a sub actor with a value. */
s32 cmdSetMainActorUnk82(struct ScriptThread *thread) {
    u16 index;

    index = resolveOperand(thread, thread->pc[0]);
    setMainActorUnk82(index, (u16) resolveOperand(thread, thread->pc[1]));
    thread->pc += 2;
    return 1;
}

/* Command 0x8B: setSubActorUnk82 on a main actor with a value. */
s32 cmdSetSubActorUnk82(struct ScriptThread *thread) {
    u16 index;

    if (getGameFlag(0x3E9) == 0) {
        index = resolveOperand(thread, thread->pc[0]);
        setSubActorUnk82(index, resolveOperand(thread, thread->pc[1]));
    }
    thread->pc += 2;
    return 1;
}

/* Command 0xA2: setMainMapExtraValue with two operands. */
s32 cmdSetMainMapStateValue(struct ScriptThread *thread) {
    s16 x = (u16) resolveOperand(thread, *thread->pc);
    s16 y = (u16) resolveOperand(thread, thread->pc[1]);
    setMainMapExtraValue(x, y);
    thread->pc += 2;
    return 1;
}

/* Command 0xA3: setSubMapExtraValue with two operands, unless event flag 0x3E9
 * is set. */
s32 cmdSetSubMapStateValue(struct ScriptThread *thread) {
    s16 index;
    s16 value;

    if (getGameFlag(0x3E9) == 0) {
        index = (u16) resolveOperand(thread, thread->pc[0]);
        value = (u16) resolveOperand(thread, thread->pc[1]);
        setSubMapExtraValue(index, value);
    }
    thread->pc += 2;
    return 1;
}

/* Command 0xC2: adds a Digimon to the party (addDigimonToParty), given by its index
 * of addDigimon. */
s32 cmdAddDigimonToParty(struct ScriptThread *thread) {
    struct Digimon *digimon;

    digimon = getDigimonAt(addDigimon((u16) readOperand(thread)));
    addDigimonToParty(digimon->id);
    setNameEntryDigimon(digimon->id);
    return 1;
}

/* Command 0xC3: gives one of an item (addItem) and puts its name
 * (getItemName) in text slot 0. */
s32 cmdGiveItem(struct ScriptThread *thread) {
    u16 item;

    item = readOperand(thread);
    addItem(item, 1);
    setTextArg(0, getItemName((s16) item));
    return 1;
}

/* Command 0x160: gives a farm item (createFarmGoods) and puts its name
 * (getFarmGoodsName) in text slot 0. */
s32 cmdGiveFarmItem(struct ScriptThread *thread) {
    s16 item;

    item = (u16) readOperand(thread);
    createFarmGoods(item);
    setTextArg(0, getFarmGoodsName(item));
    return 1;
}

/* Command 0x161: calls updateQuestEventFlags. */
s32 cmdUpdateQuestEventFlags(struct ScriptThread *thread) {
    updateQuestEventFlags();
    return 1;
}

/* Stores a value in vars[slot]: mode 0 counts the Digimon of all four farms,
 * mode 1 is the rank of addSaveUnk3E38's total against the thresholds in
 * data_ov005_022950f8 (and writes the total to text slot 0), mode 2 is
 * countKeptDigimon's value, and mode 3 is getSpeciesThirdCount of the next operand. */
s32 cmdStoreProgressValue(struct ScriptThread *thread) {
    s16 mode;
    s16 slot;
    s16 total;
    s32 value;
    s32 i;

    mode = readOperand(thread);
    slot = readOperand(thread);
    switch (mode) {
        case 0:
            total = 0;
            for (i = 0; i < 4; i++) {
                total += countAvailableFarmDigimon(getFarmIdAt((s8) i));
            }
            thread->vars[slot] = total;
            break;
        case 1:
            value = addSaveUnk3E38(0);
            setNumberTextArg(0, value, 6);
            for (i = 0;; i++) {
                if (value < data_ov005_022950f8[i]) {
                    break;
                }
            }
            thread->vars[slot] = i - 1;
            break;
        case 2:
            thread->vars[slot] = countKeptDigimon();
            break;
        case 3:
            thread->vars[slot] = getSpeciesThirdCount(readOperand(thread));
            break;
    }
    return 1;
}

/* Command 0x168: for a first operand of 0, calls clearGamePad and
 * clearTouch; the second operand is not used. */
s32 cmdClearInput(struct ScriptThread *thread) {
    s16 mode;

    mode = readOperand(thread);
    readOperand(thread);
    if (mode == 0) {
        clearGamePad();
        clearTouch();
    }
    return 1;
}
