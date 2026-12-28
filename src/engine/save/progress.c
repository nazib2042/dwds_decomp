#include "engine/save/progress.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/save/game_state.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/ui/gauge.h"
#include "farm/farm_queries.h"
#include "menus/experience/experience_screen.h"

/* The task that counts the play time in SAVE->playTime: state 0 starts it and
 * state 0x1f4 adds a tick a frame, up to 99:59:59. */
void tickPlayTimeClock(void) {
    struct PlayTimeTask *task;

    task = (struct PlayTimeTask *) getCurrentTask();
    switch (task->state) {
        case 0:
            task->state = 0x1F4;
            break;
        case 0x1F4: {
            s32 playTime = SAVE->playTime + 1;

            SAVE->playTime = playTime;
            if ((u32) playTime > 0x15F8FC0) {
                SAVE->playTime = 0x15F8FC0;
            }
            break;
        }
        case 0x258:
            break;
    }
}

/* Sets the play time, up to 99:59:59. It counts 64 a second. */
void setPlayTime(s32 hours, s32 minutes, s32 seconds) {
    if (hours > 99) {
        hours = 99;
    }
    if (minutes > 59) {
        minutes = 59;
    }
    if (seconds > 59) {
        seconds = 59;
    }
    SAVE->playTime = hours * (3600 * 64) + minutes * (60 * 64) + seconds * 64;
}

/* Returns the play time and the hours, minutes and seconds into any of the
 * three pointers that is not NULL. */
s32 getPlayTimeParts(s32 *hours, s32 *minutes, s32 *seconds) {
    s32 time = SAVE->playTime;

    if (seconds != NULL) {
        *seconds = time % (60 * PLAY_TIME_TICKS) / PLAY_TIME_TICKS;
    }
    if (minutes != NULL) {
        *minutes = time % (60 * 60 * PLAY_TIME_TICKS) / (60 * PLAY_TIME_TICKS);
    }
    if (hours != NULL) {
        *hours = time / (60 * 60 * PLAY_TIME_TICKS);
    }
    return time;
}

/* Returns how many species count in the Digimon guide, as initNewGame
 * counted them. */
s16 countGuideSpecies(void) {
    return data_021da774;
}

/* Returns why a Digimon cannot be traded, as a bit mask: 1 for no Digimon,
 * 2 and 4 for a guest or lent Digimon, 8 for an egg, 0x10 for an egg from the
 * other DS, and 0x20 if it is in the party. */
s32 getTradeBlockMask(struct Digimon *digimon) {
    u16 flags = 0;
    u16 status;

    if (digimon == NULL) {
        flags |= 1;
    }
    status = digimon->unk108;
    if (status & 2) {
        flags |= 2;
    }
    if (status & 4) {
        flags |= 4;
    }
    if (status & 8) {
        flags |= 8;
    }
    if (status & 0x10) {
        flags |= 0x10;
    }
    if (getDigimonPartySlot(digimon->id) >= 0) {
        flags |= 0x20;
    }
    return flags;
}

/* Counts the Digimon records with status bit 0x2 or 0x4. */
s32 countDigimonWithStatus2Or4(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 40; i++) {
        s32 id = data_021db82c[i].id;
        if (id != 0 && id != -1) {
            u16 status = data_021db82c[i].unk108;
            if ((status & 2) || (status & 4)) {
                count++;
            }
        }
    }
    return count;
}

/* Returns whether a Digimon record has unk10C equal to id. */
BOOL hasDigimonRecordUnk10C(s32 id) {
    s32 i;
    struct Digimon *record = data_021db82c;

    for (i = 0; i < 40; i++, record++) {
        if (record->id != 0 && record->id != -1) {
            if (id == record->unk10C) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

/* Counts link battle wins, up to 999. */
s16 addLinkWins(s32 count) {
    data_021e0af8.linkWins += count;
    if (data_021e0af8.linkWins < 0) {
        data_021e0af8.linkWins = 0;
    } else if (data_021e0af8.linkWins > 999) {
        data_021e0af8.linkWins = 999;
    }
    return data_021e0af8.linkWins;
}

/* Counts link battle losses, up to 999. */
s16 addLinkLosses(s32 count) {
    data_021e0af8.linkLosses += count;
    if (data_021e0af8.linkLosses < 0) {
        data_021e0af8.linkLosses = 0;
    } else if (data_021e0af8.linkLosses > 999) {
        data_021e0af8.linkLosses = 999;
    }
    return data_021e0af8.linkLosses;
}

/* Clears a Digimon's family tree (clearDigimonParents on its ancestors). */
void clearDigimonFamilyTree(struct Digimon *digimon) {
    clearDigimonParents(digimon->parents);
}

/* Clears a Digimon's parents and grandparents to empty. */
void clearDigimonParents(struct DigimonAncestor *ancestors) {
    ancestors[0].species      = -1;
    ancestors[0].tamerName[0] = 0xFF;
    ancestors[0].name[0]      = 0xFF;
    ancestors[1].species      = -1;
    ancestors[1].tamerName[0] = 0xFF;
    ancestors[1].name[0]      = 0xFF;
    ancestors[2].species      = -1;
    ancestors[2].tamerName[0] = 0xFF;
    ancestors[2].name[0]      = 0xFF;
    ancestors[3].species      = -1;
    ancestors[3].tamerName[0] = 0xFF;
    ancestors[3].name[0]      = 0xFF;
    ancestors[4].species      = -1;
    ancestors[4].tamerName[0] = 0xFF;
    ancestors[4].name[0]      = 0xFF;
    ancestors[5].species      = -1;
    ancestors[5].tamerName[0] = 0xFF;
    ancestors[5].name[0]      = 0xFF;
}

/* Records an egg's two parents and four grandparents. */
void recordEggParents(struct Digimon *egg, struct Digimon *parentA, u16 *tamerA, struct Digimon *parentB, u16 *tamerB) {
    egg->parents[0].species = parentA->species;
    wideTextToBytes(egg->parents[0].tamerName, tamerA);
    wideTextToBytes(egg->parents[0].name, (u16 *) parentA->name);
    egg->parents[1].species = parentB->species;
    wideTextToBytes(egg->parents[1].tamerName, tamerB);
    wideTextToBytes(egg->parents[1].name, (u16 *) parentB->name);
    egg->grandparents[0] = parentA->parents[0];
    egg->grandparents[1] = parentA->parents[1];
    egg->grandparents[2] = parentB->parents[0];
    egg->grandparents[3] = parentB->parents[1];
}

/* Converts an 0xffff-ended 16-bit text to bytes, 0xff-ended. */
void wideTextToBytes(u8 *dest, u16 *src) {
    s32 i;

    for (i = 0;; i++) {
        dest[i] = src[i];
        if (src[i] == 0xFFFF) {
            break;
        }
    }
}

/* Converts an 0xff-ended byte string to 16-bit characters, 0xffff-ended. */
void bytesToWideText(u16 *dest, u8 *src) {
    s32 i;

    for (i = 0;; i++) {
        dest[i] = src[i];
        if (src[i] == 0xFF) {
            dest[i] = 0xFFFF;
            break;
        }
    }
}

/* Returns the name of the area of an id, from 1, through data_02127030. */
void *getAreaNameById(s32 id) {
    return getAreaName(data_02127030[id - 1]);
}

/* Sets event flags from the first set quest flag, one of 301 to 360
 * (getFirstSetQuestIndex). */
void updateQuestEventFlags(void) {
    switch (getFirstSetQuestIndex()) {
        case 0x11:
            if ((s32) getSpeciesThirdCount(0x52) >= 100) {
                setGameFlag(0x295);
                setGameFlag(0x16C);
            } else {
                clearGameFlag(0x295);
                clearGameFlag(0x16C);
            }
            break;
        case 0x14:
            if (countFarmDigimonWithSpecies(getDigimonFarmId(SAVE->unk443C), 0x3C) > 0) {
                setGameFlag(0x24F);
            } else {
                clearGameFlag(0x24F);
            }
            break;
        case 0x15:
            if (countFarmDigimonWithSpecies(getDigimonFarmId(SAVE->unk443C), 0x2A) > 0) {
                setGameFlag(0x250);
            } else {
                clearGameFlag(0x250);
            }
            break;
        case 0x16:
            if ((s32) getSpeciesThirdCount(0x57) >= 50) {
                setGameFlag(0x293);
                setGameFlag(0x174);
            } else {
                clearGameFlag(0x293);
                clearGameFlag(0x174);
            }
            break;
        case 0x20:
            if ((s32) getSpeciesThirdCount(0xA7) >= 0x96) {
                setGameFlag(0x28D);
            } else {
                clearGameFlag(0x28D);
            }
            break;
        case 0x23:
            if ((s32) getSpeciesThirdCount(0x4F) >= 100) {
                setGameFlag(0x291);
                setGameFlag(0x197);
            } else {
                clearGameFlag(0x291);
                clearGameFlag(0x197);
            }
            break;
        case 0x25:
            if ((s32) getSpeciesThirdCount(0x74) >= 100) {
                setGameFlag(0x290);
                setGameFlag(0x19C);
            } else {
                clearGameFlag(0x290);
                clearGameFlag(0x19C);
            }
            break;
    }
}

/* Sets event flag 0x251 when flag 330 is the first of the quest flags
 * 301-360 set (getFirstSetQuestIndex). */
void setQuest330Flag251(s32 flag) {
    if (flag - 301 != getFirstSetQuestIndex()) {
        return;
    }
    if (flag != 330) {
        return;
    }
    setGameFlag(0x251);
}

/* Opens the screen of the experience gained (runExperienceScreen). */
void openExperienceScreen(s32 unk20) {
    struct ExpScreen *screen;

    screen          = createTask(runExperienceScreen, 0x108);
    data_021da770   = getTaskId(screen);
    screen->state   = 0;
    screen->digimon = (struct Digimon *) unk20;
}
