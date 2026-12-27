/* The logs and icebergs that Eliza crosses the water on. The code calls them all logs. */

#include "raven/raven.h"

/* A row of logs. There are four in each room. */
typedef struct LogRow {
    unsigned char places[4];      /* 1 is a log, 2 one that spins, 3 an iceberg, 4 one that sinks */
    signed char speed;
} LogRow;

extern unsigned char D_8008DED4;  /* currentRow, but nothing reads it */
extern unsigned char D_8008DED8;  /* currentColumn, but nothing reads it */
extern unsigned char D_8008DEE9;  /* logLastCam: the room the logs are placed for */
extern Marker *D_8008DEEC;        /* logRavenMarker: the near bank of this room */
extern LogRow D_801F9E6C[];       /* logArray0 */
extern unsigned char D_801F9F98[4][4]; /* filledArray: the places that are done */

void resetLogs(void);
void initLogSystem(void);
void initLog(Actor *actor);
void moveLog(Actor *actor);

void logInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2000;
    actor->u.log.unkA4 = 1;
    actor->u.log.unkA5 = 1;
    D_8008DED8 = 0;
    D_8008DED4 = 0;
    actor->u.log.used = 1;
    actor->u.log.kind = 1;
    actor->u.log.row = -1;
    actor->u.log.column = -1;
    D_8008DEE9 = 255;
    actor->u.log.wrapped = 0;
}

void icebergInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2000;
    actor->u.log.unkA4 = 1;
    actor->u.log.unkA5 = 1;
    D_8008DED8 = 0;
    D_8008DED4 = 0;
    actor->u.log.used = 1;
    actor->u.log.kind = 2;
    actor->u.log.row = -1;
    actor->u.log.column = -1;
    actor->u.log.timer = 120;
    actor->u.log.sunk = 0;
    D_8008DEE9 = 255;
    actor->u.log.wrapped = 0;
}

/* Eliza has landed on it. */
void logResponse(int message, Actor *actor)
{
    if (actor->u.log.kind != 2) {
        actor->seq = 2;
    } else if (actor->seq == 1) {
        actor->seq = 2;
    }
}

/* seq 0 is finding a place, 1 floating, 2 being landed on, 3 going under, 5 coming up. */
void logAI(Actor *actor)
{
    if (D_8008DEA2 == 1) {
        actor->flags |= 0x20;
        return;
    }
    if (D_8008DA88->unk03 > 4) {
        D_8008DEE9 = 5;
        actor->flags |= 0x20;
        return;
    }
    if (D_8008DA88->unk03 != D_8008DEE9) {
        D_8008DEE8 = 0;
        resetLogs();
    }
    D_8008DEE9 = D_8008DA88->unk03;
    if (!actor->u.log.used) {
        return;
    }
    if (actor->u.log.wrapped == 1) {
        actor->u.log.wrapped = 0;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        if (!D_8008DEE8) {
            initLogSystem();
        }
        D_8008DEE4 = findCharacter(0, "elizarav");
        initLog(actor);
        if (actor->u.log.special == 1 && actor->u.log.kind == 1) {
            if (actor->heading == 0) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 2, -1, 0);
            }
        }
        actor->seq = 1;
    case 1:
        moveLog(actor);
        break;
    case 2:
        if (goToSeq(actor, 3, -1, 0) > 1) {
            goToSeq(actor, 0, -1, 0);
            actor->seq = 1;
        }
        moveLog(actor);
        break;
    case 3:
        if (goToSeq(actor, 1, -1, 0) > 1) {
            actor->seq = 1;
            goToSeq(actor, 2, -1, 0);
            actor->u.log.sunk = 1;
        }
        moveLog(actor);
        break;
    case 5:
        actor->u.log.sunk = 0;
        if (goToSeq(actor, 3, -1, 0) > 1) {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
        }
        moveLog(actor);
        break;
    }
}

/* Every log looks for a new place in the next room. */
void resetLogs(void)
{
    Actor *log;

    log = findCharacter(0, "log");
    D_8008DED8 = 0;
    D_8008DED4 = 0;
    while (log) {
        log->seq = 0;
        log->u.log.used = 1;
        log->u.log.special = 0;
        goToSeq(log, 0, -1, 0);
        log->u.log.row = -1;
        log->u.log.column = -1;
        log->u.log.unkA5 = 1;
        log = findCharacter(log, "log");
    }
    for (log = findCharacter(0, "iceberg"); log; log = findCharacter(log, "iceberg")) {
        log->seq = 0;
        log->u.log.used = 1;
        log->u.log.timer = 120;
        log->u.log.sunk = 0;
        log->u.log.special = 0;
        log->u.log.timer = 120;
        log->u.log.sunk = 0;
        log->u.log.kind = 2;
        log->u.log.unkA5 = 1;
        goToSeq(log, 0, -1, 0);
    }
    switch (D_8008DA88->unk03) {
    case 1:
        D_8008DEEC = findMarker(9000);
        break;
    case 2:
        D_8008DEEC = findMarker(9001);
        break;
    case 3:
        D_8008DEEC = findMarker(9002);
        break;
    case 4:
        D_8008DEEC = findMarker(9003);
        break;
    }
}

void initLogSystem(void)
{
    int row;
    int column;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            D_801F9F98[row][column] = 0;
        }
    }
    D_8008DEE8 = 1;
}

/* Take the first free place in this room for this kind of log, or hide. */
void initLog(Actor *actor)
{
    int row;
    int column;
    int found;

    D_8008DEDC = findMarker(1000);
    D_8008DEE0 = findMarker(2000);
    found = 0;
    actor->seq = 1;
    for (row = 0; row < 4 && found != 1; row++) {
        for (column = 0; column < 4 && found != 1; column++) {
            if (D_801F9F98[row][column] != 1) {
                if (D_801F9E6C[row + (D_8008DA88->unk03 - 1) * 4].places[column]) {
                    if ((D_801F9E6C[row + (D_8008DA88->unk03 - 1) * 4].places[column] == 1
                         && actor->u.log.kind == 1)
                        || (D_801F9E6C[row + (D_8008DA88->unk03 - 1) * 4].places[column] == 2
                            && actor->u.log.kind == 1)
                        || (D_801F9E6C[row + (D_8008DA88->unk03 - 1) * 4].places[column] == 3
                            && actor->u.log.kind == 2)
                        || (D_801F9E6C[row + (D_8008DA88->unk03 - 1) * 4].places[column] == 4
                            && actor->u.log.kind == 2)) {
                        actor->u.log.row = row;
                        actor->u.log.column = column;
                        actor->pos.x = D_8008DEDC->pos.x - actor->u.log.column * 1800;
                        actor->pos.z = D_8008DEEC->pos.z - (actor->u.log.row + 1) * 850;
                        if (D_801F9E6C[row + (D_8008DA88->unk03 - 1) * 4].places[column] == 2
                            || D_801F9E6C[row + (D_8008DA88->unk03 - 1) * 4].places[column] == 4) {
                            actor->u.log.special = 1;
                        } else {
                            actor->u.log.special = 0;
                        }
                        actor->u.log.speed = D_801F9E6C[row + (D_8008DA88->unk03 - 1) * 4].speed;
                        if (actor->u.log.speed > 0) {
                            actor->heading = 2048;
                        } else {
                            actor->heading = 0;
                        }
                        D_801F9F98[row][column] = 1;
                        found = 1;
                        actor->flags &= ~0x20;
                        actor->u.log.wrapped = 0;
                    }
                } else {
                    D_801F9F98[row][column] = 1;
                }
            }
        }
    }
    if (!found) {
        actor->u.log.used = 0;
        actor->flags |= 0x20;
        actor->u.log.row = -1;
        actor->u.log.column = -1;
    } else {
        actor->u.log.used = 1;
    }
}

/* Logs that reach one side of the water start again on the other. */
void moveLog(Actor *actor)
{
    actor->u.log.speed = D_801F9E6C[(unsigned char)actor->u.log.row + (D_8008DA88->unk03 - 1) * 4].speed;
    actor->pos.x += actor->u.log.speed;
    if (actor->pos.x >= D_8008DEDC->pos.x) {
        actor->pos.x = D_8008DEE0->pos.x;
        actor->u.log.wrapped = 1;
    } else if (actor->pos.x <= D_8008DEE0->pos.x) {
        actor->pos.x = D_8008DEDC->pos.x;
        actor->u.log.wrapped = 1;
    }
    if (actor->u.log.kind == 2 && actor->u.log.special == 1 && !D_8008DEA0) {
        actor->u.log.timer--;
        if (!actor->u.log.timer) {
            if (!actor->u.log.sunk) {
                actor->u.log.timer = 120;
                goToSeq(actor, 1, -1, 0);
                actor->seq = 3;
            } else if (!D_8008DEE4->u.eliza.caught) {
                actor->u.log.timer = 120;
                goToSeq(actor, 3, -1, 0);
                actor->seq = 5;
            }
        }
    }
}

void logExit(void)
{
}
