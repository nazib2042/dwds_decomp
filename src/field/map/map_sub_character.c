#include "field/map/map_sub_character.h"
#include "field/map/data.h"
#include "field/map/map_character.h"
#include "field/map/map_files.h"

/* Loads a pair of map characters, value and the next one, into the sub
 * screen's character slot index. */
void loadSubMapCharacterSlot(s32 index, u16 value) {
    SUB_MAP_CHARACTER_SLOTS[index] = value;
    loadSubMapCharacter(value, index);
    loadSubMapCharacter(value + 1, index);
}

/* Map file path strings. The order of the definitions is chosen for
 * mwccarm's section ordering. */
char data_ov000_0220aba8[] = "/dat/map/";
char data_ov000_0220ab9c[] = "/dat/map/";
char data_ov000_0220ab90[] = "/dat/map/";
char data_ov000_0220abb4[] = "/dat/map/";
