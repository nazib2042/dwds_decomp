#include "battle/battle_mode/movie.h"
#include "battle/battle_mode/data.h"
#include "battle/battle_mode/link_setup.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/movie/movie_player.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "nitro/g2.h"

/* Forgets the movie's buffer. */
void initBattleMovieBufferPointer(void) {
    MOVIE_BUFFER = NULL;
}

/* Plays a movie's frames from first to last, loops times (-1 for ever). */
void playBattleMovie(s32 movie, u16 first, u16 last, s32 loops) {
    startBattleMovieTask(movie, first, last, loops);
    loadBattleMovie(movie);
}

/* Starts the movie's task, or leaves the one already playing. */
void startBattleMovieTask(s32 movie, u16 first, u16 last, s32 loops) {
    struct MovieTask *task;

    if (MOVIE_TASK != NULL) {
        return;
    }
    initBattleMovieBufferPointer();
    initBattleMovieTaskPointer();
    task                  = createTask(tickBattleMovieTask, 0x121);
    MOVIE_TASK            = task;
    task->state           = 0xFF;
    task->movie           = movie;
    task->firstFrame      = first;
    task->lastFrame       = last;
    task->frame           = first;
    task->frameCount      = 0;
    task->loops           = loops;
    task->loopsDone       = 0;
    task->frames          = NULL;
    task->unk30           = NULL;
    task->next.first      = 0;
    task->next.last       = 0;
    task->next.loops      = 0;
    task->hasNext         = FALSE;
    task->afterLoop.first = 0;
    task->afterLoop.last  = 0;
    task->afterLoop.loops = 0;
    task->hasAfterLoop    = FALSE;
    task->afterEnd.first  = 0;
    task->afterEnd.last   = 0;
    task->afterEnd.loops  = 0;
    task->hasAfterEnd     = FALSE;
    task->nextMovie       = 0;
    task->unk50           = 0;
    task->unk52           = 0;
    task->nextMovieLoops  = 0;
    task->hasNextMovie    = FALSE;
    task->stop            = FALSE;
    task->frameShown      = FALSE;
    task->task.onEnd      = freeBattleMovieTask;
}

/* Stops the movie at the end of the frame. */
void stopBattleMovie(void) {
    struct MovieTask *task = MOVIE_TASK;

    if (task != NULL) {
        task->stop = TRUE;
    }
}

/* Loads the files of a movie and sets up the screen to show its frames. */
void loadBattleMovie(u16 movie) {
    struct MovieTask *task = MOVIE_TASK;
    struct MovieFrame *frames;
    u16 *screen;
    char path[0x40];
    s32 k;
    s32 j;
    s32 i;

    frames           = data_0212e074[movie];
    task->frames     = frames;
    task->frameCount = data_0212e068[movie];

    if (MOVIE_BUFFER != NULL) {
        heapFree(MOVIE_BUFFER);
        MOVIE_BUFFER = NULL;
    }
    MOVIE_BUFFER = heapAlloc(0x19800, 4);
    task->unk30  = (u8 *) MOVIE_BUFFER + 0x19000;
    /* match depends on the order the globals are cleared: the literal loads
     * follow it. */
    BATTLE_MOVIE_GRAPHICS.palette = NULL;
    BATTLE_MOVIE_GRAPHICS.chars   = NULL;
    BATTLE_MOVIE_GRAPHICS.screen  = NULL;
    data_ov002_02262460           = 0;
    data_ov002_02262464           = 0;
    data_ov002_02262468           = 0;

    joinPath(path, data_ov002_0225a59c, frames->unk4);
    BATTLE_MOVIE_GRAPHICS.paletteFile = loadPaletteFile(&BATTLE_MOVIE_GRAPHICS.palette, path);

    joinPath(path, data_ov002_0225a5a8, frames->image);
    readFileAsync((u8 *) MOVIE_BUFFER + 0xC400, path);
    MI_UncompressRL16((u8 *) MOVIE_BUFFER + 0xC400, MOVIE_BUFFER);
    BATTLE_MOVIE_GRAPHICS.charFile = MOVIE_BUFFER;
    NNS_G2dGetUnpackedCharacterData(MOVIE_BUFFER, &BATTLE_MOVIE_GRAPHICS.chars);

    joinPath(path, data_ov002_0225a5b4, frames->unk8);
    BATTLE_MOVIE_GRAPHICS.screenFile = loadScreenFile(&BATTLE_MOVIE_GRAPHICS.screen, path);

    data_ov002_0226246c = (u16 *) ((u8 *) MOVIE_BUFFER + 0x18800);
    MIi_CpuClear16(0x3FF, (u8 *) MOVIE_BUFFER + 0x18800, 0x800);

    /* match depends on the declaration order of i and j and on k, the
     * source's linear offset, advancing a pixel each copy. */
    screen = BATTLE_MOVIE_GRAPHICS.screen->data;
    k      = 0;
    for (i = 0; i < 0x18; i++) {
        for (j = 0; j < 0x20; j++) {
            data_ov002_0226246c[i * 0x20 + j] = screen[k++];
        }
    }
    REG_DB_BG2OFS = 0;
    REG_DB_BG3OFS = 0;
    REG_DB_BG1OFS = 0;
    REG_DB_BG0OFS = 0;
}

/* Frees the movie's last frame graphics. */
void freeBattleMovieFrameGraphics(void) {
    struct ScreenCopy copy;

    if (BATTLE_MOVIE_GRAPHICS.chars != NULL) {
        copyBgScreenData(7, BATTLE_MOVIE_GRAPHICS.chars, 0, ((struct CharacterData *) BATTLE_MOVIE_GRAPHICS.chars)->size);
    }
    if (BATTLE_MOVIE_GRAPHICS.palette != NULL) {
        loadBgPalette(7, BATTLE_MOVIE_GRAPHICS.palette);
    }
    if (BATTLE_MOVIE_GRAPHICS.screen == NULL) {
        return;
    }
    copy.bg        = 3;
    copy.unk2      = 0;
    copy.unk4      = 0;
    copy.x         = 0;
    copy.y         = 0;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 0x20;
    copy.height    = 0x20;
    copy.src       = data_ov002_0226246c;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    copySubBgScreenAndFlush((u8 *) &copy);
}

/* Called when the movie's task is removed: frees what it read. */
void freeBattleMovieTask(void) {
    void *block;

    MOVIE_TASK = NULL;
    block      = MOVIE_BUFFER;
    heapFree(block);
    MOVIE_BUFFER = NULL;

    block = BATTLE_MOVIE_GRAPHICS.paletteFile;
    if (block != NULL) {
        heapFree(block);
        BATTLE_MOVIE_GRAPHICS.paletteFile = NULL;
    }

    block = BATTLE_MOVIE_GRAPHICS.screenFile;
    if (block != NULL) {
        heapFree(block);
        BATTLE_MOVIE_GRAPHICS.screenFile = NULL;
    }
}

/* Forgets the movie's task. */
void initBattleMovieTaskPointer(void) {
    MOVIE_TASK = NULL;
}

/* Plays a range of the movie from its next frame. */
void queueNextBattleMovieRange(u16 first, u16 last, s16 loops) {
    struct MovieTask *task = MOVIE_TASK;

    if (task != NULL) {
        task->next.first = first;
        task->next.last  = last;
        task->next.loops = loops;
        task->hasNext    = TRUE;
    }
}

/* Starts the range queued for the next frame, from its first frame. */
void startNextBattleMovieRange(u16 first, u16 last, s16 loops) {
    struct MovieTask *task = MOVIE_TASK;

    if (task == NULL) {
        return;
    }
    task->firstFrame = first;
    task->lastFrame  = last;
    task->frame      = first;
    task->loops      = loops;
    task->loopsDone  = 0;
    task->stop       = FALSE;
}

/* Plays a range of the movie once the range playing ends. */
void queueAfterLoopBattleMovieRange(u16 first, u16 last, s16 loops) {
    struct MovieTask *task = MOVIE_TASK;

    if (task != NULL) {
        task->afterLoop.first = first;
        task->afterLoop.last  = last;
        task->afterLoop.loops = loops;
        task->hasAfterLoop    = TRUE;
    }
}

/* Starts the range queued for after the loop. */
void startAfterLoopBattleMovieRange(u16 first, u16 last, s16 loops) {
    struct MovieTask *task = MOVIE_TASK;

    if (task == NULL) {
        return;
    }
    task->firstFrame = first;
    task->lastFrame  = last;
    task->frame      = first;
    task->loops      = loops;
    task->loopsDone  = 0;
    task->stop       = FALSE;
}

/* Starts the range queued for after the last loop. */
void startAfterEndBattleMovieRange(u16 first, u16 last, s16 loops) {
    struct MovieTask *task = MOVIE_TASK;

    if (task == NULL) {
        return;
    }
    task->firstFrame = first;
    task->lastFrame  = last;
    task->frame      = first;
    task->loops      = loops;
    task->loopsDone  = 0;
    task->stop       = FALSE;
}

/* Switches to another movie, read again from its first frame: first and last
 * are not used. */
void switchBattleMovie(u16 movie, s32 first, s32 last, s16 loops) {
    struct MovieTask *task = MOVIE_TASK;
    void *block;

    task->state      = 0xFF;
    task->frame      = 0;
    task->frameCount = 30;
    task->loops      = loops;

    block = BATTLE_MOVIE_GRAPHICS.paletteFile;
    if (block != NULL) {
        heapFree(block);
        BATTLE_MOVIE_GRAPHICS.paletteFile = NULL;
    }

    block = BATTLE_MOVIE_GRAPHICS.screenFile;
    if (block != NULL) {
        heapFree(block);
        BATTLE_MOVIE_GRAPHICS.screenFile = NULL;
    }
    loadBattleMovie(movie);
}

/* The movie's task: reads a frame at a time and shows it. */
void tickBattleMovieTask(void) {
    struct MovieTask *task = (struct MovieTask *) getCurrentTask();
    char path[0x40];

    switch (task->state) {
        case 0xFF:
            freeBattleMovieFrameGraphics();
            task->state = 0;
            return;
        case 0:
            task->frameShown = FALSE;
            if (task->stop) {
                endTask(task);
                return;
            }
            task->frameDest = (u8 *) MOVIE_BUFFER + 0xC400;
            joinPath(path, data_ov002_0225a590, task->frames[task->frame].image);
            readFileAsync(task->frameDest, path);
            task->state++;
            return;
        case 1:
            task->frameBuffer = MOVIE_BUFFER;
            task->state++;
            return;
        case 2: {
            /* match depends on the u32: the comparison stays 0 or 1 in r0
             * before it is tested. */
            u32 busy = (data_ov002_02262488.stat & 1) != 0;

            if (busy) {
                return;
            }
            FS_CloseFile(&data_ov002_02262488);
            MI_UncompressRL16(task->frameDest, task->frameBuffer);
            BATTLE_MOVIE_GRAPHICS.charFile = task->frameBuffer;
            task->state++;
            return;
        }
        case 3:
            NNS_G2dGetUnpackedCharacterData(BATTLE_MOVIE_GRAPHICS.charFile, &BATTLE_MOVIE_GRAPHICS.chars);
            if (BATTLE_MOVIE_GRAPHICS.chars != NULL) {
                copyBgScreenData(7, BATTLE_MOVIE_GRAPHICS.chars, 0,
                                 ((struct CharacterData *) BATTLE_MOVIE_GRAPHICS.chars)->size);
            }
            task->frame++;
            if (task->hasNext) {
                task->hasNext = FALSE;
                startNextBattleMovieRange(task->next.first, task->next.last, task->next.loops);
            }
            if (task->hasNextMovie) {
                task->hasNextMovie = FALSE;
                switchBattleMovie(task->nextMovie, task->unk50, task->unk52, task->nextMovieLoops);
                return;
            }
            if (task->frame > task->lastFrame || task->frame >= task->frameCount) {
                if (task->loops != -1) {
                    task->loopsDone++;
                    if (task->loopsDone >= task->loops) {
                        if (task->hasAfterEnd) {
                            task->hasAfterEnd = FALSE;
                            startAfterEndBattleMovieRange(task->afterEnd.first, task->afterEnd.last, task->afterEnd.loops);
                        } else {
                            stopBattleMovie();
                            return;
                        }
                    }
                }
                if (task->hasAfterLoop) {
                    task->hasAfterLoop = FALSE;
                    startAfterLoopBattleMovieRange(task->afterLoop.first, task->afterLoop.last, task->afterLoop.loops);
                }
                task->frame      = task->firstFrame;
                task->frameShown = TRUE;
            }
            task->state = 0;
            break;
    }
}

/* Whether the movie's frame has been shown, or no movie plays. */
u8 isBattleMovieFrameShown(void) {
    if (MOVIE_TASK != NULL) {
        return MOVIE_TASK->frameShown;
    }
    return TRUE;
}

/* The overlay 2 data object sections, in mwccarm's section order. */
s32 data_ov002_02262460;
s32 data_ov002_02262468;
s32 data_ov002_02262464;
u16 *data_ov002_0226246c;
struct BgGraphics BATTLE_MOVIE_GRAPHICS;
struct FSFile data_ov002_02262488;

char data_ov002_0225a59c[] = "/dat/movie/";
char data_ov002_0225a5a8[] = "/dat/movie/";
char data_ov002_0225a5b4[] = "/dat/movie/";
char data_ov002_0225a590[] = "/dat/movie/";
