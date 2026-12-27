/* The raven that dances along in "Wild Things". */

#include "level.h"

extern void walk(Actor *actor);

extern unsigned short D_8008DF2C; /* length of the dance */
extern unsigned short D_8008DF32; /* step Pebbles is on */
extern unsigned int D_8008DF38;   /* frames spent waiting */
extern unsigned char D_801F7638[]; /* dance step to sequence */
extern unsigned char D_801F7830[]; /* the dance */

void wravenInit(Actor *actor)
{
    actor->heading = 0;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    D_8008DF38 = 0;
}

void wravenResponse(int message, Actor *actor)
{
    if (message == 4) {
        actor->seq = 2;
    }
    if (message == 9) {
        actor->seq = 3;
    }
    if (message == 2) {
        actor->seq = 4;
    }
}

void wravenAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 3:
        if (goToSeq(actor, 32, -1, 1)) {
            actor->seq = 1;
        }
        break;
    case 1:
        if (++D_8008DF38 > 30) {
            goToSeq(actor, 29, -1, 1);
        } else {
            goToSeq(actor, 0, -1, 1);
        }
        break;
    case 2:
        D_8008DF38 = 0;
        if (D_8008DF32 < D_8008DF2C + 1) {
            goToSeq(actor, D_801F7638[D_801F7830[D_8008DF32]], -1, D_8008DF32 == 0 ? 0 : 1);
        } else {
            actor->seq = 1;
        }
        break;
    case 4:
        goToSeq(actor, 31, -1, 1);
        break;
    }
    walk(actor);
}

void wravenExit(void)
{
}
