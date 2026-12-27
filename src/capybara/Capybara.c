/* The capybaras. */

#define ACTOR_DATA \
    struct Actor *darwin;  /* 0xA4 */ \
    struct Actor *bushes;  /* 0xA8, the bushes it comes out of */ \
    Vector start;          /* 0xAC */ \
    int timer;             /* 0xB8 */ \
    int part;              /* 0xBC, part of the level, from its shot zone */ \
    int state;             /* 0xC0 */ \
    short unkC4; \
    short direction;       /* 0xC6 */

#include "level.h"

typedef struct Clock {
    unsigned int time;     /* goes up by 1 each time the game updates */
    int unk04[2];
} Clock;

extern int abs(int a);
extern char *strstr(char *text, char *part);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern Actor *findCharacter(Actor *after, char *name);
extern int findDistance(Vector *a, Vector *b);
extern int walk(Actor *actor);

extern Clock D_8008F2EC;
extern unsigned int D_8008DE30;   /* when the next one may come out */

int capyCheckCollide(Vector *point)
{
    Volume *volume;

    for (volume = findVolume(0, 4, "blocker"); volume; volume = findVolume(volume, 4, "blocker")) {
        volume->unk30 |= 0x10;
        if (pointInVolume(&volume->bounds, point)) {
            return 1;
        }
    }
    return 0;
}

unsigned short capyPickDirection(Actor *actor)
{
    Volume *volume;

    for (volume = findVolume(0, 4, 0); volume; volume = findVolume(volume, 4, 0)) {
        if (strstr(volume->name, "1way") && pointInVolume(&volume->bounds, &actor->pos)) {
            if (strstr(volume->name, "east")) {
                return 1024;
            } else {
                return -1024;
            }
        }
    }
    if (RTA_random(0, 100) <= 0) {
        if (RTA_random(0, 1) == 0) {
            return -1024;
        } else {
            return 1024;
        }
    }
    if (-RTA_getYawToTarget(actor, &actor->darwin->pos) < 0) {
        return -1024;
    }
    return 1024;
}

void capybaraInit(Actor *actor)
{
    Volume *volume;
    Actor *bushes;

    goToSeq(actor, 0, -1, 0);
    actor->flags |= 0x20000;
    actor->state = 4;
    actor->start.x = actor->pos.x;
    actor->start.y = actor->pos.y;
    actor->start.z = actor->pos.z;
    actor->part = 0;
    for (volume = findVolume(0, 4, "shotzone"); volume; volume = findVolume(volume, 4, "shotzone")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->part = volume->time;
        }
    }
    actor->bushes = 0;
    for (bushes = findCharacter(0, "bushes"); bushes; bushes = findCharacter(bushes, "bushes")) {
        if (findDistance(&actor->pos, &bushes->pos) < 100) {
            actor->bushes = bushes;
        }
    }
    actor->darwin = findCharacter(0, "capydarwin");
}

void capybaraResponse(int message, Actor *actor)
{
    if (message == 0) {
        actor->state = 4;
    } else if (message == 1) {
        actor->state = 1;
    }
}

void capybaraAI(Actor *actor)
{
    Volume *volume;
    Actor *darwin;
    Vector ahead;
    int blocked;
    short turn;

    if (actor->part != D_8008DA88->unk03) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    for (volume = findVolume(0, 4, "despawn"); volume; volume = findVolume(volume, 4, "despawn")) {
        if (actor->part == volume->time && pointInVolume(&volume->bounds, &actor->pos)) {
            actor->state = 1;
        }
    }

    switch (actor->state) {
    case 1:
        if (D_8008DE30 <= D_8008F2EC.time) {
            D_8008DE30 = D_8008F2EC.time + 30;
            actor->state = 2;
            actor->timer = 30;
            actor->heading = 0;
            actor->direction = 0;
            actor->pos.x = actor->start.x;
            actor->pos.y = actor->start.y;
            actor->pos.z = actor->start.z;
        }
        actor->flags |= 0x20;
        return;
    case 2:
        if (actor->bushes) {
            actor->bushes->response(1, actor->bushes);
        }
        if (--actor->timer == 0) {
            actor->state = 3;
        }
        actor->flags |= 0x20;
        return;
    case 3:
        actor->flags &= ~0x20;
        break;
    case 4:
        actor->flags |= 0x20;
        return;
    }

    darwin = actor->darwin;
    if (findDistance(&actor->pos, &darwin->pos) < 300) {
        actor->darwin->response(1, actor->darwin);
    }
    ahead.x = actor->pos.x;
    ahead.y = actor->pos.y;
    ahead.z = actor->pos.z + 380;
    blocked = capyCheckCollide(&ahead);
    switch (actor->heading) {
    case 0:
        if (blocked) {
            actor->direction = capyPickDirection(actor);
        }
        break;
    case 1024:
    case -1024:
        if (!blocked) {
            actor->direction = 0;
        }
        break;
    }
    turn = actor->direction - actor->heading;
    if (abs(turn) < 128) {
        actor->heading = actor->direction;
        turn = 0;
        goToSeq(actor, 1, -1, 0);
    }
    if (turn < 0) {
        actor->heading -= 128;
        goToSeq(actor, 2, -1, 0);
    }
    if (turn > 0) {
        actor->heading += 128;
        goToSeq(actor, 3, -1, 0);
    }
    walk(actor);
}

void capybaraExit(void)
{
}
