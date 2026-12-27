/* The bushes in the capybara level. */

#include "level.h"

extern void walk(Actor *actor);

void bushesInit(Actor *actor)
{
    Volume *volume;

    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->flags |= 0x20000;
    actor->unkA8 = 0;
    for (volume = findVolume(0, 4, "shotzone"); volume; volume = findVolume(volume, 4, "shotzone")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->unkA8 = volume->time;
        }
    }
}

void bushesResponse(int message, Actor *actor)
{
    actor->seq = 2;
}

void bushesAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (actor->unkA8 != D_8008DA88->unk03) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    switch (actor->seq) {
    case 1:
        goToSeq(actor, 0, -1, 0);
        break;
    case 2:
        if (goToSeq(actor, 1, -1, 0) > 1) {
            actor->seq = 1;
        }
        break;
    }
    walk(actor);
}

void bushesExit(void)
{
}
