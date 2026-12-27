/* Eliza, the player's character in "Another Vine Mess", and the glow around her. */

#define ACTOR_DATA \
    int hasSap;            /* 0xA4 */ \
    unsigned short nextSeq; /* 0xA8 */ \
    unsigned short nowSeq; /* 0xAA */ \
    unsigned short nextHeading; /* 0xAC */ \
    struct Volume *nextVolume; /* 0xB0 */ \
    unsigned short busy;   /* 0xB4 */

#include "level.h"

extern int RTA_getVirtualButtons(int pad);
extern void RTA_assignDefaultTrans(int a, int b);
extern void RTA_setAnalogOverideLeft(int a);
extern void func_800178E4(int a, int b, int c);
extern void roomSwitch(int room, int a);
extern void fly(Actor *actor);
extern int PSX_sfxIsPlaying(int voice);
extern void xaTest(int file, int channel, int seconds);
extern int xaIsPlaying(void);
extern void func_80027C7C(int a, int b);
extern Actor *findCharacter(Actor *after, char *name);
extern int func_800321E0(char *a, char *b); /* the strings are the same */
extern int lineVolumeIntersect(Vector *from, Vector *to, Bounds *bounds, Vector *out);

extern int D_8008D8F4;            /* the volumes have not been resized yet */
extern int D_8008DAB0;
extern int D_8008DC84;            /* she has reached the end */
extern int D_8008DC88;            /* which hand is climbing */
extern short D_8008DC8C;          /* voice of the last line */
extern unsigned char D_8008DC90;  /* last grunt */

static int climbUpSeqs[] = { 56, 58 };
static int climbDownSeqs[] = { 60, 59 };

void ElizaFallSound(void);
void ElizaGruntSound(void);

void vineRoomInit(void)
{
}

void vineElizaInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->flags |= 0x1000;
    actor->flags |= 0x2000;
    actor->seq = 1;
    D_8008DAB0 = 800;
    actor->nextSeq = 0;
    actor->nowSeq = 0;
    actor->heading = 3072;
    actor->nextHeading = 3072;
    actor->busy = 0;
    actor->nextVolume = 0;
    actor->hasSap = 0;
    RTA_assignDefaultTrans(0, 1);
    RTA_setAnalogOverideLeft(0);
    D_8008D8F4 = 1;
    D_8008DC84 = 0;
}

void vineElizaResponse(int message, Actor *actor)
{
    if (message == 2) {
        if (!PSX_sfxIsPlaying(D_8008DC8C)) {
            switch (RTA_random(1, 4)) {
            case 1:
                D_8008DC8C = PSX_sfxPlayR(1, 5, 60, 0, 80, 80);
                break;
            case 2:
                D_8008DC8C = PSX_sfxPlayR(1, 6, 60, 0, 80, 80);
                break;
            case 3:
                D_8008DC8C = PSX_sfxPlayR(1, 7, 60, 0, 80, 80);
                break;
            case 4:
                D_8008DC8C = PSX_sfxPlayR(1, 8, 60, 0, 80, 80);
                break;
            }
        }
        PSX_sfxPlayR(0, 0, 60, 0, 80, 80);
        func_800178E4(0, 5, 5);
        actor->hasSap = 1;
    } else if (message == 1) {
        if (actor->seq == 3) {
            if (actor->hasSap) {
                if (!PSX_sfxIsPlaying(D_8008DC8C)) {
                    switch (RTA_random(1, 2)) {
                    case 1:
                        D_8008DC8C = PSX_sfxPlayR(1, 9, 60, 0, 80, 80);
                        break;
                    case 2:
                        D_8008DC8C = PSX_sfxPlayR(1, 10, 60, 0, 80, 80);
                        break;
                    case 3:
                        if (!xaIsPlaying()) {
                            xaTest(3, 3, 2);
                        }
                        break;
                    case 4:
                        if (!xaIsPlaying()) {
                            xaTest(3, 4, 3);
                        }
                        break;
                    }
                }
                actor->hasSap = 0;
            } else {
                ElizaFallSound();
                func_800178E4(0, 8, 10);
                actor->nextSeq = 61;
                actor->nowSeq = 62;
                actor->heading = 0;
                actor->nextHeading = 0;
                actor->nextVolume = 0;
                actor->seq = 4;
                actor->busy = 1;
            }
        }
    } else if (message == 3) {
        if (actor->seq == 2) {
            ElizaFallSound();
            func_800178E4(0, 8, 10);
            actor->nextSeq = 61;
            actor->nowSeq = 62;
            actor->heading = 0;
            actor->nextHeading = 0;
            actor->nextVolume = 0;
            actor->seq = 5;
            actor->busy = 1;
        }
    }
}

void ElizaFallSound(void)
{
    if (!PSX_sfxIsPlaying(D_8008DC8C)) {
        switch (RTA_random(1, 4)) {
        case 1:
            D_8008DC8C = PSX_sfxPlayR(1, 11, 60, 0, 80, 80);
            break;
        case 2:
            D_8008DC8C = PSX_sfxPlayR(1, 12, 60, 0, 80, 80);
            break;
        case 3:
            D_8008DC8C = PSX_sfxPlayR(1, 13, 60, 0, 80, 80);
            break;
        case 4:
            D_8008DC8C = PSX_sfxPlayR(1, 14, 60, 0, 80, 80);
            break;
        }
    }
}

int nearEndOfZone(Actor *actor, Volume *volume, int heading)
{
    if (!volume) {
        return 0;
    }
    switch (heading) {
    case 1024:
        if (actor->pos.x >= volume->bounds.center.x + volume->bounds.xMax - 50) {
            return 1;
        }
        return 0;
    case 3072:
        if (actor->pos.x <= volume->bounds.center.x + volume->bounds.xMin + 50) {
            return 1;
        }
        return 0;
    case 0:
        return 0;
    case 1:
        return 0;
    }
    return 0;
}

Volume *vineAhead(Actor *actor, int x)
{
    Volume *volume;
    Vector point;

    point.x = actor->pos.x + x;
    point.y = actor->pos.y + 300;
    point.z = 0;
    volume = findVolume(0, 4, "vine");
    while (volume) {
        if (pointInVolume(&volume->bounds, &point)) {
            return volume;
        }
        volume = findVolume(volume, 4, "vine");
    }
    return 0;
}

Volume *volumeAhead(Actor *actor, int x, char *name)
{
    Volume *volume;
    Vector point;

    point.x = actor->pos.x + x;
    point.y = actor->pos.y + 300;
    point.z = 0;
    volume = findVolume(0, 4, name);
    while (volume) {
        if (pointInVolume(&volume->bounds, &point)) {
            return volume;
        }
        volume = findVolume(volume, 4, name);
    }
    return 0;
}

Volume *volumeAt(Actor *actor, int x, int y, char *name)
{
    Volume *volume;
    Vector point;

    point.x = actor->pos.x + x;
    point.y = actor->pos.y + y;
    point.z = 0;
    volume = findVolume(0, 4, name);
    while (volume) {
        if (pointInVolume(&volume->bounds, &point)) {
            return volume;
        }
        volume = findVolume(volume, 4, name);
    }
    return 0;
}

Volume *volumeBetween(Actor *actor, int x, int y, char *name)
{
    Volume *volume;
    Vector to;
    Vector from;

    from = actor->pos;
    from.y += 300;
    to.x = actor->pos.x + x;
    to.y = actor->pos.y + y;
    to.z = 0;
    volume = findVolume(0, 4, name);
    while (volume) {
        if (lineVolumeIntersect(&from, &to, &volume->bounds, 0)) {
            return volume;
        }
        volume = findVolume(volume, 4, name);
    }
    return 0;
}

void vinePostInit(void)
{
    Volume *volume;

    volume = findVolume(0, 4, "branch");
    while (volume) {
        volume->bounds.yMin -= 70;
        volume->bounds.yMax += 70;
        volume = findVolume(volume, 4, "branch");
    }
    volume = findVolume(0, 4, "vine");
    while (volume) {
        volume->bounds.xMin -= 20;
        volume->bounds.xMax += 20;
        volume = findVolume(volume, 4, "vine");
    }
}

/* seq 1 is standing on a branch, 2 on a tree, 3 on a vine, 4 and 5 falling, 6 off the screen. */
void vineElizaAI(Actor *actor)
{
    Volume *volume;
    Volume *branch = 0;
    Volume *tree = 0;
    Volume *vine = 0;
    int buttons;
    int direction;
    Vector point;

    if (D_8008D8F4) {
        vinePostInit();
        D_8008D8F4 = 0;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    volume = findVolume(0, 4, 0);
    while (volume) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            if (func_800321E0(volume->name, "tree")) {
                tree = volume;
            } else if (func_800321E0(volume->name, "branch")) {
                branch = volume;
            } else if (func_800321E0(volume->name, "vine")) {
                vine = volume;
            } else if (func_800321E0(volume->name, "offscreen")) {
                actor->seq = 6;
            } else if (func_800321E0(volume->name, "endzone")) {
                if (!D_8008DC84) {
                    func_80027C7C(16, 2);
                }
                D_8008DC84 = 1;
                return;
            }
        }
        volume = findVolume(volume, 4, 0);
    }
    actor->pos.z = 0;

    buttons = RTA_getVirtualButtons(1);
    direction = 0;
    if (buttons & 8) {
        direction = 3;
    }
    if (buttons & 2) {
        direction = 4;
    }
    if (buttons & 1) {
        direction = 1;
    }
    if (buttons & 4) {
        direction = 2;
    }

    if (actor->seq == 4) {
        branch = volumeBetween(actor, 0, 400, "branch");
        if (branch) {
            func_800178E4(0, 5, 5);
            actor->nextSeq = 75;
            actor->nowSeq = 0;
            actor->heading = 0;
            actor->nextHeading = 0;
            actor->nextVolume = branch;
            actor->seq = 1;
            actor->busy = 1;
        }
    }

    if (!actor->busy) {
        switch (actor->seq) {
        case 6:
            if (!PSX_sfxIsPlaying(D_8008DC8C)) {
                roomSwitch(D_8008DA88->level, 1);
            }
            break;
        case 1:
            switch (direction) {
            case 0:
                actor->nextSeq = 0;
                actor->nowSeq = 0;
                break;
            case 3:
                volume = volumeAhead(actor, 150, 0);
                if (volume) {
                    if (func_800321E0(volume->name, "vine")) {
                        actor->nextSeq = 71;
                        actor->nowSeq = 51;
                        actor->nextHeading = 0;
                        actor->nextVolume = volume;
                        actor->busy = 1;
                        actor->seq = 3;
                    } else if (func_800321E0(volume->name, "tree")) {
                        actor->heading = 1024;
                        actor->nextSeq = 71;
                        actor->nowSeq = 57;
                        actor->nextHeading = 0;
                        actor->nextVolume = volume;
                        actor->busy = 1;
                        actor->seq = 2;
                    } else {
                        actor->nextSeq = 32;
                        actor->nowSeq = 32;
                        actor->heading = 1024;
                        actor->nextHeading = 1024;
                    }
                } else {
                    actor->nextSeq = 32;
                    actor->nowSeq = 32;
                    actor->heading = 1024;
                    actor->nextHeading = 1024;
                }
                break;
            case 4:
                volume = volumeAhead(actor, -150, 0);
                if (volume) {
                    if (func_800321E0(volume->name, "vine")) {
                        actor->nextSeq = 72;
                        actor->nowSeq = 51;
                        actor->nextHeading = 0;
                        actor->nextVolume = volume;
                        actor->busy = 1;
                        actor->seq = 3;
                    } else if (func_800321E0(volume->name, "tree")) {
                        actor->heading = 3072;
                        actor->nextSeq = 72;
                        actor->nowSeq = 57;
                        actor->nextHeading = 0;
                        actor->nextVolume = volume;
                        actor->busy = 1;
                        actor->seq = 2;
                    } else {
                        actor->nextSeq = 32;
                        actor->nowSeq = 32;
                        actor->heading = 3072;
                        actor->nextHeading = 3072;
                    }
                } else {
                    actor->nextSeq = 32;
                    actor->nowSeq = 32;
                    actor->heading = 3072;
                    actor->nextHeading = 3072;
                }
                break;
            case 2:
                if (vine) {
                    actor->nextSeq = 80;
                    actor->nowSeq = 51;
                    actor->heading = 0;
                    actor->nextHeading = 0;
                    actor->nextVolume = vine;
                    actor->busy = 1;
                    actor->seq = 3;
                }
            case 1:
                if (tree) {
                    if (actor->heading == 1024) {
                        actor->nextSeq = 71;
                    } else {
                        actor->nextSeq = 72;
                    }
                    actor->nowSeq = 57;
                    actor->nextHeading = 0;
                    actor->nextVolume = tree;
                    actor->busy = 1;
                    actor->seq = 2;
                }
                break;
            }
            break;
        case 2:
            switch (direction) {
            case 0:
                actor->nextSeq = 57;
                actor->nowSeq = 57;
                break;
            case 3:
                ElizaGruntSound();
                if (branch) {
                    point = actor->pos;
                    point.x += 150;
                    if (pointInVolume(&branch->bounds, &point)) {
                        actor->nextSeq = 73;
                        actor->nextHeading = 1024;
                        actor->nowSeq = 0;
                        actor->nextVolume = branch;
                        actor->busy = 1;
                        actor->seq = 1;
                    }
                }
                break;
            case 4:
                ElizaGruntSound();
                if (branch) {
                    point = actor->pos;
                    point.x -= 150;
                    if (pointInVolume(&branch->bounds, &point)) {
                        actor->nextSeq = 74;
                        actor->nextHeading = 3072;
                        actor->nowSeq = 0;
                        actor->nextVolume = branch;
                        actor->busy = 1;
                        actor->seq = 1;
                    }
                }
                break;
            case 1:
                ElizaGruntSound();
                tree = volumeAt(actor, 0, 300, "tree");
                if (tree) {
                    actor->nextSeq = 56;
                    actor->nowSeq = 56;
                } else {
                    actor->nextSeq = 57;
                    actor->nowSeq = 57;
                }
                break;
            case 2:
                tree = volumeAt(actor, 0, -80, "tree");
                if (tree) {
                    actor->nextSeq = 60;
                    actor->nowSeq = 60;
                } else {
                    actor->nextSeq = 57;
                    actor->nowSeq = 57;
                }
                break;
            }
            break;
        case 3:
            if (!actor->hasSap) {
                actor->pos.y -= 5;
            }
            vine = volumeAt(actor, 0, 300, "vine");
            if (!vine) {
                actor->nextSeq = 61;
                actor->nowSeq = 62;
                actor->heading = 0;
                actor->nextHeading = 0;
                actor->nextVolume = 0;
                actor->seq = 4;
                actor->busy = 1;
                break;
            }
            switch (direction) {
            case 0:
                actor->nextSeq = 51;
                actor->nowSeq = 51;
                break;
            case 3:
                ElizaGruntSound();
                vine = vineAhead(actor, 300);
                if (vine) {
                    actor->move = 0;
                    actor->nextSeq = 55;
                    actor->nowSeq = 51;
                    actor->heading = 0;
                    actor->nextHeading = 0;
                    actor->nextVolume = vine;
                    actor->seq = 3;
                    actor->busy = 1;
                }
                break;
            case 4:
                ElizaGruntSound();
                vine = vineAhead(actor, -300);
                if (vine) {
                    actor->move = 0;
                    actor->nextSeq = 54;
                    actor->nowSeq = 51;
                    actor->heading = 0;
                    actor->nextHeading = 0;
                    actor->nextVolume = vine;
                    actor->seq = 3;
                    actor->busy = 1;
                }
                break;
            case 1:
                ElizaGruntSound();
                branch = volumeAt(actor, 0, 400, "branch");
                if (branch) {
                    actor->nextSeq = 75;
                    actor->nowSeq = 0;
                    actor->heading = 0;
                    actor->nextHeading = 0;
                    actor->nextVolume = branch;
                    actor->seq = 1;
                    actor->busy = 1;
                } else {
                    vine = volumeAt(actor, 0, 400, "vine");
                    if (vine) {
                        actor->nextSeq = 52;
                        actor->nowSeq = 52;
                    } else {
                        actor->nextSeq = 51;
                        actor->nowSeq = 51;
                    }
                }
                break;
            case 2:
                actor->nextSeq = 53;
                actor->nowSeq = 53;
                break;
            }
            break;
        }
    }

    switch (actor->nextSeq) {
    case 32:
        if (nearEndOfZone(actor, branch, actor->heading)) {
            actor->nextSeq = 0;
            actor->nowSeq = 0;
        }
        break;
    case 0:
        break;
    case 72:
        break;
    case 57:
        break;
    }

    switch (actor->nextSeq) {
    case 56:
    case 58:
        if (goToSeq(actor, climbUpSeqs[D_8008DC88], -1, 1) > 0) {
            D_8008DC88 = !D_8008DC88;
        }
        break;
    case 60:
    case 59:
        if (goToSeq(actor, climbDownSeqs[D_8008DC88], -1, 1) > 0) {
            D_8008DC88 = !D_8008DC88;
        }
        break;
    default:
        goToSeq(actor, actor->nowSeq, actor->nextSeq, 0);
        break;
    }
    fly(actor);

    if (actor->move == actor->nowSeq) {
        actor->nextSeq = actor->nowSeq;
        actor->heading = actor->nextHeading;
        if (volume = actor->nextVolume) {
            if (func_800321E0(volume->name, "tree")) {
                actor->pos.x = volume->bounds.center.x;
            } else if (func_800321E0(volume->name, "branch")) {
                actor->pos.y = volume->bounds.center.y;
            } else if (func_800321E0(volume->name, "vine")) {
                actor->pos.x = volume->bounds.center.x;
            }
        }
        actor->busy = 0;
    }
}

void ElizaGruntSound(void)
{
    if (!PSX_sfxIsPlaying(D_8008DC8C)) {
        switch (RTA_random(0, 800)) {
        case 0:
            if (D_8008DC90 != 0) {
                D_8008DC8C = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
            }
            D_8008DC90 = 0;
            break;
        case 1:
            if (D_8008DC90 != 1) {
                D_8008DC8C = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
            }
            D_8008DC90 = 1;
            break;
        case 2:
            if (D_8008DC90 != 2) {
                D_8008DC8C = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
            }
            D_8008DC90 = 2;
            break;
        case 3:
            if (D_8008DC90 != 3) {
                D_8008DC8C = PSX_sfxPlayR(1, 3, 60, 0, 80, 80);
            }
            D_8008DC90 = 3;
            break;
        case 4:
            if (D_8008DC90 != 4) {
                D_8008DC8C = PSX_sfxPlayR(1, 4, 60, 0, 80, 80);
            }
            D_8008DC90 = 4;
            break;
        }
    }
}

void vineElizaExit(void)
{
}

void vineGlowInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->flags |= 0x20000;
    actor->flags |= 0x2000;
    actor->flags |= 0x20;
}

void vineGlowResponse(void)
{
}

/* The glow follows Eliza, and shows while she has sap on her. */
void vineGlowAI(Actor *actor)
{
    Actor *eliza;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    actor->pos.z = 0;
    eliza = findCharacter(0, "vineeliza");
    actor->pos.x = eliza->pos.x;
    actor->pos.y = eliza->pos.y;
    actor->pos.z = eliza->pos.z;
    if (eliza->hasSap) {
        actor->flags &= ~0x20;
    } else {
        actor->flags |= 0x20;
    }
}

void vineGlowExit(void)
{
}
