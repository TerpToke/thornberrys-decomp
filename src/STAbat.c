/* The bats and the falling rocks of the cave level. */

#define ACTOR_DATA \
    int path;              /* 0xA4, which markers it flies between */

#include "level.h"

#define ACTOR_HIDDEN 0x20

extern Marker *findMarkerAI(int step, int path);
extern unsigned int findDistance(Vector *a, Vector *b);
extern int findDistance3D(Vector *a, Vector *b);
extern int faceTarget(Actor *actor, Vector *target, int most, short *turn);
extern void fly(Actor *actor);
extern Actor *D_8008DD54;
extern Actor *rocks;

void batInit(Actor *actor)
{
    Volume *volume;

    actor->heading = 0;
    goToSeq(actor, 1, -1, 0);
    actor->seq = 0;
    actor->flags |= 0x102000;
    for (volume = findVolume(0, 4, "hatch"); volume != 0; volume = findVolume(volume, 4, "hatch")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->path = volume->time;
        }
    }
    faceTarget(actor, &findMarkerAI(actor->seq + 1, actor->path)->pos, 2048, 0);
}

void batResponse(unsigned char message, Actor *actor)
{
}

void batAI(Actor *actor)
{
    Marker *marker;

    if (actor->unk40 != D_8008DA88->unk03) {
        actor->flags |= ACTOR_HIDDEN;
    } else {
        actor->flags &= ~ACTOR_HIDDEN;
        RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
        marker = findMarkerAI(actor->seq + 1, actor->path);
        if (marker == 0) {
            marker = findMarkerAI(0, actor->path);
        }
        faceTarget(actor, &marker->pos, 100, 0);
        if (findDistance(&actor->pos, &marker->pos) < 300) {
            actor->seq++;
            marker = findMarkerAI(actor->seq, actor->path);
            if (marker == 0) {
                actor->seq = 0;
            }
        }
        if (findDistance3D(&actor->pos, &D_8008DD54->pos) < 550
            && actor->pos.y > D_8008DD54->pos.y - 100
            && actor->pos.x > D_8008DD54->pos.x - 100
            && actor->pos.x < D_8008DD54->pos.x + 100) {
            D_8008DD54->response(9, D_8008DD54);
        }
        fly(actor);
    }
}

void batExit(Actor *actor)
{
}

void rocksInit(Actor *actor)
{
    rocks = actor;
    actor->heading = 0;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->flags |= 0x2020;
}

void rocksResponse(unsigned char message, Actor *actor)
{
}

void rocksAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        actor->flags |= ACTOR_HIDDEN;
        break;
    case 1:
        actor->flags &= ~ACTOR_HIDDEN;
        goToSeq(actor, 1, -1, 0);
        actor->seq = 2;
        break;
    case 2:
        if (goToSeq(actor, 0, -1, 1)) {
            actor->seq = 0;
        }
        break;
    }
}

void rocksExit(Actor *actor)
{
}
