#ifndef MENUS_DIGICONVERT_CONVERT_CAPTIONS_H
#define MENUS_DIGICONVERT_CONVERT_CAPTIONS_H

/* The captions' text slot and slots, and the result of the conversion
 * scene. */

#include "engine/data.h"
#include "types.h"

extern u16 data_0210adc8[];

extern u16 data_0210ada4[5];
extern u16 data_0210adb0[5];
extern u16 data_0210adbc[5];

void freeCaptionText(void);
s32 getConvertedDigimon(void);
void initCaptionText(s32 unk0, s16 unk1);
void initCaptions(void);
void *buildConvertCaption(s32 index, s32 species);
void tickConvert(void);

#endif /* MENUS_DIGICONVERT_CONVERT_CAPTIONS_H */
