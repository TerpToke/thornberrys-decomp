/* The fruit in Darwin's hands. It moves with Darwin, and is hidden when the hands are empty. */

#include "level.h"

extern Actor *D_8008DC60;         /* this actor */
extern Actor *D_8008DC74;         /* Darwin */

void darwinFruitInit(Actor *actor)
{
    actor->heading = 2048;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2A000;
    actor->flags |= 0x20;
    D_8008DC60 = actor;
}

void darwinFruitResponse(void)
{
}

void darwinFruitAI(Actor *actor)
{
    if (actor->flags & 0x20) {
        return;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        actor->seq = 2;
        /* fall through */
    case 2:
        actor->pos = D_8008DC74->pos;
        actor->heading = D_8008DC74->heading;
        switch (D_8008DC74->move) {
        case 0:
            goToSeq(actor, 0, -1, 0);
            break;
        case 3:
            goToSeq(actor, 3, -1, 0);
            break;
        case 2:
            goToSeq(actor, 2, -1, 0);
            break;
        case 4:
            goToSeq(actor, 4, -1, 0);
            break;
        case 22:
            goToSeq(actor, 18, -1, 0);
            break;
        case 6:
            goToSeq(actor, 6, -1, 0);
            break;
        case 7:
            goToSeq(actor, 7, -1, 0);
            break;
        case 15:
            goToSeq(actor, 15, -1, 0);
            break;
        case 12:
            goToSeq(actor, 12, -1, 0);
            break;
        case 16:
            goToSeq(actor, 16, -1, 0);
            break;
        case 17:
            goToSeq(actor, 17, -1, 0);
            break;
        case 19:
            goToSeq(actor, 20, -1, 0);
            break;
        default:
            actor->flags |= 0x20;
            break;
        }
        break;
    }
}

void darwinFruitExit(void)
{
}
