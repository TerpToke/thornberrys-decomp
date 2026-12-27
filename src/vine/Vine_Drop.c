/* The branches and sap that drop on Eliza in "Another Vine Mess". */

#define ACTOR_DATA \
    Vector home; \
    int timer;             /* 0xB0 */ \
    int unkB4; \
    int shot;              /* 0xB8 */ \
    struct Actor *eliza;   /* 0xBC */

#include "level.h"

extern Actor *findCharacter(Actor *after, char *name);
extern int func_800321E0(char *a, char *b); /* the strings are the same */
extern void fly(Actor *actor);

void vineDropInit(Actor *actor)
{
    Volume *volume;

    goToSeq(actor, 0, -1, 0);
    actor->home.x = actor->pos.x;
    actor->home.y = actor->pos.y;
    actor->home.z = actor->pos.z;
    actor->timer = RTA_random(10, 300);
    actor->unkB4 = 100;
    actor->shot = 0;
    volume = findVolume(0, 4, "shotzone");
    while (volume) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->shot = volume->time;
        }
        volume = findVolume(volume, 4, "shotzone");
    }
    actor->flags |= 0x20000;
    actor->flags |= 0x2000;
    actor->flags |= 0x20;
    actor->seq = 1;
    actor->eliza = findCharacter(0, "vineeliza");
}

void vineDropResponse(void)
{
}

void vineDropAI(Actor *actor)
{
    Volume *volume;
    Vector point;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    actor->pos.z = 0;
    if (actor->shot != D_8008DA88->unk03) {
        actor->flags |= 0x20;
        return;
    }
    switch (actor->seq) {
    case 1:
        if (--actor->timer == 0) {
            actor->flags &= ~0x20;
            actor->pos.x = actor->home.x;
            actor->pos.y = actor->home.y;
            actor->pos.z = actor->home.z;
            actor->unkB4 = 0;
            actor->seq = 2;
        } else {
            actor->flags |= 0x20;
        }
        break;
    case 2:
        if (goToSeq(actor, 1, -1, 0) >= 2) {
            actor->seq = 3;
        }
        break;
    case 4:
        if (goToSeq(actor, 2, -1, 0) >= 2) {
            PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
            actor->seq = 1;
        }
        break;
    case 3:
        actor->pos.y -= 20;
        point = actor->pos;
        point.y -= 150;
        goToSeq(actor, 0, -1, 0);
        volume = findVolume(0, 4, 0);
        while (volume) {
            if (func_800321E0(volume->name, "branch") && pointInVolume(&volume->bounds, &point)) {
                actor->timer = RTA_random(100, 300);
                actor->seq = 4;
            }
            if (func_800321E0(volume->name, "offscreen") && pointInVolume(&volume->bounds, &point)) {
                actor->timer = RTA_random(100, 300);
                actor->seq = 1;
            }
            volume = findVolume(volume, 4, 0);
        }
        if (actor->pos.x >= actor->eliza->pos.x - 30 && actor->pos.x <= actor->eliza->pos.x + 30
            && actor->pos.y >= actor->eliza->pos.y + 270 && actor->pos.y <= actor->eliza->pos.y + 330) {
            actor->eliza->response(1, actor->eliza);
            actor->timer = RTA_random(100, 300);
            actor->seq = 4;
        }
        break;
    }
    fly(actor);
}

void vineDropExit(void)
{
}

void vineSapInit(Actor *actor)
{
    Volume *volume;

    goToSeq(actor, 0, -1, 0);
    actor->shot = 0;
    volume = findVolume(0, 4, "shotzone");
    while (volume) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->shot = volume->time;
        }
        volume = findVolume(volume, 4, "shotzone");
    }
    actor->flags |= 0x20000;
    actor->flags |= 0x2000;
    actor->flags |= 0x20;
    actor->seq = 1;
    actor->eliza = findCharacter(0, "vineeliza");
}

void vineSapResponse(void)
{
}

void vineSapAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    actor->pos.z = 0;
    if (actor->shot != D_8008DA88->unk03) {
        actor->flags |= 0x20;
        return;
    }
    switch (actor->seq) {
    case 2:
        actor->flags |= 0x20;
        break;
    case 1:
        actor->flags &= ~0x20;
        if (actor->pos.x >= actor->eliza->pos.x - 30 && actor->pos.x <= actor->eliza->pos.x + 30
            && actor->pos.y >= actor->eliza->pos.y + 270 && actor->pos.y <= actor->eliza->pos.y + 330) {
            actor->eliza->response(2, actor->eliza);
            actor->seq = 2;
        }
        break;
    }
    goToSeq(actor, 0, -1, 0);
    fly(actor);
}

void vineSapExit(void)
{
}

void vineSapIconInit(Actor *actor)
{
    actor->flags |= 0x20;
}

void vineSapIconResponse(void)
{
}

void vineSapIconAI(Actor *actor)
{
    actor->flags |= 0x20;
}

void vineSapIconExit(void)
{
}
