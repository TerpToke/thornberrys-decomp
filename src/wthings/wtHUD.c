/* The beat counter on screen in "Wild Things". */

#include "level.h"

extern short D_8008DB00;          /* beat */
extern Actor *D_8008DF14;         /* Donnie */
extern Actor *D_8008DF3C;         /* this actor */
extern unsigned short D_8008DF40; /* state of the count-in */

void wthudInit(Actor *actor)
{
    actor->heading = 0;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    D_8008DF40 = 0;
    D_8008DF3C = actor;
}

void wthudResponse(int message, Actor *actor)
{
    if (message == 4) {
        if (D_8008DF40 == 0) {
            if (D_8008DF14->seq == 2) {
                actor->seq = 2;
            } else {
                actor->seq = 1;
            }
        } else if ((D_8008DB00 + 3) % 4 == 0) {
            actor->seq = 3;
            D_8008DF14->response(6, D_8008DF14);
            D_8008DF40 = 2;
        } else if ((D_8008DB00 + 2) % 4 == 0 && D_8008DF40 == 2) {
            actor->seq = 4;
        } else if ((D_8008DB00 + 1) % 4 == 0 && D_8008DF40 == 2) {
            actor->seq = 5;
        } else if (D_8008DB00 % 4 == 0 && D_8008DF40 == 2) {
            actor->seq = 6;
            D_8008DF40 = 0;
        } else {
            actor->seq = 1;
        }
    }
    if (message == 6) {
        D_8008DF40 = 1;
    }
}

void wthudAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        if (goToSeq(actor, 0, -1, 1)) {
            actor->flags |= 0x20;
        }
        break;
    case 1:
        goToSeq(actor, 1, -1, 0);
        actor->seq = 0;
        actor->flags |= 0x20;
        break;
    case 2:
        goToSeq(actor, 2, -1, 0);
        actor->seq = 0;
        actor->flags |= 0x20;
        break;
    case 3:
        goToSeq(actor, 3, -1, 0);
        actor->flags &= ~0x20;
        break;
    case 4:
        goToSeq(actor, 4, -1, 0);
        actor->flags &= ~0x20;
        break;
    case 5:
        goToSeq(actor, 5, -1, 0);
        actor->seq = 0;
        actor->flags &= ~0x20;
        break;
    case 6:
        goToSeq(actor, 6, -1, 0);
        actor->seq = 0;
        actor->flags |= 0x20;
        break;
    }
}

void wthudExit(void)
{
}
