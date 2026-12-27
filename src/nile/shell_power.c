/* The spinning effect around Eliza while a turtle carries her. */

#include "nile/nile.h"

void shellPowerInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x22000;
    actor->flags |= 0x20;
}

void shellPowerResponse(int message, Actor *actor)
{
}

void shellPowerAI(Actor *actor)
{
    if (D_8008DA88->unk03 > 4 || D_8008DDDA == 1) {
        actor->flags |= 0x20;
    } else {
        RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
        if (D_8008DDE0) {
            if (D_8008DDE0->u.log.kind == 1 && D_8008DE18->move != 2) {
                actor->flags &= ~0x20;
                actor->heading += 100;
                actor->pos = D_8008DE18->pos;
                if (actor->heading > 4000) {
                    actor->heading = 0;
                }
            } else {
                actor->flags |= 0x20;
                actor->heading = 0;
            }
        } else {
            actor->flags |= 0x20;
            actor->heading = 0;
        }
    }
}

void shellPowerExit(void)
{
}
