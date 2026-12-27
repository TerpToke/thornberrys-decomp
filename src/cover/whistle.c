/* The whistles in "Cover Your Tracks", one for each room. Each one calls the eagle once. */

#include "cover/cover.h"

void whistleInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->flags |= 0x2C000;
    actor->u.whistle.room = 1;
    actor->u.whistle.visible = 1;
}

void whistleInit2(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->flags |= 0x2C000;
    actor->u.whistle.room = 2;
    actor->u.whistle.visible = 1;
}

void whistleInit3(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->flags |= 0x2C000;
    actor->u.whistle.room = 3;
    actor->u.whistle.visible = 1;
}

void whistleInit4(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->flags |= 0x2C000;
    actor->u.whistle.room = 4;
    actor->u.whistle.visible = 1;
}

void whistleResponse(void)
{
}

void whistleAI(Actor *actor)
{
    if (actor->u.whistle.room != D_8008DA88->unk03 || tigerWon == 1) {
        actor->flags |= 0x20;
        return;
    }
    if (actor->u.whistle.visible == 1) {
        actor->flags &= ~0x20;
    } else {
        actor->flags |= 0x20;
        return;
    }
    if (elizaTigerPtr && eaglePtr && findDistance(&actor->pos, &elizaTigerPtr->pos) < 300
        && !(actor->flags & 0x20)) {
        actor->flags |= 0x20;
        actor->u.whistle.visible = 0;
        D_8008DA88->unk20++;
        PSX_sfxPlayR(0, 4, 60, 0, 80, 80);
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void whistleExit(void)
{
}
