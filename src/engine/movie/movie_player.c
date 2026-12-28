#include "engine/movie/movie_player.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "nitro/fs.h"
#include "nitro/g2.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"

/* MOVIE_GRAPHICS as the BgGraphics its file and unpacked data pointers make
 * up: data.h declares only the first three pointers. */
#define MOVIE_GFX ((struct BgGraphics *) MOVIE_GRAPHICS)

/* Clears the movie's buffer pointer, the first time a movie plays. */
void initMovieBufferPointer(void) {
    if (isSystemSetUp(SYSTEM_MOVIE_BUFFER) != 0) {
        return;
    }
    setSystemSetUp(SYSTEM_MOVIE_BUFFER);
    MOVIE_BUFFER = 0;
}

/* Plays a movie's frames from first to last, loops times (-1 for ever). */
void playMovie(s32 movie, u16 first, u16 last, s32 loops) {
    setupDisplayModeScreens(3);
    startMovieTask(movie, first, last, loops);
    loadMovieFiles(movie);
}

/* Starts the movie's task, or leaves the one already playing. */
void startMovieTask(s32 movie, u16 first, u16 last, s32 loops) {
    struct MovieTask *task;

    if (MOVIE_TASK != NULL) {
        return;
    }
    initMovieBufferPointer();
    initMovieTaskPointer();
    task                  = createTask(tickMovie, 0x121);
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
    task->task.onEnd      = freeMovieTask;
}

/* Stops the movie at the end of the frame. */
void stopMovie(void) {
    struct MovieTask *task = MOVIE_TASK;

    if (task != NULL) {
        task->stop = TRUE;
    }
}

/* Loads the files of a movie: its palette, its first frame and its screen,
 * sets up the screen and clears the main screen's BG offsets. */
void loadMovieFiles(u16 movie) {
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
    MOVIE_GFX->palette = NULL;
    MOVIE_GFX->chars   = NULL;
    MOVIE_GFX->screen  = NULL;
    data_021a3334      = NULL;
    data_021a332c      = NULL;
    data_021a3338      = NULL;

    joinPath(path, data_0212f00c, frames->unk4);
    MOVIE_GFX->paletteFile = loadPaletteFile(&data_021a3350, path);

    joinPath(path, data_0212f018, frames->image);
    readMovieFile((u8 *) MOVIE_BUFFER + 0xC400, path);
    MI_UncompressRL16((u8 *) MOVIE_BUFFER + 0xC400, MOVIE_BUFFER);
    MOVIE_GFX->charFile = MOVIE_BUFFER;
    NNS_G2dGetUnpackedCharacterData(MOVIE_BUFFER, &data_021a3354);

    joinPath(path, data_0212f024, frames->unk8);
    MOVIE_GFX->screenFile = loadScreenFile(&data_021a3358, path);

    data_021a3330 = (u16 *) ((u8 *) MOVIE_BUFFER + 0x18800);
    MIi_CpuClear16(0x3FF, (u8 *) MOVIE_BUFFER + 0x18800, 0x800);

    /* match depends on the declaration order of i and j and on k, the
     * source's linear offset, advancing a tile each copy. */
    screen = MOVIE_GFX->screen->data;
    k      = 0;
    for (i = 0; i < 0x18; i++) {
        for (j = 0; j < 0x20; j++) {
            data_021a3330[i * 0x20 + j] = screen[k++];
        }
    }
    REG_BG2OFS = 0;
    REG_BG3OFS = 0;
    REG_BG1OFS = 0;
    REG_BG0OFS = 0;
}

/* Frees the movie's last frame graphics. */
void freeMovieFrameGraphics(void) {
    struct ScreenCopy copy;

    /* match depends on the call through an old-style function pointer:
     * setup.h's u16 size would truncate the size it is given. */
    if (MOVIE_GFX->chars != NULL) {
        ((void (*)()) copyBgScreenData)(0, MOVIE_GFX->chars, 0, ((struct CharacterData *) MOVIE_GFX->chars)->size);
    }
    if (MOVIE_GFX->palette != NULL) {
        loadBgPalette(0, MOVIE_GFX->palette);
    }
    if (MOVIE_GFX->screen == NULL) {
        return;
    }
    copy.bg        = 0;
    copy.unk2      = 0;
    copy.unk4      = 0;
    copy.x         = 0;
    copy.y         = 0;
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 0x20;
    copy.height    = 0x20;
    copy.src       = data_021a3330;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &copy);
}

/* The movie task's end: frees what it read and clears the main screen. */
void freeMovieTask(void) {
    void *buffer;

    MOVIE_TASK = NULL;
    heapFree(MOVIE_BUFFER);
    MOVIE_BUFFER = 0;
    buffer       = MOVIE_GRAPHICS[0];
    if (buffer != NULL) {
        heapFree(buffer);
        MOVIE_GRAPHICS[0] = NULL;
    }
    buffer = MOVIE_GRAPHICS[2];
    if (buffer != NULL) {
        heapFree(buffer);
        MOVIE_GRAPHICS[2] = NULL;
    }
    clearMainScreen();
}

/* Clears the main screen's backgrounds and sprites. */
void clearMainScreen(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
}

/* Clears the movie's task pointer, the first time a movie plays. */
void initMovieTaskPointer(void) {
    if (isSystemSetUp(SYSTEM_MOVIE_TASK) != 0) {
        return;
    }
    setSystemSetUp(SYSTEM_MOVIE_TASK);
    MOVIE_TASK = NULL;
}

/* Plays a range of the movie from its next frame. */
void queueNextMovieRange(u16 first, u16 last, s16 loops) {
    struct MovieTask *task = MOVIE_TASK;

    if (task != NULL) {
        task->next.first = first;
        task->next.last  = last;
        task->next.loops = loops;
        task->hasNext    = TRUE;
    }
}

/* Plays a range of the movie at once: the task's switch to its next range.
 * startAfterLoopMovieRange and startAfterEndMovieRange, the same code, switch to the ranges after
 * a loop and after the last loop. */
void startNextMovieRange(u16 first, u16 last, s16 loops) {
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
void queueAfterLoopMovieRange(u16 first, u16 last, s16 loops) {
    struct MovieTask *task = MOVIE_TASK;

    if (task != NULL) {
        task->afterLoop.first = first;
        task->afterLoop.last  = last;
        task->afterLoop.loops = loops;
        task->hasAfterLoop    = TRUE;
    }
}

/* Plays a range of the movie from its first frame (when a range has looped). */
void startAfterLoopMovieRange(u16 first, u16 last, s16 loops) {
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

/* Plays a range of the movie from its first frame (when a range has ended). */
void startAfterEndMovieRange(u16 first, u16 last, s16 loops) {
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

/* Switches to another movie, read again from its first frame; unused1 and
 * unused2 are not used. */
void switchMovie(u16 movie, u16 unused1, u16 unused2, s16 loops) {
    struct MovieTask *task = MOVIE_TASK;
    void *buffer;

    task->state      = 0xFF;
    task->frame      = 0;
    task->frameCount = 30;
    task->loops      = loops;
    buffer           = MOVIE_GRAPHICS[0];
    if (buffer != NULL) {
        heapFree(buffer);
        MOVIE_GRAPHICS[0] = NULL;
    }
    buffer = MOVIE_GRAPHICS[2];
    if (buffer != NULL) {
        heapFree(buffer);
        MOVIE_GRAPHICS[2] = NULL;
    }
    loadMovieFiles(movie);
}

/* The movie's task: reads a frame at a time and shows it. */
void tickMovie(void) {
    struct MovieTask *task = (struct MovieTask *) getCurrentTask();
    char path[0x20];

    switch (task->state) {
        case 0xFF:
            freeMovieFrameGraphics();
            task->state = 0;
            return;
        case 0:
            task->frameShown = FALSE;
            if (task->stop) {
                endTask(task);
                return;
            }
            task->frameDest = (u8 *) MOVIE_BUFFER + 0xC400;
            joinPath(path, data_0212f000, task->frames[task->frame].image);
            readMovieFile(task->frameDest, path);
            task->state++;
            return;
        case 1:
            task->frameBuffer = MOVIE_BUFFER;
            task->state++;
            return;
        case 2: {
            /* match depends on the u32: the comparison stays 0 or 1 in r0
             * before it is tested. */
            u32 busy = (MOVIE_FILE.stat & 1) != 0;

            if (busy) {
                return;
            }
            FS_CloseFile(&MOVIE_FILE);
            MI_UncompressRL16(task->frameDest, task->frameBuffer);
            MOVIE_GFX->charFile = task->frameBuffer;
            task->state++;
            return;
        }
        case 3:
            NNS_G2dGetUnpackedCharacterData(MOVIE_GFX->charFile, &data_021a3354);
            if (MOVIE_GFX->chars != NULL) {
                /* match depends on the old-style call as in freeMovieFrameGraphics:
                 * setup.h's u16 size would truncate the size given. */
                ((void (*)()) copyBgScreenData)(0, MOVIE_GFX->chars, 0, ((struct CharacterData *) MOVIE_GFX->chars)->size);
            }
            task->frame++;
            if (task->hasNext) {
                task->hasNext = FALSE;
                startNextMovieRange(task->next.first, task->next.last, task->next.loops);
            }
            if (task->hasNextMovie) {
                task->hasNextMovie = FALSE;
                switchMovie(task->nextMovie, task->unk50, task->unk52, task->nextMovieLoops);
                return;
            }
            if (task->frame > task->lastFrame || task->frame >= task->frameCount) {
                if (task->loops != -1) {
                    task->loopsDone++;
                    if (task->loopsDone >= task->loops) {
                        if (task->hasAfterEnd) {
                            task->hasAfterEnd = FALSE;
                            startAfterEndMovieRange(task->afterEnd.first, task->afterEnd.last, task->afterEnd.loops);
                        } else {
                            stopMovie();
                            return;
                        }
                    }
                }
                if (task->hasAfterLoop) {
                    task->hasAfterLoop = FALSE;
                    startAfterLoopMovieRange(task->afterLoop.first, task->afterLoop.last, task->afterLoop.loops);
                }
                task->frame      = task->firstFrame;
                task->frameShown = TRUE;
            }
            task->state = 0;
            break;
    }
}

/* Whether the movie's frame has been shown, or no movie plays. */
u8 isMovieFrameShown(void) {
    if (MOVIE_TASK != NULL) {
        return MOVIE_TASK->frameShown;
    }
    return TRUE;
}

/* Counts a frame. */
void countFrame(void) {
    FRAME_COUNT++;
}

/* The frames counted since the game started. */
s32 getFrameCount(void) {
    return FRAME_COUNT;
}
