/* Eliza riding Bongo in the second part of "Savannah Snarl". */

#include "savannah/savannah.h"

extern unsigned char D_8008DBC8;  /* her line in the opening scene has been started */

void elizaEndIntro(Actor *actor);

void elizaBongoInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->u.eliza.marker = 0;
    actor->u.eliza.markers = 0;
    actor->u.eliza.safe = 0;
    D_8008DC2B = 0;
    if (D_8008DA88->level == 29 && !D_8008DA88->unk22) {
        D_8008DC32 = 90;
        D_8008DBC8 = 0;
    } else if (D_8008DA88->level != 30) {
        D_8008DC32 = 0;
        D_8008DBC8 = 1;
    }
}

/* A dog has caught her. */
void elizaBongoResponse(int message, Actor *actor)
{
    if (message == 8 && actor->seq != 5) {
        actor->u.eliza.caughtTime = getTime();
        actor->seq = 5;
        bongoPtr->response(8, bongoPtr);
    }
}

/* seq 1 is starting, 2 riding, 4 stopping, 5 caught, 6 talking to Bongo, 7 walking to him,
   8 getting on. */
void elizaBongoAI(Actor *actor)
{
    int buttons;

    if (D_8008DC2B == 1) {
        actor->flags |= 0x20;
    }
    buttons = RTA_getVirtualButtons(1);
    if (D_8008DC32 > 0) {
        D_8008DC32--;
        if (D_8008DC32 < 75 && buttons & 0x400) {
            D_8008DC31 = 1;
        }
        buttons = 0;
    } else if (D_8008DC31 == 1) {
        buttons |= 0x400;
        D_8008DC31 = 0;
    }
    D_8008DAB0 = 700;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 1:
        bongoPtr = findCharacter(0, "bongo");
        actor->seq = 2;
        D_8008DC2C = 0;
        if (!D_8008DA88->unk22) {
            actor->seq = 6;
            goToSeq(actor, 82, -1, 0);
            bongoPtr->response(6, bongoPtr);
            D_8008DA88->unk22 = 1;
            D_8008D8A4 = 0;
            actor->heading = 3072;
            break;
        }
        actor->pos = bongoPtr->pos;
        elizaEndIntro(actor);
        actor->heading = bongoPtr->heading = 1024;
        D_8008DC2F = 0;
    case 2:
        actor->pos = bongoPtr->pos;
        actor->heading = bongoPtr->heading;
        if (!bongoPtr->move) {
            goToSeq(actor, 16, -1, 0);
        } else {
            goToSeq(actor, 17, -1, 0);
        }
        break;
    case 4:
        actor->flags |= 0x800;
        if (goToSeq(actor, 16, -1, 0)) {
            actor->flags &= ~0x800;
            actor->seq = 2;
        }
        break;
    case 5:
        func_800178E4(0, 8, 1);
        goToSeq(actor, 16, -1, 0);
        actor->pos = bongoPtr->pos;
        actor->heading = bongoPtr->heading;
        if (!PSX_sfxIsPlaying(savDogSpeak) && !xaIsPlaying()) {
            D_8008DC2C++;
            switch (D_8008DC2C) {
            case 1:
                func_8002B000(6, 20);
                break;
            case 29:
                D_8008DC2B = 1;
                break;
            case 30:
                roomSwitch(D_8008DA88->level, 1);
                break;
            }
        }
        break;
    case 6:
        if (buttons & 0x400 || D_8008D8A4 == 1) {
            elizaEndIntro(actor);
            xaStop();
            break;
        }
        if (!D_8008DBC8 && xaIsPlaying()) {
            xaStopNow();
        }
        if (!D_8008DBC8) {
            D_8008DBC8 = 1;
            if (!xaIsPlaying()) {
                xaTest(4, 17, 24);
            }
        }
        if (goToSeq(actor, 82, -1, 0) >= 2) {
            actor->seq = 7;
            goToSeq(actor, 2, -1, 0);
        }
        break;
    case 7:
        if (buttons & 0x400 || D_8008D8A4 == 1) {
            elizaEndIntro(actor);
            break;
        }
        if (goToSeq(actor, 2, -1, 0) >= 2) {
            actor->seq = 8;
            goToSeq(actor, 83, -1, 0);
            bongoPtr->response(6, bongoPtr);
            actor->pos = bongoPtr->pos;
            actor->heading = 0;
        }
        walk(actor);
        break;
    case 8:
        if (buttons & 0x400 || D_8008D8A4 == 1) {
            elizaEndIntro(actor);
            break;
        }
        if (goToSeq(actor, 83, -1, 0) >= 2) {
            elizaEndIntro(actor);
        }
        break;
    }
}

/* She is on Bongo, and the dogs start. */
void elizaEndIntro(Actor *actor)
{
    Actor *dog;

    actor->seq = 2;
    goToSeq(actor, 16, -1, 0);
    actor->heading = bongoPtr->heading;
    dog = findCharacter(0, "wilddog0b");
    dog->response(6, dog);
    dog = findCharacter(0, "wilddog1b");
    dog->response(6, dog);
    actor->pos = bongoPtr->pos;
    bongoPtr->response(1, bongoPtr);
}

void elizaBongoExit(void)
{
}
