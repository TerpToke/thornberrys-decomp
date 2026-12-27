/* A second Eliza, who copies where the player's one is and what she does. */

#include "nile/nile.h"

void elizaLionInit(Actor *actor)
{
    actor->heading = 2048;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2000;
    actor->flags &= ~0x20;
    actor->u.eliza.unkA4 = 0;
    actor->u.eliza.unkAC = 0;
    actor->u.eliza.unkAE = 0;
    RTA_assignDefaultTrans(0, 1);
}

void elizaLionResponse(int message, Actor *actor)
{
}

void elizaLionAI(Actor *actor)
{
    if (D_8008DA88->unk03 > 4 || D_8008DDDA == 1) {
        actor->flags |= 0x20;
    } else {
        actor->flags &= ~0x20;
        RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
        switch (actor->seq) {
        case 0:
            if (!D_8008DE18) {
                D_8008DE18 = findCharacter(0, "elizanile");
            }
            actor->seq = 2;
        case 2:
            actor->pos = D_8008DE18->pos;
            actor->heading = D_8008DE18->heading;
            goToSeq(actor, D_8008DE18->move, -1, 0);
            break;
        }
    }
}

void elizaLionExit(void)
{
}
