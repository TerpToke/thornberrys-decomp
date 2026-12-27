/* The bamboo in "Bamboo Baffle", which bends when Darwin pushes through it. */

#define ACTOR_DATA \
    unsigned char id;      /* 0xA4, its volume's marker */ \
    unsigned char camera;  /* 0xA5, the camera that shows it */

#include "level.h"

extern unsigned char D_8008DC78;  /* the level is ending, so everyone hides */

void bambooInit(Actor *actor)
{
    Volume *volume;

    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->flags |= 0x2C000;
    for (volume = findVolume(0, 4, "bamboo"); volume; volume = findVolume(volume, 4, "bamboo")) {
        if (D_8008DA88->level == 0 && pointInVolume(&volume->bounds, &actor->pos)) {
            actor->id = volume->time;
            switch (actor->id) {
            case 34:
                actor->heading = 3072;
                actor->camera = 3;
                break;
            case 24:
                actor->heading = 3072;
                actor->camera = 3;
                break;
            case 35:
                actor->heading = 3072;
                actor->camera = 4;
                break;
            case 36:
                actor->heading = 3072;
                actor->camera = 4;
                break;
            }
        }
        if (D_8008DA88->level == 1 && pointInVolume(&volume->bounds, &actor->pos)) {
            actor->id = volume->time;
            switch (actor->id) {
            case 36:
                actor->heading = 1024;
                actor->camera = 1;
                break;
            case 37:
                actor->heading = 1024;
                actor->camera = 2;
                break;
            case 38:
                actor->heading = 3072;
                actor->camera = 2;
                break;
            case 39:
                actor->heading = 1024;
                actor->camera = 3;
                break;
            case 40:
                actor->heading = 3072;
                actor->camera = 4;
                break;
            }
        }
    }
}

void bambooResponse(int message, Actor *actor)
{
    if (message == actor->id) {
        actor->seq = 2;
    }
}

void bambooAI(Actor *actor)
{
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
    switch (actor->seq) {
    case 1:
        goToSeq(actor, 2, -1, 0);
        break;
    case 2:
        if (goToSeq(actor, 1, -1, 0) >= 2) {
            actor->seq = 1;
        }
        break;
    }
}

void bambooExit(void)
{
}
