/* Eliza, the player's character in "After the Nile Crocodile". She crosses the river four times,
   jumping from log to log. */

#include "nile/nile.h"

extern void readJoystick(int pad);
extern int RTA_getVirtualButtons(int pad);
extern void RTA_getVirtualAxis(int pad, int *x, int *y);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern void func_80027C7C(int a, int b);
extern void func_8002B000(int a, int b);
extern void roomSwitch(signed char room, unsigned char a);

extern int D_8008DAB0;
extern unsigned char D_8008DDC8;  /* her falling move has started, but nothing uses it */
extern int D_8008DDCC;            /* where she was before this frame, but nothing reads it */
extern short D_8008DDD0;          /* a voice to stop, but nothing sets it */
extern short D_8008DDD4;          /* voice of the splash */
extern short D_8008DDD6;          /* voice of a crocodile she nearly landed on */
extern unsigned char D_8008DDD8;  /* the sound of going off the side has been played */
extern unsigned char D_8008DDD9;  /* the splash has been played */
extern unsigned char D_8008DDDC;  /* the room, but nothing reads it */
extern unsigned short D_8008DDE4; /* frames into leaving the level */
extern Marker *D_8008DDE8;        /* the near bank of the next room */
extern unsigned char D_8008DDEC;  /* she has jumped, but nothing reads it */
extern unsigned char D_8008DDEE;  /* how many times she has crossed, from 1 */
extern unsigned char D_8008DDF0;  /* she landed safely */
extern Vector D_801F9B3C;         /* the near bank, but only its z is used */
extern Vector D_801F9B48;         /* where she was before walking */

Actor *findNileLogInRow(void);
void lockGrassZones(Actor *actor);
int checkForGrassZone(Actor *actor);
int checkNileCanWalk(Actor *actor);
Actor *checkNileLanding(Actor *actor);
int checkNileInWater(Actor *actor);
void moveNileEliza(Actor *actor);
void stopNileEliza(Actor *actor);

void elizaNileInit(Actor *actor)
{
    actor->heading = 2048;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x10003000;
    actor->flags &= ~0x20;
    actor->u.eliza.unkA4 = 0;
    actor->u.eliza.unkAC = 0;
    actor->u.eliza.unkAE = 0;
    RTA_assignDefaultTrans(0, 3);
    D_8008DDDC = D_8008DA88->unk03;
    D_8008DDDA = 0;
    D_801F9B3C.z = actor->pos.z;
    D_8008DDD8 = 0;
}

/* A fig has hit her. */
void elizaNileResponse(int message, Actor *actor)
{
    Actor *log;

    if (message == 6 && D_8008DDDD != 0 && D_8008DDDD != 5 && actor->seq != 12 && actor->seq != 16
        && actor->seq != 7 && actor->seq != 17) {
        if (actor->seq == 5) {
            if (D_8008DDDD != 0) {
                log = findNileLogInRow();
            }
            actor->u.eliza.slide = 0;
            if (abs(actor->pos.z - log->pos.z) < 300) {
                actor->seq = 17;
            } else if (abs(actor->pos.z - log->pos.z) < 500) {
                actor->seq = 7;
            } else {
                actor->seq = 16;
            }
        } else {
            actor->u.eliza.slide = 0;
            actor->seq = 16;
        }
    }
}

/* The first log in Eliza's row, not the nearest. They all go at the same speed. */
Actor *findNileLogInRow(void)
{
    Actor *log;

    if (D_8008DDDD == 0 || D_8008DDDD == 5) {
        return 0;
    }
    for (log = findCharacter(0, "turtle"); log; log = findCharacter(log, "turtle")) {
        if (D_8008DDDD - 1 == log->u.log.row) {
            return log;
        }
    }
    for (log = findCharacter(0, "croc"); log; log = findCharacter(log, "croc")) {
        if (D_8008DDDD - 1 == log->u.log.row) {
            return log;
        }
    }
    return 0;
}

/* seq 0 is starting the level, 1 standing, 2 walking, 4 stopping, 5 jumping, 6 landing,
   7 falling in the water, 8 carried off the side, 10 walking to the next crossing,
   12 caught by a crocodile, 16 and 17 sliding off a log, 18 the end.
   Nothing sets 13, 14 or 15, but there are checks for them. */
void elizaNileAI(Actor *actor)
{
    int unused;
    int x;
    int z;
    Vector target;
    int buttons;
    short distance;
    short yaw;

    if (D_8008DA88->unk03 > 4 || D_8008DDDA == 1) {
        actor->flags |= 0x20;
    }
    readJoystick(0);
    D_8008DDCC = actor->pos.x;
    z = 0;
    x = 0;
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
    D_8008DDDC = D_8008DA88->unk03;

    switch (actor->seq) {
    case 0:
        if (D_8008DDD9 == 1) {
            D_8008DDD9 = 0;
        }
        if (D_8008DDD0) {
            PSX_sfxStop(D_8008DDD0);
        }
        D_8008DDD0 = 0;
        D_8008DDDD = 0;
        D_8008DDF0 = 0;
        D_8008DDE0 = 0;
        D_8008DDEC = 0;
        D_8008DDEE = 1;
        D_8008DE10 = findMarker(1000);
        D_8008DE14 = findMarker(2000);
        actor->pos = findMarker(9000)->pos;
        actor->u.eliza.caught = 0;
        actor->u.eliza.unkAE = 0;
        D_8008DDC8 = 0;
        lockGrassZones(actor);
        D_8008DDE4 = 0;
        D_8008DDDA = 0;
    case 1:
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        goToSeq(actor, 0, -1, 0);
        if (D_8008DDE0 && D_8008DDE0->u.log.unkAE == 1) {
            if (D_8008DDE0->move) {
                actor->seq = 12;
            } else {
                actor->seq = 16;
            }
        } else if (buttons & 0x400) {
            if (actor->heading == 0 || actor->heading == 2048) {
                if (!(D_8008DDDD == 0 && actor->heading == 0) && !(D_8008DDDD == 5 && actor->heading == 2048)) {
                    if (!checkForGrassZone(actor)) {
                        actor->seq = 5;
                        goToSeq(actor, 2, -1, 0);
                    } else if (actor->heading == 0) {
                        actor->seq = 16;
                    } else {
                        actor->seq = 17;
                    }
                }
            }
        } else if (distance > 1501) {
            if (!D_8008DDE0) {
                if (actor->heading == 1024 || actor->heading == 3072) {
                    goToSeq(actor, 1, -1, 0);
                    actor->seq = 2;
                }
            } else if (checkNileCanWalk(actor) == 1) {
                if (actor->heading == 1024 || actor->heading == 3072) {
                    goToSeq(actor, 1, -1, 0);
                    actor->seq = 2;
                }
            } else {
                actor->seq = 1;
            }
        }
        break;
    case 5:
        if (goToSeq(actor, 2, -1, 0) > 1) {
            func_800178E4(0, 8, 2);
            if (actor->heading == 0) {
                D_8008DDDD--;
            } else {
                D_8008DDDD++;
            }
            D_8008DDEC = 1;
            D_8008DDE0 = checkNileLanding(actor);
            if (D_8008DDE0) {
                if (D_8008DDF0 == 1) {
                    if (D_8008DDE0->u.log.unkAE != 1) {
                        D_8008DDE0->response(6, D_8008DDE0);
                        actor->seq = 6;
                        goToSeq(actor, 0, 3, 0);
                    } else if (D_8008DDE0->move) {
                        actor->seq = 7;
                        goToSeq(actor, 5, 4, 0);
                        actor->u.eliza.time = getTime();
                        D_8008DDD2 = 1;
                    } else {
                        actor->seq = 16;
                        goToSeq(actor, 0, -1, 0);
                        actor->u.eliza.time = getTime();
                        D_8008DDD2 = 1;
                    }
                } else {
                    actor->seq = 16;
                    goToSeq(actor, 5, 4, 0);
                    actor->u.eliza.time = getTime();
                    D_8008DDD2 = 1;
                }
            } else if ((D_8008DDDD == 0 || D_8008DDDD == 5) && checkNileInWater(actor) != 1) {
                if (D_8008DDDD == 5) {
                    actor->seq = 10;
                    goToSeq(actor, 0, 3, 0);
                    switch (D_8008DDEE) {
                    case 1:
                        D_8008DDE8 = findMarker(9001);
                        break;
                    case 2:
                        D_8008DDE8 = findMarker(9002);
                        break;
                    case 3:
                        D_8008DDE8 = findMarker(9003);
                        break;
                    case 4:
                        if (!xaIsPlaying()) {
                            xaTest(2, 15, 2);
                        }
                        actor->seq = 18;
                        break;
                    }
                    D_8008DDEE++;
                } else {
                    actor->seq = 6;
                    goToSeq(actor, 0, 3, 0);
                }
            } else {
                actor->seq = 7;
                goToSeq(actor, 5, 4, 0);
                actor->u.eliza.time = getTime();
            }
        }
        break;
    case 16:
        if (D_8008DDD9 != 1 && !PSX_sfxIsPlaying(D_8008DDD4)) {
            D_8008DDD4 = PSX_sfxPlayR(0, 0, 60, 0, 100, 100);
            if (!xaIsPlaying()) {
                switch (RTA_random(0, 2)) {
                case 0:
                    xaTest(2, 13, 3);
                    break;
                case 1:
                    xaTest(2, 14, 4);
                    break;
                case 3:
                    break;
                }
            }
            D_8008DDD9 = 1;
        }
        if (actor->u.eliza.slide < 10) {
            if (actor->heading == 0 || actor->heading == 2048) {
                actor->pos.z += 70;
            } else {
                actor->pos.z += 45;
            }
            actor->u.eliza.slide++;
        } else {
            actor->seq = 7;
            goToSeq(actor, 5, -1, 0);
            actor->u.eliza.time = getTime();
            actor->u.eliza.slide = 0;
        }
        actor->heading = 1024;
        break;
    case 17:
        if (actor->u.eliza.slide < 10) {
            actor->pos.z -= 70;
            actor->u.eliza.slide++;
        } else {
            actor->seq = 7;
            goToSeq(actor, 5, -1, 0);
            actor->u.eliza.time = getTime();
            actor->u.eliza.slide = 0;
        }
        actor->heading = 1024;
        break;
    case 6:
        if (goToSeq(actor, 0, 3, 0) > 1) {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    case 7:
        if (D_8008DDD9 != 1 && !PSX_sfxIsPlaying(D_8008DDD4)) {
            func_800178E4(0, 8, 5);
            D_8008DDD4 = PSX_sfxPlayR(0, 0, 60, 0, 100, 100);
            if (!xaIsPlaying()) {
                switch (RTA_random(0, 3)) {
                case 0:
                    xaTest(2, 10, 2);
                    break;
                case 1:
                    xaTest(2, 11, 3);
                    break;
                case 2:
                    xaTest(2, 12, 2);
                    break;
                case 3:
                    break;
                }
            }
            D_8008DDD9 = 1;
        }
        actor->u.eliza.caught = 1;
        if (actor->move == 5 && !D_8008DDC8) {
            D_8008DDC8 = 1;
        }
        if (goToSeq(actor, 5, 4, 0) > 2) {
            D_8008DDE4++;
            switch (D_8008DDE4) {
            case 10:
                func_8002B000(6, 20);
                break;
            case 29:
                D_8008DDDA = 1;
                break;
            case 30:
                D_8008DE1C = 0;
                D_8008DE18 = 0;
                roomSwitch(D_8008DA88->level, 1);
                break;
            }
        }
        break;
    case 12:
        if (D_8008DDD9 != 1 && !PSX_sfxIsPlaying(D_8008DDD4)) {
            func_800178E4(0, 8, 5);
            D_8008DDD4 = PSX_sfxPlayR(0, 0, 60, 0, 100, 100);
            if (!xaIsPlaying()) {
                switch (RTA_random(0, 3)) {
                case 0:
                    xaTest(2, 10, 2);
                    break;
                case 1:
                    xaTest(2, 11, 3);
                    break;
                case 2:
                    xaTest(2, 12, 2);
                    break;
                case 3:
                    break;
                }
            }
            D_8008DDD9 = 1;
        }
        actor->u.eliza.caught = 1;
        if (goToSeq(actor, 5, -1, 0) > 2) {
            D_8008DDE4++;
            switch (D_8008DDE4) {
            case 10:
                func_8002B000(6, 20);
                break;
            case 29:
                D_8008DDDA = 1;
                break;
            case 30:
                D_8008DE1C = 0;
                D_8008DE18 = 0;
                roomSwitch(D_8008DA88->level, 1);
                break;
            }
        }
        break;
    case 2:
        if (!PSX_sfxIsPlaying(D_8008DDD4) && !PSX_sfxIsPlaying(D_8008DDD6) && !xaIsPlaying()) {
            switch (RTA_random(0, 1000)) {
            case 0:
                xaTest(2, 16, 2);
                break;
            case 1:
                xaTest(2, 17, 3);
                break;
            case 2:
                xaTest(2, 18, 2);
                break;
            case 3:
                xaTest(2, 27, 2);
                break;
            case 4:
                xaTest(2, 28, 3);
                break;
            case 5:
                xaTest(2, 29, 3);
                break;
            case 6:
                xaTest(2, 30, 3);
                break;
            }
        }
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        D_8008DDEC = 0;
        if (D_8008DDE0) {
            if (D_8008DDE0->u.log.unkAE == 1) {
                if (D_8008DDE0->move) {
                    actor->seq = 12;
                    goToSeq(actor, 5, -1, 0);
                } else {
                    actor->seq = 16;
                }
                break;
            }
        } else {
            actor->pos.z = D_801F9B3C.z;
        }
        if (distance > 1500) {
            if (actor->heading == 1024 || actor->heading == 3072) {
                if (!D_8008DDE0) {
                    goToSeq(actor, 1, -1, 0);
                    actor->seq = 2;
                } else if (checkNileCanWalk(actor) == 1) {
                    goToSeq(actor, 1, -1, 0);
                    actor->seq = 2;
                    actor->pos.z = D_8008DDE0->pos.z;
                } else {
                    goToSeq(actor, 0, -1, 0);
                    actor->seq = 1;
                }
            } else {
                goToSeq(actor, 0, -1, 0);
                actor->seq = 1;
            }
        } else {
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
        D_8008DDE4++;
        switch (D_8008DDE4) {
        case 10:
            func_8002B000(6, 20);
            break;
        case 29:
            D_8008DDDA = 1;
            break;
        case 30:
            D_8008DE1C = 0;
            D_8008DE18 = 0;
            roomSwitch(D_8008DA88->level, 1);
            break;
        }
        break;
    case 10:
        goToSeq(actor, 1, -1, 0);
        actor->heading = 2048;
        if (abs(actor->pos.z - D_8008DDE8->pos.z) < 30 || actor->pos.z < D_8008DDE8->pos.z) {
            goToSeq(actor, 0, -1, 0);
            actor->seq = 1;
            actor->pos.z = D_8008DDE8->pos.z;
            D_8008DDDD = 0;
            D_801F9B3C.z = D_8008DDE8->pos.z;
        }
        break;
    case 18:
        goToSeq(actor, 0, -1, 0);
        if (!xaIsPlaying()) {
            D_8008DDE4++;
            switch (D_8008DDE4) {
            case 1:
                func_80027C7C(18, 2);
                break;
            case 10:
                func_8002B000(6, 20);
                break;
            case 29:
                D_8008DDDA = 1;
                break;
            case 30:
                D_8008DE1C = 0;
                D_8008DE18 = 0;
                D_8008DA88->unk04 = 1;
                roomSwitch(18, 1);
                break;
            }
        }
        break;
    }

    D_801F9B48 = actor->pos;
    if (actor->seq != 5 && actor->seq != 15 && actor->seq != 16) {
        moveNileEliza(actor);
    }
    walk(actor);
    if (D_8008DDD2 != 1 && actor->seq != 5) {
        stopNileEliza(actor);
    }
    if ((D_8008DDDD == 5 || D_8008DDDD == 0) && checkNileInWater(actor) == 1) {
        actor->pos.x = D_801F9B48.x;
    }
    if (D_8008DDE0) {
        if (D_8008DDE0->u.log.wrapped == 1 && actor->seq != 8) {
            actor->flags |= 0x20;
            if (actor->seq != 12 && actor->seq != 16 && actor->seq != 7 && actor->seq != 17) {
                actor->seq = 8;
                actor->u.eliza.time = getTime();
                if (!D_8008DDD8) {
                    PSX_sfxPlayR(0, 0, 55, 0, 100, 100);
                    D_8008DDD8 = 1;
                }
            }
        }
    } else if (actor->pos.x > D_8008DE10->pos.x || actor->pos.x < D_8008DE14->pos.x) {
        if (actor->seq != 8 && actor->seq != 12 && actor->seq != 16 && actor->seq != 7 && actor->seq != 17) {
            actor->seq = 8;
            actor->u.eliza.time = getTime();
            if (!D_8008DDD8) {
                PSX_sfxPlayR(0, 0, 55, 0, 100, 100);
                D_8008DDD8 = 1;
            }
        }
    }
}

void lockGrassZones(Actor *actor)
{
    char name[] = "grass";
    Volume *volume;

    for (volume = findVolume(0, 4, name); volume; volume = findVolume(volume, 4, name)) {
        volume->unk30 |= 0x10;
    }
}

/* Would a jump end in the grass? */
int checkForGrassZone(Actor *actor)
{
    Vector point;
    char name[] = "grass";
    Volume *volume;

    if (actor->heading == 0) {
        point.z = actor->pos.z + 1000;
    } else {
        point.z = actor->pos.z - 1000;
    }
    point.x = actor->pos.x;
    point.y = actor->pos.y;
    for (volume = findVolume(0, 4, name); volume; volume = findVolume(volume, 4, name)) {
        if (pointInVolume(&volume->bounds, &point)) {
            return 1;
        }
    }
    return 0;
}

/* Is there more log ahead of her? Only sideways counts. */
int checkNileCanWalk(Actor *actor)
{
    int offset;

    offset = actor->pos.x - D_8008DDE0->pos.x;
    if (D_8008DDE0->u.log.kind == 1) {
        if (offset >= 350 && actor->heading == 1024) {
            return 0;
        }
        if (offset <= -350 && actor->heading == 3072) {
            return 0;
        }
        if (actor->heading == 0 || actor->heading == 2048) {
            return 0;
        }
        return 1;
    } else if (D_8008DDE0->move != 2 && D_8008DDE0->move != 3) {
        if (offset >= 1250 && actor->heading == 1024) {
            return 0;
        }
        if (offset <= -1250 && actor->heading == 3072) {
            return 0;
        }
        if (actor->heading == 0 || actor->heading == 2048) {
            return 0;
        }
        return 1;
    } else {
        if (offset >= 1250 && actor->heading == 1024) {
            return 0;
        }
        if (offset <= -600 && actor->heading == 3072) {
            return 0;
        }
        if (actor->heading == 0 || actor->heading == 2048) {
            return 0;
        }
        return 1;
    }
}

/* The log she has landed on, if any. D_8008DDF0 says if it was a safe part of it. */
Actor *checkNileLanding(Actor *actor)
{
    Actor *log;
    int offset;

    if (D_8008DDDD == 0 || D_8008DDDD == 5) {
        D_8008DDF0 = 0;
        return 0;
    }
    for (log = findCharacter(0, "turtle"); log; log = findCharacter(log, "turtle")) {
        if (D_8008DDDD - 1 == log->u.log.row) {
            if (abs(actor->pos.x - log->pos.x) <= 425) {
                D_8008DDF0 = 1;
                return log;
            }
        }
    }
    for (log = findCharacter(0, "croc"); log; log = findCharacter(log, "croc")) {
        if (D_8008DDDD - 1 == log->u.log.row) {
            if (log->move != 2 && log->move != 3) {
                if (abs(actor->pos.x - log->pos.x) <= 1250) {
                    D_8008DDF0 = 1;
                    return log;
                }
            } else {
                offset = actor->pos.x - log->pos.x;
                if (offset < 0) {
                    if (abs(offset) <= 1250) {
                        D_8008DDF0 = 1;
                        return log;
                    } else {
                        if (!PSX_sfxIsPlaying(D_8008DDD6)) {
                            D_8008DDD6 = PSX_sfxPlayR(1, 5, 60, 0, 80, 80);
                        }
                        D_8008DDF0 = 0;
                        return 0;
                    }
                } else if (offset > 0) {
                    if (offset <= 600) {
                        D_8008DDF0 = 1;
                        return log;
                    } else if (offset <= 1250) {
                        if (!PSX_sfxIsPlaying(D_8008DDD6)) {
                            D_8008DDD6 = PSX_sfxPlayR(1, 5, 60, 0, 80, 80);
                        }
                        D_8008DDF0 = 0;
                        return log;
                    }
                }
            }
        }
    }
    D_8008DDF0 = 0;
    return 0;
}

int checkNileInWater(Actor *actor)
{
    char name[] = "water";
    Volume *volume;

    for (volume = findVolume(0, 4, name); volume; volume = findVolume(volume, 4, name)) {
        if (pointInVolume(&volume->bounds, &actor->pos) && (D_8008DDDD == 5 || D_8008DDDD == 0)) {
            return 1;
        }
    }
    return 0;
}

/* Carry her along with the log. */
void moveNileEliza(Actor *actor)
{
    if (D_8008DDE0) {
        actor->pos.x += D_8008DDE0->u.log.speed;
    } else if (actor->seq == 7 || actor->seq == 13 || actor->seq == 14) {
        actor->pos.x += findNileLogInRow()->u.log.speed;
    }
}

/* Keep her from walking off the ends of the log. */
void stopNileEliza(Actor *actor)
{
    int offset;

    if (D_8008DDE0) {
        offset = actor->pos.x - D_8008DDE0->pos.x;
        if (D_8008DDE0->u.log.kind == 1) {
            if (offset >= 350 && actor->heading == 1024) {
                actor->pos.x = D_8008DDE0->pos.x + 350;
                goToSeq(actor, 0, -1, 0);
            } else if (offset <= -350 && actor->heading == 3072) {
                goToSeq(actor, 0, -1, 0);
                actor->pos.x = D_8008DDE0->pos.x - 350;
            }
        } else if (D_8008DDE0->move != 2 && D_8008DDE0->move != 3) {
            if (offset >= 1250 && actor->heading == 1024) {
                actor->pos.x = D_8008DDE0->pos.x + 1250;
                goToSeq(actor, 0, -1, 0);
            } else if (offset <= -1250 && actor->heading == 3072) {
                goToSeq(actor, 0, -1, 0);
                actor->pos.x = D_8008DDE0->pos.x - 1250;
            }
        } else if (D_801F9B48.x > D_8008DDE0->pos.x - 600) {
            if (offset >= 1250 && actor->heading == 1024) {
                actor->pos.x = D_8008DDE0->pos.x + 1250;
                goToSeq(actor, 0, -1, 0);
            } else if (offset <= -600 && actor->heading == 3072) {
                goToSeq(actor, 0, -1, 0);
                actor->pos.x = D_8008DDE0->pos.x - 600;
            }
        } else {
            if (offset >= 1250 && actor->heading == 1024) {
                actor->pos.x = D_8008DDE0->pos.x + 1250;
                goToSeq(actor, 0, -1, 0);
            } else {
                actor->seq = 16;
                actor->u.eliza.slide = 0;
                actor->u.eliza.time = getTime();
                goToSeq(actor, 0, -1, 0);
                D_8008DDD2 = 1;
            }
        }
    }
}

void elizaNileExit(void)
{
}
