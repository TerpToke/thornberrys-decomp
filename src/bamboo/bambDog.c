/* The dog in "Bamboo Baffle", which walks back and forth between two markers. */

#define ACTOR_DATA \
    unsigned short from;   /* 0xA4, the markers it walks between */ \
    unsigned short to;     /* 0xA6 */ \
    unsigned short goal;   /* 0xA8, 0 for the first marker, 1 for the second */ \
    int timer;             /* 0xAC */ \
    unsigned short camera; /* 0xB0, the camera that shows it */ \
    struct Actor *darwin;  /* 0xB4 */

#include "level.h"

extern Actor *findCharacter(Actor *after, char *name);
extern Marker *findMarker(int id);
extern int findDistance(Vector *a, Vector *b);
extern int RTA_computeDirTo(Actor *actor, Vector *target, int step, int a);
extern int walk(Actor *actor);

extern unsigned char D_8008DC78;  /* the level is ending, so everyone hides */

void bambdogInit(Actor *actor)
{
    Volume *volume;

    goToSeq(actor, 0, -1, 0);
    actor->unk62 = actor->seq = 2;
    actor->heading = 1024;
    actor->flags |= 0x2C000;
    actor->darwin = findCharacter(0, "darwin");
    for (volume = findVolume(0, 4, "dog"); volume; volume = findVolume(volume, 4, "dog")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->from = volume->time;
            actor->to = volume->unk50;
            actor->goal = 0;
            actor->timer = 100;
            break;
        }
    }
    switch (actor->from) {
    case 100:
    case 102:
        actor->camera = 1;
        break;
    case 104:
        actor->camera = 2;
        break;
    case 106:
    case 109:
        actor->camera = 3;
        break;
    case 110:
        actor->camera = 4;
        break;
    case 37:
        actor->camera = 1;
        break;
    case 39:
        actor->camera = 2;
        break;
    case 41:
        actor->camera = 3;
        break;
    case 43:
        actor->camera = 4;
        break;
    }
}

void bambdogResponse(void)
{
}

/* seq 2 is walking, 3 waiting at a marker, 4 catching Darwin. */
void bambdogAI(Actor *actor)
{
    Marker *marker;

    if (D_8008DC78 == 1) {
        actor->flags |= 0x20;
        return;
    }
    if (actor->camera != D_8008DA88->unk03) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (findDistance(&actor->pos, &actor->darwin->pos) < 400 && actor->seq != 4) {
        PSX_sfxPlayR(1, 13, 60, 0, 70, 70);
        actor->seq = 4;
    }
    switch (actor->seq) {
    case 1:
        goToSeq(actor, 0, -1, 1);
        break;
    case 4:
        goToSeq(actor, 6, -1, 0);
        actor->darwin->response(1, actor->darwin);
        break;
    case 3:
        if (--actor->timer <= 0) {
            if (!actor->goal) {
                marker = findMarker(actor->from);
            } else {
                marker = findMarker(actor->to);
            }
            RTA_computeDirTo(actor, &marker->pos, 120, 1);
            if (goToSeq(actor, 9, -1, 1) >= 2) {
                actor->seq = 2;
                actor->timer = RTA_random(100, 200);
            }
        } else {
            goToSeq(actor, 11, -1, 0);
        }
        break;
    case 2:
        if (!actor->goal) {
            marker = findMarker(actor->from);
        } else {
            marker = findMarker(actor->to);
        }
        RTA_computeDirTo(actor, &marker->pos, 40, 1);
        goToSeq(actor, 1, -1, 0);
        if (findDistance(&actor->pos, &marker->pos) < 60) {
            actor->goal ^= 1;
            actor->seq = 3;
        }
        walk(actor);
        break;
    }
}

void bambdogExit(void)
{
}
