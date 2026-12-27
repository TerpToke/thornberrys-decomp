/* The animals that drop out of the trees at Eliza in "Another Vine Mess". */

#define ACTOR_DATA \
    Vector home; \
    int timer;             /* 0xB0 */ \
    int shot;              /* 0xB4 */ \
    unsigned short nextSeq; /* 0xB8 */ \
    unsigned short nowSeq; /* 0xBA */ \
    struct Actor *eliza;   /* 0xBC */ \
    struct Volume *tree;   /* 0xC0 */ \
    unsigned short turning; /* 0xC4 */

#include "level.h"

extern Actor *findCharacter(Actor *after, char *name);
extern void fly(Actor *actor);

void vineMobInit(Actor *actor)
{
    Volume *volume;

    goToSeq(actor, 0, -1, 0);
    actor->home.x = actor->pos.x;
    actor->home.y = actor->pos.y;
    actor->home.z = actor->pos.z;
    actor->timer = RTA_random(10, 300);
    actor->shot = 0;
    volume = findVolume(0, 4, "shotzone");
    while (volume) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->shot = volume->time;
        }
        volume = findVolume(volume, 4, "shotzone");
    }
    actor->nowSeq = 0;
    actor->nextSeq = 0;
    actor->flags |= 0x20000;
    actor->flags |= 0x2000;
    actor->flags |= 0x20;
    actor->seq = 1;
    actor->eliza = findCharacter(0, "vineeliza");
    volume = findVolume(0, 4, "tree");
    while (volume) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->tree = volume;
        }
        volume = findVolume(volume, 4, "tree");
    }
}

void vineMobResponse(void)
{
}

void vineMobAI(Actor *actor)
{
    Volume *volume;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    actor->pos.z = 0;
    if (actor->shot != D_8008DA88->unk03) {
        actor->flags |= 0x20;
        return;
    }
    if (!actor->turning) {
        switch (actor->seq) {
        case 1:
            if (--actor->timer == 0) {
                actor->flags &= ~0x20;
                actor->pos.x = actor->home.x;
                actor->pos.y = actor->home.y;
                actor->pos.z = actor->home.z;
                actor->seq = 3;
            } else {
                actor->flags |= 0x20;
                actor->nextSeq = 0;
                actor->nowSeq = 0;
            }
            break;
        case 3:
            volume = findVolume(0, 4, "offscreen");
            while (volume) {
                if (pointInVolume(&volume->bounds, &actor->pos)) {
                    actor->seq = 2;
                }
                volume = findVolume(volume, 4, "offscreen");
            }
            if (actor->pos.x >= actor->eliza->pos.x - 30 && actor->pos.x <= actor->eliza->pos.x + 30
                && actor->pos.y >= actor->eliza->pos.y && actor->pos.y <= actor->eliza->pos.y + 600) {
                actor->eliza->response(3, actor->eliza);
                actor->seq = 2;
                actor->nextSeq = 4;
                actor->nowSeq = 1;
                actor->turning = 1;
            } else {
                actor->nextSeq = 3;
                actor->nowSeq = 3;
            }
            break;
        case 2:
            if (actor->pos.y >= actor->home.y + 500) {
                actor->timer = RTA_random(100, 300);
                actor->seq = 1;
            }
            if (actor->pos.x >= actor->eliza->pos.x - 30 && actor->pos.x <= actor->eliza->pos.x + 30
                && actor->pos.y >= actor->eliza->pos.y && actor->pos.y <= actor->eliza->pos.y + 600) {
                actor->eliza->response(3, actor->eliza);
                actor->seq = 3;
                actor->nextSeq = 2;
                actor->nowSeq = 3;
                actor->turning = 1;
            } else {
                actor->nextSeq = 1;
                actor->nowSeq = 1;
            }
            break;
        }
    }
    goToSeq(actor, actor->nowSeq, actor->nextSeq, 0);
    fly(actor);
    if (actor->move == actor->nowSeq) {
        actor->nextSeq = actor->nowSeq;
        actor->turning = 0;
    }
}

void vineMobExit(void)
{
}
