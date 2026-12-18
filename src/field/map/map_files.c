#include "field/map/map_files.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/script/interpreter.h"
#include "engine/system/system.h"
#include "engine/ui/gauge.h"
#include "field/actors/actor_commands.h"
#include "field/map/data.h"
#include "field/map/map_character.h"
#include "field/map/map_sprite.h"
#include "field/map/ov000_022001c4.h"
#include "m2c_macros.h"

void func_02080f2c(u16 id);

/* Loads the main screen map's /dat/map/<n>.a file, if the map has one, and
 * clears the screen's characters and rectangles. */
void func_ov000_02202048(s32 map) {
    char path[64];

    data_ov000_0220d964 = 0;
    if (data_ov000_0220a860[map] != NULL) {
        joinPath(path, data_ov000_0220abb4, data_ov000_0220a860[map]);
        func_02043fc4(&data_ov000_0220d964, path);
    }
    func_02030f18(data_ov000_0220d968, -1, sizeof(data_ov000_0220d968));
    func_02030f18(MAIN_MAP_RECTS, -1, sizeof(MAIN_MAP_RECTS));
    data_ov000_0220d950 = 0;
}

/* The same for the sub screen's map. */
void func_ov000_02201fc0(s32 map) {
    char path[64];

    data_ov000_0220d960 = 0;
    if (data_ov000_0220a860[map] != NULL) {
        joinPath(path, data_ov000_0220aba8, data_ov000_0220a860[map]);
        func_02043fc4(&data_ov000_0220d960, path);
    }
    func_02030f18(SUB_MAP_CHARACTER_SLOTS, 0xFF, sizeof(SUB_MAP_CHARACTER_SLOTS));
    func_02030f18(SUB_MAP_RECTS, 0xFF, sizeof(SUB_MAP_RECTS));
    data_ov000_0220d954 = 0;
}

/* Frees the main screen map's loaded map file and characters, and clears its
 * rectangles and flag. */
void func_ov000_02201f00(void) {
    s32 i;

    if (data_ov000_0220d964 != NULL) {
        heapFree(data_ov000_0220d964);
        data_ov000_0220d964 = NULL;
    }
    for (i = 0; i < 16; i++) {
        if (data_ov000_0220d968[i] != 0xFFFF) {
            releaseMainMapCharacter(data_ov000_0220d968[i]);
            releaseMainMapCharacter((u16) (data_ov000_0220d968[i] + 1));
            data_ov000_0220d968[i] = 0xFFFF;
        }
    }
    func_02030f18(MAIN_MAP_RECTS, 0xFF, sizeof(MAIN_MAP_RECTS));
    data_ov000_0220d950 = 0;
}

/* The same for the sub screen's map. */
void func_ov000_02201e40(void) {
    s32 i;

    if (data_ov000_0220d960 != NULL) {
        heapFree(data_ov000_0220d960);
        data_ov000_0220d960 = NULL;
    }
    for (i = 0; i < 16; i++) {
        if (SUB_MAP_CHARACTER_SLOTS[i] != 0xFFFF) {
            releaseSubMapCharacter(SUB_MAP_CHARACTER_SLOTS[i]);
            releaseSubMapCharacter((u16) (SUB_MAP_CHARACTER_SLOTS[i] + 1));
            SUB_MAP_CHARACTER_SLOTS[i] = 0xFFFF;
        }
    }
    func_02030f18(SUB_MAP_RECTS, 0xFF, sizeof(SUB_MAP_RECTS));
    data_ov000_0220d954 = 0;
}

/* Places a main screen actor on the map's tile: tracks the rectangle it is
 * in as a script global, and creates its sprite from the tile's character. */
void func_ov000_02201bc4(struct Actor *actor) {
    struct MapSprite *sprite;
    s32 tileX;
    s32 tileY;
    u32 width;
    u32 height;
    s16 x;
    s16 y;
    s16 index;
    s32 hit;
    s16 timer;
    u8 tile;
    u16 character;
    u16 field;
    u16 flags;

    if (data_ov000_0220d964 == NULL) {
        return;
    }
    x = actor->x;
    y = actor->y;
    if (x < 0) {
        return;
    }
    if (y < 0) {
        return;
    }
    width  = M2C_FIELD(data_ov000_0220d964, u32 *, 0);
    height = M2C_FIELD(data_ov000_0220d964, u32 *, 4);
    tileX  = x >> 3;
    tileY  = y >> 3;
    if ((u32) tileX >= width) {
        return;
    }
    if ((u32) tileY >= height) {
        return;
    }
    if (data_ov000_0220d950 != 0 && (actor->flags & 0xF0) == 0x10) {
        for (index = 0; index < 0x20; index++) {
            if (tileX >= MAIN_MAP_RECTS[index].left && tileX <= MAIN_MAP_RECTS[index].right &&
                tileY >= MAIN_MAP_RECTS[index].top && tileY <= MAIN_MAP_RECTS[index].bottom) {
                hit   = 0;
                flags = MAIN_MAP_RECTS[index].unk8;
                if ((flags & 0xF) != 0 && (actor->direction & flags) != 0) {
                    hit = 1;
                } else if (flags == 0) {
                    hit = 1;
                } else if (flags == 0x10 && (getPadPressed() & 1) != 0) {
                    hit = 1;
                }
                if (hit && data_ov000_0220d95c != index) {
                    setScriptGlobal(0xFFFF800A, index);
                    data_ov000_0220d95c = index;
                }
                break;
            }
        }
        if (index == 0x20) {
            data_ov000_0220d95c = 0xFFFF;
        }
    }
    if (actor->animation < 8) {
        M2C_FIELD(actor, s16 *, 0x8A) = 0;
        return;
    }
    M2C_FIELD(actor, s16 *, 0x8A) = M2C_FIELD(actor, s16 *, 0x8A) + 1;
    timer                         = M2C_FIELD(actor, s16 *, 0x8A);
    if (timer % 8 != 0) {
        return;
    }
    if (timer >= 8) {
        M2C_FIELD(actor, s16 *, 0x8A) = 0;
    }
    tile      = M2C_FIELD((u8 *) data_ov000_0220d964 + tileX + tileY * width, u8 *, 8);
    character = data_ov000_0220d968[tile];
    if (character == 0xFFFF) {
        return;
    }
    field = M2C_FIELD(actor->animFile, u16 *, 8);
    switch (field) {
        case 0:
            sprite            = getMainMapSprite(func_ov000_021fafac(character, x, y, tile));
            sprite->unk3A     = 0x60;
            sprite->animation = actor->animation;
            break;
        case 1:
            sprite            = getMainMapSprite(func_ov000_021fafac((u16) (character + 1), x, y, tile));
            sprite->unk3A     = 0x60;
            sprite->animation = actor->animation;
            break;
        case 2:
            break;
    }
}

/* Places a sub screen actor on the map's tile, as func_ov000_02201bc4 does
 * for the main screen. */
void func_ov000_022018e4(struct Actor *actor) {
    struct MapSprite *sprite;
    s32 tileX;
    s32 tileY;
    u32 width;
    u32 height;
    s16 x;
    s16 y;
    s16 index;
    s32 hit;
    s16 timer;
    u8 tile;
    u16 character;
    u16 field;
    u16 flags;

    if (data_ov000_0220d960 == NULL) {
        return;
    }
    x = actor->x;
    y = actor->y;
    if (x < 0) {
        return;
    }
    if (y < 0) {
        return;
    }
    width  = M2C_FIELD(data_ov000_0220d960, u32 *, 0);
    height = M2C_FIELD(data_ov000_0220d960, u32 *, 4);
    tileX  = x >> 3;
    tileY  = y >> 3;
    if ((u32) tileX >= width) {
        return;
    }
    if ((u32) tileY >= height) {
        return;
    }
    if (data_ov000_0220d954 != 0 && (actor->flags & 0xF0) == 0x10) {
        for (index = 0; index < 0x20; index++) {
            if (tileX >= SUB_MAP_RECTS[index].left && tileX <= SUB_MAP_RECTS[index].right &&
                tileY >= SUB_MAP_RECTS[index].top && tileY <= SUB_MAP_RECTS[index].bottom) {
                hit   = 0;
                flags = SUB_MAP_RECTS[index].unk8;
                if ((flags & 0xF) != 0 && (actor->direction & flags) != 0) {
                    hit = 1;
                } else if (flags == 0) {
                    hit = 1;
                } else if (flags == 0x10 && (getPadPressed() & 1) != 0) {
                    hit = 1;
                }
                if (hit && data_ov000_0220d958 != index) {
                    setScriptGlobal(0xFFFF800B, index);
                    data_ov000_0220d958 = index;
                }
                break;
            }
        }
        if (index == 0x20) {
            data_ov000_0220d958 = 0xFFFF;
        }
    }
    tile = M2C_FIELD((u8 *) data_ov000_0220d960 + tileX + tileY * width, u8 *, 8);
    if (data_ov000_0220d954 == 1 && (actor->flags & 0xF0) == 0x10 && getGameFlag(0x3EA) == 0 &&
        (actor->xFixed != actor->prevX.value || actor->yFixed != actor->prevY.value)) {
        func_ov000_02201594(tile);
    }
    if (actor->animation < 8) {
        M2C_FIELD(actor, s16 *, 0x8A) = 0;
        return;
    }
    M2C_FIELD(actor, s16 *, 0x8A) = M2C_FIELD(actor, s16 *, 0x8A) + 1;
    timer                         = M2C_FIELD(actor, s16 *, 0x8A);
    if (timer % 8 != 0) {
        return;
    }
    if (timer >= 8) {
        M2C_FIELD(actor, s16 *, 0x8A) = 0;
    }
    character = SUB_MAP_CHARACTER_SLOTS[tile];
    if (character == 0xFFFF) {
        return;
    }
    field = M2C_FIELD(actor->animFile, u16 *, 8);
    switch (field) {
        case 0:
            sprite            = getSubMapSprite(func_ov000_021faccc(character, x, y, tile));
            sprite->unk3A     = 0x60;
            sprite->animation = actor->animation;
            break;
        case 1:
            sprite            = getSubMapSprite(func_ov000_021faccc((u16) (character + 1), x, y, tile));
            sprite->unk3A     = 0x60;
            sprite->animation = actor->animation;
            break;
        case 2:
            break;
    }
}

/* Sets one of the main screen map's rectangles. */
void func_ov000_02201890(s32 index, s16 left, s16 top, s16 right, s16 bottom, u16 value) {
    MAIN_MAP_RECTS[index].left   = left;
    MAIN_MAP_RECTS[index].top    = top;
    MAIN_MAP_RECTS[index].right  = right;
    MAIN_MAP_RECTS[index].bottom = bottom;
    MAIN_MAP_RECTS[index].unk8   = value;
}

/* Sets one of the sub screen map's rectangles. */
void setSubMapRect(s32 index, s16 left, s16 top, s16 right, s16 bottom, u16 value) {
    SUB_MAP_RECTS[index].left   = left;
    SUB_MAP_RECTS[index].top    = top;
    SUB_MAP_RECTS[index].right  = right;
    SUB_MAP_RECTS[index].bottom = bottom;
    SUB_MAP_RECTS[index].unk8   = value;
}

/* Reads one of the main screen map's rectangles, into the pointers given. */
void getMainMapRect(s32 index, s16 *left, s16 *top, s16 *right, s16 *bottom, u16 *value) {
    if (left != NULL) {
        *left = MAIN_MAP_RECTS[index].left;
    }
    if (top != NULL) {
        *top = MAIN_MAP_RECTS[index].top;
    }
    if (right != NULL) {
        *right = MAIN_MAP_RECTS[index].right;
    }
    if (bottom != NULL) {
        *bottom = MAIN_MAP_RECTS[index].bottom;
    }
    if (value != NULL) {
        *value = MAIN_MAP_RECTS[index].unk8;
    }
}

/* The same for the sub screen map's. */
void getSubMapRect(s32 index, s16 *left, s16 *top, s16 *right, s16 *bottom, u16 *value) {
    if (left != NULL) {
        *left = SUB_MAP_RECTS[index].left;
    }
    if (top != NULL) {
        *top = SUB_MAP_RECTS[index].top;
    }
    if (right != NULL) {
        *right = SUB_MAP_RECTS[index].right;
    }
    if (bottom != NULL) {
        *bottom = SUB_MAP_RECTS[index].bottom;
    }
    if (value != NULL) {
        *value = SUB_MAP_RECTS[index].unk8;
    }
}

/* Sets the main screen map's flag data_ov000_0220d950 (a script command). */
void func_ov000_022016e0(void) {
    data_ov000_0220d950 = 1;
}

/* Sets the sub screen map's flag data_ov000_0220d954 and clears event flag
 * 0x5F (a script command). */
void func_ov000_022016c0(void) {
    data_ov000_0220d954 = 1;
    clearGameFlag(0x5F);
}

/* Clears the main screen map's flag data_ov000_0220d950. */
void func_ov000_022016ac(void) {
    data_ov000_0220d950 = 0;
}

/* Clears the sub screen map's flag data_ov000_0220d954 and sets event flag
 * 0x5F. */
void func_ov000_0220168c(void) {
    data_ov000_0220d954 = 0;
    setGameFlag(0x5F);
}

/* Advances the random step timer of the sub map's character in slot `index`. */
void func_ov000_02201594(s16 index) {
    struct MapState *state;
    u16 character;
    u8 *data;
    s16 value;

    state = &SUB_MAP_STATE;
    if (index >= 0x10) {
        index %= 0x10;
    }
    value = state->unk50[index];
    if (value == -1) {
        return;
    }
    character = (u16) value;
    data      = func_020a128c(character);
    if (M2C_FIELD(state, u16 *, 0x74) == 0) {
        M2C_FIELD(state, u16 *, 0x76) = getRandom((u16) (M2C_FIELD(data, s16 *, 4) - M2C_FIELD(data, s16 *, 2)));
        M2C_FIELD(state, u16 *, 0x76) = (u16) (M2C_FIELD(state, u16 *, 0x76) + M2C_FIELD(data, s16 *, 2));
    }
    M2C_FIELD(state, u16 *, 0x74) = (u16) (M2C_FIELD(state, u16 *, 0x74) + 1);
    if ((u32) M2C_FIELD(state, u16 *, 0x74) >= 0x1E) {
        M2C_FIELD(state, u16 *, 0x74) = 0;
    }
    if ((u32) M2C_FIELD(state, u32 *, 0x70) >= 0xC350) {
        M2C_FIELD(state, u32 *, 0x70) = 0;
        func_02080f2c(character);
        setScriptGlobal(0xFFFF8012, 0x13);
        setScriptGlobal(0xFFFF8024, 1);
    }
    M2C_FIELD(state, u32 *, 0x70) = M2C_FIELD(state, u32 *, 0x70) + M2C_FIELD(state, u16 *, 0x76);
}

/* Keeps the sub screen map's rectangles in the save data, at 0x25B0. */
void saveSubMapRects(void) {
    func_02030f78((void *) ((s32) data_021e0cc8 + 0x25B0), SUB_MAP_RECTS, sizeof(SUB_MAP_RECTS));
}

/* Restores the sub screen map's rectangles from the save data. */
void restoreSubMapRects(void) {
    func_02030f78(SUB_MAP_RECTS, (void *) ((s32) data_021e0cc8 + 0x25B0), sizeof(SUB_MAP_RECTS));
}

/* Empties the halfword data_ov000_0220d95c (0xFFFF) and returns it. */
u16 *func_ov000_02201524(void) {
    data_ov000_0220d95c = 0xFFFF;
    return &data_ov000_0220d95c;
}

/* Empties the halfword data_ov000_0220d958 (0xFFFF) and returns it. */
u16 *func_ov000_0220150c(void) {
    data_ov000_0220d958 = 0xFFFF;
    return &data_ov000_0220d958;
}

/* Loads the main screen map's .a file and its eight map files, allocating
 * their block. */
void func_ov000_0220140c(u16 map) {
    char path[64];
    s32 i;
    char **files;

    files = data_ov000_02203468[map];
    for (i = 0; i < 8; i++) {
        data_ov000_0220d930[i] = NULL;
        if (files[i] != NULL) {
            joinPath(path, data_ov000_0220ab9c, files[i]);
            data_ov000_0220d904 = func_02043fc4(&data_ov000_0220d930[i], path);
            if (i == 0 && data_ov000_0220d904 != 0) {
                data_ov000_0220d908 = heapAlloc(data_ov000_0220d904, 0x10);
                func_02030f18(data_ov000_0220d908, 0, data_ov000_0220d904);
            }
        }
    }
}

/* The same for the sub screen's map. */
void func_ov000_0220130c(u16 map) {
    char path[64];
    s32 i;
    char **files;

    files = data_ov000_02203468[map];
    for (i = 0; i < 8; i++) {
        data_ov000_0220d910[i] = NULL;
        if (files[i] != NULL) {
            joinPath(path, data_ov000_0220ab90, files[i]);
            data_ov000_0220d900 = func_02043fc4(&data_ov000_0220d910[i], path);
            if (i == 0 && data_ov000_0220d900 != 0) {
                data_ov000_0220d90c = heapAlloc(data_ov000_0220d900, 0x10);
                func_02030f18(data_ov000_0220d90c, 0, data_ov000_0220d900);
            }
        }
    }
}

/* Puts the main screen actor's collision rectangle on the map with the
 * rectangle it moved from as its previous place. */
void func_ov000_0220126c(s32 *rect, s32 *pos, struct Actor *actor) {
    s32 offset;
    s32 i;

    if (data_ov000_0220d930[actor->unk29] == NULL) {
        return;
    }
    if (actor->velY != 0) {
        offset = 0;
        if (actor->velX != 0) {
            offset = 8;
        }
    } else if (actor->velX != 0) {
        offset = 1;
    }
    for (i = 0; i < 8; i++) {
        if (!func_ov000_022008c8(rect, pos, actor, offset, 0)) {
            return;
        }
        offset++;
    }
}

/* The same for the sub screen's map. */
void func_ov000_022011cc(s32 *rect, s32 *pos, struct Actor *actor) {
    s32 offset;
    s32 i;

    if (data_ov000_0220d910[actor->unk29] == NULL) {
        return;
    }
    if (actor->velY != 0) {
        offset = 0;
        if (actor->velX != 0) {
            offset = 8;
        }
    } else if (actor->velX != 0) {
        offset = 1;
    }
    for (i = 0; i < 8; i++) {
        if (!func_ov000_022008c8(rect, pos, actor, offset, 1)) {
            return;
        }
        offset++;
    }
}
