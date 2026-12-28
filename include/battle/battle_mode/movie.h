#ifndef BATTLE_BATTLE_MODE_MOVIE_H
#define BATTLE_BATTLE_MODE_MOVIE_H

/* The battle's copy of engine/movie/movie_player.c: the same functions
 * built into the overlay, on the same task and buffer but with graphics of
 * their own (BATTLE_MOVIE_GRAPHICS). */

#include "types.h"

u8 isBattleMovieFrameShown(void);
void tickBattleMovieTask(void);
void initBattleMovieTaskPointer(void);
void stopBattleMovie(void);
void initBattleMovieBufferPointer(void);
void playBattleMovie(s32 movie, u16 first, u16 last, s32 loops);
void freeBattleMovieFrameGraphics(void);
void loadBattleMovie(u16 movie);
void startBattleMovieTask(s32 movie, u16 first, u16 last, s32 loops);
void freeBattleMovieTask(void);
void startAfterEndBattleMovieRange(u16 first, u16 last, s16 loops);
void startAfterLoopBattleMovieRange(u16 first, u16 last, s16 loops);
void queueAfterLoopBattleMovieRange(u16 first, u16 last, s16 loops);
void startNextBattleMovieRange(u16 first, u16 last, s16 loops);
void queueNextBattleMovieRange(u16 first, u16 last, s16 loops);
void switchBattleMovie(u16 movie, s32 first, s32 last, s16 loops);

extern struct FSFile data_ov002_02262488;
extern struct BgGraphics BATTLE_MOVIE_GRAPHICS;
extern s32 data_ov002_02262460;
extern s32 data_ov002_02262464;
extern s32 data_ov002_02262468;
extern u16 *data_ov002_0226246c;
extern char data_ov002_0225a590[];
extern char data_ov002_0225a59c[];
extern char data_ov002_0225a5a8[];
extern char data_ov002_0225a5b4[];

#endif /* BATTLE_BATTLE_MODE_MOVIE_H */
