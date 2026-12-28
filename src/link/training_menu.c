#include "link/training_menu.h"
#include "engine/bg/bg_load.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/text/text_object.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "link/link_session.h"

/* Opens the two-button prompt: its cursor sprite and its buttons, the cursor
 * on the first. */
void openLinkPrompt(struct LinkSession *session) {
    s32 i;

    if (session->buttons != -1) {
        return;
    }
    if (session->work->cursorSprite == -1) {
        session->work->cursorSprite = createMainSprite(0x40E, (s16) (LINK_PROMPT_RECTS[0] - 3), LINK_PROMPT_RECTS[1], 2, 0);
    }
    session->choice[1] = 0;
    session->choice[0] = session->choice[1];
    session->buttons   = createButtonGroup(0, session->choice[0], onLinkPromptButton);
    for (i = 0; i < 2; i++) {
        addRectButton(LINK_PROMPT_RECTS[i * 4], LINK_PROMPT_RECTS[i * 4 + 1], LINK_PROMPT_RECTS[i * 4 + 2],
                      LINK_PROMPT_RECTS[i * 4 + 3], 0, session->buttons);
    }
    findTask(session->buttons);
}

/* Closes the two-button prompt: its buttons, its cursor and its window. */
void closeLinkPrompt(struct LinkSession *session) {
    if (session->buttons != -1 && session->buttons != -1) {
        closeButtonGroup(session->buttons);
        session->buttons = -1;
    }
    if (session->work->cursorSprite != -1) {
        freeMainSprite(session->work->cursorSprite);
        session->work->cursorSprite = -1;
    }
    clearMainBgArea(3, 7, 0x1C, 0xB);
}

/* The two-button prompt's buttons' callback: moves the cursor, and on a pick
 * goes on to session state 0x136 (the first button) or 0x140. */
void onLinkPromptButton(s32 touched, s32 cursor, struct ButtonGroup *group) {
    s32 id;
    struct LinkSession *session;
    s32 changed;

    session = findTask(LINK_SESSION_TASK_ID);
    id      = getTaskId(group);
    changed = 0;
    getTouchX();
    getTouchY();
    if (touched != -1 && session->choice[0] != touched) {
        if (touched < 2) {
            session->choice[1] = session->choice[0];
            session->choice[0] = touched;
        } else {
            if (touched >= 2) {
                session->choice[1] = session->choice[0];
                session->choice[0] = 0;
            }
            setButtonGroupCursor(session->choice[0], id);
        }
        changed = 1;
    }
    if (changed != 0) {
        setMainSpritePos(session->work->cursorSprite, LINK_PROMPT_RECTS[session->choice[0] * 4] - 3,
                         LINK_PROMPT_RECTS[session->choice[0] * 4 + 1]);
    }
    if (!(getPadPressed() & 1) && takeButtonGroupTap(id) == 0) {
        return;
    }
    switch (session->choice[0]) {
        case 0:
            if (session->unk4A < 2) {
                return;
            }
            closeLinkPrompt(session);
            session->state = 0x136;
            break;
        case 1:
            closeLinkPrompt(session);
            session->state = 0x140;
            break;
    }
}

/* Opens the training choice's prompt: draws its message, makes its two choice
 * sprites and their buttons, and shows the sprite of the choice picked. */
void openTrainingChoicePrompt(struct LinkSession *session) {
    struct LinkSession *s;
    s32 i;

    if (session->buttons != -1) {
        return;
    }
    drawMainBgTextWidth(0, 0x10, getMenuHelpText(0x3C), 0, session->work->unk178, 4, 0x20);
    clearMainBgArea(4, 7, 0x18, 8);
    for (i = 0; i < 2; i++) {
        if (session->work->sprites[i] == -1) {
            session->work->sprites[i] = createMainSprite(0x410, data_02135788[i * 4], data_02135788[i * 4 + 1], 2, 0);
            setMainSpriteAnim(session->work->sprites[i], (s16) (i * 2), -1);
        }
    }
    session->choice[1] = 0;
    session->choice[0] = session->choice[1];
    session->buttons   = createButtonGroup(0, session->choice[0], onTrainingChoiceButton);
    for (i = 0; i < 2; i++) {
        addSpriteButton(session->work->sprites[i], 0, session->buttons);
    }
    findTask(session->buttons);
    setMainSpriteAnim(session->work->sprites[session->choice[0]], session->choice[0] * 2 + 1, -1);
}

/* Frees the link session's buttons and its two sprites. */
void freeLinkSessionButtons(struct LinkSession *session) {
    s32 i;

    if (session->buttons != -1) {
        if (session->buttons != -1) {
            closeButtonGroup(session->buttons);
            session->buttons = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        if (session->work->sprites[i] != -1) {
            freeMainSprite(session->work->sprites[i]);
            session->work->sprites[i] = -1;
        }
    }
}

/* The training choice's buttons' callback: moves the cursor, draws the
 * choice's message and sprites, and on a pick goes on to the next session
 * state with its answer, or on B leaves the prompt by nine states. */
void onTrainingChoiceButton(s32 touched, s32 cursor, struct ButtonGroup *group) {
    s32 id;
    struct LinkSession *session;
    s32 changed;

    session = findTask(LINK_SESSION_TASK_ID);
    id      = getTaskId(group);
    changed = 0;
    getTouchX();
    getTouchY();
    if (touched != -1 && session->choice[0] != touched) {
        if (touched < 2) {
            session->choice[1] = session->choice[0];
            session->choice[0] = touched;
        } else {
            if (touched >= 2) {
                session->choice[1] = session->choice[0];
                session->choice[0] = 0;
            }
            setButtonGroupCursor(session->choice[0], id);
        }
        changed = 1;
    }
    if (changed != 0) {
        clearMainBgArea(5, 0x10, 0x18, 2);
        if (session->choice[0] == 0) {
            drawMainBgTextWidth(0, 0x10, getMenuHelpText(0x3C), 0, session->work->unk178, 4, 0x20);
        } else if (session->choice[0] == 1) {
            drawMainBgTextWidth(0, 0x10, getMenuHelpText(0x3E), 0, session->work->unk178, 4, 0x20);
        }
        setMainSpriteAnim(session->work->sprites[0], 0, -1);
        setMainSpriteAnim(session->work->sprites[1], 2, -1);
        setMainSpriteAnim(session->work->sprites[session->choice[0]], session->choice[0] * 2 + 1, -1);
    }
    if ((getPadPressed() & 1) != 0 || takeButtonGroupTap(id) != 0) {
        switch (session->choice[0]) {
            case 0:
                freeLinkSessionButtons(session);
                session->unk4C = 0;
                session->state += 1;
                return;
            case 1:
                freeLinkSessionButtons(session);
                session->unk4C = 1;
                session->state += 1;
                return;
        }
        return;
    }
    if ((getPadPressed() & 2) == 0 && isSpriteTapped((u16) session->work->unk15C[1]) == 0) {
        return;
    }
    freeLinkSessionButtons(session);
    session->state += 9;
}

/* Whether the first 32 characters of a text have its end 0xFFFF before any
 * character from 0x200 up. */
s32 isShortTextTerminated(u16 *text) {
    s32 i;
    u16 c;

    for (i = 0; i < 0x20; i++) {
        c = text[i];
        if (c == 0xFFFF) {
            return 1;
        }
        if (c >= 0x200) {
            return 0;
        }
    }
    return 0;
}

/* Returns the width of the first of up to 32 characters of a text, in tiles
 * of 8 pixels and rounded up, 0 for a null text. */
s32 measureShortTextWidth(s32 font, u16 *text) {
    s32 i;
    u16 total;
    u16 c;
    u16 rem;

    if (text == NULL) {
        return 0;
    }
    total = 0;
    for (i = 0; i < 0x20; i++) {
        c = text[i];
        if (c == 0xFFFF || c == 0xFFFD) {
            break;
        }
        total += getMainGlyphWidth(font, c);
    }
    rem = total % 8;
    total /= 8;
    if (rem) {
        total++;
    }
    return total;
}

/* Shows message 0x98 with a choice and goes on by the answer. */
void stepLinkStartPrompt(struct LinkSession *session) {
    switch (session->step) {
        case 0:
            openFarmMessage(0x98, 1, 8, 5, 5, 4);
            session->step += 1;
            break;
        case 1:
            switch (getMessageWindowResult()) {
                case 0:
                    closeMessageWindow();
                    session->state += 1;
                    break;
                case 1:
                    closeMessageWindow();
                    session->state += 9;
                    break;
            }
            break;
    }
}
