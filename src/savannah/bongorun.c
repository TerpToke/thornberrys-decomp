/* Bongo, running away from Eliza in "Savannah Snarl", one for each room. This file is not in
   the developers' map, so its name and the names of its functions are guesses. */

#include "savannah/savannah.h"

extern unsigned char D_8008DC54;  /* Eliza is close to Bongo */
extern Actor *D_8008DC58;         /* the Bongo in this room */
extern unsigned char D_8008DC5C;  /* the seq to go back to */

/* The paths. */
extern unsigned char D_8008A2AC[];
extern unsigned char D_8008A2B8[];
extern unsigned char D_8008A2C4[];
extern unsigned char D_8008A2D0[];
extern unsigned char D_8008A2DC[];
extern unsigned char D_8008A308[];
extern unsigned char D_8008A32C[];
extern unsigned char D_8008A354[];

void bongoRunInit0(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x20;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 1;
    actor->u.dog.path = D_8008A2AC;
    actor->u.dog.nearPath = D_8008A2AC;
    actor->u.dog.farPath = D_8008A2DC;
    actor->flags |= 0x2000;
    actor->u.dog.leavePath = D_8008A2AC;
    D_8008DC58 = 0;
    D_8008DC5C = 0;
}

void bongoRunInit1(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x20;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 2;
    actor->u.dog.path = D_8008A2B8;
    actor->u.dog.nearPath = D_8008A2B8;
    actor->u.dog.farPath = D_8008A308;
    actor->flags |= 0x2000;
    actor->u.dog.leavePath = D_8008A2B8;
    D_8008DC5C = 0;
}

void bongoRunInit2(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x20;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 3;
    actor->u.dog.path = D_8008A2C4;
    actor->u.dog.nearPath = D_8008A2C4;
    actor->u.dog.farPath = D_8008A32C;
    actor->flags |= 0x2000;
    actor->u.dog.leavePath = D_8008A2C4;
    D_8008DC5C = 0;
}

void bongoRunInit3(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x20;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 4;
    actor->u.dog.path = D_8008A2D0;
    actor->u.dog.nearPath = D_8008A2D0;
    actor->u.dog.farPath = D_8008A354;
    actor->flags |= 0x2000;
    actor->u.dog.leavePath = D_8008A2D0;
    D_8008DC5C = 0;
}

void bongoRunResponse(int message, Actor *actor)
{
    if (message == 6) {
        actor->seq = 2;
        actor->flags ^= 0x20;
    }
}

/* seq 0 is starting, 1 waiting, 2 running, 3 turning, 5 standing because Eliza is close. */
void bongoRunAI(Actor *actor)
{
    if (actor->u.dog.done == 2) {
        actor->flags |= 0x20;
        return;
    }
    if (actor->u.dog.room != D_8008DA88->unk03 || D_8008DC2B == 1) {
        actor->flags |= 0x20;
        return;
    }
    if (dogElizaPtr && findDistance(&actor->pos, &dogElizaPtr->pos) <= 600) {
        dogElizaPtr->response(1, dogElizaPtr);
        D_8008DC54 = 1;
        if (!D_8008DC5C) {
            D_8008DC5C = actor->seq;
        }
        actor->seq = 5;
    }
    D_8008DC58 = actor;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        actor->flags |= 0x22000;
        actor->u.dog.turn = 0;
        dogFaceFirstMarker(actor, actor->u.dog.path);
        actor->seq = 1;
    case 1:
        return;
    case 2:
        DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        goToSeq(actor, 1, -1, 0);
        break;
    case 3:
        DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        if (!actor->u.dog.turn) {
            actor->seq = 2;
        }
        break;
    case 5:
        goToSeq(actor, 0, -1, 0);
        if (findDistance(&actor->pos, &dogElizaPtr->pos) > 800) {
            goToSeq(actor, 1, -1, 0);
            actor->seq = D_8008DC5C;
            D_8008DC5C = 0;
        }
        break;
    }
    walk(actor);
}

void bongoRunExit(void)
{
}
