/* The power-up that Eliza picks up: one more charcoal power in "Savannah Snarl". */

#include "level.h"

#define ACTOR_HIDDEN 0x20
#define ACTOR_PLAYER 0x10000000

extern Actor *findCharacter(Actor *after, char *name);
extern unsigned int findDistance(Vector *a, Vector *b);
extern Actor *gPlayerPtr;

void poweractInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->unk50 = 0;
}

void poweractResponse(unsigned char message, Actor *actor)
{
}

void poweractAI(Actor *actor)
{
    Actor *other;

    if (gPlayerPtr == 0) {
        for (other = findCharacter(0, 0); other != 0; other = findCharacter(other, 0)) {
            if (other->flags & ACTOR_PLAYER) {
                gPlayerPtr = other;
            }
        }
    }
    if (!(actor->flags & ACTOR_HIDDEN) && findDistance(&actor->pos, &gPlayerPtr->pos) < 200) {
        D_8008DA88->unk25++;
        actor->flags |= ACTOR_HIDDEN;
        actor->unk50 = 0;
        PSX_sfxPlayR(0, 6, 60, 0, 80, 80);
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void poweractExit(void)
{
    gPlayerPtr = 0;
}
