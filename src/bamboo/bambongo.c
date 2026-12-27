/* The bongo in "Bamboo Baffle". Darwin wins by reaching it. */

#include "level.h"

extern unsigned char D_8008DC78;  /* the level is ending, so everyone hides */
extern int D_8008D8EC;            /* the camera that shows the bongo */

void bamBongoInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->flags |= 0x2C000;
    actor->heading = 1024;
}

void bamBongoResponse(int message, Actor *actor)
{
    if (message == 6) {
        actor->seq = 2;
        goToSeq(actor, 3, -1, 0);
    }
}

void bamBongoAI(Actor *actor)
{
    if (D_8008DC78 == 1 || D_8008D8EC != D_8008DA88->unk03) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 1:
        goToSeq(actor, 2, -1, -1);
        break;
    case 2:
        if (goToSeq(actor, 3, -1, 0) >= 2) {
            actor->seq = 3;
        }
        break;
    case 3:
        goToSeq(actor, 0, -1, 0);
        break;
    }
}

void bamBongoExit(void)
{
}
