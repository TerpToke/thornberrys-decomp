/* The monkeys in "Monkey Tales". */

#define ACTOR_DATA \
    int trail;             /* 0xA4, place in Donnie's trail */ \
    int wait;              /* 0xA8 */ \
    int dir;               /* 0xAC, one of 8, or of 4 on the trail */ \
    unsigned int hatch;    /* 0xB0, the hatch it comes out of */ \
    unsigned int style;    /* 0xB4, first sequence of the way it walks */

#include "level.h"

extern int findDistance(Vector *a, Vector *b);
extern Marker *findMarker(int id);
extern void moveCharacter(Actor *actor, Vector *velocity);
extern char *strcpy(char *dest, char *source);

extern unsigned short D_8008DE5C; /* monkeys following Donnie */
extern unsigned short D_8008DE5E; /* place in the trail to stop at */
extern unsigned short D_8008DE60; /* frames left to stop there */
extern unsigned short D_8008DE62; /* frames since a monkey was last free */
extern int D_8008DE64;            /* frames since one was given a banana */
extern unsigned int D_8008DE68;   /* when the line starts to move */
extern unsigned short D_8008DE6C; /* hatch picked */
extern unsigned short D_8008DE70; /* a monkey has left its hatch */
extern unsigned int D_8008DE74;   /* when to pick another hatch */
extern unsigned short D_8008DE78;
extern Actor *D_8008DE58;         /* the boa */
extern unsigned short D_8008DE8C; /* Donnie's place in the trail */
extern Actor *D_8008DE90;         /* Donnie */

typedef struct Clock {
    unsigned int time;     /* goes up by 1 each time the game updates */
    int unk04[2];
} Clock;
extern Clock D_8008F2EC;

/* Donnie's trail, which the monkeys follow. */
extern int D_801F77B0[800];       /* heading */
extern int D_801F8430[800];       /* z */
extern int D_801F90B0[800];       /* x */

int ang2Seq(int angle);

void monkeyInit(Actor *actor)
{
    char name[12];
    Volume *volume;

    if (actor->unk42) {
        D_8008DE62 = 0;
        actor->heading = 0;
        goToSeq(actor, actor->dir = RTA_random(0, 3), -1, 0);
        actor->seq = 0;
        actor->unk66 = 1;
        D_8008DE60 = 0;
        D_8008DE5E = 0;
        D_8008DE5C = 0;
        D_8008DE78 = 0;
        switch (D_8008DA88->unk03) {
        case 1:
            strcpy(name, "hatch");
            break;
        case 2:
            strcpy(name, "hatch2");
            break;
        case 3:
            strcpy(name, "hatch3");
            break;
        }
        for (volume = findVolume(0, 4, name); volume; volume = findVolume(volume, 4, name)) {
            if (pointInVolume(&volume->bounds, &actor->pos)) {
                actor->seq = 3;
                actor->hatch = volume->time;
                switch (actor->hatch) {
                case 0:
                case 1:
                case 2:
                    actor->dir = 3;
                    actor->velocity.x = -30;
                    break;
                case 3:
                case 4:
                case 5:
                    actor->dir = 2;
                    actor->velocity.x = 30;
                    break;
                }
            }
        }
    }
}

void monkeyResponse(int message, Actor *actor)
{
    if (message == 6) {
        actor->seq = 1;
        D_8008DE64 = 0;
    }
    if (message == 1) {
        goToSeq(actor, actor->dir + 16, -1, 0);
    }
}

void monkeyAI(Actor *actor)
{
    unsigned int distance;

    D_8008DE62++;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 3:
        if (D_8008F2EC.time > D_8008DE74) {
            D_8008DE6C = RTA_random(0, 5);
            D_8008DE74 = D_8008F2EC.time + 2;
        }
        if (D_8008DE5C > 6 && !D_8008DE70 && D_8008DE6C == actor->hatch) {
            D_8008DE70 = 1;
            actor->seq = 4;
        }
        D_8008DE62 = 0;
        break;
    case 4:
        goToSeq(actor, actor->dir + 4, -1, 0);
        distance = findDistance(&findMarker(actor->hatch + (D_8008DA88->unk03 - 1) * 64)->pos, &actor->pos);
        if (distance < 220) {
            actor->seq = 0;
        }
        moveCharacter(actor, &actor->velocity);
        D_8008DE62 = 0;
        break;
    case 0:
        if (actor->unk66 == 1) {
            goToSeq(actor, actor->dir, -1, 1);
            if (RTA_random(0, 10000) > 9900) {
                actor->unk66 = 2;
                actor->wait = RTA_random(0, 200);
            }
        } else {
            actor->wait--;
            if (actor->wait < 0) {
                if (goToSeq(actor, actor->dir, -1, 1)) {
                    actor->unk66 = 1;
                }
            } else {
                goToSeq(actor, actor->dir + 12, -1, 1);
            }
        }
        D_8008DE62 = 0;
        break;
    case 1:
        if (D_8008DE90->seq != 2) {
            if (D_8008DE64 == 5) {
                actor->trail = D_8008DE8C - 5;
                if (actor->trail < 0) {
                    actor->trail += 800;
                }
                D_8008DE78++;
                if (D_8008DE78 > 13 && D_8008DA88->unk03 < 3) {
                    D_8008DE58->response(7, D_8008DE58);
                }
                actor->pos.x = D_801F90B0[actor->trail];
                actor->pos.z = D_801F8430[actor->trail];
                actor->dir = ang2Seq(D_801F77B0[actor->trail]);
                actor->seq = 2;
                D_8008DE90->response(6, D_8008DE90);
                D_8008DE70 = 0;
                D_8008DE74 = D_8008F2EC.time + 2;
                D_8008DE68 = D_8008F2EC.time + 1;
                D_8008DE5C++;
                D_8008DE6C = RTA_random(0, 5);
                actor->style = RTA_random(0, 2);
                switch (actor->style) {
                case 0:
                    actor->style = 4;
                    break;
                case 1:
                    actor->style = 20;
                    break;
                case 2:
                    actor->style = 24;
                    break;
                }
            }
            D_8008DE64++;
        }
        break;
    case 2:
        if (findDistance(&D_8008DE58->pos, &actor->pos) < 200) {
            D_8008DE90->seq = 7;
        }
        if (D_8008DE62 > 700) {
            D_8008DE90->seq = 4;
        }
        if (D_8008DE90->seq == 2) {
            actor->dir = RTA_random(1, 8);
            actor->seq = 5;
            switch (RTA_random(0, 3)) {
            case 0:
                PSX_sfxPlayR(0, 5, 55, 0, 100, 100);
                break;
            case 1:
                PSX_sfxPlayR(0, 6, 54, 0, 100, 100);
                break;
            case 2:
                PSX_sfxPlayR(0, 5, 55, 0, 50, 50);
                break;
            case 3:
                PSX_sfxPlayR(0, 6, 54, 0, 50, 50);
                break;
            }
        } else if (D_8008DE90->seq != 1 && D_8008DE68 < D_8008F2EC.time) {
            actor->pos.x = D_801F90B0[actor->trail];
            actor->pos.z = D_801F8430[actor->trail];
            if (actor->dir != ang2Seq(D_801F77B0[actor->trail])) {
                actor->dir = ang2Seq(D_801F77B0[actor->trail]);
                if (actor->unk66 == 1) {
                    actor->move = actor->style + actor->dir;
                } else {
                    actor->move = actor->dir + 8;
                }
            }
            actor->trail++;
            if (actor->trail == 800) {
                actor->trail = 0;
            }
            if (actor->unk66 == 1) {
                if (RTA_random(0, 10000) > 9990) {
                    actor->unk66 = 2;
                    actor->wait = RTA_random(0, 150);
                } else if (RTA_random(0, 10000) > 9990) {
                    D_8008DE60 = RTA_random(1, 40);
                    D_8008DE5E = RTA_random(0, 799);
                }
                if (D_8008DE60 && D_8008DE5E == actor->trail) {
                    goToSeq(actor, actor->dir + 16, -1, 0);
                    D_8008DE60--;
                } else {
                    goToSeq(actor, actor->style + actor->dir, -1, 1);
                }
            } else if (actor->unk66 == 2) {
                actor->wait--;
                if (actor->wait < 0) {
                    if (goToSeq(actor, actor->style + actor->dir, -1, 1)) {
                        actor->unk66 = 1;
                    }
                } else {
                    goToSeq(actor, actor->dir + 8, -1, 1);
                }
            }
        } else {
            goToSeq(actor, actor->dir, -1, 0);
        }
        break;
    case 5:
        switch (actor->dir) {
        case 1:
            actor->velocity.x = 0;
            actor->velocity.z = -100;
            break;
        case 2:
            actor->velocity.x = 0;
            actor->velocity.z = 100;
            break;
        case 3:
            actor->velocity.x = 100;
            actor->velocity.z = 0;
            break;
        case 4:
            actor->velocity.x = -100;
            actor->velocity.z = 0;
            break;
        case 5:
            actor->velocity.x = -50;
            actor->velocity.z = -50;
            break;
        case 6:
            actor->velocity.x = -50;
            actor->velocity.z = 50;
            break;
        case 7:
            actor->velocity.x = 50;
            actor->velocity.z = 50;
            break;
        case 8:
            actor->velocity.x = 50;
            actor->velocity.z = -50;
            break;
        }
        moveCharacter(actor, &actor->velocity);
        goToSeq(actor, actor->dir + 27, -1, 1);
        break;
    }
}

/* The heading as one of 4 directions. */
int ang2Seq(int angle)
{
    int seq = angle / 1024;

    if (seq == 2) {
        seq = 1;
    } else if (seq == 1) {
        seq = 2;
    }
    return seq;
}

void monkeyExit(void)
{
}
