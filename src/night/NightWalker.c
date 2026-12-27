/* The nightwalkers, and the howler monkeys and Kinka, who are the same actor with another kind. */

#include "night/night.h"

extern int RTA_random(int min, int max);
extern void faceTarget(Actor *actor, Vector *target, int step, int a);

extern short D_8008DCE0;          /* voice of the last line */
extern unsigned char D_8008DCE4;  /* one howler has a part in the opening scene */
extern unsigned char D_8008DCE5;  /* one Kinka has too */
extern Marker *D_8008DCE8;        /* where they stand in it */
extern unsigned char D_801FB354[][4]; /* the marker above, left of, below and right of each, 0 is none */
extern unsigned char D_801FB4BC[];    /* the ways out of rooms 12, 11, 10 and 9 */
extern unsigned char D_801FB4D4[];
extern unsigned char D_801FB4E8[];
extern unsigned char D_801FB4F8[];

int checkCaughtEliza(Actor *actor);
signed char determineFleeDirectionLR(Actor *actor);
signed char determineFleeDirectionUD(Actor *actor);
void ElizaShooTalk(Actor *actor);
int nightSearchPath(Actor *actor);

void nightWalkerInit(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 1;
    actor->flags |= 0x20000;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
}

void nightWalkerInit2(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 2;
    actor->flags |= 0x20000;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
}

void nightWalkerInit3(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 3;
    actor->flags |= 0x20000;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
}

void nightWalkerInit4(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 4;
    actor->flags |= 0x20000;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
}

void HowlerInit1(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 9;
    actor->flags |= 0x2C000;
    actor->u.walker.kind = 4;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
}

void HowlerInit2(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 10;
    actor->flags |= 0x2C000;
    actor->u.walker.kind = 4;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
}

void HowlerInit3(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 11;
    actor->flags |= 0x2C000;
    actor->u.walker.kind = 4;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
}

void HowlerInit4(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 12;
    actor->flags |= 0x2C000;
    actor->u.walker.kind = 4;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
    if (!D_8008DA88->unk24) {
        if (!D_8008DCE4) {
            D_8008DCE4 = 1;
            D_8008DCE8 = findMarker(73);
            actor->pos = D_8008DCE8->pos;
            actor->heading = 1024;
            actor->seq = 14;
        } else {
            actor->seq = 13;
        }
    }
}

void KinkaInit1(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 9;
    actor->flags |= 0x2C000;
    actor->u.walker.kind = 3;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
}

void KinkaInit2(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 10;
    actor->flags |= 0x2C000;
    actor->u.walker.kind = 3;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
}

void KinkaInit3(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 11;
    actor->flags |= 0x2C000;
    actor->u.walker.kind = 3;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
}

void KinkaInit4(Actor *actor)
{
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.walker.place = 0;
    actor->u.walker.room = 12;
    actor->flags |= 0x2E000;
    actor->u.walker.kind = 3;
    actor->u.walker.unkB5 = 0;
    actor->u.walker.active = 1;
    actor->u.walker.unkB6 = 32;
    if (!D_8008DA88->unk24) {
        if (!D_8008DCE5) {
            D_8008DCE5 = 1;
            D_8008DCE8 = findMarker(73);
            actor->heading = 1024;
            actor->seq = 14;
            actor->pos = D_8008DCE8->pos;
        } else {
            actor->seq = 13;
        }
    }
}

/* 6 is Eliza tagging it, 2 sends it back to the start, but nothing here sends that. */
void nightWalkerResponse(int message, Actor *actor)
{
    if (message == 6 && !actor->u.walker.tagged) {
        actor->seq = 7;
        goToSeq(actor, 4, -1, 0);
        actor->u.walker.tagged = 1;
    }
    if (message == 2) {
        actor->seq = 0;
    }
}

/* seq 0 is starting, 1 choosing the way, 2 walking, 6 climbing, 7 being tagged, 8 running after that,
   9 following the path out, 11 having caught Eliza, 12 to 14 the opening scene.
   Nightwalkers go towards Eliza unless a gem is in use. The others always go away from her. */
void nightWalkerAI(Actor *actor)
{
    int count;
    signed char way;
    int i;
    int directions;
    unsigned char back;
    unsigned char old;
    short yaw;
    signed char flee;
    Marker *marker;

    if (D_8008DA88->unk03 == 13) {
        actor->flags |= 0x20;
        return;
    }
    if (actor->u.walker.room != D_8008DA88->unk03 && actor->u.walker.room + 4 != D_8008DA88->unk03) {
        actor->flags |= 0x20;
        return;
    }
    if (!actor->u.walker.active) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    directions = actor->u.walker.directions;
    if (!D_8008DD0A && actor->u.walker.fleeing == 1 && D_8008DA88->level == 33) {
        actor->u.walker.fleeing = 0;
    }
    if (D_8008DD00 == 1) {
        actor->u.walker.fleeing = 0;
    }
    if (actor->u.walker.timer > 0) {
        actor->u.walker.timer--;
    }
    if (checkCaughtEliza(actor)) {
        actor->seq = 11;
        D_8008DD0C->response(8, D_8008DD0C);
    }

    switch (actor->seq) {
    case 0:
        actor->u.walker.hand = 1;
        for (i = 0; i < 100; i++) {
            marker = findMarker(i);
            if (marker && findDistance(&actor->pos, &marker->pos) < 100) {
                actor->u.walker.place = i;
                actor->u.walker.last = 0;
                actor->u.walker.target = 0;
            }
        }
        if (actor->u.walker.kind != 3 && actor->u.walker.kind != 4) {
            actor->u.walker.kind = RTA_random(1, 2);
        }
        actor->u.walker.tagged = 0;
    case 1:
        if (actor->u.walker.target) {
            actor->pos = actor->u.walker.target->pos;
        }
        count = 0;
        way = -1;
        for (i = 0; i < 4; i++) {
            if (D_801FB354[actor->u.walker.place][i]) {
                count++;
            }
        }
        if (count == 1) {
            for (i = 0; i < 4; i++) {
                if (D_801FB354[actor->u.walker.place][i]) {
                    way = i;
                }
            }
        } else if (findDistance(&D_8008DD0C->pos, &actor->pos) < 750) {
            yaw = RTA_getYawToTargetNight(&actor->pos, &D_8008DD0C->pos);
            if (!D_8008DD0A && actor->u.walker.kind < 3) {
                if (yaw < -512 && yaw >= -1536) {
                    way = 3;
                } else if ((yaw > -512 && yaw <= 0) || (yaw < 512 && yaw > 0)) {
                    way = 2;
                } else if (yaw >= 512 && yaw < 1536) {
                    way = 1;
                } else {
                    way = 0;
                }
            } else if (actor->u.walker.kind != 3) {
                if (yaw < -512 && yaw >= -1536) {
                    way = 1;
                } else if ((yaw > -512 && yaw <= 0) || (yaw < 512 && yaw > 0)) {
                    way = 0;
                } else if (yaw >= 512 && yaw < 1536) {
                    way = 3;
                } else {
                    way = 2;
                }
            } else if (yaw <= -1 && yaw >= -2048) {
                way = 1;
            } else {
                way = 3;
            }
        }
        if (count != 1) {
            if (way == -1) {
                way = RTA_random(0, 3);
            }
            if (actor->u.walker.kind != 3) {
                if ((!D_8008DD0A && actor->u.walker.kind < 3)
                    || findDistance(&actor->pos, &D_8008DD0C->pos) > 750) {
                    while (!D_801FB354[actor->u.walker.place][way]
                           || actor->u.walker.last == D_801FB354[actor->u.walker.place][way]) {
                        way = RTA_random(0, 3);
                    }
                } else {
                    back = 0;
                    old = way;
                    while (!D_801FB354[actor->u.walker.place][way] || back == 1) {
                        way = RTA_random(0, 3);
                        switch (way) {
                        case 0:
                            if (old == 2) {
                                back = 1;
                            } else {
                                back = 0;
                            }
                            break;
                        case 1:
                            if (old == 3) {
                                back = 1;
                            } else {
                                back = 0;
                            }
                            break;
                        case 2:
                            if (old == 0) {
                                back = 1;
                            } else {
                                back = 0;
                            }
                            break;
                        case 3:
                            if (old == 1) {
                                back = 1;
                            } else {
                                back = 0;
                            }
                            break;
                        }
                    }
                }
            } else {
                way = RTA_random(0, 1);
                if (way == 0) {
                    way = 1;
                } else {
                    way = 3;
                }
                while (!D_801FB354[actor->u.walker.place][way]) {
                    way = RTA_random(0, 1);
                    if (way == 0) {
                        way = 1;
                    } else {
                        way = 3;
                    }
                }
            }
        }
        actor->u.walker.directions = 0;
        actor->u.walker.last = actor->u.walker.place;
        actor->u.walker.place = D_801FB354[actor->u.walker.place][way];
        actor->u.walker.target = findMarker(actor->u.walker.place);
        switch (way) {
        case 0:
            actor->u.walker.directions |= 1;
            actor->seq = 6;
            break;
        case 2:
            actor->u.walker.directions |= 4;
            actor->seq = 6;
            break;
        case 1:
            actor->u.walker.directions |= 8;
            actor->seq = 2;
            if (actor->u.walker.kind == 1) {
                goToSeq(actor, 1, -1, 0);
            } else if (actor->u.walker.kind == 2) {
                goToSeq(actor, 2, -1, 0);
            } else if (actor->u.walker.kind == 4) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 1, -1, 0);
            }
            break;
        case 3:
            actor->u.walker.directions |= 2;
            actor->seq = 2;
            if (actor->u.walker.kind == 1) {
                goToSeq(actor, 1, -1, 0);
            } else if (actor->u.walker.kind == 2) {
                goToSeq(actor, 2, -1, 0);
            } else if (actor->u.walker.kind == 4) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 1, -1, 0);
            }
            break;
        }
        break;
    case 2:
        if ((D_8008DD0A || actor->u.walker.kind == 4) && !actor->u.walker.fleeing) {
            flee = determineFleeDirectionLR(actor);
            if (flee != -1) {
                if (flee == 1) {
                    directions = 8;
                } else {
                    directions = 2;
                }
            }
        }
        if (findDistance(&actor->pos, &actor->u.walker.target->pos) < 100) {
            actor->seq = 1;
        }
        if (directions & 2) {
            actor->heading = 1024;
        } else {
            actor->heading = 3072;
        }
        break;
    case 6:
        if (findDistance(&actor->pos, &actor->u.walker.target->pos) < 100) {
            actor->seq = 1;
            actor->flags &= ~0x2000;
            actor->flags &= ~0x80000;
            break;
        }
        if ((D_8008DD0A || actor->u.walker.kind >= 3) && !actor->u.walker.fleeing) {
            flee = determineFleeDirectionUD(actor);
            if (flee != -1) {
                if (flee == 0) {
                    directions = 1;
                } else {
                    directions = 4;
                }
            }
        }
        if (checkInDown(actor) || checkInUp(actor)) {
            if (directions & 4) {
                actor->heading = 0;
            } else {
                actor->heading = 2048;
            }
            actor->seq = 6;
            actor->u.walker.unkAE = 1;
            if (actor->u.walker.kind == 1) {
                goToSeq(actor, 1, -1, 0);
            } else if (actor->u.walker.kind == 2) {
                goToSeq(actor, 2, -1, 0);
            } else if (actor->u.walker.kind == 4) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 1, -1, 0);
            }
            break;
        }
        if (directions & 1) {
            actor->heading = 2048;
        } else if (directions & 4) {
            actor->heading = 0;
        }
        if (actor->heading == 0 || actor->heading == 2048) {
            if (actor->u.walker.kind != 4) {
                if (actor->heading == 0) {
                    actor->flags |= 0x2000;
                    actor->flags |= 0x80000;
                    if (actor->move == 3) {
                        actor->heading = 2048;
                        if (goToSeq(actor, 3, -1, 0) > 1) {
                            goToSeq(actor, 5, -1, 0);
                            actor->u.walker.hand = 1;
                            actor->heading = 0;
                        }
                    } else if (actor->move == 4) {
                        actor->heading = 2048;
                        if (goToSeq(actor, 4, -1, 0) > 1) {
                            goToSeq(actor, 6, -1, 0);
                            actor->u.walker.hand = 0;
                            actor->heading = 0;
                        }
                    } else if (actor->u.walker.hand == 1) {
                        if (goToSeq(actor, 5, -1, 0) > 1) {
                            actor->u.walker.hand = 0;
                            goToSeq(actor, 6, -1, 0);
                        }
                    } else if (goToSeq(actor, 6, -1, 0) > 1) {
                        actor->u.walker.hand = 1;
                        goToSeq(actor, 5, -1, 0);
                    }
                } else {
                    actor->flags |= 0x2000;
                    actor->flags |= 0x80000;
                    if (actor->move == 5) {
                        actor->heading = 0;
                        if (goToSeq(actor, 5, -1, 0) > 1) {
                            goToSeq(actor, 3, -1, 0);
                            actor->u.walker.hand = 1;
                            actor->heading = 2048;
                        }
                    } else if (actor->move == 6) {
                        actor->heading = 0;
                        if (goToSeq(actor, 6, -1, 0) > 1) {
                            goToSeq(actor, 4, -1, 0);
                            actor->u.walker.hand = 0;
                            actor->heading = 2048;
                        }
                    } else if (actor->u.walker.hand == 1) {
                        if (goToSeq(actor, 3, -1, 0) > 1) {
                            actor->u.walker.hand = 0;
                            goToSeq(actor, 4, -1, 0);
                        }
                    } else if (goToSeq(actor, 4, -1, 0) > 1) {
                        actor->u.walker.hand = 1;
                        goToSeq(actor, 3, -1, 0);
                    }
                }
            } else {
                goToSeq(actor, 1, -1, 0);
            }
        }
        break;
    case 7:
        actor->flags &= ~0x2000;
        if (goToSeq(actor, 4, -1, 0) > 1) {
            actor->seq = 8;
            actor->u.walker.unkB6 = 64;
            ElizaShooTalk(actor);
        }
        break;
    case 8:
        goToSeq(actor, 5, -1, 0);
        if (findDistance(&actor->pos, &actor->u.walker.target->pos) < 100 && nightSearchPath(actor) == -1) {
            actor->pos = actor->u.walker.target->pos;
            actor->u.walker.directions = 0;
            count = 0;
            way = -1;
            for (i = 0; i < 4; i++) {
                if (D_801FB354[actor->u.walker.place][i]) {
                    count++;
                }
            }
            if (count == 1) {
                for (i = 0; i < 4; i++) {
                    if (D_801FB354[actor->u.walker.place][i]) {
                        way = i;
                    }
                }
            } else if (findDistance(&D_8008DD0C->pos, &actor->pos) < 750) {
                yaw = RTA_getYawToTargetNight(&actor->pos, &D_8008DD0C->pos);
                if (actor->u.walker.kind != 3) {
                    if (yaw < -512 && yaw >= -1536) {
                        way = 1;
                    } else if ((yaw > -512 && yaw <= 0) || (yaw < 512 && yaw > 0)) {
                        way = 0;
                    } else if (yaw >= 512 && yaw < 1536) {
                        way = 3;
                    } else {
                        way = 2;
                    }
                } else if (yaw <= -1 && yaw >= -2048) {
                    way = 1;
                } else {
                    way = 3;
                }
            }
            if (count != 1) {
                if (way == -1) {
                    way = RTA_random(0, 3);
                }
                if (actor->u.walker.kind != 3) {
                    while (!D_801FB354[actor->u.walker.place][way]
                           || actor->u.walker.last == D_801FB354[actor->u.walker.place][way]) {
                        way = RTA_random(0, 3);
                    }
                } else {
                    way = RTA_random(0, 1);
                    if (way == 0) {
                        way = 1;
                    } else {
                        way = 3;
                    }
                    while (!D_801FB354[actor->u.walker.place][way]) {
                        way = RTA_random(0, 1);
                        if (way == 0) {
                            way = 1;
                        } else {
                            way = 3;
                        }
                    }
                }
            }
            actor->u.walker.last = actor->u.walker.place;
            actor->u.walker.place = D_801FB354[actor->u.walker.place][way];
            actor->u.walker.target = findMarker(actor->u.walker.place);
            switch (way) {
            case 0:
                actor->u.walker.directions |= 1;
                actor->heading = 2048;
                break;
            case 2:
                actor->u.walker.directions |= 4;
                actor->heading = 0;
                break;
            case 1:
                actor->u.walker.directions |= 8;
                actor->heading = 3072;
                break;
            case 3:
                actor->u.walker.directions |= 2;
                actor->heading = 1024;
                break;
            }
        }
        break;
    case 9:
        marker = actor->u.walker.target;
        if (findDistance(&actor->pos, &actor->u.walker.target->pos) < 100) {
            actor->pos = marker->pos;
            actor->u.walker.step++;
            if (actor->u.walker.path[actor->u.walker.step & 0xFF] != 255) {
                actor->u.walker.target = marker = findMarker(actor->u.walker.path[actor->u.walker.step & 0xFF]);
                faceTarget(actor, &marker->pos, 2048, 0);
            } else {
                actor->u.walker.active = 0;
            }
        }
        break;
    case 11:
        goToSeq(actor, 8, -1, 0);
        break;
    case 13:
        if (actor->u.walker.kind == 3) {
            goToSeq(actor, 0, -1, 0);
        } else {
            goToSeq(actor, 0, -1, 0);
        }
        if (D_8008DCE6 == 1) {
            actor->seq = 0;
        }
        break;
    case 12:
        if (actor->u.walker.kind == 3) {
            if (goToSeq(actor, 6, -1, 0) > 1) {
                actor->seq = 0;
                D_8008DCE6 = 1;
                break;
            }
        } else {
            if (goToSeq(actor, 6, -1, 0) > 1) {
                actor->seq = 0;
                D_8008DCE6 = 1;
                break;
            }
        }
        if (D_8008DCE6 == 1) {
            actor->seq = 0;
        }
    case 14:
        if (actor->u.walker.kind == 3) {
            D_8008DCE7++;
        }
        if (D_8008DCE7 > 20) {
            actor->seq = 12;
        }
        if (D_8008DCE6 == 1) {
            actor->seq = 0;
        }
        break;
    }
    nightWalk(actor);
}

/* Only the nightwalkers catch her, and not from behind. */
int checkCaughtEliza(Actor *actor)
{
    short distance;
    short yaw;

    if (actor->u.walker.kind >= 3) {
        return 0;
    }
    distance = findDistance(&actor->pos, &D_8008DD0C->pos);
    if (((actor->heading == 2048 || actor->heading == 0) && distance < 150)
        || ((actor->heading == 1024 || actor->heading == 3072) && distance < 300)) {
        yaw = RTA_getYawToTargetNight(&actor->pos, &D_8008DD0C->pos);
        switch (actor->heading) {
        case 0:
            if ((yaw > 1024 && yaw < 2048) || (yaw < -1024 && yaw > -2048)) {
                return 0;
            }
            break;
        case 1024:
            if (yaw > 0 && yaw < 2048) {
                return 0;
            }
            break;
        case 2048:
            if ((yaw < 1024 && yaw > 0) || (yaw > -1024 && yaw < 0)) {
                return 0;
            }
            break;
        case 3072:
            if (yaw < 0 && yaw > -2048) {
                return 0;
            }
            break;
        }
        return 1;
    }
    return 0;
}

/* Turns it away from Eliza while it walks. Returns the way it chose, or -1. */
signed char determineFleeDirectionLR(Actor *actor)
{
    unsigned char i;
    unsigned char count;
    signed char way;
    short yaw;

    count = 0;
    for (i = 0; i < 4; i++) {
        if (D_801FB354[actor->u.walker.place][i]) {
            count++;
        }
    }
    if (count == 1) {
        return -1;
    }
    if (findDistance(&D_8008DD0C->pos, &actor->pos) < 750) {
        yaw = RTA_getYawToTargetNight(&actor->pos, &D_8008DD0C->pos);
        if (yaw < 0 && yaw > -2048) {
            way = 1;
        } else {
            way = 3;
        }
        if (!D_801FB354[actor->u.walker.place][way]) {
            return -1;
        }
        actor->u.walker.last = actor->u.walker.place;
        actor->u.walker.place = D_801FB354[actor->u.walker.place][way];
        actor->u.walker.target = findMarker(actor->u.walker.place);
        actor->u.walker.fleeing = 1;
        switch (way) {
        case 1:
            actor->u.walker.directions = 8;
            actor->seq = 2;
            if (actor->u.walker.kind == 1) {
                goToSeq(actor, 1, -1, 0);
            } else if (actor->u.walker.kind == 2) {
                goToSeq(actor, 2, -1, 0);
            } else if (actor->u.walker.kind == 4) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 1, -1, 0);
            }
            break;
        case 3:
            actor->u.walker.directions = 2;
            actor->seq = 2;
            if (actor->u.walker.kind == 1) {
                goToSeq(actor, 1, -1, 0);
            } else if (actor->u.walker.kind == 2) {
                goToSeq(actor, 2, -1, 0);
            } else if (actor->u.walker.kind == 4) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 1, -1, 0);
            }
            break;
        }
    } else {
        return -1;
    }
    return way;
}

/* The same while it climbs. */
signed char determineFleeDirectionUD(Actor *actor)
{
    unsigned char i;
    unsigned char count;
    signed char way;
    short yaw;

    count = 0;
    for (i = 0; i < 4; i++) {
        if (D_801FB354[actor->u.walker.place][i]) {
            count++;
        }
    }
    if (count == 1) {
        return -1;
    }
    if (findDistance(&actor->pos, &D_8008DD0C->pos) < 750) {
        yaw = RTA_getYawToTargetNight(&actor->pos, &D_8008DD0C->pos);
        if ((yaw > -1024 && yaw <= 0) || (yaw < 1024 && yaw > 0)) {
            way = 0;
        } else {
            way = 2;
        }
        if (!D_801FB354[actor->u.walker.place][way]) {
            return -1;
        }
        actor->u.walker.last = actor->u.walker.place;
        actor->u.walker.place = D_801FB354[actor->u.walker.place][way];
        actor->u.walker.target = findMarker(actor->u.walker.place);
        actor->u.walker.fleeing = 1;
        switch (way) {
        case 0:
            actor->u.walker.directions = 1;
            actor->seq = 6;
            if (actor->u.walker.kind != 4) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 1, -1, 0);
            }
            break;
        case 2:
            actor->u.walker.directions = 4;
            actor->seq = 6;
            if (actor->u.walker.kind != 4) {
                goToSeq(actor, 1, -1, 0);
            } else {
                goToSeq(actor, 1, -1, 0);
            }
            break;
        }
    } else {
        return -1;
    }
    return way;
}

/* What Eliza says when she has tagged one. */
void ElizaShooTalk(Actor *actor)
{
    int line;

    line = RTA_random(0, 3);
    if (!PSX_sfxIsPlaying(D_8008DCE0)) {
        if (actor->u.walker.kind == 3) {
            switch (line) {
            case 0:
                D_8008DCE0 = PSX_sfxPlayR(2, 4, 60, 0, 80, 80);
                break;
            case 1:
                D_8008DCE0 = PSX_sfxPlayR(2, 6, 60, 0, 80, 80);
                break;
            case 2:
                D_8008DCE0 = PSX_sfxPlayR(2, 7, 60, 0, 80, 80);
                break;
            case 3:
                D_8008DCE0 = PSX_sfxPlayR(2, 5, 60, 0, 80, 80);
                break;
            }
        } else {
            switch (line) {
            case 0:
                D_8008DCE0 = PSX_sfxPlayR(2, 2, 60, 0, 80, 80);
                break;
            case 1:
                D_8008DCE0 = PSX_sfxPlayR(2, 0, 60, 0, 80, 80);
                break;
            case 2:
                D_8008DCE0 = PSX_sfxPlayR(2, 1, 60, 0, 80, 80);
                break;
            case 3:
                D_8008DCE0 = PSX_sfxPlayR(2, 3, 60, 0, 80, 80);
                break;
            }
        }
    }
}

/* Puts it on the room's path out if it has reached a marker on it. Returns -1 if not. */
int nightSearchPath(Actor *actor)
{
    unsigned char *path;
    int i;

    switch (D_8008DA88->unk03) {
    case 9:
        path = D_801FB4F8;
        break;
    case 10:
        path = D_801FB4E8;
        break;
    case 11:
        path = D_801FB4D4;
        break;
    case 12:
        path = D_801FB4BC;
        break;
    }
    for (i = 0; path[i] != 255; i++) {
        if (actor->u.walker.target->id == path[i]) {
            actor->seq = 9;
            actor->u.walker.path = path;
            actor->u.walker.step = i;
            return i;
        }
    }
    return -1;
}

void nightWalkerExit(void)
{
}
