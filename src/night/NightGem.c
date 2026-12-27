/* The gems in "The Nightwalkers". Four red ones and a green one. */

#include "night/night.h"

void gemRedInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->u.gem.taken = 0;
    actor->flags |= 0x20000;
    actor->u.gem.kind = 1;
}

/* It is hidden at first. */
void gemGreenInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->u.gem.taken = 0;
    actor->flags |= 0x20000;
    actor->flags |= 0x20;
    actor->u.gem.kind = 2;
}

void gemRedResponse(void)
{
}

void gemRedAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void gemRedExit(void)
{
}
