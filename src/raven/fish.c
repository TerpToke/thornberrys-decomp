/* The fish. Some of them jump onto icebergs, and one that jumps to Eliza lets her
   survive her next fall. */

#include "raven/raven.h"

/* fishArray0: where in its row each fish starts. There is no entry for a fifth fish, which gets
   the byte after them, the "l" of "log", if there is one. */
extern unsigned char D_8008D954[4];
extern unsigned char D_8008DEC0;  /* fishOnIceberg */
extern unsigned char D_8008DEC4;  /* fishLastCam: the room the fish are placed for */
extern unsigned char D_8008DEC8;  /* fishColumn, but nothing reads it */
extern unsigned char D_8008DEC9;  /* fishRow: the row for the next fish */
extern Marker *D_8008DED0;        /* fishRavenMarker: the near bank of this room */

void resetFish(void);
void fishMove(Actor *actor);
Actor *findIcebergInRow(Actor *actor);
Actor *checkFishLanding(Actor *actor);
void fishThrow(Actor *actor);
int checkClearedLog(Actor *actor, Actor *log);

void fishInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->u.fish.unkA4 = 1;
    actor->u.fish.unkA5 = 1;
    D_8008DEC9 = 0;
    D_8008DEC8 = 0;
    actor->u.fish.used = 1;
    actor->u.fish.direction = 0;
    D_8008DEC4 = 255;
    actor->u.fish.carried = 0;
    D_8008DEC0 = 0;
}

/* The fish that Eliza carries. */
void fishRescueInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->u.fish.unkA4 = 1;
    actor->u.fish.unkA5 = 1;
    D_8008DEC9 = 0;
    D_8008DEC8 = 0;
    actor->u.fish.used = 1;
    actor->u.fish.direction = 0;
    D_8008DEC4 = 255;
    actor->u.fish.carried = 1;
    D_8008DECC = actor;
    actor->u.fish.used = 0;
    actor->flags |= 0x20;
}

/* 6 is Eliza catching it, 3 it saving her from a log, 7 putting it away and 11 it
   saving her at the far bank. */
void fishResponse(int message, Actor *actor)
{
    if (message == 6) {
        goToSeq(actor, 3, -1, 0);
        actor->seq = 8;
        actor->heading = D_8008DEE4->heading;
        switch (D_8008DEE4->heading) {
        case 0:
            actor->u.fish.direction = 4;
            break;
        case 1024:
            actor->u.fish.direction = 2;
            break;
        case 2048:
            actor->u.fish.direction = 3;
            break;
        case 3072:
            actor->u.fish.direction = 1;
            break;
        }
    } else if (message == 3) {
        actor->u.fish.used = 1;
        goToSeq(actor, 4, -1, 0);
        actor->flags &= ~0x20;
        actor->pos = D_8008DEE4->pos;
        if (actor->u.fish.log->u.log.special == 1) {
            actor->seq = 10;
        } else {
            actor->seq = 9;
        }
    } else if (message == 7) {
        actor->u.fish.used = 0;
        actor->flags |= 0x20;
    } else if (message == 11) {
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
        }
        actor->seq = 12;
        actor->u.fish.used = 1;
        goToSeq(actor, 4, -1, 0);
        actor->flags &= ~0x20;
        actor->pos = D_8008DEE4->pos;
    }
}

/* seq 1 is starting, 2 swimming, 4 turning, 5 jumping, 6 jumping onto an iceberg, 7 on it,
   8 jumping to Eliza. The rest are for the fish she carries: 9 going along with a log,
   10 getting clear of it, 11 going past it, 12 going to the bank, 13 done. */
void fishAI(Actor *actor)
{
    unsigned short chance;

    if (D_8008DA88->unk03 > 4) {
        D_8008DEC4 = 5;
        return;
    }
    if (D_8008DEC4 != D_8008DA88->unk03) {
        resetFish();
    }
    D_8008DEC4 = D_8008DA88->unk03;
    if (!actor->u.fish.used || D_8008DEA2 == 1) {
        actor->flags |= 0x20;
        return;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 1:
        D_8008DEE4 = findCharacter(0, "elizarav");
        goToSeq(actor, 1, -1, 0);
        D_8008DEDC = findMarker(1000);
        D_8008DEE0 = findMarker(2000);
        actor->seq = 2;
        actor->u.fish.row = D_8008DEC9;
        D_8008DEC9++;
        if (D_8008DEC9 > 4) {
            actor->u.fish.used = 0;
            actor->flags |= 0x20;
        } else {
            actor->u.fish.used = 1;
        }
        actor->pos.x = D_8008DEDC->pos.x - D_8008D954[actor->u.fish.row] * 900;
        actor->pos.z = D_8008DED0->pos.z - (actor->u.log.row * 850 + 450);
        actor->u.fish.z = actor->pos.z = actor->pos.z;
    case 2:
        goToSeq(actor, 1, -1, 0);
        chance = RTA_random(1, 5000);
        if (chance > 100) {
            fishMove(actor);
        } else if (chance < 80) {
            if (!findIcebergInRow(actor) || D_8008DEE4->u.eliza.hasFish == 1 || D_8008DEC0 == 1) {
                goToSeq(actor, 3, -1, 0);
                actor->seq = 5;
                fishMove(actor);
            } else {
                goToSeq(actor, 3, -1, 0);
                actor->seq = 6;
                actor->u.fish.direction = 3;
                actor->heading = 2048;
                D_8008DEC0 = 1;
                fishMove(actor);
            }
        } else {
            goToSeq(actor, 2, -1, 0);
            actor->seq = 4;
            fishMove(actor);
        }
        break;
    case 4:
        fishMove(actor);
        if (goToSeq(actor, 2, -1, 0) > 1) {
            actor->seq = 2;
            goToSeq(actor, 1, -1, 0);
        }
        break;
    case 5:
        fishMove(actor);
        if (goToSeq(actor, 3, -1, 0) > 1) {
            actor->seq = 2;
            goToSeq(actor, 1, -1, 0);
            switch (RTA_random(0, 4)) {
            case 1:
                PSX_sfxPlayR(0, 1, 56, 0, 100, 100);
                break;
            case 2:
                PSX_sfxPlayR(0, 1, 56, 0, 50, 50);
                break;
            case 3:
                PSX_sfxPlayR(0, 1, 56, 0, 30, 30);
                break;
            }
        }
        break;
    case 6:
        fishMove(actor);
        if (goToSeq(actor, 3, -1, 0) > 1) {
            if (actor->u.fish.log = checkFishLanding(actor)) {
                actor->seq = 7;
                goToSeq(actor, 6, 5, 0);
                actor->u.fish.direction = 5;
                PSX_sfxPlayR(0, 4, 58, 0, 100, 100);
            } else {
                D_8008DEC0 = 0;
                chance = RTA_random(1, 2);
                actor->seq = 2;
                actor->u.fish.direction = 0;
                goToSeq(actor, 1, -1, 0);
                if (chance == 1) {
                    actor->pos.x = D_8008DEDC->pos.x;
                } else {
                    actor->pos.x = D_8008DEE0->pos.x;
                }
                actor->pos.z = actor->u.fish.z;
                PSX_sfxPlayR(0, 1, 56, 0, 100, 100);
            }
        }
        break;
    case 7:
        goToSeq(actor, 6, 5, 0);
        fishMove(actor);
        if (findDistance(&actor->pos, &D_8008DEE4->pos) < 64) {
            if (D_8008DEE4->seq == 1 || D_8008DEE4->seq == 2) {
                D_8008DEE4->u.eliza.fish = actor;
                D_8008DEE4->response(6, D_8008DEE4);
            }
        }
        break;
    case 8:
        if (goToSeq(actor, 3, -1, 0) > 1) {
            chance = RTA_random(1, 2);
            actor->seq = 2;
            actor->u.fish.direction = 0;
            goToSeq(actor, 1, -1, 0);
            if (chance == 1) {
                actor->pos.x = D_8008DEDC->pos.x;
            } else {
                actor->pos.x = D_8008DEE0->pos.x;
            }
            actor->pos.z = actor->u.fish.z;
            D_8008DEE4->u.eliza.fish = 0;
            D_8008DEC0 = 0;
        }
        fishThrow(actor);
        break;
    case 9:
        actor->u.fish.log = findLogInRow();
        actor->pos.x += actor->u.fish.log->u.log.speed;
        break;
    case 10:
        actor->pos.x += -actor->u.fish.log->u.log.speed;
        if (checkClearedLog(actor, actor->u.fish.log) == 1) {
            actor->seq = 11;
        }
        break;
    case 11:
        actor->pos.z -= 30;
        if (abs(actor->pos.z - actor->u.fish.log->pos.z) <= 32) {
            actor->pos.z = actor->u.fish.log->pos.z;
            actor->seq = 9;
            D_8008DEE4->response(3, D_8008DEE4);
        }
        break;
    case 12:
        actor->heading = 2048;
        actor->pos.z -= 30;
        if (abs(actor->pos.z - D_8008DEB8->pos.z) < 30) {
            D_8008DEE4->response(3, D_8008DEE4);
            actor->seq = 13;
            D_8008DEAC = 0;
        }
        break;
    case 13:
        break;
    }
}

/* Every fish looks for a new row in the next room. */
void resetFish(void)
{
    Actor *fish;

    for (fish = findCharacter(0, "fish"); fish; fish = findCharacter(fish, "fish")) {
        fish->seq = 1;
        D_8008DEC9 = 0;
        D_8008DEC8 = 0;
        fish->u.fish.used = 1;
        fish->u.fish.direction = 0;
        D_8008DEC0 = 0;
        goToSeq(fish, 1, -1, 0);
    }
    switch (D_8008DA88->unk03) {
    case 1:
        D_8008DED0 = findMarker(9000);
        break;
    case 2:
        D_8008DED0 = findMarker(9001);
        break;
    case 3:
        D_8008DED0 = findMarker(9002);
        break;
    case 4:
        D_8008DED0 = findMarker(9003);
        break;
    }
    D_8008DEC9 = 0;
}

/* Pick a way to go if it has none or has reached a side, then move. */
void fishMove(Actor *actor)
{
    int side;

    if (actor->seq != 4 && (!actor->u.fish.direction || actor->pos.x > D_8008DEDC->pos.x
                            || actor->pos.x < D_8008DEE0->pos.x)) {
        if (actor->seq == 6 || actor->seq == 7) {
            D_8008DEC0 = 0;
        }
        if (actor->pos.x >= D_8008DEDC->pos.x) {
            actor->u.fish.direction = 1;
        } else if (actor->pos.x <= D_8008DEE0->pos.x) {
            actor->u.fish.direction = 2;
        } else {
            actor->u.fish.direction = RTA_random(1, 2);
        }
        if (actor->u.fish.direction == 2) {
            actor->u.fish.distance = RTA_random(850, 6800);
            actor->u.fish.target = actor->pos.x + actor->u.fish.distance;
            actor->heading = 1024;
        } else {
            actor->u.fish.distance = -RTA_random(850, 6800);
            actor->u.fish.target = actor->pos.x + actor->u.fish.distance;
            actor->heading = 3072;
        }
        actor->u.fish.speed = RTA_random(15, 30);
    }
    if (actor->u.fish.direction == 2) {
        if (actor->seq == 4 || actor->seq == 5) {
            actor->pos.x += 15;
        } else {
            actor->pos.x += actor->u.fish.speed;
        }
    } else if (actor->u.fish.direction == 1) {
        if (actor->seq == 4 || actor->seq == 5) {
            actor->pos.x -= 15;
        } else {
            actor->pos.x -= actor->u.fish.speed;
        }
    } else if (actor->u.fish.direction == 5) {
        actor->pos.x += actor->u.fish.log->u.log.speed;
        if (actor->pos.x >= D_8008DEDC->pos.x || actor->pos.x <= D_8008DEE0->pos.x) {
            side = RTA_random(1, 2);
            D_8008DEC0 = 0;
            actor->seq = 2;
            actor->u.fish.direction = 0;
            goToSeq(actor, 1, -1, 0);
            if (side == 1) {
                actor->pos.x = D_8008DEDC->pos.x;
            } else {
                actor->pos.x = D_8008DEE0->pos.x;
            }
            actor->pos.z = actor->u.fish.z;
        }
    } else if (actor->u.fish.direction == 3) {
        actor->pos.z += 15;
    } else {
        actor->pos.z -= 15;
    }
}

/* An iceberg in the row of logs next to it, on the near side. */
Actor *findIcebergInRow(Actor *actor)
{
    Actor *log;

    if (!actor->u.fish.row) {
        return 0;
    }
    for (log = findCharacter(0, "iceberg"); log; log = findCharacter(log, "iceberg")) {
        if (actor->u.fish.row - 1 == log->u.log.row) {
            return log;
        }
    }
    return 0;
}

/* The iceberg it has landed on, if any. */
Actor *checkFishLanding(Actor *actor)
{
    Actor *log;

    for (log = findCharacter(0, "iceberg"); log; log = findCharacter(log, "iceberg")) {
        if (actor->u.fish.row - 1 == log->u.log.row) {
            if (abs(actor->pos.x - log->pos.x) <= 450) {
                return log;
            }
        }
    }
    return 0;
}

/* Jump the way that Eliza is facing. */
void fishThrow(Actor *actor)
{
    if (actor->u.fish.direction == 2) {
        actor->pos.x += D_8008DEB0->u.log.speed + 30;
    } else if (actor->u.fish.direction == 1) {
        actor->pos.x -= 30 - D_8008DEB0->u.log.speed;
    } else if (actor->u.fish.direction == 3) {
        actor->pos.z += 15;
    } else {
        actor->pos.z -= 15;
    }
}

int checkClearedLog(Actor *actor, Actor *log)
{
    if (abs(actor->pos.x - log->pos.x) >= 450) {
        return 1;
    } else {
        return 0;
    }
}

void fishExit(void)
{
}
