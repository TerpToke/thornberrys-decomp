/* Neil Biederman and Kip O'Donnell in "Savannah Snarl", one in each room. They walk along a
   path and put back the charcoal Eliza picks up, and run away when there is too little left. */

#include "savannah/savannah.h"

extern unsigned char D_8008DBE4;  /* last line on seeing Eliza */
extern unsigned short neilReverseTimer;
extern unsigned char neil_sound_once;  /* the line for running away has been played */
extern Actor *talkNeilPtr;
extern int elizaDistance;         /* only set here, and nothing reads it */

/* The paths. */
extern unsigned char D_8008A1DC[];
extern unsigned char D_8008A208[];
extern unsigned char D_8008A22C[];
extern unsigned char D_8008A250[];
extern unsigned char D_8008A27C[];
extern unsigned char D_8008A288[];
extern unsigned char D_8008A294[];
extern unsigned char D_8008A2A0[];
extern unsigned char D_8008A2DC[];
extern unsigned char D_8008A308[];
extern unsigned char D_8008A354[];

int neilFindRunPath(Actor *actor, unsigned char *path, unsigned char *step, short *turn);
Actor *anyCharcoal(Actor *actor);
void PlayRandomSound(Actor *actor);

void neilInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 1;
    actor->u.dog.path = D_8008A1DC;
    actor->u.dog.nearPath = D_8008A1DC;
    actor->u.dog.farPath = D_8008A2DC;
    actor->flags |= 0x2E000;
    actor->u.dog.leavePath = D_8008A27C;
    actor->u.dog.kind = 1;
    neilPtr = actor;
}

void neilInit1(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 2;
    actor->u.dog.path = D_8008A208;
    actor->u.dog.nearPath = D_8008A208;
    actor->u.dog.farPath = D_8008A308;
    actor->flags |= 0x2E000;
    actor->u.dog.leavePath = D_8008A288;
    actor->u.dog.kind = 1;
    neilPtr = actor;
}

void neilInit2(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 3;
    actor->u.dog.path = D_8008A22C;
    actor->u.dog.nearPath = D_8008A22C;
    actor->u.dog.farPath = D_8008A22C;
    actor->flags |= 0x2E000;
    actor->u.dog.leavePath = D_8008A294;
    actor->u.dog.kind = 2;
    neilPtr = actor;
}

void neilInit3(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 4;
    actor->u.dog.path = D_8008A250;
    actor->u.dog.nearPath = D_8008A250;
    actor->u.dog.farPath = D_8008A354;
    actor->flags |= 0x2E000;
    actor->u.dog.leavePath = D_8008A2A0;
    actor->u.dog.kind = 2;
    neilPtr = actor;
}

/* He takes over from the one talking to the other in the opening scene. */
void neilResponse(int message, Actor *actor)
{
    if (message == 6) {
        talkNeilPtr = findCharacter(0, "neiltalk");
        actor->pos = talkNeilPtr->pos;
        actor->flags &= ~0x20;
        actor->seq = 1;
    }
}

/* seq 0 is starting, 1 standing, 5 walking his path, 3 turning, 7 running away, 9 having caught
   Eliza, 10 waiting for the opening scene to end. */
void neilAI(Actor *actor)
{
    Actor *coal;
    unsigned char line;

    if (actor->u.dog.done == 2) {
        actor->flags |= 0x20;
        return;
    }
    if (actor->u.dog.room != D_8008DA88->unk03 || D_8008DC2B == 1) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (neilReverseTimer) {
        neilReverseTimer--;
    }
    if (canSeeCone(actor, &actor->pos, &neilDogPtr->pos, 0, 0, actor->heading, 512) && !neilReverseTimer
        && actor->u.dog.done != 1) {
        if (!actor->u.dog.reverse) {
            actor->u.dog.reverse = 1;
        } else {
            actor->u.dog.reverse = 0;
        }
        neilReverseTimer = 30;
        DogReverseDirection(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
    }
    switch (actor->seq) {
    case 0:
        neil_sound_once = 0;
        actor->u.dog.turn = 0;
        dogFaceFirstMarker(actor, actor->u.dog.path);
        actor->u.dog.done = 0;
        dogElizaPtr = findCharacter(0, "test");
        actor->seq = 1;
        if (!dogElizaPtr) {
            dogElizaPtr = findCharacter(0, "elizabongo");
        }
        if (!D_8008DA88->unk23) {
            if (D_8008DA88->unk03 == 1) {
                actor->seq = 10;
            }
            break;
        }
        if (D_8008DA88->unk03 == 1) {
            talkNeilPtr = findCharacter(0, "neiltalk");
            actor->pos = talkNeilPtr->pos;
        }
        neilPtr = actor;
    case 1:
        if (actor->u.dog.kind == 1) {
            goToSeq(actor, 0, -1, 1);
        } else {
            goToSeq(actor, 0, -1, 1);
        }
        actor->seq = 5;
        break;
    case 5:
        DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        if (activeCoalCount[D_8008DA88->unk03 - 1] < 4) {
            if (actor->u.dog.kind == 1) {
                goToSeq(actor, 2, -1, 0);
            } else {
                goToSeq(actor, 1, -1, 0);
            }
            actor->u.dog.target = findMarker(actor->u.dog.nearPath[actor->u.dog.step]);
            actor->seq = 7;
            actor->u.dog.nearPath = actor->u.dog.leavePath;
            actor->u.dog.path = actor->u.dog.leavePath;
            actor->u.dog.done = 1;
            actor->u.dog.step = 0;
            neilFindRunPath(actor, actor->u.dog.leavePath, &actor->u.dog.step, &actor->u.dog.turn);
            break;
        }
        coal = anyCharcoal(actor);
        if (!coal) {
            if (actor->u.dog.kind == 1) {
                goToSeq(actor, 1, -1, 1);
            } else {
                goToSeq(actor, 1, -1, 1);
            }
        } else {
            if (actor->u.dog.kind == 1) {
                goToSeq(actor, 3, 0, 0);
            } else {
                goToSeq(actor, 2, 0, 0);
            }
            if ((actor->move == 3 || actor->move == 2) && actor->unk48) {
                coal->u.coal.active = 1;
                PSX_sfxPlayR(0, 1, 64, 0, 120, 120);
                activeCoalCount[coal->u.coal.room - 1]++;
                if (actor->u.dog.kind == 1) {
                    goToSeq(actor, 1, 0, 0);
                } else {
                    goToSeq(actor, 1, 0, 0);
                }
            }
        }
        elizaDistance = findDistance(&actor->pos, &dogElizaPtr->pos);
        if (canSeeCone(actor, &actor->pos, &dogElizaPtr->pos, 0, 0, actor->heading, 512)) {
            line = RTA_random(0, 5);
            if (line != D_8008DBE4) {
                if (actor->u.dog.kind == 1) {
                    switch (line) {
                    case 0:
                        if (!xaIsPlaying()) {
                            xaTest(1, 19, 3);
                        }
                        D_8008DBE4 = 0;
                        break;
                    case 1:
                        if (!xaIsPlaying()) {
                            xaTest(1, 20, 3);
                        }
                        D_8008DBE4 = 1;
                        break;
                    case 2:
                        if (!xaIsPlaying()) {
                            xaTest(1, 21, 3);
                        }
                        D_8008DBE4 = 2;
                        break;
                    case 3:
                        if (!xaIsPlaying()) {
                            xaTest(1, 10, 3);
                        }
                        D_8008DBE4 = 3;
                        break;
                    case 4:
                        if (!xaIsPlaying()) {
                            xaTest(1, 11, 3);
                        }
                        D_8008DBE4 = 4;
                        break;
                    case 5:
                        if (!xaIsPlaying()) {
                            xaTest(3, 29, 5);
                        }
                        D_8008DBE4 = 5;
                        break;
                    }
                } else {
                    switch (line) {
                    case 0:
                        if (!xaIsPlaying()) {
                            xaTest(1, 17, 3);
                        }
                        D_8008DBE4 = 0;
                        break;
                    case 1:
                        if (!xaIsPlaying()) {
                            xaTest(1, 9, 2);
                        }
                        D_8008DBE4 = 1;
                        break;
                    case 2:
                        if (!xaIsPlaying()) {
                            xaTest(1, 8, 2);
                        }
                        D_8008DBE4 = 2;
                        break;
                    case 3:
                        if (!xaIsPlaying()) {
                            xaTest(3, 23, 4);
                        }
                        D_8008DBE4 = 3;
                        break;
                    case 4:
                        if (!xaIsPlaying()) {
                            xaTest(3, 22, 4);
                        }
                        D_8008DBE4 = 4;
                        break;
                    }
                }
            }
        }
        if (dogCaughtEliza(actor, dogElizaPtr) && !dogElizaPtr->u.eliza.safe) {
            actor->seq = 9;
            PlayRandomSound(actor);
            dogElizaPtr->response(8, dogElizaPtr);
        } else if (dogCaughtEliza(actor, dogElizaPtr)) {
            dogElizaPtr->response(1, dogElizaPtr);
        }
        break;
    case 3:
        if (!actor->u.dog.done) {
            DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        } else {
            DogMoveOnPath(actor, actor->u.dog.leavePath, &actor->u.dog.step, &actor->u.dog.turn);
        }
        if (!actor->u.dog.turn) {
            if (!actor->u.dog.done) {
                if (actor->u.dog.kind == 1) {
                    goToSeq(actor, 1, -1, 1);
                } else {
                    goToSeq(actor, 1, -1, 1);
                }
                actor->seq = 5;
            } else {
                if (actor->u.dog.kind == 1) {
                    goToSeq(actor, 2, -1, 1);
                } else {
                    goToSeq(actor, 1, -1, 1);
                }
                actor->seq = 7;
            }
        }
        if (dogCaughtEliza(actor, dogElizaPtr) && !dogElizaPtr->u.eliza.safe) {
            actor->seq = 9;
            PlayRandomSound(actor);
            dogElizaPtr->response(8, dogElizaPtr);
        } else if (dogCaughtEliza(actor, dogElizaPtr)) {
            dogElizaPtr->response(1, dogElizaPtr);
        }
        break;
    case 7:
        actor->u.dog.reverse = 0;
        DogMoveOnPath(actor, actor->u.dog.leavePath, &actor->u.dog.step, &actor->u.dog.turn);
        if (actor->u.dog.kind == 1 && !neil_sound_once) {
            switch (RTA_random(0, 1)) {
            case 0:
                if (!xaIsPlaying()) {
                    xaTest(1, 22, 3);
                }
                neil_sound_once = 1;
                break;
            case 1:
                if (!xaIsPlaying()) {
                    xaTest(1, 23, 3);
                }
                neil_sound_once = 1;
                break;
            }
        } else if (!neil_sound_once) {
            switch (RTA_random(0, 1)) {
            case 0:
                if (!xaIsPlaying()) {
                    xaTest(1, 18, 4);
                }
                neil_sound_once = 1;
                break;
            case 1:
                if (!xaIsPlaying()) {
                    xaTest(3, 24, 5);
                }
                neil_sound_once = 1;
                break;
            }
        }
        if (dogCaughtEliza(actor, dogElizaPtr) && !dogElizaPtr->u.eliza.safe) {
            dogElizaPtr->response(8, dogElizaPtr);
        } else if (dogCaughtEliza(actor, dogElizaPtr)) {
            dogElizaPtr->response(1, dogElizaPtr);
        }
        if (actor->u.dog.done == 2) {
            actor->flags |= 0x20;
        }
        break;
    case 9:
        faceTarget(actor, &dogElizaPtr->pos, 2048, 0);
        if (actor->u.dog.kind == 1) {
            goToSeq(actor, 5, -1, 0);
        } else {
            goToSeq(actor, 4, -1, 0);
        }
        break;
    case 10:
        actor->flags |= 0x20;
        if (D_8008DC28 == 1) {
            actor->seq = 0;
        }
        return;
    case 2:
        break;
    }
    walk(actor);
}

/* Finds where the marker he is at is on the way out. */
int neilFindRunPath(Actor *actor, unsigned char *path, unsigned char *step, short *turn)
{
    while (path[*step] < 250 && actor->u.dog.target->id != path[*step]) {
        (*step)++;
    }
    if (path[*step] >= 250) {
        *step = 0;
        dogFindOffPath(actor, actor->u.dog.leavePath, actor->u.dog.farPath, step, turn);
    }
    return 0;
}

/* The place without charcoal that he can reach from here. */
Actor *anyCharcoal(Actor *actor)
{
    Actor *coal;

    coal = findCharacter(0, "coal");
    while (coal) {
        if (coal->u.coal.room != D_8008DA88->unk03) {
            coal = findCharacter(coal, "coal");
            continue;
        }
        if (findDistance(&actor->pos, &coal->pos) < 300 && !coal->u.coal.active) {
            return coal;
        }
        coal = findCharacter(coal, "coal");
    }
    return 0;
}

/* What he says when he catches Eliza. */
void PlayRandomSound(Actor *actor)
{
    if (xaIsPlaying()) {
        xaStopNow();
    }
    switch (RTA_random(0, 3)) {
    case 0:
        if (actor->u.dog.kind == 1) {
            PSX_sfxPlayR(1, 9, 60, 0, 127, 127);
        } else {
            PSX_sfxPlayR(1, 7, 60, 0, 127, 127);
        }
        break;
    case 1:
        if (actor->u.dog.kind == 1) {
            PSX_sfxPlayR(1, 9, 60, 0, 127, 127);
        } else {
            PSX_sfxPlayR(1, 8, 60, 0, 127, 127);
        }
        break;
    case 2:
        PSX_sfxPlayR(1, 5, 60, 0, 127, 127);
        break;
    case 3:
        PSX_sfxPlayR(1, 6, 60, 0, 127, 127);
        break;
    }
}

void neilExit(void)
{
}
