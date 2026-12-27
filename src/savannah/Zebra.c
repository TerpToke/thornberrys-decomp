/* The zebra in "Savannah Snarl". When it gets away it calls two of the wild dogs. */

#include "savannah/savannah.h"

extern unsigned char D_8008A144[];  /* its path */
extern int talkCounter;             /* only set here, and nothing reads it */

void zebraInit(Actor *actor)
{
    Actor *dog;

    goToSeq(actor, 2, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 1;
    actor->u.dog.path = D_8008A144;
    actor->u.dog.nearPath = D_8008A144;
    actor->u.dog.farPath = D_8008A144;
    actor->flags |= 0x2000;
    actor->u.dog.leavePath = D_8008A144;
    talkCounter = 0;
    if (D_8008DA88->unk21 == 1) {
        actor->flags |= 0x20020;
        actor->seq = 6;
        actor->unk62 = 6;
        actor->u.dog.room = 10;
        dog = findCharacter(0, "wilddog0");
        dog->response(6, dog);
        dog = findCharacter(0, "wilddog1");
        dog->response(6, dog);
    }
}

void zebraResponse(int message, Actor *actor)
{
    if (message == 6) {
        actor->seq = 2;
    }
}

/* seq 0 is starting, 5 looking at Eliza, 2 walking away, 3 turning, 6 gone. */
void zebraAI(Actor *actor)
{
    Actor *dog;

    if (actor->u.dog.room != D_8008DA88->unk03) {
        actor->flags |= 0x20;
        return;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        actor->flags |= 0x22000;
        actor->u.dog.turn = 0;
        dogFaceFirstMarker(actor, actor->u.dog.path);
        dogElizaPtr = findCharacter(0, "test");
        actor->seq = 5;
        goToSeq(actor, 4, -1, 0);
        faceTarget(actor, &dogElizaPtr->pos, 2048, 0);
    case 5:
        if (goToSeq(actor, 4, -1, 0) >= 2) {
            actor->seq = 2;
            DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
            goToSeq(actor, 1, -1, 0);
        }
        break;
    case 1:
        return;
    case 2:
        DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        goToSeq(actor, 1, -1, 0);
        if (actor->u.dog.done == 2) {
            actor->flags |= 0x20;
            actor->seq = 6;
            actor->u.dog.room = 10;
            dog = findCharacter(0, "wilddog0");
            dog->response(6, dog);
            dog = findCharacter(0, "wilddog1");
            dog->response(6, dog);
        }
        break;
    case 3:
        DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        if (!actor->u.dog.turn) {
            actor->seq = 2;
        }
        break;
    case 4:
    case 6:
        break;
    }
    walk(actor);
}

void zebraExit(void)
{
}
