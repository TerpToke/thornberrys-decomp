/* Kip O'Donnell, talking to Neil in the opening of "Savannah Snarl". When Kip has left,
   Eliza can move. */

#include "savannah/savannah.h"

extern unsigned char D_8008A2DC[];
extern unsigned char D_8008A3D8[];
extern unsigned char D_8008DBF8;  /* the voice playing before has been stopped */
extern unsigned char D_8008DBF9;  /* their voices have been started */
extern Actor *bongoTalkPtr;       /* only set here, and nothing reads it */

void kipTalkInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 1;
    actor->u.dog.path = D_8008A3D8;
    actor->u.dog.nearPath = D_8008A3D8;
    actor->u.dog.farPath = D_8008A2DC;
    actor->flags |= 0x2E000;
    actor->u.dog.leavePath = D_8008A3D8;
    actor->u.dog.kind = 2;
    actor->heading = 1024;
    if (D_8008DA88->unk23 == 1) {
        actor->u.dog.room = 10;
    } else {
        D_8008DBF9 = 0;
        D_8008DBF8 = 0;
    }
}

void kipTalkResponse(void)
{
}

/* seq 0 is starting, 1 talking, 2 leaving, 3 turning. */
void kipTalkAI(Actor *actor)
{
    if (actor->u.dog.room != D_8008DA88->unk03 || D_8008DC2B == 1) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    if (D_8008DC28 == 1 && actor->seq != 3 && actor->seq != 2) {
        actor->seq = 2;
        goToSeq(actor, 1, -1, 0);
        dogFaceFirstMarker(actor, actor->u.dog.path);
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        actor->u.dog.turn = 0;
        actor->u.dog.done = 0;
        dogElizaPtr = findCharacter(0, "test");
        goToSeq(actor, 5, -1, 0);
        if (D_8008DBF9 != 1 && !D_8008DBF8 && xaIsPlaying()) {
            xaStop();
            D_8008DBF8 = 1;
        }
        if (!xaIsPlaying() && !D_8008DBF9) {
            xaTest(4, 16, 16);
            D_8008DBF9 = 1;
        }
    case 1:
        if (goToSeq(actor, 5, -1, 0) >= 2) {
            actor->seq = 2;
            goToSeq(actor, 1, -1, 0);
            dogFaceFirstMarker(actor, actor->u.dog.path);
        }
        break;
    case 3:
        DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        if (!actor->u.dog.turn) {
            if (actor->u.dog.kind == 1) {
                goToSeq(actor, 2, -1, 1);
            } else {
                goToSeq(actor, 1, -1, 1);
            }
            actor->seq = 2;
        }
        break;
    case 2:
        DogMoveOnPath(actor, actor->u.dog.leavePath, &actor->u.dog.step, &actor->u.dog.turn);
        if (actor->u.dog.done == 2) {
            actor->flags |= 0x20;
            if (!D_8008DC28) {
                dogElizaPtr->response(6, dogElizaPtr);
                bongoTalkPtr = findCharacter(0, "bongotalk");
                bongoTalkPtr->response(2, bongoTalkPtr);
                actor->u.dog.room = 10;
            } else {
                actor->u.dog.room = 10;
            }
        }
        break;
    }
    walk(actor);
}

void kipTalkExit(void)
{
}
