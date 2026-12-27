/* Eliza, the player's character in "The Nightwalkers", with the gems, the path from
   room to room and the monkeys she has to tag. */

#include "night/night.h"

typedef struct Sprite {
    char unk00[0x3C];
    unsigned char unk3C;
    char unk3D;
    short x;               /* 0x3E */
    short y;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char red;     /* 0x44 */
    unsigned char green;
    unsigned char blue;
} Sprite;

extern int RTA_random(int min, int max);
extern int readJoystick(int pad);
extern int RTA_getVirtualButtons(int pad);
extern void RTA_getVirtualAxis(int pad, int *x, int *y);
extern void RTA_assignDefaultTrans(int a, int b);
extern void RTA_setAnalogOverideLeft(int a);
extern void turnLayerOff(int group, int layer);
extern void setRoomCam(int camera);
extern void roomSwitch(signed char room, unsigned char a);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern int abs(int a);
extern void xaTest(int file, int channel, int seconds);
extern int xaIsPlaying(void);
extern void xaStop(void);
extern void xaStopNow(void);
extern void func_800178E4(int a, int b, int c);   /* shakes the controller */
extern void func_80027C7C(int a, int b);
extern void func_8002AE70(int a, int b);
extern void func_8002B000(int a, int b);          /* probably fades the picture out */
extern Sprite *findSprite(Sprite *after, char *name);
extern void renderSprite(Sprite *sprite);

extern short D_8008D8A4;
extern int D_8008D908;            /* how she got on the vine: 0 at the bottom, 1 at the top, -1 is not on one */
extern int D_8008D90C;            /* last line for tagging */
extern int D_8008D918;            /* last line for a gem */
extern int D_8008DAB0;
extern int D_8008DCEC;            /* how many moves she has climbed from there */
extern int D_8008DCF0;            /* the sound before the opening scene has been stopped */
extern int D_8008DCF4;            /* only ever set to 0 */
extern unsigned short D_8008DCF8; /* last line while walking, in the second part */
extern unsigned short D_8008DCFA; /* the same in the first part */
extern short D_8008DCFC;          /* voice of the last line */
extern signed char D_8008DCFE;    /* frames after the opening scene, up to 5 */
extern unsigned char D_8008DD04;  /* she has shouted at being caught */
extern short D_8008DD08;          /* frames left of the gem in use */
extern unsigned char D_8008DD10;  /* the room, but nothing reads it */
extern Actor *D_8008DD14;         /* who sent her message 6, but nothing sets it */
extern unsigned char D_8008DD18;  /* seq to go back to after tagging */
extern Sprite *D_8008DD1C;        /* the gem icon */
extern int D_8008DD20;            /* frames into leaving the level */
extern signed char D_8008DD24;    /* monkeys left to tag in this room */
extern Marker *D_8008DD28;        /* she runs to the next room from here */
extern Marker *D_8008DD2C;        /* to here */
extern unsigned char D_8008DD30;  /* room that nightLockVolume shuts */

int nearGem(Actor *actor);
Actor *checkForMonkey(Actor *actor);
void nightUnlockVolume(Actor *actor);
int nightCheckWin(Actor *actor);
void nightLockVolume(Actor *actor);
int nightCheckSkipAnim(int buttons);
void ElizaSeeTalk(void);

void elizaNightInit(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x10001000;
    actor->u.eliza.unkA4 = 0;
    RTA_assignDefaultTrans(0, 1);
    RTA_setAnalogOverideLeft(0);
    D_8008DD10 = 0;
    D_8008DD0C = actor;
    D_8008DD0A = 0;
    D_8008DD08 = 0;
    D_8008DD04 = 0;
    D_8008DD00 = 0;
}

/* 8 is a nightwalker catching her. Nothing here sends 6, which has her answer a monkey. */
void elizaNightResponse(int message, Actor *actor)
{
    if (message == 6) {
        if (!actor->u.eliza.tagging) {
            D_8008DD18 = actor->seq;
            actor->u.eliza.tagging = D_8008DD14;
            actor->seq = 9;
        }
    } else if (message == 8) {
        func_800178E4(0, 8, 1);
        if (xaIsPlaying()) {
            xaStopNow();
        }
        if (!PSX_sfxIsPlaying(D_8008DCFC) && !D_8008DD04 && !xaIsPlaying()) {
            D_8008DD04 = 1;
            D_8008DCFC = PSX_sfxPlayR(1, 4, 60, 0, 80, 80);
        }
        actor->seq = 10;
    }
}

/* seq 0 is starting, 1 standing, 2 walking, 6 climbing, 7 getting off the vine, 8 running to the next room,
   9 tagging a monkey, 10 caught, 11 having won, 12 and 13 the opening scene. Nothing sets 5 or 13. */
void elizaNightAI(Actor *actor)
{
    int x;
    int z;
    Vector target;
    int buttons;
    short distance;
    short yaw;
    short turn;
    unsigned char inDown;
    unsigned char inUp;
    unsigned short line;
    int say;
    int i;
    Actor *monkey;

    readJoystick(0);
    if (D_8008DA88->unk03 == 13) {
        actor->flags |= 0x20;
    } else {
        actor->flags &= ~0x20;
    }
    z = 0;
    x = 0;
    RTA_getVirtualAxis(1, &x, &z);
    buttons = RTA_getVirtualButtons(1);
    if (buttons & 1) {
        if (buttons & 2) {
            z = -2896;
            x = 2896;
        } else if (buttons & 8) {
            z = -2896;
            x = -2896;
        } else {
            z = -4096;
            x = 0;
        }
    } else if (buttons & 4) {
        if (buttons & 2) {
            z = 2896;
            x = 2896;
        } else if (buttons & 8) {
            z = 2896;
            x = -2896;
        } else {
            z = 4096;
            x = 0;
        }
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
    if (D_8008DD00 == 1) {
        D_8008DD00 = 0;
    }
    if (D_8008DD28 && actor->seq != 8 && findDistance(&actor->pos, &D_8008DD28->pos) < 300) {
        turn = RTA_getYawToTargetNight(&actor->pos, &D_8008DD2C->pos);
        if (turn < 0 && turn > -2048) {
            actor->heading = 1024;
        } else {
            actor->heading = 3072;
        }
        actor->seq = 8;
    }
    D_8008DD10 = D_8008DA88->unk03;
    nearGem(actor);
    if (D_8008DA88->unk03 >= 9 && D_8008DA88->unk03 <= 12) {
        if (!actor->u.eliza.tagging && (buttons & 0x400) && D_8008DCFE >= 5) {
            monkey = checkForMonkey(actor);
            if (monkey) {
                D_8008DD18 = actor->seq;
                actor->u.eliza.tagging = monkey;
                actor->seq = 9;
                D_8008DD24--;
                if (D_8008DD24 <= 0) {
                    nightUnlockVolume(actor);
                }
            }
        }
    } else if (actor->u.eliza.gems && !D_8008DD0A) {
        if (buttons & 0x400) {
            PSX_sfxPlayR(0, 1, 60, 0, 80, 80);
            func_8002AE70(2, 10);
            D_8008DD0A = 1;
            D_8008DD08 = 200;
            actor->u.eliza.gems--;
        }
    } else if (D_8008DD0A == 1) {
        D_8008DD08--;
        if (D_8008DD08 < 0) {
            D_8008DD08 = 0;
            D_8008DD0A = 0;
        }
    }
    if (nightCheckWin(actor)) {
        actor->seq = 11;
        goToSeq(actor, 0, -1, 0);
    }
    if (D_8008DCE6 == 1 && D_8008DCFE < 5) {
        D_8008DCFE++;
    }

    switch (actor->seq) {
    case 0:
        actor->u.eliza.hand = 1;
        turnLayerOff(1, 1);
        turnLayerOff(2, 1);
        turnLayerOff(3, 1);
        turnLayerOff(4, 1);
        actor->u.eliza.gems = 0;
        D_8008DD20 = 0;
        if (D_8008DA88->level == 34) {
            setRoomCam(12);
            func_8002AE70(5, 10);
            actor->heading = 3072;
            D_8008DD30 = 12;
            nightLockVolume(actor);
            D_8008DD24 = 6;
            if (!D_8008DA88->unk24) {
                actor->seq = 12;
                D_8008D8A4 = 0;
                break;
            }
            D_8008DCE6 = 1;
        } else {
            D_8008DD30 = 1;
            nightLockVolume(actor);
        }
        actor->seq = 1;
    case 1:
        goToSeq(actor, 0, -1, 0);
        inDown = checkInDown(actor);
        inUp = checkInUp(actor);
        if (distance > 1501) {
            if (inDown) {
                if ((buttons & 2) || (buttons & 8)) {
                    if (buttons & 2) {
                        actor->heading = 1024;
                    } else {
                        actor->heading = 3072;
                    }
                    actor->seq = 2;
                    goToSeq(actor, 2, -1, 0);
                } else if ((buttons & 4) || (buttons & 1)) {
                    if (buttons & 4) {
                        actor->heading = 0;
                    } else {
                        actor->heading = 2048;
                    }
                    actor->seq = 6;
                    goToSeq(actor, 2, -1, 0);
                }
            }
            if (inUp) {
                if ((buttons & 2) || (buttons & 8)) {
                    if (buttons & 2) {
                        actor->heading = 1024;
                    } else {
                        actor->heading = 3072;
                    }
                    actor->seq = 2;
                    goToSeq(actor, 2, -1, 0);
                } else if ((buttons & 1) || (buttons & 4)) {
                    if (buttons & 1) {
                        actor->heading = 2048;
                    } else {
                        actor->heading = 0;
                    }
                    actor->seq = 6;
                    goToSeq(actor, 2, -1, 0);
                }
            }
            if (!inUp && !inDown) {
                if ((buttons & 2) || (buttons & 8)) {
                    actor->seq = 2;
                    goToSeq(actor, 2, -1, 0);
                    if (buttons & 2) {
                        actor->heading = 1024;
                    } else {
                        actor->heading = 3072;
                    }
                } else if ((buttons & 1) || (buttons & 4)) {
                    actor->seq = 2;
                    goToSeq(actor, 2, -1, 0);
                    if (buttons & 1) {
                        actor->heading = 2048;
                    } else {
                        actor->heading = 0;
                    }
                }
            }
        } else if (distance > 0) {
            actor->heading += yaw;
            actor->heading &= 0xFFF;
        }
        break;
    case 9:
        if (D_8008DD24 == 2 && !PSX_sfxIsPlaying(D_8008DCFC) && !xaIsPlaying()) {
            if (!RTA_random(0, 1)) {
                xaTest(3, 11, 3);
            } else if (RTA_random(0, 1) == 1) {
                xaTest(3, 12, 3);
            }
        } else if (D_8008DD24 == 1 && !PSX_sfxIsPlaying(D_8008DCFC) && !xaIsPlaying()) {
            if (!RTA_random(0, 1)) {
                xaTest(3, 13, 3);
            } else if (RTA_random(0, 1) == 1) {
                xaTest(3, 14, 3);
            }
        } else if (!PSX_sfxIsPlaying(D_8008DCFC) && !xaIsPlaying()) {
            say = RTA_random(0, 4);
            func_800178E4(0, 8, 2);
            if (say != D_8008D90C) {
                switch (say) {
                case 0:
                    D_8008DCFC = PSX_sfxPlayR(1, 5, 60, 0, 80, 80);
                    D_8008D90C = 0;
                    break;
                case 1:
                    D_8008DCFC = PSX_sfxPlayR(1, 6, 60, 0, 80, 80);
                    D_8008D90C = 1;
                    break;
                case 2:
                    D_8008DCFC = PSX_sfxPlayR(1, 7, 60, 0, 80, 80);
                    D_8008D90C = 2;
                    break;
                case 3:
                    D_8008DCFC = PSX_sfxPlayR(1, 8, 60, 0, 80, 80);
                    D_8008D90C = 3;
                    break;
                case 4:
                    D_8008DCFC = PSX_sfxPlayR(1, 9, 60, 0, 80, 80);
                    D_8008D90C = 4;
                    break;
                }
            }
        }
        if (actor->move == 42) {
            if (goToSeq(actor, 42, -1, 0) > 1) {
                goToSeq(actor, 70, -1, 0);
                actor->u.eliza.hand = 1;
                if (D_8008D908 == 0) {
                    D_8008DCEC++;
                } else {
                    D_8008DCEC--;
                }
            }
        } else if (actor->move == 43) {
            if (goToSeq(actor, 43, -1, 0) > 1) {
                goToSeq(actor, 70, -1, 0);
                actor->u.eliza.hand = 0;
                if (D_8008D908 == 0) {
                    D_8008DCEC++;
                } else {
                    D_8008DCEC--;
                }
            }
        } else if (actor->move == 45) {
            if (goToSeq(actor, 45, -1, 0) > 1) {
                goToSeq(actor, 70, -1, 0);
                actor->u.eliza.hand = 1;
                if (D_8008D908 == 1) {
                    D_8008DCEC++;
                } else {
                    D_8008DCEC--;
                }
            }
        } else if (actor->move == 46) {
            if (goToSeq(actor, 46, -1, 0) > 1) {
                goToSeq(actor, 70, -1, 0);
                actor->u.eliza.hand = 0;
                if (D_8008D908 == 1) {
                    D_8008DCEC++;
                } else {
                    D_8008DCEC--;
                }
            }
        } else if (goToSeq(actor, 70, -1, 0) > 1) {
            actor->u.eliza.tagging->response(6, actor->u.eliza.tagging);
            actor->seq = D_8008DD18;
            actor->u.eliza.tagging = 0;
        }
        break;
    case 2:
        if (D_8008DA88->level == 33 && !xaIsPlaying() && !PSX_sfxIsPlaying(D_8008DCFC)) {
            while (D_8008DCFA == line) {
                line = RTA_random(0, 2000);
            }
            switch (line) {
            case 0:
                xaTest(3, 5, 2);
                D_8008DCFA = 0;
                break;
            case 1:
                xaTest(3, 6, 2);
                D_8008DCFA = 1;
                break;
            case 2:
                xaTest(3, 7, 3);
                D_8008DCFA = 2;
                break;
            case 3:
                xaTest(3, 8, 5);
                D_8008DCFA = 3;
                break;
            case 4:
                xaTest(3, 9, 4);
                D_8008DCFA = 4;
                break;
            case 5:
                xaTest(3, 10, 3);
                D_8008DCFA = 5;
                break;
            case 6:
                xaTest(3, 17, 2);
                D_8008DCFA = 6;
                break;
            case 7:
                xaTest(3, 18, 3);
                D_8008DCFA = 7;
                break;
            case 8:
                xaTest(3, 21, 3);
                D_8008DCFA = 8;
                break;
            case 9:
                xaTest(3, 19, 4);
                D_8008DCFA = 9;
                break;
            case 10:
                xaTest(3, 20, 4);
                D_8008DCFA = 10;
                break;
            case 11:
                xaTest(3, 28, 4);
                D_8008DCFA = 11;
                break;
            case 12:
                if (!actor->u.eliza.gems) {
                    xaTest(3, 26, 5);
                    D_8008DCFA = 12;
                }
                break;
            case 13:
                xaTest(3, 25, 6);
                D_8008DCFA = 13;
                break;
            case 14:
                xaTest(3, 27, 5);
                D_8008DCFA = 14;
                break;
            }
        } else if (D_8008DA88->level == 34 && !xaIsPlaying() && !PSX_sfxIsPlaying(D_8008DCFC)) {
            while (D_8008DCF8 == line) {
                line = RTA_random(0, 1000);
            }
            switch (line) {
            case 0:
                xaTest(4, 8, 2);
                D_8008DCF8 = 0;
                break;
            case 1:
                xaTest(4, 7, 2);
                D_8008DCF8 = 1;
                break;
            case 2:
                xaTest(4, 6, 2);
                D_8008DCF8 = 2;
                break;
            }
        }
        goToSeq(actor, 2, -1, 0);
        if (distance > 1500) {
            inDown = checkInDown(actor);
            inUp = checkInUp(actor);
            if (!inUp && !inDown) {
                if (buttons & 2) {
                    actor->heading = 1024;
                } else if (buttons & 8) {
                    actor->heading = 3072;
                } else if (buttons & 1) {
                    actor->heading = 2048;
                } else if (buttons & 4) {
                    actor->heading = 0;
                } else {
                    actor->seq = 1;
                    goToSeq(actor, 1, -1, 0);
                }
            } else {
                if ((buttons & 2) || (buttons & 8)) {
                    if (buttons & 2) {
                        actor->heading = 1024;
                    } else {
                        actor->heading = 3072;
                    }
                    actor->seq = 2;
                    goToSeq(actor, 2, -1, 0);
                } else if ((buttons & 1) || (buttons & 4)) {
                    if (buttons & 1) {
                        actor->heading = 2048;
                    } else {
                        actor->heading = 0;
                    }
                    actor->seq = 6;
                    goToSeq(actor, 2, -1, 0);
                }
            }
        } else {
            actor->seq = 1;
        }
        break;
    case 8:
        goToSeq(actor, 2, -1, 0);
        if (abs(actor->pos.x - D_8008DD2C->pos.x) < 100) {
            D_8008DD30 = D_8008DA88->unk03;
            actor->seq = 1;
            D_8008DD2C = 0;
            D_8008DD28 = 0;
            nightLockVolume(actor);
            switch (D_8008DA88->unk03) {
            case 9:
                D_8008DD24 = 5;
                break;
            case 10:
                D_8008DD24 = 5;
                break;
            case 11:
                D_8008DD24 = 5;
                break;
            case 12:
                D_8008DD24 = 6;
                break;
            }
        }
        break;
    case 6:
        inDown = checkInDown(actor);
        inUp = checkInUp(actor);
        if (inUp || inDown) {
            if (actor->heading == 2048 && D_8008D908 == 1 && D_8008DCEC == 0) {
                actor->flags &= ~0x2000;
                actor->flags &= ~0x80000;
                goToSeq(actor, 2, -1, 0);
                D_8008DCF4 = 0;
                actor->seq = 7;
                break;
            }
            if (actor->heading == 0 && D_8008D908 == 0 && D_8008DCEC == 0) {
                actor->flags &= ~0x2000;
                actor->flags &= ~0x80000;
                goToSeq(actor, 2, -1, 0);
                D_8008DCF4 = 0;
                actor->seq = 7;
                break;
            }
            if (D_8008DCEC >= 5) {
                actor->flags &= ~0x2000;
                actor->flags &= ~0x80000;
                goToSeq(actor, 2, -1, 0);
                D_8008DCF4 = 0;
                actor->seq = 7;
                break;
            }
        }
        if (inDown) {
            if (D_8008DCEC) {
                actor->seq = 7;
                goToSeq(actor, 2, -1, 0);
                actor->flags &= ~0x2000;
                actor->flags &= ~0x80000;
                break;
            }
            if ((buttons & 2) || (buttons & 8)) {
                if (buttons & 2) {
                    actor->heading = 1024;
                } else {
                    actor->heading = 3072;
                }
                actor->seq = 2;
                goToSeq(actor, 2, -1, 0);
                actor->flags &= ~0x2000;
                actor->flags &= ~0x80000;
                break;
            } else if (buttons & 4) {
                actor->seq = 6;
                actor->heading = 0;
                actor->u.eliza.hand = 1;
                D_8008D908 = 1;
                goToSeq(actor, 2, -1, 0);
                D_8008DCEC = 0;
                break;
            } else if (buttons & 1) {
                actor->seq = 6;
                actor->heading = 2048;
                actor->u.eliza.hand = 1;
                D_8008D908 = 0;
                goToSeq(actor, 2, -1, 0);
                D_8008DCEC = 0;
                break;
            } else {
                goToSeq(actor, 0, -1, 0);
                actor->flags &= ~0x2000;
                actor->flags &= ~0x80000;
            }
        }
        if (inUp) {
            if (D_8008DCEC) {
                actor->seq = 7;
                goToSeq(actor, 2, -1, 0);
                actor->flags &= ~0x2000;
                actor->flags &= ~0x80000;
                break;
            }
            if ((buttons & 2) || (buttons & 8)) {
                if (buttons & 2) {
                    actor->heading = 1024;
                } else {
                    actor->heading = 3072;
                }
                actor->seq = 2;
                goToSeq(actor, 2, -1, 0);
                actor->flags &= ~0x2000;
                actor->flags &= ~0x80000;
                break;
            } else if (buttons & 1) {
                actor->heading = 2048;
                actor->seq = 6;
                actor->u.eliza.hand = 1;
                D_8008D908 = 0;
                goToSeq(actor, 2, -1, 0);
                D_8008DCEC = 0;
                break;
            } else if (buttons & 4) {
                actor->heading = 0;
                actor->seq = 6;
                actor->u.eliza.hand = 1;
                D_8008D908 = 1;
                goToSeq(actor, 2, -1, 0);
                D_8008DCEC = 0;
                break;
            } else {
                goToSeq(actor, 0, -1, 0);
                actor->flags &= ~0x2000;
                actor->flags &= ~0x80000;
            }
        }
        if (!inDown && !inUp) {
            if (!(buttons & 1) && !(buttons & 4)) {
                if (actor->heading == 0) {
                    if (actor->move != 45 && actor->move != 46 && actor->move != 44) {
                        goToSeq(actor, 45, -1, 0);
                    }
                    if (actor->move == 44) {
                        if (goToSeq(actor, 44, -1, 1) < 3 && actor->frame == 0) {
                            if (D_8008D908 == 1) {
                                D_8008DCEC++;
                            } else {
                                D_8008DCEC--;
                            }
                        }
                    } else {
                        goToSeq(actor, 44, -1, 1);
                    }
                } else {
                    if (actor->move != 42 && actor->move != 43 && actor->move != 41) {
                        goToSeq(actor, 42, -1, 0);
                    }
                    if (actor->move == 41) {
                        if (goToSeq(actor, 41, -1, 1) < 3 && actor->frame == 0) {
                            if (D_8008D908 == 0) {
                                D_8008DCEC++;
                            } else {
                                D_8008DCEC--;
                            }
                        }
                    } else {
                        goToSeq(actor, 41, -1, 1);
                    }
                }
            } else if (buttons & 4) {
                actor->flags |= 0x2000;
                actor->flags |= 0x80000;
                if (actor->move == 42) {
                    if (goToSeq(actor, 42, -1, 0) > 1) {
                        goToSeq(actor, 45, -1, 0);
                        actor->u.eliza.hand = 1;
                        if (D_8008D908 == 0) {
                            D_8008DCEC++;
                        } else {
                            D_8008DCEC--;
                        }
                    }
                } else if (actor->move == 43) {
                    if (goToSeq(actor, 43, -1, 0) > 1) {
                        goToSeq(actor, 46, -1, 0);
                        actor->u.eliza.hand = 0;
                        if (D_8008D908 == 0) {
                            D_8008DCEC++;
                        } else {
                            D_8008DCEC--;
                        }
                    }
                } else if (actor->u.eliza.hand == 1) {
                    actor->heading = 0;
                    if (goToSeq(actor, 45, -1, 0) > 1) {
                        actor->u.eliza.hand = 0;
                        goToSeq(actor, 46, -1, 0);
                        if (D_8008D908 == 1) {
                            D_8008DCEC++;
                        } else {
                            D_8008DCEC--;
                        }
                    }
                } else {
                    actor->heading = 0;
                    if (goToSeq(actor, 46, -1, 0) > 1) {
                        actor->u.eliza.hand = 1;
                        goToSeq(actor, 45, -1, 0);
                        if (D_8008D908 == 1) {
                            D_8008DCEC++;
                        } else {
                            D_8008DCEC--;
                        }
                    }
                }
            } else {
                actor->flags |= 0x2000;
                actor->flags |= 0x80000;
                if (actor->move == 45) {
                    if (goToSeq(actor, 45, -1, 0) > 1) {
                        goToSeq(actor, 42, -1, 0);
                        actor->u.eliza.hand = 1;
                        if (D_8008D908 == 1) {
                            D_8008DCEC++;
                        } else {
                            D_8008DCEC--;
                        }
                    }
                } else if (actor->move == 46) {
                    if (goToSeq(actor, 46, -1, 0) > 1) {
                        goToSeq(actor, 43, -1, 0);
                        actor->u.eliza.hand = 0;
                        if (D_8008D908 == 1) {
                            D_8008DCEC++;
                        } else {
                            D_8008DCEC--;
                        }
                    }
                } else if (actor->u.eliza.hand == 1) {
                    actor->heading = 2048;
                    if (goToSeq(actor, 42, -1, 0) > 1) {
                        actor->u.eliza.hand = 0;
                        goToSeq(actor, 43, -1, 0);
                        if (D_8008D908 == 0) {
                            D_8008DCEC++;
                        } else {
                            D_8008DCEC--;
                        }
                    }
                } else {
                    actor->heading = 2048;
                    if (goToSeq(actor, 43, -1, 0) > 1) {
                        if (D_8008D908 == 0) {
                            D_8008DCEC++;
                        } else {
                            D_8008DCEC--;
                        }
                        actor->u.eliza.hand = 1;
                        goToSeq(actor, 42, -1, 0);
                    }
                }
            }
        }
        break;
    case 7:
        if (buttons & 0xF) {
            actor->seq = 2;
            goToSeq(actor, 2, -1, 0);
        } else {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
        }
        D_8008DCEC = 0;
        D_8008DCF4 = 0;
        D_8008D908 = -1;
        break;
    case 5:
        if (goToSeq(actor, 0, -1, 0)) {
            actor->seq = 1;
        }
        break;
    case 10:
        goToSeq(actor, 47, -1, 0);
        if (!PSX_sfxIsPlaying(D_8008DCFC)) {
            switch (++D_8008DD20) {
            case 10:
                func_8002B000(6, 20);
                break;
            case 29:
                break;
            case 30:
                D_8008DD0A = 0;
                roomSwitch(D_8008DA88->level, 1);
                break;
            }
        }
        break;
    case 11:
        switch (++D_8008DD20) {
        case 1:
            func_80027C7C(25, 2);
            break;
        case 10:
            func_8002B000(6, 20);
            break;
        case 30:
            D_8008DA88->unk04 = 1;
            roomSwitch(25, 1);
            break;
        }
        break;
    case 12:
        if (!D_8008DCF0 && xaIsPlaying()) {
            xaStopNow();
            D_8008DCF0 = 1;
        }
        if (!xaIsPlaying()) {
            xaTest(4, 31, 17);
        }
        if (goToSeq(actor, 84, -1, 0) > 1) {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
            D_8008DA88->unk24 = 1;
        }
        if (nightCheckSkipAnim(buttons) == 1) {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
            D_8008DCE6 = 1;
            D_8008DA88->unk24 = 1;
            xaStop();
        }
        break;
    case 13:
        if (D_8008DCE7 > 20) {
            actor->seq = 12;
        }
        if (nightCheckSkipAnim(buttons) == 1) {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
            D_8008DCE6 = 1;
            D_8008DA88->unk24 = 1;
            xaStop();
        }
        break;
    }

    D_8008DD1C = findSprite(0, "gemicon");
    if (actor->u.eliza.gems) {
        D_8008DD1C->unk3C = 0;
        for (i = 0; i < actor->u.eliza.gems; i++) {
            D_8008DD1C->x = 24 + i * 32;
            D_8008DD1C->y = 16;
            D_8008DD1C->red = 127;
            D_8008DD1C->green = 127;
            D_8008DD1C->blue = 127;
            D_8008DD1C->unk42 = 0;
            D_8008DD1C->unk43 = 0;
            renderSprite(D_8008DD1C);
        }
    }
    nightWalk(actor);
}

/* Picks up this room's gem if she is near it. Rooms 1 to 4 have the red ones, 8 the green one. */
int nearGem(Actor *actor)
{
    Actor *gem;
    Volume *volume;

    gem = 0;
    switch (D_8008DA88->unk03) {
    case 1:
        gem = findCharacter(0, "gemred");
        break;
    case 2:
        gem = findCharacter(0, "gemred2");
        break;
    case 3:
        gem = findCharacter(0, "gemred3");
        break;
    case 4:
        gem = findCharacter(0, "gemred4");
        break;
    case 8:
        gem = findCharacter(0, "gemgreen");
        break;
    }
    if (gem && !gem->u.gem.taken && findDistance(&actor->pos, &gem->pos) < 200) {
        switch (D_8008DA88->unk03) {
        case 1:
            setRoomCam(5);
            D_8008DD30 = 5;
            D_8008DD28 = findMarker(3000);
            D_8008DD2C = findMarker(2000);
            nightLockVolume(actor);
            ElizaSeeTalk();
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            D_8008DD00 = 1;
            break;
        case 2:
            setRoomCam(6);
            D_8008DD30 = 6;
            D_8008DD28 = findMarker(3001);
            D_8008DD2C = findMarker(2001);
            nightLockVolume(actor);
            ElizaSeeTalk();
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            D_8008DD00 = 1;
            break;
        case 3:
            setRoomCam(7);
            D_8008DD30 = 7;
            D_8008DD28 = findMarker(3002);
            D_8008DD2C = findMarker(2002);
            nightLockVolume(actor);
            ElizaSeeTalk();
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            D_8008DD00 = 1;
            break;
        case 4:
            setRoomCam(8);
            D_8008DD30 = 8;
            findCharacter(0, "gemgreen")->flags &= ~0x20;
            ElizaSeeTalk();
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            D_8008DD00 = 1;
            break;
        case 8:
            func_8002AE70(5, 10);
            roomSwitch(34, 1);
            setRoomCam(12);
            D_8008DD30 = 12;
            findCharacter(0, "gemgreen")->flags |= 0x20;
            volume = findVolume(0, 5, 0);
            ElizaSeeTalk();
            PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
            while (volume) {
                volume->time += 7;
                volume = findVolume(volume, 5, 0);
            }
            D_8008DD0A = 0;
            D_8008DD24 = 6;
            break;
        }
        gem->flags |= 0x20;
        gem->u.gem.taken = 1;
        actor->u.eliza.gems++;
    }
    return 0;
}

/* A howler monkey or Kinka in this room that she faces, can reach and hasn't tagged yet. */
Actor *checkForMonkey(Actor *actor)
{
    Actor *monkey;

    switch (D_8008DA88->unk03) {
    case 9:
        monkey = findCharacter(0, "howler1");
        break;
    case 10:
        monkey = findCharacter(0, "howler2");
        break;
    case 11:
        monkey = findCharacter(0, "howler3");
        break;
    case 12:
        monkey = findCharacter(0, "howler4");
        break;
    }
    while (monkey) {
        if (actor->heading == 1024 || actor->heading == 3072) {
            if (findDistance(&actor->pos, &monkey->pos) < 300
                && abs(RTA_getYawToTarget(actor, &monkey->pos)) < 512 && !monkey->u.walker.tagged) {
                return monkey;
            }
        } else {
            if (findDistance(&actor->pos, &monkey->pos) < 150
                && abs(RTA_getYawToTarget(actor, &monkey->pos)) < 512 && !monkey->u.walker.tagged) {
                return monkey;
            }
        }
        switch (D_8008DA88->unk03) {
        case 9:
            monkey = findCharacter(monkey, "howler1");
            break;
        case 10:
            monkey = findCharacter(monkey, "howler2");
            break;
        case 11:
            monkey = findCharacter(monkey, "howler3");
            break;
        case 12:
            monkey = findCharacter(monkey, "howler4");
            break;
        }
    }
    switch (D_8008DA88->unk03) {
    case 9:
        monkey = findCharacter(0, "kinka1");
        break;
    case 10:
        monkey = findCharacter(0, "kinka2");
        break;
    case 11:
        monkey = findCharacter(0, "kinka3");
        break;
    case 12:
        monkey = findCharacter(0, "kinka4");
        break;
    }
    while (monkey) {
        if (actor->heading == 1024 || actor->heading == 3072) {
            if (findDistance(&actor->pos, &monkey->pos) < 300
                && abs(RTA_getYawToTarget(actor, &monkey->pos)) < 512 && !monkey->u.walker.tagged) {
                return monkey;
            }
        } else {
            if (findDistance(&actor->pos, &monkey->pos) < 150
                && abs(RTA_getYawToTarget(actor, &monkey->pos)) < 512 && !monkey->u.walker.tagged) {
                return monkey;
            }
        }
        switch (D_8008DA88->unk03) {
        case 9:
            monkey = findCharacter(monkey, "kinka1");
            break;
        case 10:
            monkey = findCharacter(monkey, "kinka2");
            break;
        case 11:
            monkey = findCharacter(monkey, "kinka3");
            break;
        case 12:
            monkey = findCharacter(monkey, "kinka4");
            break;
        }
    }
    return 0;
}

/* Opens the way to the next room when all the monkeys here are tagged. */
void nightUnlockVolume(Actor *actor)
{
    switch (D_8008DA88->unk03) {
    case 9:
        D_8008DD24 = 0;
        break;
    case 10:
        findVolume(0, 4, "block1")->unk30 &= ~0x10;
        D_8008DD28 = findMarker(2000);
        D_8008DD2C = findMarker(3000);
        break;
    case 11:
        findVolume(0, 4, "block2")->unk30 &= ~0x10;
        D_8008DD28 = findMarker(2001);
        D_8008DD2C = findMarker(3001);
        break;
    case 12:
        findVolume(0, 4, "block3")->unk30 &= ~0x10;
        D_8008DD28 = findMarker(2002);
        D_8008DD2C = findMarker(3002);
        break;
    }
}

int nightCheckWin(Actor *actor)
{
    char name[] = "win";
    Volume *volume;

    volume = findVolume(0, 4, name);
    if (pointInVolume(&volume->bounds, &actor->pos) && D_8008DA88->unk03 == 9 && D_8008DD24 <= 0) {
        return 1;
    }
    return 0;
}

/* Shuts the ways out of the room in D_8008DD30, and opens the one behind a gem. */
void nightLockVolume(Actor *actor)
{
    switch (D_8008DD30) {
    case 1:
        findVolume(0, 4, "block1")->unk30 |= 0x10;
        /* no break, but 2 shuts block1 as well */
    case 2:
        findVolume(0, 4, "block2")->unk30 |= 0x10;
        findVolume(0, 4, "block1")->unk30 |= 0x10;
        break;
    case 3:
        findVolume(0, 4, "block3")->unk30 |= 0x10;
        findVolume(0, 4, "block2")->unk30 |= 0x10;
        break;
    case 4:
        findVolume(0, 4, "block3")->unk30 |= 0x10;
        break;
    case 5:
        findVolume(0, 4, "block1")->unk30 &= ~0x10;
        break;
    case 6:
        findVolume(0, 4, "block2")->unk30 &= ~0x10;
        findVolume(0, 4, "block1")->unk30 |= 0x10;
        break;
    case 7:
        findVolume(0, 4, "block3")->unk30 &= ~0x10;
        findVolume(0, 4, "block2")->unk30 |= 0x10;
        break;
    case 8:
        findVolume(0, 4, "block3")->unk30 |= 0x10;
        break;
    case 9:
        findVolume(0, 4, "block1")->unk30 |= 0x10;
        break;
    case 10:
        findVolume(0, 4, "block2")->unk30 |= 0x10;
        findVolume(0, 4, "block1")->unk30 |= 0x10;
        break;
    case 11:
        findVolume(0, 4, "block3")->unk30 |= 0x10;
        findVolume(0, 4, "block2")->unk30 |= 0x10;
        break;
    case 12:
        findVolume(0, 4, "block3")->unk30 |= 0x10;
        break;
    default:
        break;
    }
}

/* Whether an actor is at the bottom of a vine. */
int checkInDown(Actor *actor)
{
    char name[] = "down";
    Volume *volume;

    for (volume = findVolume(0, 4, name); volume; volume = findVolume(volume, 4, name)) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            return 1;
        }
    }
    return 0;
}

/* Whether it is at the top. */
int checkInUp(Actor *actor)
{
    char name[] = "up";
    Volume *volume;

    for (volume = findVolume(0, 4, name); volume; volume = findVolume(volume, 4, name)) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            return 1;
        }
    }
    return 0;
}

int nightCheckSkipAnim(int buttons)
{
    if ((buttons & 0x400) || D_8008D8A4 == 1) {
        return 1;
    }
    return 0;
}

void elizaNightExit(void)
{
}

/* What Eliza says when she finds a gem. */
void ElizaSeeTalk(void)
{
    int line;

    line = RTA_random(0, 2);
    if (!PSX_sfxIsPlaying(D_8008DCFC) && line != D_8008D918) {
        switch (line) {
        case 0:
            D_8008DCFC = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
            D_8008D918 = 0;
            break;
        case 1:
            D_8008DCFC = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
            D_8008D918 = 1;
            break;
        case 2:
            D_8008DCFC = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
            D_8008D918 = 2;
            break;
        }
    }
}
