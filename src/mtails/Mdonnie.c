/* Donnie, the player's character in "Monkey Tales". */

#define ACTOR_DATA \
    int trail;             /* 0xA4, place in Donnie's trail */

#include "level.h"

typedef struct Sprite {
    char unk00[0x3C];
    unsigned char unk3C;
    short x;               /* 0x3E */
    short y;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char red;     /* 0x44 */
    unsigned char green;
    unsigned char blue;
} Sprite;

extern void RTA_assignDefaultTrans(int a, int b);
extern void RTA_setAnalogOverideLeft(int a);
extern int RTA_getVirtualButtons(int pad);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern void func_800178E4(int a, int b, int c);
extern void func_80027C7C(int a, int b);
extern void func_8002B000(int a, int b);
extern void roomSwitch(signed char room, unsigned char a);
extern Actor *findCharacter(Actor *after, char *name);
extern Sprite *findSprite(Sprite *after, char *name);
extern void renderSprite(Sprite *sprite);
extern int findDistance(Vector *a, Vector *b);
extern int walk(Actor *actor);

extern int D_8008DE7C;            /* the icon is set up, but nothing sets this */
extern unsigned short D_8008DE80; /* frames into the ending */
extern int D_8008DE84;            /* part of the level */
extern Sprite *D_8008DE88;        /* the banana icon */
extern unsigned short D_8008DE8C; /* place in the trail */
extern Actor *D_8008DE90;         /* this actor */

/* Donnie's trail, which the monkeys follow. */
extern int D_801F77B0[800];       /* heading */
extern int D_801F8430[800];       /* z */
extern int D_801F90B0[800];       /* x */

Actor *isDonnieNearBanana(Actor *actor, unsigned int distance, int seq);
Actor *isDonnieNearMonkey(Actor *actor, unsigned int distance, int seq);
Actor *findRndBanana(void);
void donnieCollision(Actor *actor);

void mdonnieInit(Actor *actor)
{
    if (actor->unk42) {
        D_8008DE90 = actor;
        actor->heading = 0;
        goToSeq(actor, 15, -1, 0);
        actor->seq = 3;
        D_8008DE8C = 0;
        D_8008DE80 = 0;
        RTA_assignDefaultTrans(0, 1);
        RTA_setAnalogOverideLeft(0);
        D_8008DE7C = 0;
    }
}

void mdonnieResponse(int message, Actor *actor)
{
    if (message == 6) {
        actor->seq = 3;
    }
}

void mdonnieAI(Actor *actor)
{
    Vector target;
    Actor *other;
    int buttons;
    int x;
    int z;
    short yaw;

    if (!D_8008DE7C) {
        D_8008DE88 = findSprite(0, "ban_icon");
        D_8008DE88->unk3C = 0;
        D_8008DE88->x = 32;
        D_8008DE88->y = 16;
        D_8008DE88->unk42 = 0;
        D_8008DE88->unk43 = 0;
        D_8008DE88->blue = D_8008DE88->green = D_8008DE88->red = 128;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);

    buttons = RTA_getVirtualButtons(1);
    x = 0;
    z = 0;
    if (buttons & 1) {
        z = -4096;
    } else if (buttons & 4) {
        z = 4096;
    } else if (buttons & 2) {
        x = 4096;
    } else if (buttons & 8) {
        x = -4096;
    }
    target = actor->pos;
    target.x += x;
    target.z += z;
    if ((short)findDistance(&actor->pos, &target) > 0) {
        yaw = -RTA_getYawToTarget(actor, &target);
    } else {
        yaw = 0;
    }
    if (yaw > 1030 || yaw < -1030) {
        yaw = 0;
    }
    actor->heading += yaw;
    actor->heading &= 0xFFF;

    switch (actor->seq) {
    case 3:
        other = isDonnieNearBanana(actor, 250, 0);
        if (other) {
            other->response(9, other);
            actor->seq = 0;
        }
        break;
    case 0:
        renderSprite(D_8008DE88);
        other = isDonnieNearMonkey(actor, 1000, 0);
        if (other) {
            other->response(1, other);
            other = isDonnieNearMonkey(actor, 300, 0);
            if (other) {
                other->response(6, other);
                actor->seq = 1;
                other = findRndBanana();
                if (other) {
                    other->response(6, other);
                }
            }
        }
        break;
    case 7:
        goToSeq(actor, 0, -1, 0);
        actor->seq = 2;
        func_800178E4(0, 8, 5);
        /* fall through */
    case 2:
        D_8008DE80++;
        switch (D_8008DE80) {
        case 5:
            D_8008DE84 = D_8008DA88->unk03;
            func_8002B000(6, 10);
            break;
        case 20:
            roomSwitch(D_8008DA88->level, D_8008DE84);
            break;
        }
        break;
    case 6:
        func_800178E4(0, 8, 5);
        if (goToSeq(actor, 14, 13, 0)) {
            actor->seq = 2;
        }
        break;
    case 4:
        D_8008DE80++;
        switch (D_8008DE80) {
        case 1:
            D_8008DE84 = D_8008DA88->unk03;
            if (D_8008DE84 == 1) {
                func_80027C7C(44, 1);
                actor->seq = 8;
            } else if (D_8008DE84 == 3) {
                func_80027C7C(44, 2);
                actor->seq = 8;
            } else {
                func_8002B000(6, 10);
            }
            break;
        case 10:
            roomSwitch(D_8008DA88->level, D_8008DE84 + 1);
            break;
        }
        break;
    }

    D_801F90B0[D_8008DE8C] = actor->pos.x;
    D_801F8430[D_8008DE8C] = actor->pos.z;
    D_801F77B0[D_8008DE8C] = actor->heading;
    D_8008DE8C++;
    if (D_8008DE8C == 800) {
        D_8008DE8C = 0;
    }
    if (actor->seq != 2 && actor->seq != 6) {
        donnieCollision(actor);
    }
}

Actor *isDonnieNearBanana(Actor *actor, unsigned int distance, int seq)
{
    Actor *banana;

    for (banana = findCharacter(0, "banana"); banana; banana = findCharacter(banana, "banana")) {
        if (banana->seq == seq && findDistance(&actor->pos, &banana->pos) < distance) {
            return banana;
        }
    }
    return 0;
}

Actor *isDonnieNearMonkey(Actor *actor, unsigned int distance, int seq)
{
    Actor *monkey;

    for (monkey = findCharacter(0, "monkey"); monkey; monkey = findCharacter(monkey, "monkey")) {
        if (monkey->seq == seq && findDistance(&actor->pos, &monkey->pos) < distance) {
            return monkey;
        }
    }
    return 0;
}

/* The search does not stop at the end of the list. It reads unk8F of a null actor, and
   only starts again because that byte of the console's memory is normally 0. */
Actor *findRndBanana(void)
{
    int count = RTA_random(0, 10);
    Actor *banana;

    while (1) {
        banana = 0;
        do {
            banana = findCharacter(banana, "banana");
        } while (!banana->unk8F);
        while (banana) {
            if (!count) {
                return banana;
            }
            count--;
            do {
                banana = findCharacter(banana, "banana");
            } while (!banana->unk8F);
        }
    }
}

/* Running into a monkey in the line, but not one that has just joined it. */
void donnieCollision(Actor *actor)
{
    Actor *monkey;
    int behind;

    monkey = isDonnieNearMonkey(actor, 150, 2);
    if (monkey) {
        behind = D_8008DE8C - monkey->trail;
        if (behind < 0) {
            behind += 800;
        }
        if (behind > 10) {
            monkey->response(7, monkey);
            actor->seq = 6;
        }
    }
    if (!walk(actor)) {
        actor->seq = 6;
    }
}

void mdonnieExit(void)
{
}
