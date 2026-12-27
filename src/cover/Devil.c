/* The Tasmanian devils in "Cover Your Tracks", two for each room: devil1 to devil4 in the
   first part, devil1b to devil4b in the second. They walk along a path of markers, and
   chase Eliza when they see her. */

#include "cover/cover.h"

extern int abs(int a);
extern void fly(Actor *actor);
extern int canSeeCone(Actor *actor, Vector *from, Vector *to, int a, int b, short heading, int width);

extern unsigned char D_8008DF78;  /* last line while chasing */
extern Actor *devilElizaPtr;
extern unsigned int devilTime;
extern int D_8008DF88;            /* move and seq to go back to after the eagle */
extern int D_8008DF8C;

/* The paths. 250 is the end. */
extern unsigned char D_801FA78C[];
extern unsigned char D_801FA798[];
extern unsigned char D_801FA7AC[];
extern unsigned char D_801FA7C0[];
extern unsigned char D_801FA7D8[];
extern unsigned char D_801FA7E8[];
extern unsigned char D_801FA7FC[];
extern unsigned char D_801FA814[];
extern unsigned char D_801FA828[];

/* The markers that can be seen from each marker, one for each direction, 0 is none. */
extern unsigned char D_801FA890[][4];     /* in the second part */
extern unsigned char D_801FAC8C[][4];     /* in the first */
extern unsigned char *covCanSeePath[255];

void devilFaceFirstMarker(Actor *actor, unsigned char *path);
void devilInitMarkerCanSee(void);
int devilMoveOnPath(Actor *actor, unsigned char *path, unsigned char *step, short *turn);
int devilCaughtEliza(Actor *actor, Actor *eliza);
int devilMoveChase(Actor *actor, unsigned char *path, unsigned char *step, short *turn);
void devilSeesAudio(Actor *actor);
void devilSitsAudio(Actor *actor);
Marker *devilMoveOffPath(Actor *actor, unsigned char *path, unsigned char *farPath, unsigned char *step, short *turn);
Marker *devilGetNearestMarker(Actor *actor, Marker *marker, int direction);
void devilChooseAudio(Actor *actor, int chasing);

void devil1Init(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.devil.room = 1;
    actor->u.devil.unkA4 = 2;
    actor->u.devil.step = 0;
    actor->u.devil.path = D_801FA78C;
    actor->u.devil.nearPath = D_801FA78C;
    actor->u.devil.farPath = D_801FA798;
    devilTime = 0;
}

void devil2Init(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.devil.room = 2;
    actor->u.devil.unkA4 = 2;
    actor->u.devil.step = 0;
    actor->u.devil.path = D_801FA7AC;
    actor->u.devil.nearPath = D_801FA7AC;
    actor->u.devil.farPath = D_801FA7AC;
    devilTime = 0;
}

void devil3Init(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.devil.room = 3;
    actor->u.devil.unkA4 = 3;
    actor->u.devil.step = 0;
    actor->u.devil.path = D_801FA7C0;
    actor->u.devil.nearPath = D_801FA7C0;
    actor->u.devil.farPath = D_801FA7C0;
    devilTime = 0;
}

void devil4Init(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.devil.room = 4;
    actor->u.devil.unkA4 = 4;
    actor->u.devil.step = 0;
    actor->u.devil.path = D_801FA7D8;
    actor->u.devil.nearPath = D_801FA7D8;
    actor->u.devil.farPath = D_801FA7D8;
    devilTime = 0;
}

void devil1bInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.devil.room = 1;
    actor->u.devil.unkA4 = 1;
    actor->u.devil.step = 0;
    actor->u.devil.path = D_801FA7E8;
    actor->u.devil.nearPath = D_801FA7E8;
    actor->u.devil.farPath = D_801FA7E8;
    devilTime = 0;
}

void devil2bInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.devil.room = 2;
    actor->u.devil.unkA4 = 2;
    actor->u.devil.step = 0;
    actor->u.devil.path = D_801FA7FC;
    actor->u.devil.nearPath = D_801FA7FC;
    actor->u.devil.farPath = D_801FA7FC;
    devilTime = 0;
}

void devil3bInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.devil.room = 3;
    actor->u.devil.unkA4 = 3;
    actor->u.devil.step = 0;
    actor->u.devil.path = D_801FA814;
    actor->u.devil.nearPath = D_801FA814;
    actor->u.devil.farPath = D_801FA814;
    devilTime = 0;
}

void devil4bInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.devil.room = 4;
    actor->u.devil.unkA4 = 4;
    actor->u.devil.step = 0;
    actor->u.devil.path = D_801FA828;
    actor->u.devil.nearPath = D_801FA828;
    actor->u.devil.farPath = D_801FA828;
    devilTime = 0;
}

void devilResponse(void)
{
}

/* seq 0 is starting, 1 standing, 2 walking its path, 3 turning, 4 chasing Eliza, 5 having caught her,
   6 sitting while the eagle has her. */
void devilAI(Actor *actor)
{
    unsigned int distance;
    int turned;
    unsigned char line;

    if (actor->u.devil.room != D_8008DA88->unk03 || tigerWon == 1) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch ((unsigned short)actor->seq) {
    case 0:
        actor->flags |= 0x2000;
        actor->u.devil.turn = 0;
        devilFaceFirstMarker(actor, actor->u.devil.path);
        devilElizaPtr = findCharacter(0, "elizacov");
        actor->u.devil.unkCE = 0;
        if (!devilElizaPtr) {
            devilElizaPtr = findCharacter(0, "elizacov");
        }
        devilInitMarkerCanSee();
    case 1:
        goToSeq(actor, 0, -1, 1);
        actor->seq = 2;
        break;
    case 5:
        goToSeq(actor, 0, -1, 0);
        break;
    case 2:
        if (eagleActive == 1) {
            D_8008DF8C = actor->seq;
            D_8008DF88 = actor->move;
            actor->seq = 6;
            break;
        }
        actor->u.devil.turning = 0;
        devilMoveOnPath(actor, actor->u.devil.path, &actor->u.devil.step, &actor->u.devil.turn);
        goToSeq(actor, 1, -1, 1);
        distance = findDistance(&actor->pos, &devilElizaPtr->pos);
        if (canSeeCone(actor, &actor->pos, &devilElizaPtr->pos, 0, 0, actor->heading, 512) || distance < 127) {
            findDistance(&actor->pos, &devilElizaPtr->pos);
            actor->seq = 4;
            actor->u.devil.audioTime = 0;
            devilElizaPtr->u.eliza.markers = 0;
            if (!actor->u.devil.offPath) {
                actor->u.devil.target = findMarker(actor->u.devil.nearPath[actor->u.devil.step]);
            } else {
                actor->u.devil.target = findMarker(actor->u.devil.next);
            }
            devilElizaPtr->u.eliza.seen = 1;
        }
        if (devilCaughtEliza(actor, devilElizaPtr) && !devilElizaPtr->u.eliza.safe) {
            actor->seq = 5;
            if (!PSX_sfxIsPlaying(catch_sound) && !xaIsPlaying()) {
                switch (RTA_random(0, 4)) {
                case 0:
                    catch_sound = PSX_sfxPlayR(1, 3, 60, 0, 100, 100);
                    break;
                case 1:
                    catch_sound = PSX_sfxPlayR(1, 4, 60, 0, 100, 100);
                    break;
                case 2:
                    catch_sound = PSX_sfxPlayR(1, 5, 60, 0, 100, 100);
                    break;
                case 3:
                    catch_sound = PSX_sfxPlayR(1, 11, 60, 0, 100, 100);
                    break;
                case 4:
                    catch_sound = PSX_sfxPlayR(1, 12, 60, 0, 100, 100);
                    break;
                }
            }
            devilElizaPtr->response(8, devilElizaPtr);
        }
        break;
    case 3:
        if (eagleActive == 1) {
            D_8008DF8C = actor->seq;
            D_8008DF88 = actor->move;
            actor->seq = 6;
            break;
        }
        devilMoveOnPath(actor, actor->u.devil.path, &actor->u.devil.step, &actor->u.devil.turn);
        if (!actor->u.devil.turn) {
            goToSeq(actor, 1, -1, 1);
            actor->seq = 2;
        } else {
            if (actor->u.devil.turn > 0) {
            } else if (actor->u.devil.turn < 0) {
            } else {
                turned = goToSeq(actor, 1, -1, 0);
            }
            if (turned > 0) {
                goToSeq(actor, 1, -1, 1);
                actor->seq = 2;
            }
        }
        if (devilCaughtEliza(actor, devilElizaPtr) && !devilElizaPtr->u.eliza.safe) {
            actor->seq = 5;
            if (!PSX_sfxIsPlaying(catch_sound) && !xaIsPlaying()) {
                switch (RTA_random(0, 4)) {
                case 0:
                    catch_sound = PSX_sfxPlayR(1, 3, 60, 0, 100, 100);
                    break;
                case 1:
                    catch_sound = PSX_sfxPlayR(1, 4, 60, 0, 100, 100);
                    break;
                case 2:
                    catch_sound = PSX_sfxPlayR(1, 5, 60, 0, 100, 100);
                    break;
                case 3:
                    catch_sound = PSX_sfxPlayR(1, 11, 60, 0, 100, 100);
                    break;
                case 4:
                    catch_sound = PSX_sfxPlayR(1, 12, 60, 0, 100, 100);
                    break;
                }
            }
            devilElizaPtr->response(8, devilElizaPtr);
        }
        break;
    case 4:
        if (!xaIsPlaying()) {
            line = RTA_random(0, 60);
            while (D_8008DF78 == line) {
                line = RTA_random(0, 60);
            }
            switch (line) {
            case 0:
                xaTest(4, 21, 3);
                D_8008DF78 = 0;
                break;
            case 1:
                xaTest(4, 20, 3);
                D_8008DF78 = 1;
                break;
            case 2:
                xaTest(4, 22, 3);
                D_8008DF78 = 2;
                break;
            }
        }
        if (eagleActive == 1) {
            D_8008DF8C = actor->seq;
            D_8008DF88 = actor->move;
            actor->seq = 6;
            break;
        }
        devilMoveChase(actor, actor->u.devil.path, &actor->u.devil.step, &actor->u.devil.turn);
        devilSeesAudio(actor);
        if (devilCaughtEliza(actor, devilElizaPtr) && !devilElizaPtr->u.eliza.safe) {
            actor->seq = 5;
            if (!PSX_sfxIsPlaying(catch_sound) && !xaIsPlaying()) {
                switch (RTA_random(0, 4)) {
                case 0:
                    catch_sound = PSX_sfxPlayR(1, 3, 60, 0, 100, 100);
                    break;
                case 1:
                    catch_sound = PSX_sfxPlayR(1, 4, 60, 0, 100, 100);
                    break;
                case 2:
                    catch_sound = PSX_sfxPlayR(1, 5, 60, 0, 100, 100);
                    break;
                case 3:
                    catch_sound = PSX_sfxPlayR(1, 11, 60, 0, 100, 100);
                    break;
                case 4:
                    catch_sound = PSX_sfxPlayR(1, 12, 60, 0, 100, 100);
                    break;
                }
            }
            devilElizaPtr->response(8, devilElizaPtr);
        }
        break;
    case 6:
        if (findDistance(&actor->pos, &devilElizaPtr->pos) < 200) {
            devilElizaPtr->response(9, devilElizaPtr);
        }
        if (eagleActive == 1) {
            goToSeq(actor, 6, 5, 0);
        } else {
            actor->seq = D_8008DF8C;
            goToSeq(actor, D_8008DF88, -1, 0);
        }
        devilSitsAudio(actor);
        break;
    }
    fly(actor);
}

void devilFaceFirstMarker(Actor *actor, unsigned char *path)
{
    Marker *marker;

    marker = findMarker(path[0]);
    actor->u.devil.last = marker->id;
    actor->u.devil.next = marker->id;
    faceTarget(actor, &marker->pos, 2048, 0);
}

void devilInitMarkerCanSee(void)
{
    unsigned int i;

    for (i = 0; i < 255; i++) {
        switch (D_8008DA88->level) {
        case 2:
            covCanSeePath[i] = D_801FAC8C[i];
            break;
        case 3:
            covCanSeePath[i] = D_801FA890[i];
            break;
        }
    }
}

int devilMoveOnPath(Actor *actor, unsigned char *path, unsigned char *step, short *turn)
{
    Marker *marker;
    Marker *found;
    unsigned char *route;
    unsigned int distance;
    unsigned char last;
    int yaw;

    if (actor->u.devil.offPath == 1) {
        marker = findMarker(actor->u.devil.next);
    } else {
        route = path;
        marker = findMarker(route[*step]);
    }
    distance = findDistance(&actor->pos, &marker->pos);
    if (distance < 320) {
        last = actor->u.devil.next;
        if (actor->u.devil.offPath == 1) {
            found = devilMoveOffPath(actor, actor->u.devil.nearPath, actor->u.devil.farPath, step, turn);
            marker = found;
            if (actor->u.devil.offPath == 1) {
                actor->u.devil.target = found;
            } else {
                marker = findMarker(actor->u.devil.nearPath[*step]);
                actor->u.devil.target = marker;
            }
            actor->seq = 3;
        } else {
            (*step)++;
            if (route[*step] == 250) {
                *step = 0;
            } else if (route[*step] == 251) {
                actor->u.devil.unkC8 = 2;
                *step = 0;
            }
            marker = findMarker(route[*step]);
            actor->u.devil.last = last;
            actor->u.devil.next = marker->id;
            actor->u.devil.target = marker;
            actor->seq = 3;
        }
    }
    yaw = faceTarget(actor, &marker->pos, 0, turn);
    if ((abs(*turn) > 1700 || actor->u.devil.turning == 1) && abs(*turn) >= 58) {
        faceTarget(actor, &marker->pos, 512, turn);
        actor->u.devil.turning = 1;
    } else {
        faceTarget(actor, &marker->pos, 57, turn);
        actor->u.devil.turning = 0;
    }
    return yaw;
}

int devilCaughtEliza(Actor *actor, Actor *eliza)
{
    unsigned int distance;

    distance = findDistance(&actor->pos, &eliza->pos);
    if (distance < 400) {
        return 1;
    }
    return 0;
}

/* Goes to the marker nearest to Eliza that it can see. */
int devilMoveChase(Actor *actor, unsigned char *path, unsigned char *step, short *turn)
{
    Marker *target;
    Marker *marker;
    unsigned int distance;
    unsigned char last;
    int direction;
    int yaw;

    target = actor->u.devil.target;
    if (!target) {
        target = devilElizaPtr->u.eliza.marker;
    }
    if (target) {
        distance = findDistance(&actor->pos, &target->pos);
    }
    findDistance(&actor->pos, &devilElizaPtr->pos);
    if (distance < 320) {
        last = actor->u.devil.next;
        direction = -2048;
        marker = 0;
        while (!marker && direction < 2048) {
            if (canSeeCone(actor, &target->pos, &devilElizaPtr->pos, 0, 0, direction, 512)) {
                marker = devilGetNearestMarker(actor, target, direction);
            }
            direction += 1024;
        }
        if (marker) {
            actor->u.devil.target = marker;
            actor->u.devil.next = marker->id;
            actor->u.devil.last = last;
            faceTarget(actor, &marker->pos, 57, turn);
            return 0;
        }
        marker = devilMoveOffPath(actor, actor->u.devil.nearPath, actor->u.devil.farPath, step, turn);
        if (!actor->u.devil.offPath) {
            marker = findMarker(path[*step]);
        } else {
            marker = marker;
        }
        actor->u.devil.next = marker->id;
        actor->u.devil.target = findMarker(actor->u.devil.next);
        actor->u.devil.last = last;
        faceTarget(actor, &marker->pos, 0, turn);
        if ((abs(*turn) > 1700 || actor->u.devil.turning == 1) && abs(*turn) >= 58) {
            faceTarget(actor, &marker->pos, 512, turn);
            actor->u.devil.turning = 1;
        } else {
            faceTarget(actor, &marker->pos, 57, turn);
            actor->u.devil.turning = 0;
        }
        actor->seq = 3;
        devilElizaPtr->u.eliza.seen = 0;
    } else {
        yaw = faceTarget(actor, &target->pos, 0, turn);
        if ((abs(*turn) > 1700 || actor->u.devil.turning == 1) && abs(*turn) >= 58) {
            faceTarget(actor, &target->pos, 256, turn);
            actor->u.devil.turning = 1;
        } else {
            faceTarget(actor, &target->pos, 57, turn);
            actor->u.devil.turning = 0;
        }
        return yaw;
    }
    return 0;
}

void devilSeesAudio(Actor *actor)
{
    if (!actor->u.devil.audioTime) {
        actor->u.devil.audioTime = getTime();
        devilChooseAudio(actor, 1);
    } else if (getTime() - actor->u.devil.audioTime > 5000) {
        devilChooseAudio(actor, 1);
        actor->u.devil.audioTime = getTime();
    }
}

void devilSitsAudio(Actor *actor)
{
    if (devilTime) {
        if (getTime() - devilTime < 10000) {
            return;
        }
        devilTime = getTime();
    } else {
        devilTime = getTime();
        actor->u.devil.audioTime = 0;
    }
    if (!actor->u.devil.audioTime) {
        actor->u.devil.audioTime = getTime();
        devilChooseAudio(actor, 0);
    }
}

void devilExit(void)
{
}

/* Goes back to its path if the marker it is at is on it, and otherwise to any marker it can see. */
Marker *devilMoveOffPath(Actor *actor, unsigned char *path, unsigned char *farPath, unsigned char *step, short *turn)
{
    Marker *marker;
    unsigned int distance;
    unsigned char i;
    unsigned char next;
    short yaw;
    unsigned char last;
    unsigned char from;
    unsigned char count;
    unsigned char j;
    signed char choice;

    marker = findMarker(actor->u.devil.next);
    distance = findDistance(&actor->pos, &marker->pos);
    i = 0;
    while (path[i] < 250 && marker->id != path[i]) {
        i++;
    }
    if (path[i] < 250) {
        next = i;
        next++;
        if (path[next] >= 250) {
            next = 0;
        }
        faceTarget(actor, &findMarker(path[next])->pos, 0, &yaw);
        yaw = abs(yaw);
    } else {
        yaw = 0;
    }
    if (path[i] < 250 && yaw < 1200) {
        actor->u.devil.offPath = 0;
        *step = i;
        if (distance < 320) {
            (*step)++;
        }
        if (path[*step] >= 250) {
            *step = 0;
        }
        actor->u.devil.last = marker->id;
        marker = findMarker(path[*step]);
        actor->u.devil.next = marker->id;
    } else {
        actor->u.devil.offPath = 1;
        if (distance < 320) {
            last = actor->u.devil.next;
            count = 0;
            from = actor->u.devil.target->id;
            choice = -1;
            for (j = 0; j < 4; j++) {
                if (covCanSeePath[from][j]) {
                    count++;
                }
            }
            if (count == 1) {
                for (j = 0; j < 4; j++) {
                    if (covCanSeePath[from][j]) {
                        choice = j;
                    }
                }
            } else {
                choice = RTA_random(0, 3);
                while (!covCanSeePath[from][choice] || covCanSeePath[from][choice] == actor->u.devil.last) {
                    choice = RTA_random(0, 3);
                }
            }
            actor->u.devil.next = covCanSeePath[from][choice];
            actor->u.devil.last = last;
            return findMarker(actor->u.devil.next);
        }
    }
    return marker;
}

/* The marker that can be seen from this one in a direction. */
Marker *devilGetNearestMarker(Actor *actor, Marker *marker, int direction)
{
    int from;
    int side;
    int id;

    from = marker->id;
    if ((direction >= -2048 && direction <= -1536) || (direction <= 2048 && direction >= 1536)) {
        side = 0;
    } else if (direction >= -1536 && direction <= -512) {
        side = 1;
    } else if (direction >= -512 && direction <= 512) {
        side = 2;
    } else {
        side = 3;
    }
    id = covCanSeePath[from][side];
    if (!id) {
        return 0;
    }
    return findMarker(id);
}

/* Only sets audio, which nothing else reads. */
void devilChooseAudio(Actor *actor, int chasing)
{
    if (!chasing) {
        actor->u.devil.audio = 1;
    } else {
        actor->u.devil.audio = 0;
    }
    switch (actor->u.devil.audio) {
    case 0:
        actor->u.devil.audio = 1;
        break;
    case 1:
        RTA_random(1, 3);
        actor->u.devil.audio = 0;
        break;
    default:
        actor->u.devil.audio = 0;
        break;
    }
}

/* Eliza can't walk into a devil that is sitting. */
int checkCollideTiger(Actor *actor)
{
    Actor *devil;

    if (D_8008DA88->level == 2) {
        switch (D_8008DA88->unk03) {
        case 1:
            devil = findCharacter(0, "devil1");
            break;
        case 2:
            devil = findCharacter(0, "devil2");
            break;
        case 3:
            devil = findCharacter(0, "devil3");
            break;
        case 4:
            devil = findCharacter(0, "devil4");
            break;
        }
    } else {
        switch (D_8008DA88->unk03) {
        case 1:
            devil = findCharacter(0, "devil1b");
            break;
        case 2:
            devil = findCharacter(0, "devil2b");
            break;
        case 3:
            devil = findCharacter(0, "devil3b");
            break;
        case 4:
            devil = findCharacter(0, "devil4b");
            break;
        }
    }
    if (devil && devil->seq == 6 && findDistance(&devil->pos, &actor->pos) < 300) {
        return 1;
    }
    return 0;
}
