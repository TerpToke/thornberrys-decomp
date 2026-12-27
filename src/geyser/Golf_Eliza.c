/* Geyser Golf: Eliza, who is the player, the fox that keeps the score, and the rabbit. */

#include "geyser/golf.h"

typedef struct Backdrop {
    char unk00[0x16];
    unsigned short unk16;
} Backdrop;

typedef struct Sprite {
    char unk00[0x3C];
    unsigned char frame;   /* 0x3C */
    char unk3D;
    unsigned short x;      /* 0x3E */
    unsigned short y;      /* 0x40 */
    char unk42[2];
    unsigned char r;       /* 0x44 */
    unsigned char g;
    unsigned char b;
} Sprite;

extern void buildPathEdgeList(void);
extern void RTA_particleInitModule(void);
extern int roomCurrent(void);
extern void roomSwitch(int room, int a);
extern Backdrop *findThisBackdrop(int camera);
extern void setRoomCam(int camera);
extern int RTA_getVirtualButtons(int pad);
extern void RTA_getVirtualAxis(int pad, int *x, int *y);
extern void RTA_assignDefaultTrans(int a, int b);
extern void RTA_setAnalogOverideLeft(int a);
extern void func_800178E4(int a, int b, int c);
extern void moveDistanceDir(short direction, Vector *point, int distance);
extern void walk(Actor *actor);
extern void fly(Actor *actor);
extern Actor *findCharacter(Actor *after, char *name);
extern Sprite *findSprite(Sprite *after, char *name);
extern void renderSprite(Sprite *sprite);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern int findDistance(Vector *a, Vector *b);
extern int findAltitudeAtPoint(Vector *pos, unsigned short poly);
extern int PSX_sfxIsPlaying(int voice);
extern void xaTest(int file, int channel, int seconds);
extern int xaIsPlaying(void);
extern void func_80027C7C(int a, int b);

extern int D_8008D8FC;            /* shots left */
extern int D_8008D900;            /* camera to go back to */
extern int D_8008DAB0;
extern Actor *D_8008DCB8;         /* the fox */
extern short D_8008DCBC;          /* voice of the last line or swing */
extern int D_8008DCC0;            /* camera that shows the hole */
extern unsigned char D_8008DCC4;  /* the swing's sound has played */
extern int D_8008DCC8;            /* the last hole is finished */
extern short D_8008DCCC;          /* voice of the geyser */
extern short D_8008DCCE;          /* voice of the ball falling in */
extern int D_8008DCD0;            /* shots allowed on this hole */
extern int D_8008DCDC;            /* the geyser is erupting */
extern int D_80094BE0;

void golfFoxResponse(unsigned char shots, Actor *fox);

void golfRoomInit(void)
{
    buildPathEdgeList();
    RTA_particleInitModule();
}

void golfElizaInit(Actor *actor)
{
    Volume *volume;

    goToSeq(actor, 0, -1, 0);
    actor->flags |= 0x2000;
    actor->flags &= ~0x20000;
    for (volume = findVolume(0, 4, "blocker"); volume; volume = findVolume(volume, 4, "blocker")) {
        volume->unk30 |= 0x10;
    }
    actor->seq = 2;
    D_8008DAB0 = 0;
    D_8008DCB8 = findCharacter(0, "golffox");
    D_8008D900 = D_8008DA88->unk03;
    switch (roomCurrent()) {
    case 5:
        D_8008DCD0 = D_8008D8FC = 3;
        D_8008DCC0 = 4;
        break;
    case 6:
        D_8008DCD0 = D_8008D8FC = 7;
        D_8008DCC0 = 4;
        break;
    case 7:
        D_8008DCD0 = D_8008D8FC = 5;
        D_8008DCC0 = 4;
        break;
    case 8:
        D_8008DCD0 = D_8008D8FC = 5;
        D_8008DCC0 = 4;
        break;
    case 9:
        D_8008DCD0 = D_8008D8FC = 6;
        D_8008DCC0 = 7;
        break;
    case 10:
        D_8008DCD0 = D_8008D8FC = 5;
        D_8008DCC0 = 6;
        break;
    case 11:
        D_8008DCC0 = D_8008DCD0 = D_8008D8FC = 6;
        break;
    case 12:
        D_8008DCD0 = D_8008D8FC = 8;
        D_8008DCC0 = 4;
        break;
    case 13:
        D_8008DCD0 = D_8008D8FC = 6;
        D_8008DCC0 = 5;
        break;
    }
    RTA_assignDefaultTrans(0, 1);
    RTA_setAnalogOverideLeft(0);
    D_8008DCC8 = 0;
    D_8008DCC4 = 0;
    D_8008DCCC = 0;
    D_8008DCCE = 0;
}

void golfElizaResponse(void)
{
}

void setCurCamera(int camera)
{
    Backdrop *backdrop;

    if (camera != D_8008DA88->unk03) {
        backdrop = findThisBackdrop(camera);
        if (!backdrop || !backdrop->unk16) {
            setRoomCam(camera);
        }
    }
}

/* seq 1 is waiting for the ball to stop, 2 walking to it, 3 aiming, 4 swinging, 5 watching
   the ball, 6 celebrating, 7 out of shots. */
void golfElizaAI(Actor *actor)
{
    Actor *ball;
    Actor *arrow;
    Sprite *icon;
    Vector stand;          /* next to the ball */
    int x;
    int y;
    int buttons;
    int distance;
    int moving;
    unsigned char frame;

    buttons = RTA_getVirtualButtons(1);
    RTA_getVirtualAxis(1, &x, &y);
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    D_80094BE0 = 4;
    ball = findCharacter(0, "golfball");
    if (ball) {
        if (ball->u.ball.speed.x || ball->u.ball.speed.y || ball->u.ball.speed.z) {
            moving = 1;
        } else {
            moving = 0;
        }
    }
    stand.x = ball->pos.x;
    stand.y = ball->pos.y;
    stand.z = ball->pos.z;
    moveDistanceDir(ball->heading + 1024, &stand, -160);
    distance = findDistance(&actor->pos, &stand);
    findDistance(&actor->pos, &ball->pos);

    switch (actor->seq) {
    case 0:
        break;
    case 1:
        if (!moving && distance > 180) {
            actor->seq = 2;
        }
        break;
    case 2:
        actor->heading = actor->heading - RTA_getYawToTarget(actor, &stand);
        actor->pos.y = findAltitudeAtPoint(&actor->pos, actor->poly);
        if (distance >= 800) {
            goToSeq(actor, 2, -1, 1);
        }
        if (distance < 800 && distance > 200) {
            goToSeq(actor, 1, -1, 1);
        }
        if (distance <= 200) {
            actor->heading = actor->heading - RTA_getYawToTarget(actor, &ball->pos);
            actor->pos.x = stand.x;
            actor->pos.y = stand.y;
            actor->pos.z = stand.z;
            actor->seq = 3;
            goToSeq(actor, 4, -1, 0);
        }
        D_8008DCC4 = 0;
        break;
    case 3:
        arrow = findCharacter(0, "golfarrow");
        if (ball->u.ball.power < 50) {
            ball->u.ball.power = 50;
        }
        arrow->flags &= ~0x20;
        if (x > 300 || x < -300) {
            goToSeq(actor, 4, 15, 0);
            ball->heading -= (short)(x / 128);
            ball->heading &= 0xFFF;
        } else if (buttons & 8) {
            goToSeq(actor, 4, 15, 0);
            ball->heading += 32;
            ball->heading &= 0xFFF;
        } else if (buttons & 2) {
            goToSeq(actor, 4, 16, 0);
            ball->heading -= 32;
            ball->heading &= 0xFFF;
        }
        if (y > 300 || y < -300) {
            ball->u.ball.power -= y / 128;
            if (ball->u.ball.power > 400) {
                ball->u.ball.power = 400;
            }
            if (ball->u.ball.power < 50) {
                ball->u.ball.power = 50;
            }
        } else {
            if (buttons & 1) {
                ball->u.ball.power += 10;
                if (ball->u.ball.power > 400) {
                    ball->u.ball.power = 400;
                }
            }
            if (buttons & 4) {
                ball->u.ball.power -= 10;
                if (ball->u.ball.power < 50) {
                    ball->u.ball.power = 50;
                }
            }
        }
        if (buttons & 0x800) {
            if (D_8008DA88->unk03 != D_8008DCC0) {
                setCurCamera(D_8008DCC0);
            }
        } else {
            if (D_8008DA88->unk03 == D_8008DCC0) {
                setCurCamera(D_8008D900);
            }
        }
        if (buttons & 0x400 && ball->u.ball.power >= 50) {
            actor->seq = 4;
            arrow->flags |= 0x20;
        }
        actor->pos.x = stand.x;
        actor->pos.y = stand.y;
        actor->pos.z = stand.z;
        actor->heading = ball->heading + 1024;
        break;
    case 4:
        frame = goToSeq(actor, 5, -1, 1);
        if (frame > 1 && ball->u.ball.power > 300 && !PSX_sfxIsPlaying(D_8008DCBC) && !D_8008DCC4) {
            func_800178E4(0, 8, 5);
            D_8008DCBC = PSX_sfxPlayR(0, 0, 60, 0, 100, 100);
            D_8008DCC4 = 1;
        } else if (frame > 1 && !PSX_sfxIsPlaying(D_8008DCBC) && !D_8008DCC4) {
            func_800178E4(0, 5, 5);
            D_8008DCC4 = 1;
            D_8008DCBC = PSX_sfxPlayR(0, 1, 60, 0, 100, 100);
        }
        if (frame > 1) {
            goToSeq(actor, 6, -1, 0);
            actor->seq = 5;
            ball->u.ball.speed.x = 0;
            ball->u.ball.speed.y = 0;
            ball->u.ball.speed.z = 0;
            moveDistanceDir(ball->heading, &ball->u.ball.speed, -(ball->u.ball.power * 50));
        }
        break;
    case 5:
        goToSeq(actor, 7, -1, 1);
        if (!PSX_sfxIsPlaying(D_8008DCCE) && ball->u.ball.inHole) {
            D_8008DCCE = PSX_sfxPlayR(0, 2, 60, 0, 100, 100);
        }
        if (D_8008D8FC == 2 && ball->u.ball.inHole && !PSX_sfxIsPlaying(D_8008DCBC)) {
            D_8008DCBC = PSX_sfxPlayR(1, 0, 60, 0, 120, 120);
        } else if (ball->u.ball.inHole && !PSX_sfxIsPlaying(D_8008DCBC)) {
            switch (RTA_random(0, 8)) {
            case 0:
                if (D_8008D8FC == 1) {
                    D_8008DCBC = PSX_sfxPlayR(1, 8, 60, 0, 120, 120);
                } else {
                    D_8008DCBC = PSX_sfxPlayR(1, 1, 60, 0, 120, 120);
                }
                break;
            case 1:
                if (D_8008D8FC == 1) {
                    D_8008DCBC = PSX_sfxPlayR(1, 9, 60, 0, 120, 120);
                } else {
                    D_8008DCBC = PSX_sfxPlayR(1, 2, 60, 0, 120, 120);
                }
                break;
            case 2:
                if (D_8008D8FC == 1) {
                    D_8008DCBC = PSX_sfxPlayR(1, 10, 60, 0, 120, 120);
                } else {
                    D_8008DCBC = PSX_sfxPlayR(1, 1, 60, 0, 120, 120);
                }
                break;
            case 3:
                if (D_8008D8FC == 1) {
                    D_8008DCBC = PSX_sfxPlayR(1, 11, 60, 0, 120, 120);
                } else {
                    D_8008DCBC = PSX_sfxPlayR(1, 2, 60, 0, 120, 120);
                }
                break;
            case 4:
                if (D_8008D8FC == 1) {
                    D_8008DCBC = PSX_sfxPlayR(1, 12, 60, 0, 120, 120);
                } else {
                    D_8008DCBC = PSX_sfxPlayR(1, 1, 60, 0, 120, 120);
                }
                break;
            case 5:
                if (D_8008D8FC == 1) {
                    D_8008DCBC = PSX_sfxPlayR(1, 13, 60, 0, 120, 120);
                } else {
                    D_8008DCBC = PSX_sfxPlayR(1, 2, 60, 0, 120, 120);
                }
                break;
            case 6:
                D_8008DCBC = PSX_sfxPlayR(2, 0, 60, 0, 120, 120);
                break;
            case 7:
                D_8008DCBC = PSX_sfxPlayR(2, 1, 60, 0, 120, 120);
                break;
            case 8:
                if (!xaIsPlaying() && D_8008D8FC == 1) {
                    xaTest(3, 15, 3);
                } else if (!xaIsPlaying()) {
                    xaTest(2, 21, 2);
                }
                break;
            }
        } else if (D_8008D8FC == 2 && !ball->u.ball.inHole && !PSX_sfxIsPlaying(D_8008DCBC) && !moving
                   && !xaIsPlaying()) {
            switch (RTA_random(0, 3)) {
            case 0:
                xaTest(2, 24, 2);
                break;
            case 1:
                xaTest(2, 25, 2);
                break;
            case 2:
                xaTest(2, 26, 3);
                break;
            case 3:
                xaTest(3, 16, 4);
                break;
            }
        }
        if (ball->u.ball.inHole) {
            actor->seq = 6;
        } else if (!moving) {
            D_8008D8FC--;
            D_8008D900 = D_8008DA88->unk03;
            if (D_8008D8FC <= 0) {
                func_800178E4(0, 8, 130);
                if (!PSX_sfxIsPlaying(D_8008DCBC)) {
                    switch (RTA_random(0, 7)) {
                    case 0:
                        D_8008DCBC = PSX_sfxPlayR(1, 3, 60, 0, 120, 120);
                        break;
                    case 1:
                        D_8008DCBC = PSX_sfxPlayR(1, 4, 60, 0, 120, 120);
                        break;
                    case 2:
                        D_8008DCBC = PSX_sfxPlayR(1, 5, 60, 0, 120, 120);
                        break;
                    case 3:
                        D_8008DCBC = PSX_sfxPlayR(1, 6, 60, 0, 120, 120);
                        break;
                    case 4:
                        D_8008DCBC = PSX_sfxPlayR(1, 14, 60, 0, 120, 120);
                        break;
                    case 5:
                        D_8008DCBC = PSX_sfxPlayR(2, 2, 60, 0, 120, 120);
                        break;
                    case 6:
                        D_8008DCBC = PSX_sfxPlayR(2, 3, 60, 0, 120, 120);
                        break;
                    case 7:
                        D_8008DCBC = PSX_sfxPlayR(2, 4, 60, 0, 120, 120);
                        break;
                    }
                }
                actor->seq = 7;
                D_8008DCDC = 1;
                switch (roomCurrent()) {
                case 5:
                    setCurCamera(3);
                    break;
                case 6:
                    setCurCamera(3);
                    break;
                case 7:
                    setCurCamera(3);
                    break;
                case 8:
                    setCurCamera(3);
                    break;
                case 9:
                    setCurCamera(5);
                    break;
                case 10:
                    setCurCamera(5);
                    break;
                case 11:
                    setCurCamera(5);
                    break;
                case 12:
                    setCurCamera(3);
                    break;
                case 13:
                    setCurCamera(4);
                    break;
                }
            } else {
                actor->seq = 2;
            }
        }
        golfFoxResponse(D_8008D8FC, D_8008DCB8);
        break;
    case 7:
        if (!PSX_sfxIsPlaying(D_8008DCCC)) {
            switch (RTA_random(0, 1)) {
            case 0:
                D_8008DCCC = PSX_sfxPlayR(0, 3, 60, 0, 100, 100);
                break;
            case 1:
                D_8008DCCC = PSX_sfxPlayR(0, 4, 60, 0, 100, 100);
                break;
            }
        }
        if (goToSeq(actor, 13, 12, 0) > 8 && !PSX_sfxIsPlaying(D_8008DCBC)) {
            roomSwitch(roomCurrent(), 1);
        }
        break;
    case 6:
        golfFoxResponse(0, D_8008DCB8);
        if (goToSeq(actor, 9, 8, 0) > 5 && !PSX_sfxIsPlaying(D_8008DCBC)) {
            switch (roomCurrent()) {
            case 5:
                roomSwitch(6, 1);
                break;
            case 6:
                roomSwitch(7, 1);
                break;
            case 7:
                roomSwitch(8, 1);
                break;
            case 8:
                roomSwitch(9, 1);
                break;
            case 9:
                roomSwitch(10, 1);
                break;
            case 10:
                roomSwitch(11, 1);
                break;
            case 11:
                roomSwitch(12, 1);
                break;
            case 12:
                roomSwitch(13, 1);
                break;
            case 13:
                if (!D_8008DCC8) {
                    func_80027C7C(44, 2);
                }
                D_8008DCC8 = 1;
                break;
            default:
                D_8008DA88->unk04 = 1;
                roomSwitch(44, 1);
                break;
            }
        }
        break;
    }
    walk(actor);

    /* The score: shots allowed, and shots left. */
    icon = findSprite(0, "paricon");
    if (icon) {
        icon->x = 30;
        icon->y = 186;
        icon->r = icon->g = icon->b = 127;
        icon->frame = 11;
        renderSprite(icon);
        icon->x += 64;
        icon->frame = D_8008DCD0;
        renderSprite(icon);
        icon->x += 32;
        icon->frame = 10;
        renderSprite(icon);
        icon->x += 32;
        icon->frame = D_8008D8FC;
        renderSprite(icon);
    }
}

/* The fox reacts to how many shots are left. 0 is also used when the ball is in the hole. */
void golfFoxResponse(unsigned char shots, Actor *fox)
{
    if (fox) {
        switch (shots) {
        case 0:
        case 1:
        case 2:
            goToSeq(fox, 14, -1, 1);
            break;
        case 3:
            goToSeq(fox, 12, -1, 1);
            break;
        case 4:
            goToSeq(fox, 0, -1, 1);
            break;
        case 5:
            goToSeq(fox, 9, -1, 1);
            break;
        default:
            goToSeq(fox, 5, -1, 1);
            break;
        }
    }
}

void golfElizaExit(void)
{
}

void golfFoxInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->flags &= ~0x20000;
}

/* The fox always faces Eliza. */
void golfFoxAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    actor->heading = actor->heading - RTA_getYawToTarget(actor, &findCharacter(0, "golfeliza")->pos);
}

void golfFoxExit(void)
{
}

void golfRabbitInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->flags |= 0x2000;
    actor->flags &= ~0x20000;
    actor->seq = 1;
    actor->timer = RTA_random(30, 100);
}

void golfRabbitResponse(int message, Actor *actor)
{
    actor->heading = RTA_random(0, 4096);
    actor->seq = 8;
    actor->timer = 200;
}

void randomPointInVol(Volume *volume, Vector *point)
{
    int max, min;

    min = volume->bounds.xMin;
    max = volume->bounds.xMax;
    point->x = volume->bounds.center.x + RTA_random(min, max);
    point->y = volume->bounds.center.y + RTA_random(volume->bounds.yMin, volume->bounds.yMax);
    point->z = volume->bounds.center.z + RTA_random(volume->bounds.zMin, volume->bounds.zMax);
}

/* seq 1 is sitting, 2 going to a random place, 8 running away. */
void golfRabbitAI(Actor *actor)
{
    Actor *eliza;
    Volume *volume;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (actor->seq != 8) {
        eliza = findCharacter(0, "golfeliza");
        if (findDistance(&actor->pos, &eliza->pos) < 600) {
            actor->seq = 8;
            actor->heading = RTA_getYawToTarget(actor, &eliza->pos);
            actor->timer = 100;
        }
    }
    switch (actor->seq) {
    case 1:
        goToSeq(actor, 0, -1, 1);
        if (--actor->timer == 0 && D_8008DA88->unk03 != D_8008DCC0) {
            for (volume = findVolume(0, 5, 0); volume; volume = findVolume(volume, 5, 0)) {
                if (volume->time == D_8008DA88->unk03) {
                    randomPointInVol(volume, &actor->u.target);
                    actor->heading = actor->heading - RTA_getYawToTarget(actor, &actor->u.target);
                }
            }
            actor->seq = 2;
        }
        break;
    case 2:
        if (findDistance(&actor->pos, &actor->u.target) < 300) {
            actor->seq = 1;
            actor->timer = RTA_random(30, 100);
        } else {
            goToSeq(actor, 1, -1, 1);
        }
        break;
    case 8:
        if (--actor->timer == 0) {
            actor->seq = 1;
            actor->timer = RTA_random(30, 100);
        } else {
            goToSeq(actor, 2, -1, 1);
        }
        break;
    }
    fly(actor);
}

void golfRabbitExit(void)
{
}
