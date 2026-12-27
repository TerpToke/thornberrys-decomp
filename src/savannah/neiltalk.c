/* Neil Biederman, talking to Kip in the opening of "Savannah Snarl". */

#include "savannah/savannah.h"

extern unsigned char D_8008A1DC[];
extern unsigned char D_8008A27C[];
extern unsigned char D_8008A2DC[];

void neilTalkInit(Actor *actor)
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
    actor->heading = 3072;
    if (D_8008DA88->unk23 == 1) {
        actor->u.dog.room = 10;
    }
}

void neilTalkResponse(void)
{
}

/* seq 0 is starting, 1 talking, 4 turning, 2 telling the other Neil to start. */
void neilTalkAI(Actor *actor)
{
    if (actor->u.dog.done == 2) {
        actor->flags |= 0x20;
        return;
    }
    if (actor->u.dog.room != D_8008DA88->unk03 || D_8008DC2B == 1) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    if (D_8008DC28 == 1) {
        actor->u.dog.room = 10;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        actor->u.dog.turn = 0;
        actor->u.dog.done = 0;
        dogElizaPtr = findCharacter(0, "test");
        goToSeq(actor, 6, -1, 0);
        neilPtr = findCharacter(0, "neil");
    case 1:
        if (goToSeq(actor, 6, -1, 0) >= 2) {
            actor->seq = 2;
            goToSeq(actor, 1, -1, 0);
            dogFaceFirstMarker(actor, actor->u.dog.path);
        }
        break;
    case 4:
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
        actor->u.dog.done = 2;
        neilPtr->response(6, neilPtr);
        break;
    }
    walk(actor);
}

void neilTalkExit(void)
{
}
