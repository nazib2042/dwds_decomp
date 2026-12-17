#include "field/map/map.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/display_modes.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "field/actors/actor_update.h"
#include "field/actors/actor_walk.h"
#include "field/map/data.h"
#include "field/map/map_files.h"
#include "field/map/map_sub_character.h"
#include "field/map/map_task_end.h"
#include "field/map/ov000_021fbb2c.h"
#include "field/map/ov000_021fc674.h"
#include "m2c_macros.h"

/* Clears the main screen's map state, with no task. */
void clearMainMapState(void) {
    setSystemSetUp(0);
    CLEAR(&MAIN_MAP_STATE, sizeof(struct MapState));
    func_02030f18(MAIN_MAP_STATE.unk50, -1, sizeof(MAIN_MAP_STATE.unk50));
    MAIN_MAP_STATE.taskId = -1;
    data_ov000_0220d860   = 0;
    data_ov000_0220d86c   = 0;
    func_02030f18(data_021ab808, -1, 0x20);
}

/* The same for the sub screen. */
void clearSubMapState(void) {
    setSystemSetUp(1);
    CLEAR(&SUB_MAP_STATE, sizeof(struct MapState));
    func_02030f18(SUB_MAP_STATE.unk50, -1, sizeof(SUB_MAP_STATE.unk50));
    SUB_MAP_STATE.taskId = -1;
    data_ov000_0220d868  = 0;
    data_ov000_0220d864  = 0;
    func_02030f18(data_021ab848, -1, 0x20);
}

/* Starts the main screen's map anew, its four backgrounds unscrolled. */
void startMainMap(void) {
    clearMainMapState();
    startMainMapTask();
    func_020a3454(1);
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
}

/* The same for the sub screen. */
void startSubMap(void) {
    clearSubMapState();
    startSubMapTask();
    func_020a3454(2);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Loads the main screen's map: its files, its layers' sizes, its characters
 * and its actors. */
void func_ov000_021ff4f4(u16 map, s16 x, s16 y) {
    struct MapActorSpawn *spawn;
    s32 i;
    s32 index;

    func_ov000_021feb6c(map);
    func_ov000_0220140c(map);
    func_ov000_02202048(map);
    MAIN_MAP_STATE.id = map;
    if (M2C_FIELD(data_021ab7b0, u16 *, 0x6) == 0 && M2C_FIELD(data_021ab7b0, s16 *, 0x2) == 0x64 &&
        M2C_FIELD(data_021ab7b0, s16 *, 0x4) == 0x64 && data_ov000_0220d884 != NULL) {
        MAIN_MAP_STATE.width  = data_ov000_0220d884->width;
        MAIN_MAP_STATE.height = data_ov000_0220d884->height;
    } else if (M2C_FIELD(data_021ab7b0, u16 *, 0x12) == 0 && M2C_FIELD(data_021ab7b0, s16 *, 0xE) == 0x64 &&
               M2C_FIELD(data_021ab7b0, s16 *, 0x10) == 0x64 && data_ov000_0220d878 != NULL) {
        MAIN_MAP_STATE.width  = data_ov000_0220d878->width;
        MAIN_MAP_STATE.height = data_ov000_0220d878->height;
    } else if (M2C_FIELD(data_021ab7b0, u16 *, 0x1E) == 0 && M2C_FIELD(data_021ab7b0, s16 *, 0x1A) == 0x64 &&
               M2C_FIELD(data_021ab7b0, s16 *, 0x1C) == 0x64 && data_ov000_0220d8b4 != NULL) {
        MAIN_MAP_STATE.width  = data_ov000_0220d8b4->width;
        MAIN_MAP_STATE.height = data_ov000_0220d8b4->height;
    }
    if (data_ov000_0220d884 != NULL) {
        MAIN_MAP_STATE.layerWidth[0]  = data_ov000_0220d884->width;
        MAIN_MAP_STATE.layerHeight[0] = data_ov000_0220d884->height;
    } else {
        MAIN_MAP_STATE.layerWidth[0]  = 0;
        MAIN_MAP_STATE.layerHeight[0] = 0;
    }
    if (data_ov000_0220d878 != NULL) {
        MAIN_MAP_STATE.layerWidth[1]  = data_ov000_0220d878->width;
        MAIN_MAP_STATE.layerHeight[1] = data_ov000_0220d878->height;
    } else {
        MAIN_MAP_STATE.layerWidth[1]  = 0;
        MAIN_MAP_STATE.layerHeight[1] = 0;
    }
    if (data_ov000_0220d8b4 != NULL) {
        MAIN_MAP_STATE.layerWidth[2]  = data_ov000_0220d8b4->width;
        MAIN_MAP_STATE.layerHeight[2] = data_ov000_0220d8b4->height;
    } else {
        MAIN_MAP_STATE.layerWidth[2]  = 0;
        MAIN_MAP_STATE.layerHeight[2] = 0;
    }
    MAIN_MAP_STATE.x.value              = 0;
    MAIN_MAP_STATE.y.value              = 0;
    MAIN_MAP_STATE.layerX[0].value      = 0;
    MAIN_MAP_STATE.layerY[0].value      = 0;
    MAIN_MAP_STATE.layerX[1].value      = 0;
    MAIN_MAP_STATE.layerY[1].value      = 0;
    MAIN_MAP_STATE.layerX[2].value      = 0;
    MAIN_MAP_STATE.layerY[2].value      = 0;
    MAIN_MAP_STATE.x.part.whole         = x;
    MAIN_MAP_STATE.y.part.whole         = y;
    MAIN_MAP_STATE.layerX[0].part.whole = x;
    MAIN_MAP_STATE.layerY[0].part.whole = y;
    MAIN_MAP_STATE.layerX[1].part.whole = x;
    MAIN_MAP_STATE.layerY[1].part.whole = y;
    MAIN_MAP_STATE.layerX[2].part.whole = x;
    MAIN_MAP_STATE.layerY[2].part.whole = y;
    func_ov000_021fe23c();
    spawn = data_0212d2c0[map];
    for (i = 0; i < 16; i++, spawn++) {
        if (spawn->character == 0xFFFF) {
            return;
        }
        index = func_020c8410(spawn->character, spawn->x, spawn->y, spawn->unkC);
        func_020c4c70(index);
        setActorAnimation(getMainActor(index), spawn->animation);
        func_020c2088(index, spawn->unk8);
        func_020c2158(index, spawn->unkA);
    }
}

/* Loads the sub screen's map: its files, its layers' sizes, its characters
 * and its actors. */
void loadSubMap(u16 map, s16 x, s16 y) {
    struct MapActorSpawn *spawn;
    s32 i;
    u16 *characters;
    s32 index;

    func_ov000_021fe598(map);
    func_ov000_0220130c(map);
    func_ov000_02201fc0(map);
    SUB_MAP_STATE.id = map;
    if (M2C_FIELD(data_021ab7a8, u16 *, 0x6) == 0 && M2C_FIELD(data_021ab7a8, s16 *, 0x2) == 0x64 &&
        M2C_FIELD(data_021ab7a8, s16 *, 0x4) == 0x64 && data_ov000_0220d89c != NULL) {
        SUB_MAP_STATE.width  = data_ov000_0220d89c->width;
        SUB_MAP_STATE.height = data_ov000_0220d89c->height;
    } else if (M2C_FIELD(data_021ab7a8, u16 *, 0x12) == 0 && M2C_FIELD(data_021ab7a8, s16 *, 0xE) == 0x64 &&
               M2C_FIELD(data_021ab7a8, s16 *, 0x10) == 0x64 && data_ov000_0220d8a8 != NULL) {
        SUB_MAP_STATE.width  = data_ov000_0220d8a8->width;
        SUB_MAP_STATE.height = data_ov000_0220d8a8->height;
    } else if (M2C_FIELD(data_021ab7a8, u16 *, 0x1E) == 0 && M2C_FIELD(data_021ab7a8, s16 *, 0x1A) == 0x64 &&
               M2C_FIELD(data_021ab7a8, s16 *, 0x1C) == 0x64 && data_ov000_0220d870 != NULL) {
        SUB_MAP_STATE.width  = data_ov000_0220d870->width;
        SUB_MAP_STATE.height = data_ov000_0220d870->height;
    }
    if (data_ov000_0220d89c != NULL) {
        SUB_MAP_STATE.layerWidth[0]  = data_ov000_0220d89c->width;
        SUB_MAP_STATE.layerHeight[0] = data_ov000_0220d89c->height;
    } else {
        SUB_MAP_STATE.layerWidth[0]  = 0;
        SUB_MAP_STATE.layerHeight[0] = 0;
    }
    if (data_ov000_0220d8a8 != NULL) {
        SUB_MAP_STATE.layerWidth[1]  = data_ov000_0220d8a8->width;
        SUB_MAP_STATE.layerHeight[1] = data_ov000_0220d8a8->height;
    } else {
        SUB_MAP_STATE.layerWidth[1]  = 0;
        SUB_MAP_STATE.layerHeight[1] = 0;
    }
    if (data_ov000_0220d870 != NULL) {
        SUB_MAP_STATE.layerWidth[2]  = data_ov000_0220d870->width;
        SUB_MAP_STATE.layerHeight[2] = data_ov000_0220d870->height;
    } else {
        SUB_MAP_STATE.layerWidth[2]  = 0;
        SUB_MAP_STATE.layerHeight[2] = 0;
    }
    SUB_MAP_STATE.x.value              = 0;
    SUB_MAP_STATE.y.value              = 0;
    SUB_MAP_STATE.layerX[0].value      = 0;
    SUB_MAP_STATE.layerY[0].value      = 0;
    SUB_MAP_STATE.layerX[1].value      = 0;
    SUB_MAP_STATE.layerY[1].value      = 0;
    SUB_MAP_STATE.layerX[2].value      = 0;
    SUB_MAP_STATE.layerY[2].value      = 0;
    SUB_MAP_STATE.x.part.whole         = x;
    SUB_MAP_STATE.y.part.whole         = y;
    SUB_MAP_STATE.layerX[0].part.whole = x;
    SUB_MAP_STATE.layerY[0].part.whole = y;
    SUB_MAP_STATE.layerX[1].part.whole = x;
    SUB_MAP_STATE.layerY[1].part.whole = y;
    SUB_MAP_STATE.layerX[2].part.whole = x;
    SUB_MAP_STATE.layerY[2].part.whole = y;
    func_ov000_021fdee0();
    characters = &data_ov000_02204de8[map * 16];
    for (i = 0; i < 16; i++) {
        if (characters[i] != 0xFFFF) {
            loadSubMapCharacterSlot((u16) i, characters[i]);
        }
    }
    spawn = data_0212d2c0[map];
    for (i = 0; i < 16; i++, spawn++) {
        if (spawn->character == 0xFFFF) {
            return;
        }
        index = func_020c7ed8(spawn->character, spawn->x, spawn->y, spawn->unkC);
        func_020c4bd4(index);
        setActorAnimation(getSubActor(index), spawn->animation);
        func_020c2070(index, spawn->unk8);
        setSubActorPriority(index, spawn->unkA);
    }
}

/* Starts the main screen's map task, which frees the map when it ends. */
void startMainMapTask(void) {
    struct Task *task = createTask(tickMainMap, 0x116);

    MAIN_MAP_STATE.taskId = getTaskId(task);
    task->onEnd           = freeMainMap;
}

/* Starts the sub screen's map task, which frees the map when it ends. */
void startSubMapTask(void) {
    struct Task *task = createTask(tickSubMap, 0x116);

    SUB_MAP_STATE.taskId = getTaskId(task);
    task->onEnd          = freeSubMap;
}

/* Ends the main screen's map task, if there is one. */
void stopMainMapTask(void) {
    if (MAIN_MAP_STATE.taskId == -1) {
        return;
    }
    endTaskById(MAIN_MAP_STATE.taskId);
    MAIN_MAP_STATE.taskId = -1;
}

/* The same for the sub screen. */
void stopSubMapTask(void) {
    if (SUB_MAP_STATE.taskId == -1) {
        return;
    }
    endTaskById(SUB_MAP_STATE.taskId);
    SUB_MAP_STATE.taskId = -1;
}
