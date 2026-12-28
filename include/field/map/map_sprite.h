#ifndef FIELD_MAP_MAP_SPRITE_H
#define FIELD_MAP_MAP_SPRITE_H

/* The map sprites of each screen: getting them, ending them and loading their
 * characters' files. */

#include "field/map/data.h"
#include "types.h"

struct MapSprite;

void endAllSubMapSprites(void);
void endAllMainMapSprites(void);
void requestEndSubMapSprite(u32 index);
void requestEndMainMapSprite(u32 index);
struct MapSprite *getSubMapSprite(u32 index);
struct MapSprite *getMainMapSprite(u32 index);
void releaseMapCharacterFiles(s32 character);
void loadMapCharacterAnim(s32 character);
s16 loadSubMapCharacterGraphics(s32 character, u16 palette);
s16 loadMainMapCharacterGraphics(s32 character, u16 palette);
void loadMapCharacterPalette(s32 character, u16 palette);
void endSubMapSprite(u32 index);
void endMainMapSprite(u32 index);
s32 createSubMapSprite(s32 character, s32 x, s32 y, s32 palette);
s32 createMainMapSprite(s32 character, s32 x, s32 y, s32 palette);

extern s16 MAIN_MAP_SPRITE_VRAM_BASE;
extern s16 SUB_MAP_SPRITE_VRAM_SIZE;
extern s16 SUB_MAP_SPRITE_VRAM_USED;
extern s16 MAIN_MAP_SPRITE_VRAM_USED;
extern s16 SUB_MAP_SPRITE_VRAM_BASE;
extern s16 MAIN_MAP_SPRITE_VRAM_SIZE;
extern s32 MAIN_MAP_SPRITE_TASK_ID;
extern s32 SUB_MAP_SPRITE_TASK_ID;
extern u8 MAIN_MAP_SPRITES_ENDING[MAP_SPRITE_COUNT];
extern u8 SUB_MAP_SPRITES_ENDING[MAP_SPRITE_COUNT];
extern struct MapSprite *SUB_MAP_SPRITE_ORDER[MAP_SPRITE_COUNT];
extern struct MapSprite *MAIN_MAP_SPRITE_ORDER[MAP_SPRITE_COUNT];
extern u16 SUB_MAP_CHARACTER_VRAM[615];
extern u16 MAIN_MAP_CHARACTER_VRAM[615];
extern struct MapSprite SUB_MAP_SPRITES[MAP_SPRITE_COUNT];
extern struct MapSprite MAIN_MAP_SPRITES[MAP_SPRITE_COUNT];
extern char data_ov000_02206780[];
extern char data_ov000_02206784[];
extern char data_ov000_02206790[];
extern char data_ov000_02206794[];
extern char data_ov000_022067a0[];
extern char data_ov000_022067a4[];
extern char data_ov000_022067b0[];
extern char data_ov000_022067b4[];

#endif /* FIELD_MAP_MAP_SPRITE_H */
