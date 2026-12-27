/* The birds in "Bamboo Baffle", which block Darwin's way until they are given a fruit. */

#define ACTOR_DATA \
    union { \
        struct Actor *darwin;  /* 0xA4 */ \
        unsigned short taken;  /* the fruit's, a bird is after it */ \
    } a; \
    Volume *volume;        /* 0xA8, the part of the path it blocks */ \
    unsigned short blocking; /* 0xAC */ \
    union { \
        struct Actor *fruit;   /* 0xB0, the fruit it was given */ \
        unsigned short holding; /* Darwin's, has a fruit */ \
    } b; \
    unsigned char camera;  /* 0xB4, the camera that shows it */ \
    unsigned char unkB5; \
    int unkB8;

typedef struct Volume Volume;
#include "level.h"

extern Actor *findCharacter(Actor *after, char *name);
extern int findDistance(Vector *a, Vector *b);
extern int findDistance3D(Vector *a, Vector *b);
extern int RTA_computeDirTo(Actor *actor, Vector *target, int step, int a);
extern int walk(Actor *actor);
extern int PSX_sfxIsPlaying(int voice);
extern void PSX_sfxStop(int voice);

extern short D_8008DC64;          /* voice of the birds' last sound */
extern unsigned char D_8008DC78;  /* the level is ending, so everyone hides */

void goawayInit(Actor *actor)
{
    Volume *volume;

    goToSeq(actor, 0, -1, 0);
    actor->unk62 = actor->seq = 1;
    actor->flags |= 0x2C000;
    actor->heading = 1024;
    actor->a.darwin = findCharacter(0, "darwin");
    actor->flags |= 0x20000;
    actor->blocking = 1;
    actor->unkB5 = 0;
    actor->unkB8 = 0;
    for (volume = findVolume(0, 4, "bird"); volume; volume = findVolume(volume, 4, "bird")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->volume = volume;
            break;
        }
    }
    if (volume->time >= 5) {
        actor->heading = 3072;
    }
    switch (volume->time) {
    case 1:
    case 2:
        actor->camera = 1;
        break;
    case 3:
    case 4:
        actor->camera = 2;
        break;
    case 5:
    case 6:
        actor->camera = 3;
        break;
    case 7:
    case 8:
        actor->camera = 4;
        break;
    case 20:
    case 21:
        actor->camera = 1;
        break;
    case 22:
    case 23:
        actor->camera = 2;
        break;
    case 24:
    case 25:
        actor->camera = 3;
        break;
    case 26:
        actor->camera = 4;
        break;
    }
}

void goawayResponse(void)
{
}

/* seq 1 is waiting, 2 warning Darwin, 3, 4 and 7 fidgeting, 5 going to a fruit, 6 eating it. */
void goawayAI(Actor *actor)
{
    Actor *darwin;
    Actor *fruit;
    Volume *volume;
    int chance;

    if (D_8008DC78 == 1) {
        actor->flags |= 0x20;
        return;
    }
    if (actor->camera != D_8008DA88->unk03) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    volume = actor->volume;
    if (volume) {
        if (actor->blocking) {
            volume->unk30 |= 0x10;
        } else {
            volume->unk30 &= ~0x10;
        }
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    darwin = actor->a.darwin;
    if (actor->seq != 5 && actor->seq != 6) {
        for (fruit = findCharacter(0, "fruit"); fruit; fruit = findCharacter(fruit, "fruit")) {
            if (findDistance(&actor->pos, &fruit->pos) < 700) {
                actor->b.fruit = fruit;
                if (PSX_sfxIsPlaying(D_8008DC64)) {
                    PSX_sfxStop(D_8008DC64);
                }
                switch (RTA_random(0, 3)) {
                case 0:
                    D_8008DC64 = PSX_sfxPlayR(1, 5, 60, 0, 85, 85);
                    break;
                case 1:
                    D_8008DC64 = PSX_sfxPlayR(1, 6, 60, 0, 85, 85);
                    break;
                case 2:
                    D_8008DC64 = PSX_sfxPlayR(1, 7, 60, 0, 85, 85);
                    break;
                case 3:
                    D_8008DC64 = PSX_sfxPlayR(1, 8, 60, 0, 85, 85);
                    break;
                }
                actor->seq = 5;
                fruit->a.taken = 1;
                break;
            }
        }
    }
    switch (actor->seq) {
    case 1:
        goToSeq(actor, 0, -1, 1);
        chance = RTA_random(1, 100);
        if (chance == 1) {
            actor->seq = 7;
        }
        if (chance == 11) {
            actor->seq = 3;
        }
        if (chance == 21) {
            actor->seq = 4;
        }
        if (findDistance3D(&actor->pos, &darwin->pos) < 700) {
            actor->seq = 2;
            if (!darwin->b.holding && !PSX_sfxIsPlaying(D_8008DC64)) {
                D_8008DC64 = PSX_sfxPlayR(1, 10, 60, 0, 85, 85);
            } else if (!PSX_sfxIsPlaying(D_8008DC64)) {
                switch (RTA_random(0, 1)) {
                case 0:
                    D_8008DC64 = PSX_sfxPlayR(1, 11, 60, 0, 85, 85);
                    break;
                case 1:
                    D_8008DC64 = PSX_sfxPlayR(1, 12, 60, 0, 85, 85);
                    break;
                }
            }
        }
        break;
    case 7:
        if (goToSeq(actor, 10, -1, 1) >= 2) {
            actor->seq = 1;
        }
        break;
    case 3:
        if (goToSeq(actor, 6, 6, 1) >= 4) {
            goToSeq(actor, 0, 9, 1);
            actor->seq = 1;
        }
        break;
    case 4:
        if (goToSeq(actor, 12, 11, 1) >= 4) {
            goToSeq(actor, 0, 13, 1);
            actor->seq = 1;
        }
        break;
    case 2:
        if (goToSeq(actor, 2, -1, 1) >= 6) {
            actor->seq = 1;
        }
        break;
    case 5:
        goToSeq(actor, 1, -1, 0);
        actor->blocking = 0;
        fruit = actor->b.fruit;
        if (fruit) {
            RTA_computeDirTo(actor, &fruit->pos, 40, 1);
            if (findDistance(&actor->pos, &fruit->pos) < 200) {
                actor->seq = 6;
            }
        }
        walk(actor);
        break;
    case 6:
        goToSeq(actor, 4, 3, 0);
        fruit = actor->b.fruit;
        if (fruit) {
            RTA_computeDirTo(actor, &fruit->pos, 40, 1);
        }
        walk(actor);
        break;
    }
}

void goawayExit(void)
{
}
