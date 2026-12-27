/* The turtles and crocodiles that Eliza crosses the Nile on. The code calls them all logs. */

#include "nile/nile.h"

/* A row of logs. There are four in each room. */
typedef struct LogRow {
    unsigned char places[5];      /* 1 is a turtle, 3 a crocodile */
    signed char speed;
} LogRow;

extern short D_8008DE22;          /* voice of a crocodile */
extern unsigned char D_8008DE08;  /* nothing reads this, or the next */
extern unsigned char D_8008DE0C;
extern unsigned char D_8008DE20;  /* the room the logs are placed for */
extern short D_8008DE24;          /* voice of a turtle or crocodile that was landed on */
extern short D_8008DE28;          /* voice of the landing */
extern Marker *D_8008DE2C;        /* the near bank of this room */
extern LogRow D_801F9A00[];
extern unsigned char D_801F9B54[4][5]; /* the places that are done */

void resetNileLogs(void);
void initNileLogSystem(void);
void initNileLog(Actor *actor);
void moveNileLog(Actor *actor);

void logNileInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2E000;
    actor->u.log.unkA4 = 1;
    actor->u.log.unkA5 = 1;
    D_8008DE0C = 0;
    D_8008DE08 = 0;
    actor->u.log.used = 1;
    actor->u.log.kind = 1;
    actor->u.log.row = -1;
    actor->u.log.column = -1;
    D_8008DE20 = 255;
}

/* The crocodiles. */
void icebergNileInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2E000;
    actor->u.log.unkA4 = 1;
    actor->u.log.unkA5 = 1;
    D_8008DE0C = 0;
    D_8008DE08 = 0;
    actor->u.log.used = 1;
    actor->u.log.kind = 2;
    actor->u.log.row = -1;
    actor->u.log.column = -1;
    actor->u.log.timer = 120;
    actor->u.log.unkAE = 0;
    D_8008DE20 = 255;
}

/* Eliza has landed on it. */
void logNileResponse(int message, Actor *actor)
{
    if (actor->u.log.kind != 2) {
        actor->seq = 2;
    } else if (actor->seq == 1) {
        actor->seq = 2;
    }
}

/* seq 0 is finding a place, 1 floating, 2 being landed on, 3 and 7 a crocodile changing,
   5 it changing back. */
void logNileAI(Actor *actor)
{
    if (D_8008DA88->unk03 > 4 || D_8008DDDA == 1) {
        D_8008DE20 = 5;
        actor->flags |= 0x20;
        return;
    }
    if (D_8008DA88->unk03 != D_8008DE20) {
        D_8008DE1C = 0;
        resetNileLogs();
    }
    D_8008DE20 = D_8008DA88->unk03;
    if (!actor->u.log.used) {
        return;
    }
    if (actor->u.log.wrapped == 1) {
        actor->u.log.wrapped = 0;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        if (!D_8008DE1C) {
            initNileLogSystem();
        }
        if (!D_8008DE18) {
            D_8008DE18 = findCharacter(0, "elizanile");
        }
        initNileLog(actor);
        actor->seq = 1;
    case 1:
        moveNileLog(actor);
        break;
    case 2:
        if (!PSX_sfxIsPlaying(D_8008DE28)) {
            D_8008DE28 = PSX_sfxPlayR(0, 3, 60, 0, 120, 120);
        }
        if (actor->u.log.kind == 1) {
            if (!PSX_sfxIsPlaying(D_8008DE24)) {
                switch (RTA_random(0, 94)) {
                case 0:
                    D_8008DE24 = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
                    break;
                case 1:
                    D_8008DE24 = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
                    break;
                case 3:
                    D_8008DE24 = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
                    break;
                case 4:
                    D_8008DE24 = PSX_sfxPlayR(1, 8, 60, 0, 80, 80);
                    break;
                case 5:
                    D_8008DE24 = PSX_sfxPlayR(1, 9, 60, 0, 80, 80);
                    break;
                case 6:
                    D_8008DE24 = PSX_sfxPlayR(1, 11, 60, 0, 80, 80);
                    break;
                case 7:
                    D_8008DE24 = PSX_sfxPlayR(1, 12, 60, 0, 80, 80);
                    break;
                default:
                    break;
                }
            }
            if (actor->heading == 1024) {
                if (goToSeq(actor, 2, -1, 0) > 1) {
                    goToSeq(actor, 0, -1, 0);
                    actor->seq = 1;
                }
            } else {
                if (goToSeq(actor, 3, -1, 0) > 1) {
                    goToSeq(actor, 1, -1, 0);
                    actor->seq = 1;
                }
            }
        } else {
            if (!PSX_sfxIsPlaying(D_8008DE24)) {
                switch (RTA_random(0, 53)) {
                case 0:
                    D_8008DE24 = PSX_sfxPlayR(1, 3, 60, 0, 80, 80);
                    break;
                case 1:
                    D_8008DE24 = PSX_sfxPlayR(1, 4, 60, 0, 80, 80);
                    break;
                case 3:
                    if (D_8008DA88->unk03 < 4) {
                        D_8008DE24 = PSX_sfxPlayR(1, 7, 60, 0, 80, 80);
                    }
                    break;
                }
            }
            if (actor->heading == 1024) {
                if (goToSeq(actor, 4, -1, 0) > 1) {
                    goToSeq(actor, 0, -1, 0);
                    actor->seq = 1;
                }
            } else {
                if (goToSeq(actor, 5, -1, 0) > 1) {
                    goToSeq(actor, 1, -1, 0);
                    actor->seq = 1;
                }
            }
        }
        moveNileLog(actor);
        break;
    case 3:
        if (!PSX_sfxIsPlaying(D_8008DE22)) {
            D_8008DE22 = PSX_sfxPlayR(0, 4, 60, 0, 100, 100);
        }
        if (actor->heading == 1024) {
            if (goToSeq(actor, 6, -1, 0) > 1) {
                actor->seq = 1;
                goToSeq(actor, 8, -1, 0);
                actor->u.log.unkAE = 1;
            }
        } else {
            if (goToSeq(actor, 7, -1, 0) > 1) {
                actor->seq = 1;
                goToSeq(actor, 9, -1, 0);
                actor->u.log.unkAE = 1;
            }
        }
        moveNileLog(actor);
        break;
    case 5:
        actor->u.log.unkAE = 0;
        if (actor->heading == 1024) {
            if (goToSeq(actor, 10, -1, 0) > 1) {
                actor->seq = 1;
                goToSeq(actor, 0, -1, 0);
            }
        } else {
            if (goToSeq(actor, 11, -1, 0) > 1) {
                actor->seq = 1;
                goToSeq(actor, 1, -1, 0);
            }
        }
        moveNileLog(actor);
        break;
    case 7:
        if (actor->heading == 1024) {
            if (goToSeq(actor, 2, -1, 0) > 1) {
                actor->seq = 3;
                goToSeq(actor, 6, -1, 0);
                actor->u.log.timer = RTA_random(60, 120);
            }
        } else {
            if (goToSeq(actor, 3, -1, 0) > 1) {
                actor->seq = 3;
                goToSeq(actor, 7, -1, 0);
                actor->u.log.timer = RTA_random(60, 120);
            }
        }
        moveNileLog(actor);
        break;
    }
}

/* Every log looks for a new place in the next room. */
void resetNileLogs(void)
{
    Actor *log;

    log = findCharacter(0, "turtle");
    D_8008DDD2 = 0;
    while (log) {
        log->seq = 0;
        log->u.log.used = 1;
        log->u.log.unkA8 = 0;
        log->u.log.unkAE = 0;
        if (log->heading == 1024) {
            goToSeq(log, 0, -1, 0);
        } else {
            goToSeq(log, 1, -1, 0);
        }
        log = findCharacter(log, "turtle");
    }
    for (log = findCharacter(0, "croc"); log; log = findCharacter(log, "croc")) {
        log->seq = 0;
        log->u.log.used = 1;
        log->u.log.timer = RTA_random(360, 720);
        log->u.log.unkAE = 0;
        log->u.log.unkA8 = 0;
        if (log->heading == 1024) {
            goToSeq(log, 0, -1, 0);
        } else {
            goToSeq(log, 1, -1, 0);
        }
    }
    switch (D_8008DA88->unk03) {
    case 1:
        D_8008DE2C = findMarker(9000);
        break;
    case 2:
        D_8008DE2C = findMarker(9001);
        break;
    case 3:
        D_8008DE2C = findMarker(9002);
        break;
    case 4:
        D_8008DE2C = findMarker(9003);
        break;
    }
}

void initNileLogSystem(void)
{
    int row;
    int column;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 5; column++) {
            D_801F9B54[row][column] = 0;
        }
    }
    D_8008DE1C = 1;
}

/* Take the first free place in this room for this kind of log, or hide. */
void initNileLog(Actor *actor)
{
    int row;
    int column;
    int found;

    D_8008DE10 = findMarker(1000);
    D_8008DE14 = findMarker(2000);
    found = 0;
    actor->seq = 1;
    for (row = 0; row < 4 && found != 1; row++) {
        for (column = 0; column < 5 && found != 1; column++) {
            if (D_801F9B54[row][column] != 1) {
                if (D_801F9A00[row + (D_8008DA88->unk03 - 1) * 4].places[column]) {
                    if ((D_801F9A00[row + (D_8008DA88->unk03 - 1) * 4].places[column] == 1
                         && actor->u.log.kind == 1)
                        || (D_801F9A00[row + (D_8008DA88->unk03 - 1) * 4].places[column] == 3
                            && actor->u.log.kind == 2)) {
                        actor->u.log.row = row;
                        actor->u.log.column = column;
                        actor->pos.x = D_8008DE10->pos.x - actor->u.log.column * 1970;
                        actor->pos.z = D_8008DE2C->pos.z - (actor->u.log.row + 1) * 850;
                        /* No place is ever 2 or 4. */
                        if (D_801F9A00[row + (D_8008DA88->unk03 - 1) * 4].places[column] == 2
                            || D_801F9A00[row + (D_8008DA88->unk03 - 1) * 4].places[column] == 4) {
                            actor->u.log.unkA8 = 1;
                        } else {
                            actor->u.log.unkA8 = 0;
                        }
                        actor->u.log.speed = D_801F9A00[row + (D_8008DA88->unk03 - 1) * 4].speed;
                        if (actor->u.log.speed > 0) {
                            actor->heading = 1024;
                            if (actor->unk08 == 1) {
                                goToSeq(actor, 0, -1, 0);
                                actor->u.log.wrapped = 0;
                            } else {
                                goToSeq(actor, 0, -1, 0);
                                actor->u.log.wrapped = 0;
                            }
                        } else {
                            actor->heading = 3072;
                            if (actor->unk08 == 1) {
                                goToSeq(actor, 1, -1, 0);
                                actor->u.log.wrapped = 0;
                            } else {
                                goToSeq(actor, 1, -1, 0);
                                actor->u.log.wrapped = 0;
                            }
                        }
                        actor->u.log.timer = RTA_random(360, 720);
                        D_801F9B54[row][column] = 1;
                        found = 1;
                        actor->flags &= ~0x20;
                    }
                } else {
                    D_801F9B54[row][column] = 1;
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

/* Logs that reach one side of the river start again on the other. */
void moveNileLog(Actor *actor)
{
    actor->u.log.speed = D_801F9A00[(unsigned char)actor->u.log.row + (D_8008DA88->unk03 - 1) * 4].speed;
    actor->pos.x += actor->u.log.speed;
    if (actor->pos.x >= D_8008DE10->pos.x) {
        actor->pos.x = D_8008DE14->pos.x;
        actor->u.log.wrapped = 1;
    } else if (actor->pos.x <= D_8008DE14->pos.x) {
        actor->pos.x = D_8008DE10->pos.x;
        actor->u.log.wrapped = 1;
    }
    if (actor->u.log.kind == 2 && !D_8008DDD2) {
        actor->u.log.timer--;
        if (!actor->u.log.timer) {
            if (!actor->u.log.unkAE) {
                if (actor->heading == 1024) {
                    goToSeq(actor, 6, -1, 0);
                    actor->seq = 7;
                    PSX_sfxPlayR(0, 6, 60, 0, 100, 100);
                } else {
                    goToSeq(actor, 7, -1, 0);
                    actor->seq = 7;
                    PSX_sfxPlayR(0, 6, 60, 0, 100, 100);
                }
            } else if (!D_8008DE18->u.eliza.caught) {
                if (actor->heading == 1024) {
                    actor->u.log.timer = RTA_random(360, 720);
                    goToSeq(actor, 10, -1, 0);
                    actor->seq = 5;
                } else {
                    actor->u.log.timer = RTA_random(360, 720);
                    goToSeq(actor, 11, -1, 0);
                    actor->seq = 5;
                }
            }
        }
    }
}

void logNileExit(void)
{
}
