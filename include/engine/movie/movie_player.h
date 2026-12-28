#ifndef ENGINE_MOVIE_MOVIE_PLAYER_H
#define ENGINE_MOVIE_MOVIE_PLAYER_H

/* The movie player: its task, its files and the ranges of frames it plays. */

#include "engine/data.h"
#include "types.h"

extern s32 FRAME_COUNT;
extern struct MovieTask *MOVIE_TASK;
extern void *MOVIE_BUFFER;
extern struct FSFile MOVIE_FILE; /* the movie's file */
extern void *MOVIE_GRAPHICS[3]; /* the movie's palette, characters and screen */

struct MovieFrame;
struct NNSG2dPaletteData;
struct ScreenData;

s32 getFrameCount(void);
void countFrame(void);
u8 isMovieFrameShown(void);
void tickMovie(void);
void initMovieTaskPointer(void);
void clearMainScreen(void);
void stopMovie(void);
void initMovieBufferPointer(void);
void playMovie(s32 movie, u16 first, u16 last, s32 loops);
void freeMovieFrameGraphics(void);
void loadMovieFiles(u16 movie);
void startMovieTask(s32 movie, u16 first, u16 last, s32 loops);
void freeMovieTask(void);
void startAfterEndMovieRange(u16 first, u16 last, s16 loops);
void startAfterLoopMovieRange(u16 first, u16 last, s16 loops);
void queueAfterLoopMovieRange(u16 first, u16 last, s16 loops);
void startNextMovieRange(u16 first, u16 last, s16 loops);
void queueNextMovieRange(u16 first, u16 last, s16 loops);
void switchMovie(u16 movie, u16 unused1, u16 unused2, s16 loops);

/* The movie player's data. */
extern char data_0212f000[];
extern char data_0212f00c[];
extern char data_0212f018[];
extern char data_0212f024[];
extern u16 data_0212e068[];
extern struct MovieFrame *data_0212e074[];
extern void *data_021a332c;
extern u16 *data_021a3330;
extern void *data_021a3334;
extern void *data_021a3338;
extern struct NNSG2dPaletteData *data_021a3350;
extern void *data_021a3354;
extern struct ScreenData *data_021a3358;

#endif /* ENGINE_MOVIE_MOVIE_PLAYER_H */
