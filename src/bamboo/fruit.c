/* The fruit that Darwin can pick up in "Bamboo Baffle". */

#define ACTOR_DATA \
    unsigned short taken;  /* 0xA4, a bird is after it */

#include "level.h"

extern unsigned char D_8008DC78;  /* the level is ending, so everyone hides */

void fruitInit(Actor *actor)
{
    goToSeq(actor, 4, -1, 0);
    actor->seq = 1;
    actor->flags |= 0x2C000;
    actor->taken = 0;
}

void fruitResponse(int message, Actor *actor)
{
    actor->flags |= 0x20;
}

void fruitAI(Actor *actor)
{
    if (D_8008DC78 == 1) {
        actor->flags |= 0x20;
        return;
    }
    goToSeq(actor, 4, -1, 0);
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void fruitExit(void)
{
}
