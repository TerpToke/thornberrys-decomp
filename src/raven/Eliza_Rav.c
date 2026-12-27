/* Eliza, the player's character in "Raven Lunatics". She crosses the water four times, jumping
   from log to log. A fish that she catches can save her once. */

#include "raven/raven.h"

typedef struct Sprite {
    char unk00[0x3C];
    unsigned char unk3C;
    short x;               /* 0x3E */
    short y;               /* 0x40 */
    unsigned char unk42;
    unsigned char unk43;
    unsigned char red;     /* 0x44 */
    unsigned char green;
    unsigned char blue;
} Sprite;

extern void readJoystick(int pad);
extern int RTA_getVirtualButtons(int pad);
extern void RTA_getVirtualAxis(int pad, int *x, int *y);
extern void RTA_assignDefaultTrans(int a, int b);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern int walk(Actor *actor);
extern int getTime(void);
extern void func_800178E4(int a, int b, int c);
extern void func_80027C7C(int a, int b);
extern void func_8002B000(int a, int b);
extern void roomSwitch(signed char room, unsigned char a);
extern int PSX_sfxIsPlaying(int voice);
extern void PSX_sfxStop(int voice);
extern void xaTest(int file, int channel, int seconds);
extern int xaIsPlaying(void);
extern void PSX_weatherModuleInit(void);
extern void PSX_weatherSnowInit(int count);
extern void PSX_weatherSnowFlakes(int count);
extern void PSX_weatherSnowFree(void);
extern Sprite *findSprite(Sprite *after, char *name);
extern void renderSprite(Sprite *sprite);

extern int D_8008DAB0;
extern unsigned char D_8008D9A4;  /* it is snowing */
extern int D_8008DE94;            /* lastX: where she was before this frame */
extern unsigned char D_8008DE98;  /* treadingWater */
extern signed char D_8008DE99;    /* spinningTimer: frames on a log that spins */
extern short D_8008DE9C;          /* elizaSwimAudio: voice of the splashing */
extern short D_8008DE9E;          /* elizaRavSpeaking: voice of what she says */
extern unsigned char D_8008DEA1;  /* the sound of going off the side has been played */
extern unsigned char D_8008DEA4;  /* elizaRavenLastCam: the room, but nothing reads it */
extern Sprite *D_8008DEA8;        /* fishSprite: shows that she has a fish */
extern short D_8008DEB4;          /* ravenCounter: frames into leaving the level */
extern unsigned char D_8008DEB6;  /* elizaRavenJumped */
extern unsigned char D_8008DEBC;  /* elizaOnLog, but nothing reads it */
extern Vector D_801F9F80;         /* ravenFinalZ: the near bank, but only its z is used */
extern Vector D_801F9F8C;         /* elizaRavenLastLocation, but nothing reads it */

int checkCanWalk(Actor *actor);
Actor *checkLanding(Actor *actor);
int checkInWater(Actor *actor);
void moveElizaRaven(Actor *actor);
void stopElizaRaven(Actor *actor);

void elizaRavenInit(Actor *actor)
{
    actor->heading = 2048;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x10003000;
    actor->flags &= ~0x20;
    actor->u.eliza.unkA4 = 0;
    actor->u.eliza.unkAC = 0;
    actor->u.eliza.hasFish = 0;
    RTA_assignDefaultTrans(0, 3);
    D_8008DEA4 = D_8008DA88->unk03;
    D_8008DEA2 = 0;
    D_801F9F80.z = actor->pos.z;
    D_8008DEA1 = 0;
}

/* 6 is a fish jumping to her, 3 the fish having brought her back. */
void elizaRavenResponse(int message, Actor *actor)
{
    switch (message) {
    case 6:
        actor->seq = 11;
        goToSeq(actor, 37, -1, 0);
        break;
    case 3:
        actor->seq = 14;
        goToSeq(actor, 0, -1, 0);
        break;
    }
}

/* seq 0 is starting the level, 1 standing, 2 walking, 4 stopping, 5 jumping, 6 landing,
   7 falling in the water, 8 carried off the side, 9 on a log that spins, 10 walking to the
   next crossing, 11 catching a fish, 12 her iceberg going under, 13 being saved by the fish,
   14 standing on the fish, 15 riding it, 16 sliding off a log, 17 the end. */
void elizaRavenAI(Actor *actor)
{
    int unused;
    int x;
    int z;
    Vector target;
    int buttons;
    short distance;
    short yaw;

    readJoystick(0);
    D_8008DE94 = actor->pos.x;
    z = 0;
    x = 0;
    if (D_8008DEA2 == 1) {
        actor->flags |= 0x20;
    } else {
        actor->flags &= ~0x20;
    }
    RTA_getVirtualAxis(1, &x, &z);
    buttons = RTA_getVirtualButtons(1);
    if (buttons & 1) {
        z = -4096;
        x = 0;
    } else if (buttons & 4) {
        z = 4096;
        x = 0;
    } else if (buttons & 2) {
        z = 0;
        x = 4096;
    } else if (buttons & 8) {
        z = 0;
        x = -4096;
    }
    target = actor->pos;
    target.x += x;
    target.z += z;
    distance = findDistance(&actor->pos, &target);
    if (distance > 0) {
        yaw = -RTA_getYawToTarget(actor, &target);
    } else {
        yaw = 0;
    }
    D_8008DAB0 = 700;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    D_8008DEA4 = D_8008DA88->unk03;

    switch (actor->seq) {
    case 0:
        if (D_8008DE9C) {
            PSX_sfxStop(D_8008DE9C);
        }
        PSX_weatherModuleInit();
        D_8008D9A4 = 1;
        PSX_weatherSnowInit(50);
        PSX_weatherSnowFlakes(50);
        D_8008DE9C = 0;
        D_8008DEAC = 0;
        D_8008DE9E = 0;
        D_8008DEBC = 0;
        D_8008DEB0 = 0;
        D_8008DEB6 = 0;
        D_8008DEA0 = 0;
        D_8008DEDC = findMarker(1000);
        D_8008DEE0 = findMarker(2000);
        actor->u.eliza.caught = 0;
        actor->u.eliza.hasFish = 0;
        actor->u.eliza.unkBB = 0;
        D_8008DE98 = 0;
        D_8008DEB4 = 0;
        D_8008DEA2 = 0;
        actor->seq = 1;
    case 1:
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        if (!D_8008DEB6) {
            goToSeq(actor, 0, -1, 0);
        } else {
            goToSeq(actor, 0, 7, 0);
        }
        if (!RTA_random(0, 1300) && !PSX_sfxIsPlaying(D_8008DE9E) && !xaIsPlaying()) {
            xaTest(2, 7, 3);
        }
        if (D_8008DEB0) {
            if (D_8008DEB0->u.log.sunk == 1) {
                if (!actor->u.eliza.hasFish) {
                    actor->seq = 12;
                    goToSeq(actor, 34, -1, 0);
                    break;
                } else {
                    actor->seq = 13;
                    goToSeq(actor, 0, -1, 0);
                    D_8008DECC->response(3, D_8008DECC);
                    PSX_sfxPlayR(0, 2, 54, 0, 100, 100);
                    D_8008DEA0 = 1;
                }
            }
        }
        if (buttons & 0x400 && actor->seq != 13) {
            if (actor->heading == 0 || actor->heading == 2048) {
                if (!(D_8008DEAC == 0 && actor->heading == 0) && !(D_8008DEAC == 5 && actor->heading == 2048)) {
                    actor->seq = 5;
                    goToSeq(actor, 6, -1, 0);
                }
            }
        } else if (distance > 1501 && actor->seq != 13) {
            if (!D_8008DEB0) {
                if (actor->heading == 1024 || actor->heading == 3072) {
                    goToSeq(actor, 1, -1, 0);
                    actor->seq = 2;
                    actor->pos.z = D_801F9F80.z;
                }
            } else if (checkCanWalk(actor) == 1) {
                if (actor->heading == 1024 || actor->heading == 3072) {
                    goToSeq(actor, 32, -1, 0);
                    actor->seq = 2;
                }
            } else {
                actor->seq = 1;
            }
        }
        if (D_8008DEAC == 0) {
            actor->pos.z = D_801F9F80.z;
        }
        break;
    case 5:
        if (goToSeq(actor, 6, -1, 0) > 1) {
            if (actor->heading == 0) {
                D_8008DEAC--;
            } else {
                D_8008DEAC++;
            }
            D_8008DEB6 = 1;
            D_8008DEB0 = checkLanding(actor);
            if (D_8008DEB0) {
                if (D_8008DEB0->u.log.sunk != 1) {
                    if (D_8008DEB0->u.log.special != 1 || D_8008DEB0->u.log.kind == 2) {
                        D_8008DEB0->response(6, D_8008DEB0);
                        actor->seq = 6;
                        goToSeq(actor, 7, 38, 0);
                        PSX_sfxPlayR(0, 2, 54, 0, 100, 100);
                        func_800178E4(0, 8, 2);
                    } else {
                        actor->seq = 9;
                        goToSeq(actor, 39, -1, 0);
                        D_8008DE99 = 0;
                        PSX_sfxPlayR(0, 2, 54, 0, 100, 100);
                        func_800178E4(0, 8, 2);
                    }
                } else if (actor->u.eliza.hasFish == 1) {
                    actor->seq = 13;
                    goToSeq(actor, 0, -1, 0);
                    D_8008DECC->response(3, D_8008DECC);
                    PSX_sfxPlayR(0, 2, 54, 0, 100, 100);
                    func_800178E4(0, 8, 2);
                    D_8008DEA0 = 1;
                } else {
                    actor->seq = 7;
                    goToSeq(actor, 34, 33, 0);
                    actor->u.eliza.time = getTime();
                    PSX_sfxPlayR(0, 0, 55, 0, 100, 100);
                    func_800178E4(0, 8, 5);
                    D_8008DEA0 = 1;
                }
            } else if ((D_8008DEAC == 0 || D_8008DEAC == 5) && checkInWater(actor) != 1) {
                if (D_8008DEAC == 5) {
                    actor->seq = 10;
                    goToSeq(actor, 0, 7, 0);
                    switch (D_8008DA88->unk03) {
                    case 1:
                        D_8008DEB8 = findMarker(9001);
                        break;
                    case 2:
                        D_8008DEB8 = findMarker(9002);
                        break;
                    case 3:
                        D_8008DEB8 = findMarker(9003);
                        break;
                    case 4:
                        actor->seq = 17;
                        if (!xaIsPlaying() && !PSX_sfxIsPlaying(D_8008DE9E)) {
                            switch (RTA_random(0, 1)) {
                            case 0:
                                xaTest(2, 5, 2);
                                break;
                            case 1:
                                xaTest(2, 6, 2);
                                break;
                            }
                        }
                        break;
                    }
                } else {
                    actor->seq = 1;
                    goToSeq(actor, 0, 7, 0);
                }
                PSX_sfxPlayR(0, 2, 54, 0, 50, 50);
            } else if (actor->u.eliza.hasFish == 1) {
                if (D_8008DEAC == 5) {
                    actor->seq = 15;
                    goToSeq(actor, 0, 7, 0);
                    D_8008DECC->response(11, D_8008DECC);
                    PSX_sfxPlayR(0, 2, 54, 0, 50, 50);
                } else {
                    actor->seq = 13;
                    goToSeq(actor, 0, 7, 0);
                    D_8008DECC->response(3, D_8008DECC);
                    PSX_sfxPlayR(0, 2, 54, 0, 50, 50);
                }
            } else {
                actor->seq = 7;
                goToSeq(actor, 34, 33, 0);
                actor->u.eliza.time = getTime();
                PSX_sfxPlayR(0, 0, 55, 0, 50, 50);
                func_800178E4(0, 8, 5);
            }
        }
        break;
    case 6:
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        /* The two banks are the wrong way round here and in case 9, but she is always on a log. */
        if (buttons & 0x400) {
            if (actor->heading == 0 || actor->heading == 2048) {
                if (!(D_8008DEAC == 0 && actor->heading == 2048) && !(D_8008DEAC == 5 && actor->heading == 0)) {
                    actor->seq = 5;
                    goToSeq(actor, 6, -1, 0);
                }
            }
        } else if (distance > 1501) {
            if (!D_8008DEB0) {
                if (actor->heading == 1024 || actor->heading == 3072) {
                    goToSeq(actor, 1, -1, 0);
                    actor->seq = 2;
                }
            } else if (checkCanWalk(actor) == 1) {
                if (actor->heading == 1024 || actor->heading == 3072) {
                    goToSeq(actor, 32, -1, 0);
                    actor->seq = 2;
                }
            } else if (goToSeq(actor, 7, 38, 0) > 1) {
                actor->seq = 1;
                goToSeq(actor, 0, -1, 0);
            }
        } else if (goToSeq(actor, 7, 38, 0) > 1) {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    case 9:
        func_800178E4(0, 8, 1);
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        goToSeq(actor, 39, -1, 0);
        D_8008DE99++;
        if (D_8008DE99 == 5 && !PSX_sfxIsPlaying(D_8008DE9E) && !xaIsPlaying()) {
            switch (RTA_random(0, 3)) {
            case 0:
                D_8008DE9E = PSX_sfxPlayR(1, 2, 60, 0, 50, 50);
                break;
            case 1:
                D_8008DE9E = PSX_sfxPlayR(1, 3, 60, 0, 50, 50);
                break;
            }
        }
        if (D_8008DE99 > 60) {
            actor->pos.z += 45;
            actor->u.eliza.slide = 1;
            actor->seq = 16;
            D_8008DECC->u.fish.log = D_8008DEB0;
            D_8008DEB0 = 0;
            D_8008DE99 = 0;
        } else if (buttons & 0x400) {
            if (actor->heading == 0 || actor->heading == 2048) {
                if (!(D_8008DEAC == 0 && actor->heading == 2048) && !(D_8008DEAC == 5 && actor->heading == 0)) {
                    actor->seq = 5;
                    goToSeq(actor, 6, -1, 0);
                }
            }
        }
        break;
    case 16:
        if (actor->u.eliza.slide < 10) {
            actor->pos.z += 45;
            actor->u.eliza.slide++;
        } else {
            if (actor->u.eliza.hasFish == 1) {
                actor->seq = 15;
                goToSeq(actor, 0, 7, 0);
                D_8008DECC->response(3, D_8008DECC);
            } else {
                actor->seq = 7;
                goToSeq(actor, 34, 33, 0);
                actor->u.eliza.time = getTime();
            }
            actor->u.eliza.slide = 0;
        }
        break;
    case 7:
        actor->u.eliza.caught = 1;
        if (actor->move == 34 && !D_8008DE98) {
            D_8008DE9C = PSX_sfxPlayR(0, 3, 57, 0, 50, 50);
            D_8008DE98 = 1;
            if (!PSX_sfxIsPlaying(D_8008DE9E) && !xaIsPlaying()) {
                switch (RTA_random(1, 2)) {
                case 1:
                    D_8008DE9E = PSX_sfxPlayR(1, 0, 60, 0, 50, 50);
                    break;
                case 2:
                    D_8008DE9E = PSX_sfxPlayR(1, 1, 60, 0, 50, 50);
                    break;
                }
            }
        }
        if (goToSeq(actor, 34, 33, 0) > 3) {
            if (D_8008DE9C) {
                PSX_sfxStop(D_8008DE9C);
                D_8008DE9C = 0;
            }
            D_8008DEB4++;
            switch (D_8008DEB4) {
            case 10:
                func_8002B000(6, 20);
                break;
            case 29:
                D_8008DEA2 = 1;
                break;
            case 30:
                D_8008DEE8 = 0;
                roomSwitch(D_8008DA88->level, 1);
                D_8008DEDC = 0;
                break;
            }
        }
        break;
    case 12:
        actor->u.eliza.caught = 1;
        if (!D_8008DE98) {
            D_8008DE9C = PSX_sfxPlayR(0, 3, 57, 0, 50, 50);
            D_8008DE98 = 1;
            if (!PSX_sfxIsPlaying(D_8008DE9E) && !xaIsPlaying()) {
                switch (RTA_random(1, 2)) {
                case 1:
                    D_8008DE9E = PSX_sfxPlayR(1, 0, 60, 0, 50, 50);
                    break;
                case 2:
                    D_8008DE9E = PSX_sfxPlayR(1, 1, 60, 0, 50, 50);
                    break;
                }
            }
        }
        if (goToSeq(actor, 34, -1, 0) > 3) {
            if (D_8008DE9C) {
                PSX_sfxStop(D_8008DE9C);
                D_8008DE9C = 0;
            }
            D_8008DEB4++;
            switch (D_8008DEB4) {
            case 10:
                func_8002B000(6, 20);
                break;
            case 29:
                D_8008DEA2 = 1;
                break;
            case 30:
                D_8008DEE8 = 0;
                roomSwitch(D_8008DA88->level, 1);
                D_8008DEDC = 0;
                break;
            }
        }
        break;
    case 2:
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        D_8008DEB6 = 0;
        if (D_8008DEB0) {
            if (D_8008DEB0->u.log.sunk == 1) {
                if (!actor->u.eliza.hasFish) {
                    actor->seq = 12;
                    goToSeq(actor, 34, -1, 0);
                    break;
                } else {
                    actor->seq = 13;
                    goToSeq(actor, 0, -1, 0);
                    D_8008DECC->response(3, D_8008DECC);
                    PSX_sfxPlayR(0, 2, 54, 0, 100, 100);
                    func_800178E4(0, 8, 2);
                    D_8008DEA0 = 1;
                }
            }
        } else if (D_8008DEAC == 0) {
            actor->pos.z = D_801F9F80.z;
        }
        if (distance > 1500 && actor->seq != 13) {
            if (actor->heading == 1024 || actor->heading == 3072) {
                if (!D_8008DEB0) {
                    goToSeq(actor, 1, -1, 0);
                    actor->seq = 2;
                } else if (checkCanWalk(actor) == 1) {
                    goToSeq(actor, 32, -1, 0);
                    actor->pos.z = D_8008DEB0->pos.z;
                    actor->seq = 2;
                } else {
                    goToSeq(actor, 0, -1, 0);
                    actor->pos.z = D_8008DEB0->pos.z;
                    actor->seq = 1;
                }
            } else {
                goToSeq(actor, 0, -1, 0);
                actor->seq = 1;
            }
        } else if (actor->seq != 13) {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    case 4:
        actor->flags |= 0x800;
        if (goToSeq(actor, 0, -1, 0)) {
            actor->flags &= ~0x800;
            actor->seq = 1;
        }
        break;
    case 8:
        actor->flags |= 0x20;
        if (D_8008DE9C) {
            PSX_sfxStop(D_8008DE9C);
            D_8008DE9C = 0;
        }
        D_8008DEB4++;
        switch (D_8008DEB4) {
        case 10:
            func_8002B000(6, 20);
            break;
        case 29:
            D_8008DEA2 = 1;
            break;
        case 30:
            D_8008DEE8 = 0;
            D_8008DEDC = 0;
            roomSwitch(D_8008DA88->level, 1);
            break;
        }
        break;
    case 10:
        goToSeq(actor, 1, -1, 0);
        actor->heading = 2048;
        if (abs(actor->pos.z - D_8008DEB8->pos.z) < 30) {
            goToSeq(actor, 0, -1, 0);
            actor->seq = 1;
            actor->pos.z = D_8008DEB8->pos.z;
            D_801F9F80.z = actor->pos.z;
            D_8008DEAC = 0;
        }
        break;
    case 11:
        if (actor->frame == 6) {
            actor->u.eliza.fish->response(6, actor->u.eliza.fish);
            actor->u.eliza.hasFish = 1;
            if (!xaIsPlaying() && !PSX_sfxIsPlaying(D_8008DE9E)) {
                switch (RTA_random(0, 3)) {
                case 0:
                    D_8008DE9E = PSX_sfxPlayR(1, 4, 60, 0, 50, 50);
                    break;
                case 1:
                    D_8008DE9E = PSX_sfxPlayR(1, 6, 60, 0, 50, 50);
                    break;
                case 2:
                    D_8008DE9E = PSX_sfxPlayR(1, 5, 60, 0, 50, 50);
                    break;
                case 3:
                    break;
                }
            }
        }
        if (goToSeq(actor, 37, -1, 0) > 1) {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    case 13:
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        if (!PSX_sfxIsPlaying(D_8008DE9E)) {
            switch (RTA_random(0, 5)) {
            case 0:
                D_8008DE9E = PSX_sfxPlayR(1, 7, 60, 0, 50, 50);
                break;
            case 1:
                D_8008DE9E = PSX_sfxPlayR(1, 8, 60, 0, 50, 50);
                break;
            case 2:
                D_8008DE9E = PSX_sfxPlayR(1, 9, 60, 0, 50, 50);
                break;
            case 3:
                D_8008DE9E = PSX_sfxPlayR(1, 10, 60, 0, 50, 50);
                break;
            case 4:
                D_8008DE9E = PSX_sfxPlayR(1, 11, 60, 0, 50, 50);
                break;
            case 5:
                D_8008DE9E = PSX_sfxPlayR(1, 12, 60, 0, 50, 50);
                break;
            }
        }
        if (D_8008DEAC == 0) {
            actor->pos.z = D_8008DECC->pos.z;
        }
        if (buttons & 0x400) {
            if (actor->heading == 0 || actor->heading == 2048) {
                if (!(actor->heading == 0 && D_8008DEAC == 0)) {
                    actor->seq = 5;
                    goToSeq(actor, 6, -1, 0);
                    actor->u.eliza.hasFish = 0;
                    D_8008DECC->response(7, D_8008DECC);
                    D_8008DEA0 = 0;
                }
            }
        } else if (goToSeq(actor, 7, 38, 0) > 1) {
            actor->seq = 14;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    case 14:
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        if (!D_8008DEB6) {
            goToSeq(actor, 0, -1, 0);
        } else {
            goToSeq(actor, 0, 7, 0);
        }
        if (D_8008DEAC == 0) {
            actor->pos.z = D_8008DECC->pos.z;
        }
        if (buttons & 0x400) {
            if (actor->heading == 0 || actor->heading == 2048) {
                if (!(actor->heading == 0 && D_8008DEAC == 0)) {
                    actor->seq = 5;
                    goToSeq(actor, 6, -1, 0);
                    actor->u.eliza.hasFish = 0;
                    D_8008DECC->response(7, D_8008DECC);
                    D_8008DEA0 = 0;
                }
            }
        }
        break;
    case 15:
        goToSeq(actor, 0, 7, 0);
        actor->pos = D_8008DECC->pos;
        break;
    case 17:
        goToSeq(actor, 0, 7, 0);
        if (!xaIsPlaying()) {
            D_8008DEB4++;
        }
        if (D_8008DE9C) {
            PSX_sfxStop(D_8008DE9C);
            D_8008DE9C = 0;
        }
        switch (D_8008DEB4) {
        case 1:
            func_80027C7C(44, 2);
            break;
        case 10:
            func_8002B000(6, 20);
            break;
        case 29:
            D_8008DEA2 = 1;
            break;
        case 30:
            D_8008DEE8 = 0;
            D_8008DA88->unk04 = 1;
            roomSwitch(44, 1);
            break;
        }
        break;
    }

    D_801F9F8C = actor->pos;
    if (actor->seq != 5 && actor->seq != 15 && actor->seq != 16) {
        moveElizaRaven(actor);
    }
    walk(actor);
    stopElizaRaven(actor);
    if ((D_8008DEAC == 0 || D_8008DEAC == 5) && checkInWater(actor) == 1) {
        actor->pos.x = D_8008DE94;
    }
    if (D_8008DEB0) {
        if (D_8008DEB0->u.log.wrapped == 1 && actor->seq != 8) {
            actor->flags |= 0x20;
            if (actor->seq != 7 && actor->seq != 12 && actor->seq != 16) {
                actor->seq = 8;
                actor->u.eliza.time = getTime();
                actor->flags |= 0x20;
                if (!D_8008DEA1) {
                    D_8008DEA1 = 1;
                    PSX_sfxPlayR(0, 0, 55, 0, 100, 100);
                }
            }
        }
    } else if (actor->pos.x > D_8008DEDC->pos.x || actor->pos.x < D_8008DEE0->pos.x) {
        if (D_8008DEAC == 0 || D_8008DEAC == 5) {
            actor->pos.x = D_8008DE94;
        } else if (actor->seq != 8 && actor->seq != 7 && actor->seq != 12 && actor->seq != 16) {
            actor->seq = 8;
            actor->u.eliza.time = getTime();
            if (!D_8008DEA1) {
                D_8008DEA1 = 1;
                PSX_sfxPlayR(0, 0, 55, 0, 100, 100);
            }
        }
    }
    if (actor->u.eliza.hasFish == 1) {
        D_8008DEA8 = findSprite(0, "fishicon");
        D_8008DEA8->x = 24;
        D_8008DEA8->y = 16;
        D_8008DEA8->red = 127;
        D_8008DEA8->green = 127;
        D_8008DEA8->blue = 127;
        D_8008DEA8->unk42 = 0;
        D_8008DEA8->unk43 = 0;
        D_8008DEA8->unk3C = 0;
        renderSprite(D_8008DEA8);
    }
}

/* Is there more log ahead of her? Only sideways counts. */
int checkCanWalk(Actor *actor)
{
    int offset;

    offset = actor->pos.x - D_8008DEB0->pos.x;
    if (offset >= 450 && actor->heading == 1024) {
        return 0;
    }
    if (offset <= -450 && actor->heading == 3072) {
        return 0;
    }
    if (actor->heading == 0 || actor->heading == 2048) {
        return 0;
    }
    return 1;
}

/* The log she has landed on, if any. */
Actor *checkLanding(Actor *actor)
{
    Actor *log;

    if (D_8008DEAC == 0 || D_8008DEAC == 5) {
        return 0;
    }
    for (log = findCharacter(0, "log"); log; log = findCharacter(log, "log")) {
        if (D_8008DEAC - 1 == log->u.log.row) {
            if (abs(actor->pos.x - log->pos.x) <= 450) {
                D_8008DEBC = 1;
                return log;
            }
        }
    }
    for (log = findCharacter(0, "iceberg"); log; log = findCharacter(log, "iceberg")) {
        if (D_8008DEAC - 1 == log->u.log.row) {
            if (abs(actor->pos.x - log->pos.x) <= 450) {
                D_8008DEBC = 1;
                return log;
            }
        }
    }
    D_8008DEBC = 0;
    return 0;
}

int checkInWater(Actor *actor)
{
    char name[] = "water";
    Volume *volume;

    for (volume = findVolume(0, 4, name); volume; volume = findVolume(volume, 4, name)) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            return 1;
        }
    }
    return 0;
}

/* Carry her along with the log. */
void moveElizaRaven(Actor *actor)
{
    if (D_8008DEB0) {
        actor->pos.x += D_8008DEB0->u.log.speed;
    } else if (actor->seq == 7 || actor->seq == 13 || actor->seq == 14) {
        actor->pos.x += findLogInRow()->u.log.speed;
    }
}

/* Keep her from walking off the ends of the log. */
void stopElizaRaven(Actor *actor)
{
    int offset;

    if (D_8008DEB0) {
        offset = actor->pos.x - D_8008DEB0->pos.x;
        if (offset > 450 && actor->heading == 1024) {
            actor->pos.x = D_8008DEB0->pos.x + 450;
            goToSeq(actor, 0, -1, 0);
        } else if (offset < -450 && actor->heading == 3072) {
            goToSeq(actor, 0, -1, 0);
            actor->pos.x = D_8008DEB0->pos.x - 450;
        }
    }
}

void elizaRavenExit(void)
{
    PSX_weatherSnowFree();
    D_8008D9A4 = 0;
}

/* The first log in Eliza's row, not the nearest. They all go at the same speed. */
Actor *findLogInRow(void)
{
    Actor *log;

    if (D_8008DEAC == 0 || D_8008DEAC == 5) {
        return 0;
    }
    for (log = findCharacter(0, "log"); log; log = findCharacter(log, "log")) {
        if (D_8008DEAC - 1 == log->u.log.row) {
            return log;
        }
    }
    for (log = findCharacter(0, "iceberg"); log; log = findCharacter(log, "iceberg")) {
        if (D_8008DEAC - 1 == log->u.log.row) {
            return log;
        }
    }
    return 0;
}
