/* Darwin, the player's character in "Bamboo Baffle". */

#define ACTOR_DATA \
    union { \
        struct Marker *marker; /* 0xA4, where Darwin is being taken */ \
        unsigned short taken;  /* the fruit's, a bird is after it */ \
    } u; \
    unsigned short onPath; /* 0xA8, inside the volume that takes Darwin there */ \
    unsigned short pushed; /* 0xAA, past the bamboo's first bend */ \
    struct Actor *fruit;   /* 0xAC, the last one picked up */ \
    unsigned short holding; /* 0xB0, has a fruit */ \
    unsigned short wait;   /* 0xB2, frames until a fruit can be used, but nothing sets it */ \
    int caught;            /* 0xB4, when the dog caught Darwin */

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
extern int RTA_computeDirTo(Actor *actor, Vector *target, int step, int a);
extern int faceTarget(Actor *actor, Vector *target, int step, int a);
extern void func_800178E4(int a, int b, int c);
extern void func_80027C7C(int a, int b);
extern void func_8002B000(int a, int b);
extern void roomSwitch(signed char room, unsigned char a);
extern void moveDistanceDir(short direction, Vector *point, int distance);
extern int walk(Actor *actor);
extern int nightWalk(Actor *actor);
extern Actor *findCharacter(Actor *after, char *name);
extern Marker *findMarker(int id);
extern Sprite *findSprite(Sprite *after, char *name);
extern void renderSprite(Sprite *sprite);
extern int findDistance(Vector *a, Vector *b);
extern int getTime(void);
extern int PSX_sfxIsPlaying(int voice);
extern void PSX_sfxStop(int voice);
extern void xaTest(int file, int channel, int seconds);
extern int xaIsPlaying(void);
extern void xaStop(void);
extern void xaStopNow(void);
extern int abs(int a);

extern short D_8008D8A4;
extern Actor *D_8008DC60;         /* the fruit in Darwin's hands */
extern int D_8008DC68;            /* frames since the ending speech */
extern unsigned char D_8008DC6C;  /* the last speech was stopped for the ending */
extern unsigned char D_8008DC6D;  /* the ending speech has started */
extern unsigned char D_8008DC6E;  /* stay still for a frame, but nothing sets it */
extern unsigned char D_8008DC6F;  /* Darwin has reached the bongo */
extern short D_8008DC70;          /* voice of the slide */
extern Actor *D_8008DC74;         /* this actor */
extern unsigned char D_8008DC78;  /* the level is ending, so everyone hides */
extern unsigned char D_8008DC79;  /* frames into leaving the level */
extern short D_8008DC7A;          /* voice of Darwin being caught */
extern Sprite *D_8008DC7C;        /* the fruit icon */
extern Actor *D_8008DC80;         /* the bongo */

int darwinCheckInWin(Actor *actor);
void automaticDarwin(Actor *actor, int jumping);

void darwinInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->unk62 = actor->seq = 1;
    actor->flags |= 0x1000;
    actor->holding = 0;
    actor->caught = 0;
    actor->flags &= ~0x20000;
    D_8008DC79 = 0;
    D_8008DC78 = 0;
    RTA_assignDefaultTrans(0, 3);
    RTA_setAnalogOverideLeft(0);
    D_8008DC74 = actor;
    D_8008DC70 = 0;
    D_8008DC6F = 0;
    D_8008DC6D = 0;
    D_8008DC6C = 0;
}

/* The dog has caught Darwin. */
void darwinResponse(int message, Actor *actor)
{
    if (actor->seq != 12) {
        actor->caught = getTime();
        actor->seq = 12;
        switch (RTA_random(0, 2)) {
        case 0:
            D_8008DC7A = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
            break;
        case 1:
            D_8008DC7A = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
            break;
        case 2:
            D_8008DC7A = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
            break;
        }
    }
}

/* seq 1 is standing, 2 walking, 3 stopping, 4 and 5 jumping, 6 climbing, 7 sliding,
   8 walking on a path, 9 pushing through bamboo, 10 picking up a fruit, 11 putting it down,
   12 caught, 13 leaving, 14 the ending speech, 15 walking off. */
void darwinAI(Actor *actor)
{
    int buttons;
    int stopped;
    short x;
    Actor *fruit;
    Volume *volume;
    Marker *marker;

    buttons = RTA_getVirtualButtons(1);
    stopped = 0;
    if (D_8008DC78 == 1) {
        actor->flags |= 0x20;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (actor->holding == 1) {
        D_8008DC60->flags &= !0x20; /* clears every flag. A guess: ~0x20 was meant, and "&= 0" matches too */
    } else {
        D_8008DC60->flags |= 0x20;
    }
    if (D_8008DA88->unk03 == 4 && darwinCheckInWin(actor) && !D_8008DC6F) {
        D_8008DC6F = 1;
        actor->seq = 14;
        goToSeq(actor, 66, -1, 0);
        D_8008DC80 = findCharacter(0, "bambongo");
        D_8008DC80->response(6, D_8008DC80);
        D_8008D8A4 = 0;
    }
    if (actor->wait) {
        actor->wait = actor->wait - 1;
    }

    switch (actor->seq) {
    case 1:
        automaticDarwin(actor, 0);
        goToSeq(actor, 0, -1, 1);
        if (D_8008DC70 && PSX_sfxIsPlaying(D_8008DC70)) {
            PSX_sfxStop(D_8008DC70);
            D_8008DC70 = 0;
        }
        if (buttons & 0x400 && buttons & 2) {
            actor->seq = 4;
            goToSeq(actor, 3, -1, 0);
        } else if (buttons & 0x400) {
            if (buttons & 2) {
                actor->heading = 1024;
            } else if (buttons & 8) {
                actor->heading = 3072;
            }
            actor->seq = 5;
            goToSeq(actor, 3, -1, 0);
        }
        if (buttons & 1 || buttons & 4 || buttons & 2 || buttons & 8) {
            actor->seq = 2;
            goToSeq(actor, 2, -1, 0);
        }
        if (buttons & 0x800) {
            if (!actor->holding) {
                for (fruit = findCharacter(0, "fruit"); fruit; fruit = findCharacter(fruit, "fruit")) {
                    if (findDistance(&actor->pos, &fruit->pos) < 500 && !actor->wait && !fruit->u.taken) {
                        actor->wait = 0;
                        actor->seq = 10;
                        actor->fruit = fruit;
                    }
                }
            } else if (!actor->wait && (abs(actor->heading) == 1024 || abs(actor->heading) == 3072)) {
                actor->wait = 0;
                actor->seq = 11;
            }
        }
        break;
    case 6:
        actor->heading = 2048;
        for (volume = findVolume(0, 4, "stopclimb"); volume; volume = findVolume(volume, 4, "stopclimb")) {
            volume->unk30 &= ~0x10;
            if (pointInVolume(&volume->bounds, &actor->pos)) {
                actor->seq = 6;
                actor->onPath = 1;
                stopped = 1;
                break;
            }
            if (actor->onPath) {
                actor->seq = 1;
                actor->onPath = 0;
            }
        }
        if (actor->seq == 6) {
            faceTarget(actor, &actor->u.marker->pos, 400, 0);
            if (stopped == 0) {
                goToSeq(actor, 4, -1, 0);
            } else if (stopped == 2) {
                goToSeq(actor, 2, -1, 0);
            } else if (goToSeq(actor, 22, -1, 0) >= 2) {
                stopped = 2; /* a guess: the original tests this but does nothing */
            }
        }
        break;
    case 7:
        if (!D_8008DC70) {
            D_8008DC70 = PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
        }
        func_800178E4(0, 8, 1);
        for (volume = findVolume(0, 4, "stopslide"); volume; volume = findVolume(volume, 4, "stopslide")) {
            volume->unk30 &= ~0x10;
            if (pointInVolume(&volume->bounds, &actor->pos)) {
                actor->seq = 7;
                actor->onPath = 1;
                break;
            }
            if (actor->onPath) {
                actor->seq = 1;
                actor->onPath = 0;
            }
        }
        if (actor->seq == 7) {
            faceTarget(actor, &actor->u.marker->pos, 400, 0);
            goToSeq(actor, 6, -1, 0);
        } else {
            goToSeq(actor, 7, -1, 0);
            if (PSX_sfxIsPlaying(D_8008DC70)) {
                PSX_sfxStop(D_8008DC70);
                D_8008DC70 = 0;
            }
        }
        break;
    case 8:
        for (volume = findVolume(0, 4, "stopwalk"); volume; volume = findVolume(volume, 4, "stopwalk")) {
            volume->unk30 &= ~0x10;
            if (pointInVolume(&volume->bounds, &actor->pos)) {
                actor->seq = 8;
                actor->onPath = 1;
                break;
            }
            if (actor->onPath) {
                actor->seq = 1;
                actor->onPath = 0;
            }
        }
        if (actor->seq == 8) {
            RTA_computeDirTo(actor, &actor->u.marker->pos, 100, 1);
            goToSeq(actor, 2, -1, 0);
        }
        break;
    case 9:
        for (volume = findVolume(0, 4, "stopbamboo"); volume; volume = findVolume(volume, 4, "stopbamboo")) {
            volume->unk30 &= ~0x10;
            if (pointInVolume(&volume->bounds, &actor->pos)) {
                actor->seq = 9;
                actor->onPath = 1;
                break;
            }
            if (actor->onPath) {
                actor->seq = 1;
                actor->onPath = 0;
            }
        }
        if (actor->seq == 9) {
            if (!actor->pushed) {
                RTA_computeDirTo(actor, &actor->u.marker->pos, 100, 1);
                if (goToSeq(actor, 15, -1, 0) >= 2) {
                    actor->pushed = 1;
                    RTA_computeDirTo(actor, &actor->u.marker->pos, 100, 1);
                    goToSeq(actor, 2, -1, 0);
                }
            } else {
                RTA_computeDirTo(actor, &actor->u.marker->pos, 100, 1);
                goToSeq(actor, 2, -1, 0);
            }
        }
        break;
    case 12:
        func_800178E4(0, 8, 1);
        if (!PSX_sfxIsPlaying(D_8008DC7A)) {
            D_8008DC79++;
            switch (D_8008DC79) {
            case 10:
                func_8002B000(6, 20);
                break;
            case 29:
                D_8008DC78 = 1;
                break;
            case 30:
                roomSwitch(D_8008DA88->level, 1);
                break;
            }
        }
        goToSeq(actor, 12, -1, 0);
        break;
    case 2:
        if (buttons & 8) {
            actor->heading = -1024;
        } else if (buttons & 2) {
            actor->heading = 1024;
        } else if (buttons & 1) {
            actor->heading = 2048;
        } else if (buttons & 4) {
            actor->heading = 0;
        }
        if (buttons & 0x800) {
            if (!actor->holding) {
                for (fruit = findCharacter(0, "fruit"); fruit; fruit = findCharacter(fruit, "fruit")) {
                    if (findDistance(&actor->pos, &fruit->pos) < 500 && !actor->wait && !fruit->u.taken) {
                        actor->wait = 0;
                        actor->seq = 10;
                        actor->fruit = fruit;
                    }
                }
            } else if (!actor->wait && (abs(actor->heading) == 1024 || abs(actor->heading) == 3072)) {
                actor->wait = 0;
                actor->seq = 11;
            }
        } else if (buttons & 1 || buttons & 8 || buttons & 2 || buttons & 4) {
            goToSeq(actor, 2, -1, 0);
        } else {
            actor->seq = 3;
        }
        if (buttons & 0x400) {
            if (buttons & 2) {
                actor->heading = 1024;
            } else if (buttons & 8) {
                actor->heading = 3072;
            }
            goToSeq(actor, 3, -1, 0);
            actor->seq = 4;
        }
        automaticDarwin(actor, 0);
        break;
    case 3:
        actor->flags |= 0x800;
        if (goToSeq(actor, 0, -1, 0)) {
            actor->flags &= ~0x800;
            actor->seq = 1;
        }
        break;
    case 4:
        actor->flags |= 0x800;
        if (goToSeq(actor, 0, 3, 0)) {
            func_800178E4(0, 8, 1);
            actor->seq = 1;
            actor->flags &= ~0x800;
        }
        automaticDarwin(actor, 1);
        break;
    case 5:
        actor->flags |= 0x800;
        if (goToSeq(actor, 0, 3, 0)) {
            func_800178E4(0, 8, 1);
            actor->seq = 1;
            actor->flags &= ~0x800;
        }
        automaticDarwin(actor, 1);
        break;
    case 10:
        if (goToSeq(actor, 16, -1, 0) >= 2) {
            fruit = actor->fruit;
            actor->holding = 1;
            fruit->response(1, fruit);
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    case 11:
        if (goToSeq(actor, 19, 17, 0) >= 2) {
            fruit = actor->fruit;
            actor->holding = 0;
            fruit->pos = actor->pos;
            fruit->flags ^= 0x20;
            moveDistanceDir(actor->heading, &fruit->pos, 400);
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    case 13:
        D_8008DC79++;
        switch (D_8008DC79) {
        case 1:
            func_80027C7C(44, 2);
            break;
        case 10:
            func_8002B000(6, 20);
            break;
        case 29:
            D_8008DC78 = 1;
            break;
        case 30:
            D_8008DA88->unk04 = 1;
            roomSwitch(44, 1);
            break;
        }
        break;
    case 14:
        if (D_8008DC6D != 1 && !D_8008DC6C && xaIsPlaying()) {
            xaStopNow();
            D_8008DC6C = 1;
        }
        if (!xaIsPlaying() && !D_8008DC6D) {
            xaTest(4, 0, 13);
            D_8008DC6D = 1;
        }
        if (goToSeq(actor, 66, -1, 0) >= 2) {
            actor->seq = 15;
            goToSeq(actor, 2, -1, 0);
            actor->heading = 1024;
        }
        if (buttons & 0x400 || D_8008D8A4 == 1) {
            actor->seq = 15;
            goToSeq(actor, 2, -1, 0);
            actor->heading = 1024;
            xaStop();
        }
        break;
    case 15:
        if (++D_8008DC68 > 10) {
            actor->seq = 13;
        }
        break;
    }

    D_8008DC7C = findSprite(0, "fruiticon");
    if (actor->holding) {
        D_8008DC7C->unk3C = 0;
        D_8008DC7C->x = 24;
        D_8008DC7C->y = 16;
        D_8008DC7C->red = 127;
        D_8008DC7C->green = 127;
        D_8008DC7C->blue = 127;
        D_8008DC7C->unk42 = 0;
        D_8008DC7C->unk43 = 0;
        renderSprite(D_8008DC7C);
    }

    if (D_8008DC6E == 1) {
        D_8008DC6E = 0;
    } else if (actor->seq == 7 || actor->seq == 6) {
        nightWalk(actor);
        marker = actor->u.marker;
        x = marker->pos.x - actor->pos.x;
        if (abs(x) < 5) {
            actor->pos.x = marker->pos.x;
        } else if (x < 0) {
            actor->pos.x -= 5;
        } else {
            actor->pos.x += 5;
        }
    } else {
        walk(actor);
    }
}

int darwinCheckInWin(Actor *actor)
{
    char name[] = "won";
    Volume *volume;

    volume = findVolume(0, 4, name);
    if (volume && pointInVolume(&volume->bounds, &actor->pos)) {
        return 1;
    }
    return 0;
}

/* Some volumes take Darwin to a marker. Others are walls, except while Darwin is being taken. */
void automaticDarwin(Actor *actor, int jumping)
{
    Volume *volume;
    Actor *bamboo;

    for (volume = findVolume(0, 4, "climb"); volume; volume = findVolume(volume, 4, "climb")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            goToSeq(actor, 4, -1, 0);
            actor->seq = 6;
            actor->u.marker = findMarker(volume->time);
            break;
        }
    }
    for (volume = findVolume(0, 4, "stopclimb"); volume; volume = findVolume(volume, 4, "stopclimb")) {
        if (!pointInVolume(&volume->bounds, &actor->pos)) {
            volume->unk30 |= 0x10;
        }
    }
    if (!jumping) {
        for (volume = findVolume(0, 4, "slide"); volume; volume = findVolume(volume, 4, "slide")) {
            if (pointInVolume(&volume->bounds, &actor->pos)) {
                goToSeq(actor, 6, -1, 0);
                actor->seq = 7;
                actor->u.marker = findMarker(volume->time);
                break;
            }
        }
    }
    for (volume = findVolume(0, 4, "stopslide"); volume; volume = findVolume(volume, 4, "stopslide")) {
        if (!pointInVolume(&volume->bounds, &actor->pos)) {
            volume->unk30 |= 0x10;
        }
    }
    for (volume = findVolume(0, 4, "walk"); volume; volume = findVolume(volume, 4, "walk")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            goToSeq(actor, 2, -1, 0);
            actor->seq = 8;
            actor->u.marker = findMarker(volume->time);
            break;
        }
    }
    for (volume = findVolume(0, 4, "stopwalk"); volume; volume = findVolume(volume, 4, "stopwalk")) {
        if (!pointInVolume(&volume->bounds, &actor->pos)) {
            volume->unk30 |= 0x10;
        }
    }
    for (volume = findVolume(0, 4, "bamboo"); volume; volume = findVolume(volume, 4, "bamboo")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            goToSeq(actor, 2, -1, 0);
            actor->seq = 9;
            actor->pushed = 0;
            actor->u.marker = findMarker(volume->time);
            for (bamboo = findCharacter(0, "bamboo"); bamboo; bamboo = findCharacter(bamboo, "bamboo")) {
                bamboo->response((unsigned char)volume->time, bamboo);
            }
            break;
        }
    }
    for (volume = findVolume(0, 4, "stopbamboo"); volume; volume = findVolume(volume, 4, "stopbamboo")) {
        if (!pointInVolume(&volume->bounds, &actor->pos)) {
            volume->unk30 |= 0x10;
        }
    }
}

void darwinExit(void)
{
}
