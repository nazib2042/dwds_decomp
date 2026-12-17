#include "field/map/map_task_end.h"
#include "engine/bg/bg_load.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/ui/dial.h"
#include "field/actors/actor_create.h"
#include "field/map/data.h"
#include "field/map/map.h"
#include "field/map/map_files.h"
#include "field/map/map_sprite.h"
#include "field/map/ov000_021fbb2c.h"
#include "field/map/ov000_021ff94c.h"
#include "field/map/ov000_022001c4.h"
#include "nitro/g2.h"

/* Uploads the main screen's map layers, characters and palettes, and frees
 * their files. */
void func_ov000_021fe23c(void) {
    struct VramCopy copy = {0};

    if (data_ov000_0220d894 != NULL) {
        copy.src  = data_ov000_0220d894->data;
        copy.dest = (void *) func_020db4a0();
        copy.size = (u16) data_ov000_0220d894->size;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d880 != NULL) {
        copy.src  = data_ov000_0220d880->data;
        copy.dest = (void *) func_020db3f8();
        copy.size = (u16) data_ov000_0220d880->size;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d874 != NULL) {
        copy.src  = data_ov000_0220d874->data;
        copy.dest = (void *) func_020db518();
        copy.size = (u16) data_ov000_0220d874->size;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d890 != NULL) {
        loadMainPalette(0, (u16) (data_ov000_0220d890->size >> 1), (s32) data_ov000_0220d890->data);
    }
    if (data_ov000_0220d87c != NULL) {
        loadMainPalette(0, (u16) (data_ov000_0220d87c->size >> 1), (s32) data_ov000_0220d87c->data);
    }
    if (data_ov000_0220d888 != NULL) {
        loadMainPalette(0, (u16) (data_ov000_0220d888->size >> 1), (s32) data_ov000_0220d888->data);
    }
    if (data_ov000_0220d884 != NULL) {
        func_0204306c(data_ov000_0220d884->data, data_021afd68, 0, 0, MAIN_MAP_STATE.layerWidth[0],
                      MAIN_MAP_STATE.layerHeight[0]);
        copy.src  = data_021afd68;
        copy.dest = (void *) func_020db72c();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d878 != NULL) {
        void *buffer = data_021b0d68;
        func_0204306c(data_ov000_0220d878->data, buffer, 0, 0, MAIN_MAP_STATE.layerWidth[1], MAIN_MAP_STATE.layerHeight[1]);
        copy.src  = buffer;
        copy.dest = (void *) func_020db620();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d8b4 != NULL) {
        void *buffer = data_021b1d68;
        func_0204306c(data_ov000_0220d8b4->data, buffer, 0, 0, MAIN_MAP_STATE.layerWidth[1], MAIN_MAP_STATE.layerHeight[1]);
        copy.src  = buffer;
        copy.dest = (void *) func_020db7d8();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d8d0.palette != NULL) {
        freeLater(data_ov000_0220d8d0.palette);
        data_ov000_0220d8d0.palette = NULL;
    }
    if (data_ov000_0220d8d0.chars != NULL) {
        freeLater(data_ov000_0220d8d0.chars);
        data_ov000_0220d8d0.chars = NULL;
    }
    if (data_ov000_0220d8f4.palette != NULL) {
        freeLater(data_ov000_0220d8f4.palette);
        data_ov000_0220d8f4.palette = NULL;
    }
    if (data_ov000_0220d8f4.chars != NULL) {
        freeLater(data_ov000_0220d8f4.chars);
        data_ov000_0220d8f4.chars = NULL;
    }
    if (data_ov000_0220d8b8.palette != NULL) {
        freeLater(data_ov000_0220d8b8.palette);
        data_ov000_0220d8b8.palette = NULL;
    }
    if (data_ov000_0220d8b8.chars != NULL) {
        freeLater(data_ov000_0220d8b8.chars);
        data_ov000_0220d8b8.chars = NULL;
    }
}

/* Uploads the sub screen's map layers, characters and palettes, and frees
 * their files. */
void func_ov000_021fdee0(void) {
    struct VramCopy copy = {0};

    if (data_ov000_0220d88c != NULL) {
        copy.src  = data_ov000_0220d88c->data;
        copy.dest = (void *) func_020db458();
        copy.size = (u16) data_ov000_0220d88c->size;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d8a4 != NULL) {
        copy.src  = data_ov000_0220d8a4->data;
        copy.dest = (void *) func_020db3a8();
        copy.size = (u16) data_ov000_0220d8a4->size;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d8b0 != NULL) {
        copy.src  = data_ov000_0220d8b0->data;
        copy.dest = (void *) func_020db4f8();
        copy.size = (u16) data_ov000_0220d8b0->size;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d898 != NULL) {
        loadSubPalette(0, (u16) (data_ov000_0220d898->size >> 1), (s32) data_ov000_0220d898->data);
    }
    if (data_ov000_0220d8a0 != NULL) {
        loadSubPalette(0, (u16) (data_ov000_0220d8a0->size >> 1), (s32) data_ov000_0220d8a0->data);
    }
    if (data_ov000_0220d8ac != NULL) {
        loadSubPalette(0, (u16) (data_ov000_0220d8ac->size >> 1), (s32) data_ov000_0220d8ac->data);
    }
    if (data_ov000_0220d89c != NULL) {
        func_0204306c(data_ov000_0220d89c->data, data_021abd68, 0, 0, SUB_MAP_STATE.layerWidth[0],
                      SUB_MAP_STATE.layerHeight[0]);
        copy.src  = data_021abd68;
        copy.dest = (void *) func_020db6ac();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d8a8 != NULL) {
        void *buffer = data_021acd68;
        func_0204306c(data_ov000_0220d8a8->data, buffer, 0, 0, SUB_MAP_STATE.layerWidth[1], SUB_MAP_STATE.layerHeight[1]);
        copy.src  = buffer;
        copy.dest = (void *) func_020db5a0();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d870 != NULL) {
        void *buffer = data_021add68;
        func_0204306c(data_ov000_0220d870->data, buffer, 0, 0, SUB_MAP_STATE.layerWidth[2], SUB_MAP_STATE.layerHeight[2]);
        copy.src  = buffer;
        copy.dest = (void *) func_020db7b8();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d8e8.palette != NULL) {
        freeLater(data_ov000_0220d8e8.palette);
        data_ov000_0220d8e8.palette = NULL;
    }
    if (data_ov000_0220d8e8.chars != NULL) {
        freeLater(data_ov000_0220d8e8.chars);
        data_ov000_0220d8e8.chars = NULL;
    }
    if (data_ov000_0220d8dc.palette != NULL) {
        freeLater(data_ov000_0220d8dc.palette);
        data_ov000_0220d8dc.palette = NULL;
    }
    if (data_ov000_0220d8dc.chars != NULL) {
        freeLater(data_ov000_0220d8dc.chars);
        data_ov000_0220d8dc.chars = NULL;
    }
    if (data_ov000_0220d8c4.palette != NULL) {
        freeLater(data_ov000_0220d8c4.palette);
        data_ov000_0220d8c4.palette = NULL;
    }
    if (data_ov000_0220d8c4.chars != NULL) {
        freeLater(data_ov000_0220d8c4.chars);
        data_ov000_0220d8c4.chars = NULL;
    }
}
/* Called when the main screen's map task ends: frees the map's files and its
 * sprites and clears its state. */
void freeMainMap(void) {
    void *screen;
    void *map;

    func_ov000_021fbec0();
    screen = data_ov000_0220d8d0.screen;
    if (screen != NULL) {
        heapFree(screen);
        data_ov000_0220d8d0.screen = NULL;
    }
    screen = data_ov000_0220d8f4.screen;
    if (screen != NULL) {
        heapFree(screen);
        data_ov000_0220d8f4.screen = NULL;
    }
    screen = data_ov000_0220d8b8.screen;
    if (screen != NULL) {
        heapFree(screen);
        data_ov000_0220d8b8.screen = NULL;
    }
    map = data_021ab7b0;
    if (map != NULL) {
        heapFree(map);
        data_021ab7b0 = NULL;
    }
    G2_BlendNone();
    func_ov000_02200838();
    func_ov000_02201f00();
    deleteMainActors();
    endAllMainMapSprites();
    freeMainSprites();
    clearMainScreenAndBlending();
    clearMainMapState();
}

/* The same for the sub screen's map task. */
void freeSubMap(void) {
    void *screen;
    void *map;

    func_ov000_021fbe88();
    screen = data_ov000_0220d8e8.screen;
    if (screen != NULL) {
        heapFree(screen);
        data_ov000_0220d8e8.screen = NULL;
    }
    screen = data_ov000_0220d8dc.screen;
    if (screen != NULL) {
        heapFree(screen);
        data_ov000_0220d8dc.screen = NULL;
    }
    screen = data_ov000_0220d8c4.screen;
    if (screen != NULL) {
        heapFree(screen);
        data_ov000_0220d8c4.screen = NULL;
    }
    map = data_021ab7a8;
    if (map != NULL) {
        heapFree(map);
        data_021ab7a8 = NULL;
    }
    G2S_BlendNone();
    func_ov000_022007a8();
    func_ov000_02201e40();
    deleteSubActors();
    endAllSubMapSprites();
    freeSubSprites();
    clearSubScreenAndBlending();
    clearSubMapState();
}
