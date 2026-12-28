#ifndef FIELD_MAP_MAP_UPDATE_H
#define FIELD_MAP_MAP_UPDATE_H

/* The main screen's map task. */

#include "types.h"

void tickMainMap(void);
void updateSubMapScroll(void);
void updateMainMapScroll(void);

extern s16 data_ov000_0220d860;
extern s16 data_ov000_0220d864;
extern s16 data_ov000_0220d868;
extern s16 data_ov000_0220d86c;

#endif /* FIELD_MAP_MAP_UPDATE_H */
