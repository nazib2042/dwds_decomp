#include "field/map/map_task_end.h"
#include "engine/bg/bg_load.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/ui/dial.h"
#include "field/actors/actor_create.h"
#include "field/map/data.h"
#include "field/map/map.h"
#include "field/map/map_clear.h"
#include "field/map/map_collision.h"
#include "field/map/map_files.h"
#include "field/map/map_sprite.h"
#include "field/map/map_state.h"
#include "nitro/g2.h"
#include "nitro/gx.h"

/* Clears the main screen's map layers and loads its map file and layers. */
void loadMainMapLayers(u16 map) {
    char path[64];
    const struct MapFileNames *filesA;
    const struct MapFileNames *filesB;
    const struct MapFileNames *filesC;
    s32 planes;
    s32 mask;

    /* match depends on assigning the file pointers before clearing the layers. */
    filesA                      = data_ov000_0220a200[map];
    filesB                      = data_ov000_02209ed0[map];
    filesC                      = data_ov000_0220a530[map];
    data_ov000_0220d8d0.palette = NULL;
    data_ov000_0220d8d0.chars   = NULL;
    data_ov000_0220d8d0.screen  = NULL;
    data_ov000_0220d890         = NULL;
    data_ov000_0220d894         = NULL;
    data_ov000_0220d884         = NULL;
    data_ov000_0220d8f4.palette = NULL;
    data_ov000_0220d8f4.chars   = NULL;
    data_ov000_0220d8f4.screen  = NULL;
    data_ov000_0220d87c         = NULL;
    data_ov000_0220d880         = NULL;
    data_ov000_0220d878         = NULL;
    data_ov000_0220d8b8.palette = NULL;
    data_ov000_0220d8b8.chars   = NULL;
    data_ov000_0220d8b8.screen  = NULL;
    data_ov000_0220d888         = NULL;
    data_ov000_0220d874         = NULL;
    data_ov000_0220d8b4         = NULL;
    data_021ab7b0               = NULL;
    joinPath(path, data_ov000_02206838, data_ov000_02209ba0[map]);
    loadCompressedGfxAtFront(&data_021ab7b0, path);
    if (((struct MapFileData *) data_021ab7b0)->layers[0].unkA != 0 ||
        ((struct MapFileData *) data_021ab7b0)->layers[1].unkA != 0 ||
        ((struct MapFileData *) data_021ab7b0)->layers[2].unkA != 0) {
        mask = 0x20;
        if (((struct MapFileData *) data_021ab7b0)->layers[0].unkA == 0) {
            mask |= 4;
            planes = 0;
            if (((struct MapFileData *) data_021ab7b0)->layers[1].unkA == 0) {
                mask |= 8;
                if (((struct MapFileData *) data_021ab7b0)->layers[2].unkA == 0) {
                    mask |= 2;
                } else {
                    planes = 2;
                    if (((struct MapFileData *) data_021ab7b0)->unk28 >= 2) {
                        mask |= 0x10;
                    }
                }
            } else {
                planes = 8;
                if (((struct MapFileData *) data_021ab7b0)->unk28 >= 3) {
                    mask |= 0x10;
                }
            }
        } else {
            planes = 4;
        }
        G2_SetBlendAlpha(planes, mask, ((struct MapFileData *) data_021ab7b0)->unk26,
                         ((struct MapFileData *) data_021ab7b0)->unk24);
    } else {
        G2_BlendNone();
    }
    if (((struct MapFileData *) data_021ab7b0)->layers[0].unk8 == 0x400) {
        REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x4004;
        REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x420C;
        REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x4410;
        REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x4614;
    } else if (((struct MapFileData *) data_021ab7b0)->layers[1].unk8 == 0x400) {
        REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x4004;
        REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x4208;
        REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x4410;
        REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x4614;
    } else if (((struct MapFileData *) data_021ab7b0)->layers[2].unk8 == 0x400) {
        REG_BG2CNT = (REG_BG2CNT & 0x43) | 0x4004;
        REG_BG3CNT = (REG_BG3CNT & 0x43) | 0x4208;
        REG_BG1CNT = (REG_BG1CNT & 0x43) | 0x440C;
        REG_BG0CNT = (REG_BG0CNT & 0x43) | 0x4614;
    }
    if (filesA != NULL) {
        if (filesA->palette != NULL) {
            joinPath(path, data_ov000_02206844, filesA->palette);
            loadCompressedGfxAtEnd(&data_ov000_0220d8d0, path);
            data_ov000_0220d890 = data_ov000_0220d8d0.palette;
        }
        if (filesA->chars != NULL) {
            joinPath(path, data_ov000_02206850, filesA->chars);
            loadCompressedGfxAtEnd(&data_ov000_0220d8d0.chars, path);
            data_ov000_0220d894 = data_ov000_0220d8d0.chars;
        }
        if (filesA->screen != NULL) {
            joinPath(path, data_ov000_0220685c, filesA->screen);
            loadCompressedGfxAtFront(&data_ov000_0220d8d0.screen, path);
            data_ov000_0220d884         = data_ov000_0220d8d0.screen;
            data_ov000_0220d884->width  = (u16) ((u32) data_ov000_0220d884->width >> 3);
            data_ov000_0220d884->height = (u16) ((u32) data_ov000_0220d884->height >> 3);
        }
    }
    if (filesB != NULL) {
        if (filesB->palette != NULL) {
            joinPath(path, data_ov000_02206868, filesB->palette);
            loadCompressedGfxAtEnd(&data_ov000_0220d8f4, path);
            data_ov000_0220d87c = data_ov000_0220d8f4.palette;
        }
        if (filesB->chars != NULL) {
            joinPath(path, data_ov000_02206874, filesB->chars);
            loadCompressedGfxAtEnd(&data_ov000_0220d8f4.chars, path);
            data_ov000_0220d880 = data_ov000_0220d8f4.chars;
        }
        if (filesB->screen != NULL) {
            joinPath(path, data_ov000_02206880, filesB->screen);
            loadCompressedGfxAtFront(&data_ov000_0220d8f4.screen, path);
            data_ov000_0220d878         = data_ov000_0220d8f4.screen;
            data_ov000_0220d878->width  = (u16) ((u32) data_ov000_0220d878->width >> 3);
            data_ov000_0220d878->height = (u16) ((u32) data_ov000_0220d878->height >> 3);
        }
    }
    if (filesC == NULL) {
        return;
    }
    if (filesC->palette != NULL) {
        joinPath(path, data_ov000_0220688c, filesC->palette);
        loadCompressedGfxAtEnd(&data_ov000_0220d8b8, path);
        data_ov000_0220d888 = data_ov000_0220d8b8.palette;
    }
    if (filesC->chars != NULL) {
        joinPath(path, data_ov000_02206898, filesC->chars);
        loadCompressedGfxAtEnd(&data_ov000_0220d8b8.chars, path);
        data_ov000_0220d874 = data_ov000_0220d8b8.chars;
    }
    if (filesC->screen == NULL) {
        return;
    }
    joinPath(path, data_ov000_022068a4, filesC->screen);
    loadCompressedGfxAtFront(&data_ov000_0220d8b8.screen, path);
    data_ov000_0220d8b4         = data_ov000_0220d8b8.screen;
    data_ov000_0220d8b4->width  = (u16) ((u32) data_ov000_0220d8b4->width >> 3);
    data_ov000_0220d8b4->height = (u16) ((u32) data_ov000_0220d8b4->height >> 3);
}

/* Clears the sub screen's map layers and loads its map file and layers. */
void loadSubMapLayers(u16 map) {
    char path[64];
    const struct MapFileNames *filesA;
    const struct MapFileNames *filesB;
    const struct MapFileNames *filesC;
    s32 planes;
    s32 mask;

    /* match depends on assigning the file pointers before clearing the layers. */
    filesA                      = data_ov000_0220a200[map];
    filesB                      = data_ov000_02209ed0[map];
    filesC                      = data_ov000_0220a530[map];
    data_ov000_0220d8e8.palette = NULL;
    data_ov000_0220d8e8.chars   = NULL;
    data_ov000_0220d8e8.screen  = NULL;
    data_ov000_0220d898         = NULL;
    data_ov000_0220d88c         = NULL;
    data_ov000_0220d89c         = NULL;
    data_ov000_0220d8dc.palette = NULL;
    data_ov000_0220d8dc.chars   = NULL;
    data_ov000_0220d8dc.screen  = NULL;
    data_ov000_0220d8a0         = NULL;
    data_ov000_0220d8a4         = NULL;
    data_ov000_0220d8a8         = NULL;
    data_ov000_0220d8c4.palette = NULL;
    data_ov000_0220d8c4.chars   = NULL;
    data_ov000_0220d8c4.screen  = NULL;
    data_ov000_0220d8ac         = NULL;
    data_ov000_0220d8b0         = NULL;
    data_ov000_0220d870         = NULL;
    data_021ab7a8               = NULL;
    joinPath(path, data_ov000_022067c0, data_ov000_02209ba0[map]);
    loadCompressedGfxAtFront(&data_021ab7a8, path);
    if (((struct MapFileData *) data_021ab7a8)->layers[0].unkA != 0 ||
        ((struct MapFileData *) data_021ab7a8)->layers[1].unkA != 0 ||
        ((struct MapFileData *) data_021ab7a8)->layers[2].unkA != 0) {
        mask = 0x20;
        if (((struct MapFileData *) data_021ab7a8)->layers[0].unkA == 0) {
            mask |= 4;
            planes = 0;
            if (((struct MapFileData *) data_021ab7a8)->layers[1].unkA == 0) {
                mask |= 8;
                if (((struct MapFileData *) data_021ab7a8)->layers[2].unkA == 0) {
                    mask |= 2;
                } else {
                    planes = 2;
                    if (((struct MapFileData *) data_021ab7a8)->unk28 >= 2) {
                        mask |= 0x10;
                    }
                }
            } else {
                planes = 8;
                if (((struct MapFileData *) data_021ab7a8)->unk28 >= 3) {
                    mask |= 0x10;
                }
            }
        } else {
            planes = 4;
        }
        G2S_SetBlendAlpha(planes, mask, ((struct MapFileData *) data_021ab7a8)->unk26,
                          ((struct MapFileData *) data_021ab7a8)->unk24);
    } else {
        G2S_BlendNone();
    }
    if (((struct MapFileData *) data_021ab7a8)->layers[0].unk8 == 0x400) {
        REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4004;
        REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x420C;
        REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x4410;
        REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4614;
    } else if (((struct MapFileData *) data_021ab7a8)->layers[1].unk8 == 0x400) {
        REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4004;
        REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4208;
        REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x4410;
        REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4614;
    } else if (((struct MapFileData *) data_021ab7a8)->layers[2].unk8 == 0x400) {
        REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4004;
        REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4208;
        REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x440C;
        REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4614;
    }
    if (filesA != NULL) {
        if (filesA->palette != NULL) {
            joinPath(path, data_ov000_022067cc, filesA->palette);
            loadCompressedGfxAtEnd(&data_ov000_0220d8e8, path);
            data_ov000_0220d898 = data_ov000_0220d8e8.palette;
        }
        if (filesA->chars != NULL) {
            joinPath(path, data_ov000_022067d8, filesA->chars);
            loadCompressedGfxAtEnd(&data_ov000_0220d8e8.chars, path);
            data_ov000_0220d88c = data_ov000_0220d8e8.chars;
        }
        if (filesA->screen != NULL) {
            joinPath(path, data_ov000_022067e4, filesA->screen);
            loadCompressedGfxAtFront(&data_ov000_0220d8e8.screen, path);
            data_ov000_0220d89c         = data_ov000_0220d8e8.screen;
            data_ov000_0220d89c->width  = (u16) ((u32) data_ov000_0220d89c->width >> 3);
            data_ov000_0220d89c->height = (u16) ((u32) data_ov000_0220d89c->height >> 3);
        }
    }
    if (filesB != NULL) {
        if (filesB->palette != NULL) {
            joinPath(path, data_ov000_022067f0, filesB->palette);
            loadCompressedGfxAtEnd(&data_ov000_0220d8dc, path);
            data_ov000_0220d8a0 = data_ov000_0220d8dc.palette;
        }
        if (filesB->chars != NULL) {
            joinPath(path, data_ov000_022067fc, filesB->chars);
            loadCompressedGfxAtEnd(&data_ov000_0220d8dc.chars, path);
            data_ov000_0220d8a4 = data_ov000_0220d8dc.chars;
        }
        if (filesB->screen != NULL) {
            joinPath(path, data_ov000_02206808, filesB->screen);
            loadCompressedGfxAtFront(&data_ov000_0220d8dc.screen, path);
            data_ov000_0220d8a8         = data_ov000_0220d8dc.screen;
            data_ov000_0220d8a8->width  = (u16) ((u32) data_ov000_0220d8a8->width >> 3);
            data_ov000_0220d8a8->height = (u16) ((u32) data_ov000_0220d8a8->height >> 3);
        }
    }
    if (filesC == NULL) {
        return;
    }
    if (filesC->palette != NULL) {
        joinPath(path, data_ov000_02206814, filesC->palette);
        loadCompressedGfxAtEnd(&data_ov000_0220d8c4, path);
        data_ov000_0220d8ac = data_ov000_0220d8c4.palette;
    }
    if (filesC->chars != NULL) {
        joinPath(path, data_ov000_02206820, filesC->chars);
        loadCompressedGfxAtEnd(&data_ov000_0220d8c4.chars, path);
        data_ov000_0220d8b0 = data_ov000_0220d8c4.chars;
    }
    if (filesC->screen == NULL) {
        return;
    }
    joinPath(path, data_ov000_0220682c, filesC->screen);
    loadCompressedGfxAtFront(&data_ov000_0220d8c4.screen, path);
    data_ov000_0220d870         = data_ov000_0220d8c4.screen;
    data_ov000_0220d870->width  = (u16) ((u32) data_ov000_0220d870->width >> 3);
    data_ov000_0220d870->height = (u16) ((u32) data_ov000_0220d870->height >> 3);
}

/* Uploads the main screen's map layers, characters and palettes, and frees
 * their files. */
void uploadMainMapLayers(void) {
    struct VramCopy copy = {0};

    if (data_ov000_0220d894 != NULL) {
        copy.src  = data_ov000_0220d894->data;
        copy.dest = (void *) G2_GetBG2CharPtr();
        copy.size = (u16) data_ov000_0220d894->size;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d880 != NULL) {
        copy.src  = data_ov000_0220d880->data;
        copy.dest = (void *) G2_GetBG3CharPtr();
        copy.size = (u16) data_ov000_0220d880->size;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d874 != NULL) {
        copy.src  = data_ov000_0220d874->data;
        copy.dest = (void *) G2_GetBG1CharPtr();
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
        copyWrappedMapLayerWindow(data_ov000_0220d884->data, data_021afd68, 0, 0, MAIN_MAP_STATE.layerWidth[0],
                                  MAIN_MAP_STATE.layerHeight[0]);
        copy.src  = data_021afd68;
        copy.dest = (void *) G2_GetBG2ScrPtr();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d878 != NULL) {
        void *buffer = data_021b0d68;
        copyWrappedMapLayerWindow(data_ov000_0220d878->data, buffer, 0, 0, MAIN_MAP_STATE.layerWidth[1],
                                  MAIN_MAP_STATE.layerHeight[1]);
        copy.src  = buffer;
        copy.dest = (void *) G2_GetBG3ScrPtr();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d8b4 != NULL) {
        void *buffer = data_021b1d68;
        copyWrappedMapLayerWindow(data_ov000_0220d8b4->data, buffer, 0, 0, MAIN_MAP_STATE.layerWidth[1],
                                  MAIN_MAP_STATE.layerHeight[1]);
        copy.src  = buffer;
        copy.dest = (void *) G2_GetBG1ScrPtr();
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
void uploadSubMapLayers(void) {
    struct VramCopy copy = {0};

    if (data_ov000_0220d88c != NULL) {
        copy.src  = data_ov000_0220d88c->data;
        copy.dest = (void *) G2S_GetBG2CharPtr();
        copy.size = (u16) data_ov000_0220d88c->size;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d8a4 != NULL) {
        copy.src  = data_ov000_0220d8a4->data;
        copy.dest = (void *) G2S_GetBG3CharPtr();
        copy.size = (u16) data_ov000_0220d8a4->size;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d8b0 != NULL) {
        copy.src  = data_ov000_0220d8b0->data;
        copy.dest = (void *) G2S_GetBG1CharPtr();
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
        copyWrappedMapLayerWindow(data_ov000_0220d89c->data, data_021abd68, 0, 0, SUB_MAP_STATE.layerWidth[0],
                                  SUB_MAP_STATE.layerHeight[0]);
        copy.src  = data_021abd68;
        copy.dest = (void *) G2S_GetBG2ScrPtr();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d8a8 != NULL) {
        void *buffer = data_021acd68;
        copyWrappedMapLayerWindow(data_ov000_0220d8a8->data, buffer, 0, 0, SUB_MAP_STATE.layerWidth[1],
                                  SUB_MAP_STATE.layerHeight[1]);
        copy.src  = buffer;
        copy.dest = (void *) G2S_GetBG3ScrPtr();
        copy.size = 0x1000;
        queueVramTransfer(&copy);
    }
    if (data_ov000_0220d870 != NULL) {
        void *buffer = data_021add68;
        copyWrappedMapLayerWindow(data_ov000_0220d870->data, buffer, 0, 0, SUB_MAP_STATE.layerWidth[2],
                                  SUB_MAP_STATE.layerHeight[2]);
        copy.src  = buffer;
        copy.dest = (void *) G2S_GetBG1ScrPtr();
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

    stopMainMapScrollEffects();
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
    freeMainMapCollisionBuffers();
    freeMainMapFile();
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

    stopSubMapScrollEffects();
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
    freeSubMapCollisionBuffers();
    freeSubMapFile();
    deleteSubActors();
    endAllSubMapSprites();
    freeSubSprites();
    clearSubScreenAndBlending();
    clearSubMapState();
}

/* The screen maps' task data. The order of the definitions is chosen for
 * mwccarm's section ordering. */
struct MapScreen *data_ov000_0220d8b4;
struct MapScreen *data_ov000_0220d8a8;
struct MapFileBlock *data_ov000_0220d898;
struct MapFileBlock *data_ov000_0220d888;
struct MapFileBlock *data_ov000_0220d874;
struct MapScreen *data_ov000_0220d89c;
struct MapFileBlock *data_ov000_0220d8a4;
struct MapScreen *data_ov000_0220d878;
struct MapFileBlock *data_ov000_0220d8ac;
struct MapFileBlock *data_ov000_0220d87c;
struct MapFileBlock *data_ov000_0220d8a0;
struct MapFileBlock *data_ov000_0220d880;
struct MapScreen *data_ov000_0220d870;
struct MapFileBlock *data_ov000_0220d894;
struct MapFileBlock *data_ov000_0220d890;
struct MapScreen *data_ov000_0220d884;
struct MapFileBlock *data_ov000_0220d88c;
struct MapFileBlock *data_ov000_0220d8b0;
struct MapLayerFiles data_ov000_0220d8f4;
struct MapLayerFiles data_ov000_0220d8e8;
struct MapLayerFiles data_ov000_0220d8dc;
struct MapLayerFiles data_ov000_0220d8d0;
struct MapLayerFiles data_ov000_0220d8c4;
struct MapLayerFiles data_ov000_0220d8b8;
char data_ov000_02206808[] = "/dat/map/";
char data_ov000_02206814[] = "/dat/map/";
char data_ov000_02206820[] = "/dat/map/";
char data_ov000_0220682c[] = "/dat/map/";
char data_ov000_02206838[] = "/dat/map/";
char data_ov000_022068a4[] = "/dat/map/";
char data_ov000_02206850[] = "/dat/map/";
char data_ov000_0220685c[] = "/dat/map/";
char data_ov000_02206868[] = "/dat/map/";
char data_ov000_02206874[] = "/dat/map/";
char data_ov000_02206880[] = "/dat/map/";
char data_ov000_0220688c[] = "/dat/map/";
char data_ov000_02206898[] = "/dat/map/";
char data_ov000_02206844[] = "/dat/map/";
char data_ov000_022067c0[] = "/dat/map/";
char data_ov000_022067cc[] = "/dat/map/";
char data_ov000_022067d8[] = "/dat/map/";
char data_ov000_022067e4[] = "/dat/map/";
char data_ov000_022067f0[] = "/dat/map/";
char data_ov000_022067fc[] = "/dat/map/";
