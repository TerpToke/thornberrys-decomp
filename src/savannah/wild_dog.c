/* The wild dogs in "Savannah Snarl", two for each room in the first two parts and one for each in
   the last: wilddog0 to wilddog7 with the zebra, wilddog0b to wilddog7b with Eliza riding Bongo,
   and wilddog0c to wilddog3c with Neil and Kip. They walk along a path of markers, and chase Eliza
   when they see her. */

#include "savannah/savannah.h"

extern int abs(int a);

extern int startDistance;            /* how far she was when it started waiting */
extern unsigned char D_8008DC04;     /* the room the two dogs below are of */
extern unsigned int wildDogTime;     /* only set here, and nothing reads it */
extern unsigned char chase_sound_once;
extern Actor *D_8008DC10;            /* the two dogs of the room */
extern Actor *D_8008DC14;
extern unsigned char D_8008D8E0;     /* startDistance is to be set */
extern Actor *D_8008DC58;            /* the running Bongo of the room */

/* The paths. 250 is the end, and 251 the end of a path that is walked once. */
extern unsigned char D_8008A0A8[];
extern unsigned char D_8008A0BC[];
extern unsigned char D_8008A0C8[];
extern unsigned char D_8008A0DC[];
extern unsigned char D_8008A0F0[];
extern unsigned char D_8008A0FC[];
extern unsigned char D_8008A10C[];
extern unsigned char D_8008A118[];
extern unsigned char D_8008A124[];
extern unsigned char D_8008A134[];
extern unsigned char D_8008A154[];
extern unsigned char D_8008A16C[];
extern unsigned char D_8008A184[];
extern unsigned char D_8008A194[];
extern unsigned char D_8008A1A0[];
extern unsigned char D_8008A1AC[];
extern unsigned char D_8008A1B8[];
extern unsigned char D_8008A1C4[];
extern unsigned char D_8008A2DC[];
extern unsigned char D_8008A308[];
extern unsigned char D_8008A32C[];
extern unsigned char D_8008A354[];

/* The markers that can be seen from each marker, one for each direction, 0 is none. */
extern unsigned char D_8008A3EC[][4];     /* in the second part */
extern unsigned char D_8008A5A8[][4];     /* in the last */
extern unsigned char D_8008A764[][4];     /* in the first */
extern unsigned char *canSeePath[111];

void dogInitMarkerCanSee(void);
void dogCheckCaught(Actor *actor);
void playAmbientDog(void);
int DogMoveChase(Actor *actor, unsigned char *path, unsigned char *step, short *turn);
int DogCheckSit(Actor *actor, unsigned char *path, unsigned char *step, short *turn);
Marker *DogMoveOffPath(Actor *actor, unsigned char *path, unsigned char *farPath, unsigned char *step, short *turn);
Marker *dogGetNearestMarker(Actor *actor, Marker *marker, int direction);

void wilddog0Init(Actor *actor)
{
    actor->u.dog.path = D_8008A124;
    actor->u.dog.nearPath = D_8008A124;
    actor->seq = 6;
    actor->unk62 = 6;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 1;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->flags |= 0x2000;
}

void wilddog1Init(Actor *actor)
{
    actor->seq = 6;
    actor->unk62 = 6;
    actor->u.dog.part = 1;
    actor->u.dog.step = 0;
    actor->u.dog.room = 1;
    actor->u.dog.path = D_8008A134;
    actor->u.dog.nearPath = D_8008A134;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->flags |= 0x2000;
}

void wilddog2Init(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 2;
    actor->u.dog.part = 2;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A0C8;
    actor->u.dog.nearPath = D_8008A0C8;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
}

void wilddog3Init(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 2;
    actor->u.dog.part = 3;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A0DC;
    actor->u.dog.nearPath = D_8008A0DC;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
}

void wilddog4Init(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 3;
    actor->u.dog.part = 4;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A0F0;
    actor->u.dog.nearPath = D_8008A0F0;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
}

void wilddog5Init(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 3;
    actor->u.dog.part = 5;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A0FC;
    actor->u.dog.nearPath = D_8008A0FC;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
}

void wilddog6Init(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 4;
    actor->u.dog.part = 6;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A10C;
    actor->u.dog.nearPath = D_8008A10C;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
}

void wilddog7Init(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 4;
    actor->u.dog.part = 7;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A118;
    actor->u.dog.nearPath = D_8008A118;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
}

void wilddog0BInit(Actor *actor)
{
    actor->seq = 11;
    actor->unk62 = 11;
    actor->u.dog.part = 0;
    actor->u.dog.step = 0;
    actor->u.dog.room = 1;
    actor->u.dog.path = D_8008A154;
    actor->u.dog.nearPath = D_8008A154;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog1BInit(Actor *actor)
{
    actor->seq = 11;
    actor->unk62 = 11;
    actor->u.dog.part = 1;
    actor->u.dog.step = 1;
    actor->u.dog.room = 1;
    actor->u.dog.path = D_8008A16C;
    actor->u.dog.nearPath = D_8008A16C;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog2BInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 2;
    actor->u.dog.part = 2;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A184;
    actor->u.dog.nearPath = D_8008A184;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog3BInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 2;
    actor->u.dog.part = 3;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A194;
    actor->u.dog.nearPath = D_8008A194;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog4BInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 3;
    actor->u.dog.part = 4;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A1A0;
    actor->u.dog.nearPath = D_8008A1A0;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog5BInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 3;
    actor->u.dog.part = 5;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A1AC;
    actor->u.dog.nearPath = D_8008A1AC;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog6BInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 4;
    actor->u.dog.part = 6;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A1B8;
    actor->u.dog.nearPath = D_8008A1B8;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog7BInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.room = 4;
    actor->u.dog.part = 7;
    actor->u.dog.step = 0;
    actor->u.dog.path = D_8008A1C4;
    actor->u.dog.nearPath = D_8008A1C4;
    actor->u.dog.farPath = 0;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog0CInit(Actor *actor)
{
    if (!D_8008DA88->unk23) {
        actor->seq = 11;
        actor->flags |= 0x20;
    } else {
        actor->seq = 0;
    }
    actor->unk62 = 0;
    actor->u.dog.part = 0;
    actor->u.dog.step = 28;
    actor->u.dog.room = 1;
    actor->u.dog.path = D_8008A2DC;
    actor->u.dog.nearPath = D_8008A2DC;
    actor->u.dog.farPath = D_8008A2DC;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog1CInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.part = 1;
    actor->u.dog.step = 1;
    actor->u.dog.room = 2;
    actor->u.dog.path = D_8008A308;
    actor->u.dog.nearPath = D_8008A308;
    actor->u.dog.farPath = D_8008A308;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog2CInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.part = 2;
    actor->u.dog.step = 2;
    actor->u.dog.room = 3;
    actor->u.dog.path = D_8008A32C;
    actor->u.dog.nearPath = D_8008A32C;
    actor->u.dog.farPath = D_8008A32C;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

void wilddog3CInit(Actor *actor)
{
    actor->seq = 0;
    actor->unk62 = 0;
    actor->u.dog.part = 3;
    actor->u.dog.step = 14;
    actor->u.dog.room = 4;
    actor->u.dog.path = D_8008A354;
    actor->u.dog.nearPath = D_8008A354;
    actor->u.dog.farPath = D_8008A354;
    wildDogTime = 0;
    actor->u.dog.reverse = 0;
    actor->u.dog.unkD3 = 0;
    actor->u.dog.waitTimer = 0;
    actor->u.dog.reverseTimer = 0;
}

/* 6 starts it. */
void wilddogResponse(int message, Actor *actor)
{
    if (message == 6) {
        if (D_8008DA88->level == 28) {
            actor->seq = 8;
            actor->flags &= ~0x20;
        } else if (D_8008DA88->level == 29 || D_8008DA88->level == 30) {
            actor->seq = 1;
            actor->flags &= ~0x20;
            if (D_8008DA88->level == 29) {
                D_8008DC10 = findCharacter(0, "wilddog0b");
                D_8008DC14 = findCharacter(0, "wilddog1b");
            }
            actor->u.dog.turn = 0;
            actor->flags |= 0x2E000;
            dogElizaPtr = findCharacter(0, "test");
            if (!dogElizaPtr) {
                dogElizaPtr = findCharacter(0, "elizabongo");
            }
            dogInitMarkerCanSee();
            dogFaceFirstMarker(actor, actor->u.dog.path);
        }
    }
}

void dogInitMarkerCanSee(void)
{
    unsigned int i;

    for (i = 0; i < 111; i++) {
        switch (D_8008DA88->level) {
        case 28:
            canSeePath[i] = D_8008A764[i];
            break;
        case 29:
            canSeePath[i] = D_8008A3EC[i];
            break;
        case 30:
            canSeePath[i] = D_8008A5A8[i];
            break;
        }
    }
}

void dogFaceFirstMarker(Actor *actor, unsigned char *path)
{
    Marker *marker;

    marker = findMarker(path[0]);
    actor->u.dog.last = marker->id;
    actor->u.dog.next = marker->id;
    faceTarget(actor, &marker->pos, 2048, 0);
}


/* seq 0 and 1 are starting, 2 walking its path, 3 turning, 4 chasing Eliza, 5 having caught her,
   6 and 7 hiding, 8 starting in the first part, 9 waiting while she is safe, 10 and 11 waiting to be
   started, 12 waiting for the other dog. */
void wilddogAI(Actor *actor)
{
    Actor *other;
    unsigned int distance;
    int turned;

    if (actor->u.dog.room != D_8008DA88->unk03 || D_8008DC2B == 1) {
        actor->flags |= 0x20;
        return;
    }
    if (actor->seq != 11 && actor->seq != 10) {
        actor->flags &= ~0x20;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (actor->u.dog.reverseTimer > 0) {
        actor->u.dog.reverseTimer--;
    }
    if (D_8008DA88->level == 30 && neilPtr) {
        if (canSeeCone(actor, &actor->pos, &neilPtr->pos, 0, 0, actor->heading, 512)
            && (findDistance(&actor->pos, &neilPtr->pos) < 500 || neilPtr->u.dog.done == 1) && !actor->u.dog.reverseTimer) {
            if (!actor->u.dog.reverse) {
                actor->u.dog.reverse = 1;
            } else {
                actor->u.dog.reverse = 0;
            }
            actor->u.dog.reverseTimer = 10;
            DogReverseDirection(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        }
    } else if (D_8008DC58) {
        if (canSeeCone(actor, &actor->pos, &D_8008DC58->pos, 0, 0, actor->heading, 512) && !actor->u.dog.reverseTimer) {
            if (!actor->u.dog.reverse) {
                actor->u.dog.reverse = 1;
            } else {
                actor->u.dog.reverse = 0;
            }
            actor->u.dog.reverseTimer = 10;
            DogReverseDirection(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        }
    }
    if (D_8008DA88->unk03 != D_8008DC04) {
        switch (D_8008DA88->level) {
        case 28:
            switch (D_8008DA88->unk03) {
            case 1:
                D_8008DC10 = findCharacter(0, "wilddog0");
                D_8008DC14 = findCharacter(0, "wilddog1");
                break;
            case 2:
                D_8008DC10 = findCharacter(0, "wilddog2");
                D_8008DC14 = findCharacter(0, "wilddog3");
                break;
            case 3:
                D_8008DC10 = findCharacter(0, "wilddog4");
                D_8008DC14 = findCharacter(0, "wilddog5");
                break;
            case 4:
                D_8008DC10 = findCharacter(0, "wilddog6");
                D_8008DC14 = findCharacter(0, "wilddog7");
                break;
            }
            break;
        case 29:
            switch (D_8008DA88->unk03) {
            case 1:
                D_8008DC10 = findCharacter(0, "wilddog0b");
                D_8008DC14 = findCharacter(0, "wilddog1b");
                break;
            case 2:
                D_8008DC10 = findCharacter(0, "wilddog2b");
                D_8008DC14 = findCharacter(0, "wilddog3b");
                break;
            case 3:
                D_8008DC10 = findCharacter(0, "wilddog4b");
                D_8008DC14 = findCharacter(0, "wilddog5b");
                break;
            case 4:
                D_8008DC10 = findCharacter(0, "wilddog6b");
                D_8008DC14 = findCharacter(0, "wilddog7b");
                break;
            }
            break;
        case 30:
            D_8008DC10 = 0;
            D_8008DC14 = 0;
            break;
        }
    }
    if (D_8008DC10 && actor->seq != 9 && actor->seq != 12 && actor->seq != 6 && actor->seq != 7 && actor->seq != 8) {
        if (actor == D_8008DC10) {
            other = D_8008DC14;
        } else {
            other = D_8008DC10;
        }
        if (other->seq == 5) {
            actor->seq = 12;
        } else if (actor->seq == 5) {
            actor->seq = 5;
        } else if (findDistance(&D_8008DC10->pos, &D_8008DC14->pos) < 800
            && canSeeCone(actor, &actor->pos, &other->pos, 0, 0, actor->heading, 512)) {
            if (other->seq != 12) {
                actor->u.dog.savedSeq = actor->seq;
                actor->u.dog.savedMove = actor->move;
                actor->seq = 12;
                actor->u.dog.waitTimer = 60;
            } else if (!actor->u.dog.reverseTimer) {
                if (!actor->u.dog.reverse) {
                    actor->u.dog.reverse = 1;
                } else {
                    actor->u.dog.reverse = 0;
                }
                actor->u.dog.reverseTimer = 10;
                DogReverseDirection(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
            }
        }
    }
    D_8008DC04 = D_8008DA88->unk03;
    switch (actor->seq) {
    case 0:
        actor->flags |= 0x2E000;
        actor->u.dog.turn = 0;
        dogFaceFirstMarker(actor, actor->u.dog.path);
        dogElizaPtr = findCharacter(0, "test");
        actor->u.dog.unkCE = 0;
        if (!dogElizaPtr) {
            dogElizaPtr = findCharacter(0, "bongo");
        }
        dogInitMarkerCanSee();
        actor->u.dog.kind = 0;
        neilDogPtr = actor;
        switch (D_8008DA88->level) {
        case 28:
            switch (D_8008DA88->unk03) {
            case 1:
                D_8008DC10 = findCharacter(0, "wilddog0");
                D_8008DC14 = findCharacter(0, "wilddog1");
                break;
            case 2:
                D_8008DC10 = findCharacter(0, "wilddog2");
                D_8008DC14 = findCharacter(0, "wilddog3");
                break;
            case 3:
                D_8008DC10 = findCharacter(0, "wilddog4");
                D_8008DC14 = findCharacter(0, "wilddog5");
                break;
            case 4:
                D_8008DC10 = findCharacter(0, "wilddog6");
                D_8008DC14 = findCharacter(0, "wilddog7");
                break;
            }
            break;
        case 29:
            switch (D_8008DA88->unk03) {
            case 1:
                D_8008DC10 = findCharacter(0, "wilddog0b");
                D_8008DC14 = findCharacter(0, "wilddog1b");
                break;
            case 2:
                D_8008DC10 = findCharacter(0, "wilddog2b");
                D_8008DC14 = findCharacter(0, "wilddog3b");
                break;
            case 3:
                D_8008DC10 = findCharacter(0, "wilddog4b");
                D_8008DC14 = findCharacter(0, "wilddog5b");
                break;
            case 4:
                D_8008DC10 = findCharacter(0, "wilddog6b");
                D_8008DC14 = findCharacter(0, "wilddog7b");
                break;
            }
            break;
        case 30:
            D_8008DC10 = 0;
            D_8008DC14 = 0;
            break;
        }
    case 1:
        goToSeq(actor, 0, -1, 1);
        actor->seq = 2;
        break;
    case 5:
        goToSeq(actor, 6, -1, 0);
        break;
    case 2:
        chase_sound_once = 0;
        actor->u.dog.turning = 0;
        DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        goToSeq(actor, 1, -1, 1);
        distance = findDistance(&actor->pos, &dogElizaPtr->pos);
        if (canSeeCone(actor, &actor->pos, &dogElizaPtr->pos, 0, 0, actor->heading, 512) || distance < 127) {
            findDistance(&actor->pos, &dogElizaPtr->pos);
            actor->seq = 4;
            actor->u.dog.audioTime = 0;
            dogElizaPtr->u.eliza.markers = 0;
            if (!actor->u.dog.offPath) {
                actor->u.dog.target = findMarker(actor->u.dog.nearPath[actor->u.dog.step]);
            } else {
                actor->u.dog.target = findMarker(actor->u.dog.next);
            }
            dogElizaPtr->u.eliza.seen = 1;
        }
        dogCheckCaught(actor);
        break;
    case 3:
        DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        if (!actor->u.dog.turn) {
            goToSeq(actor, 1, -1, 1);
            actor->seq = 2;
        } else {
            if (actor->u.dog.turn > 0) {
                turned = goToSeq(actor, 2, -1, 0);
            } else if (actor->u.dog.turn < 0) {
                turned = goToSeq(actor, 3, -1, 0);
            } else {
                turned = goToSeq(actor, 1, -1, 0);
            }
            if (turned > 0) {
                goToSeq(actor, 1, -1, 1);
                actor->seq = 2;
            }
        }
        dogCheckCaught(actor);
        break;
    case 4:
        if (dogElizaPtr->u.eliza.safe == 1
            && canSeeCone(actor, &actor->pos, &dogElizaPtr->pos, 0, 0, actor->heading, 512)) {
            if (!chase_sound_once && !xaIsPlaying()) {
                if (!RTA_random(0, 1)) {
                    xaTest(1, 27, 3);
                } else {
                    xaTest(3, 31, 2);
                }
                chase_sound_once = 1;
            }
            actor->u.dog.savedSeq = actor->seq;
            actor->u.dog.savedMove = actor->move;
            actor->seq = 9;
            goToSeq(actor, 10, 11, 0);
            actor->u.dog.waitTimer = 60;
        } else {
            if (!actor->u.dog.turning) {
                if (!chase_sound_once && !xaIsPlaying()) {
                    playAmbientDog();
                    chase_sound_once = 1;
                }
                goToSeq(actor, 8, -1, 0);
            } else {
                goToSeq(actor, 9, -1, 0);
            }
            DogMoveChase(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        }
        dogCheckCaught(actor);
        break;
    case 6:
        actor->flags |= 0x2E020;
        actor->seq = 7;
        goToSeq(actor, 0, -1, 0);
        actor->flags |= 0x2000;
        actor->u.dog.turn = 0;
        dogElizaPtr = findCharacter(0, "test");
        if (!dogElizaPtr) {
            dogElizaPtr = findCharacter(0, "elizabongo");
        }
        dogInitMarkerCanSee();
        dogFaceFirstMarker(actor, actor->u.dog.path);
        D_8008DC10 = findCharacter(0, "wilddog0");
        D_8008DC14 = findCharacter(0, "wilddog1");
        break;
    case 7:
        goToSeq(actor, 0, -1, 0);
        actor->flags |= 0x20;
        break;
    case 8:
        DogMoveOnPath(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn);
        goToSeq(actor, 1, -1, 1);
        actor->seq = 2;
        break;
    case 9:
        if (actor->u.dog.waitTimer > 0) {
            actor->u.dog.waitTimer--;
            actor->seq = 9;
        } else if (!DogCheckSit(actor, actor->u.dog.path, &actor->u.dog.step, &actor->u.dog.turn)) {
            actor->seq = actor->u.dog.savedSeq;
            goToSeq(actor, actor->u.dog.savedMove, -1, 0);
            actor->u.dog.unkD3 = 1;
        }
        if (!dogElizaPtr->u.eliza.safe) {
            actor->seq = actor->u.dog.savedSeq;
            goToSeq(actor, actor->u.dog.savedMove, -1, 0);
            actor->u.dog.unkD3 = 1;
        }
        dogCheckCaught(actor);
        break;
    case 10:
        goToSeq(actor, 11, -1, 0);
        if (D_8008DC28 == 1) {
            actor->seq = 0;
        }
        break;
    case 11:
        actor->u.dog.turn = 0;
        actor->flags |= 0x2E000;
        dogElizaPtr = findCharacter(0, "test");
        if (!dogElizaPtr) {
            dogElizaPtr = findCharacter(0, "elizabongo");
        }
        dogInitMarkerCanSee();
        dogFaceFirstMarker(actor, actor->u.dog.path);
        actor->seq = 10;
        neilDogPtr = actor;
        break;
    case 12:
        goToSeq(actor, 11, -1, 0);
        if (actor->u.dog.waitTimer > 0) {
            actor->u.dog.waitTimer--;
            actor->seq = 12;
        } else {
            if (actor == D_8008DC10) {
                other = D_8008DC14;
            } else {
                other = D_8008DC10;
            }
            if (canSeeCone(actor, &actor->pos, &other->pos, 0, 0, actor->heading, 512)) {
                actor->seq = 12;
            } else {
                actor->seq = actor->u.dog.savedSeq;
                goToSeq(actor, actor->u.dog.savedMove, -1, 0);
                actor->u.dog.unkD3 = 1;
            }
        }
        break;
    }
    walk(actor);
}

/* Turns round, and goes to the marker before. */
void DogReverseDirection(Actor *actor, unsigned char *path, unsigned char *step, short *turn)
{
    unsigned char *route;

    route = path;
    if (!actor->u.dog.reverse) {
        (*step)++;
        if (path[*step] == 250) {
            *step = 0;
        } else if (path[*step] == 251) {
            actor->u.dog.done = 2;
            *step = 0;
        }
    } else {
        if (!*step) {
            while (path[*step] != 250 && path[*step] != 251) {
                (*step)++;
            }
        } else {
            (*step)--;
        }
        if (path[*step] == 250) {
            (*step)--;
        } else if (path[*step] == 251) {
            actor->u.dog.done = 2;
            (*step)--;
        }
        findMarker(route[*step]);
        actor->seq = 3;
    }
}

/* The first two dogs come in on a path of their own, and then go on to another. */
int DogMoveOnPath(Actor *actor, unsigned char *path, unsigned char *step, short *turn)
{
    Marker *marker;
    Marker *found;
    unsigned char *route;
    unsigned int distance;
    unsigned char last;
    int yaw;

    if (actor->u.dog.offPath == 1) {
        marker = findMarker(actor->u.dog.next);
    } else {
        route = path;
        marker = findMarker(route[*step]);
    }
    distance = findDistance(&actor->pos, &marker->pos);
    if (distance < 320) {
        actor->u.dog.turning = 0;
        last = actor->u.dog.next;
        if (actor->u.dog.offPath == 1) {
            found = DogMoveOffPath(actor, actor->u.dog.nearPath, actor->u.dog.farPath, step, turn);
            marker = found;
            if (actor->u.dog.offPath == 1) {
                actor->u.dog.target = found;
            } else {
                marker = findMarker(actor->u.dog.nearPath[*step]);
                actor->u.dog.target = marker;
            }
            actor->seq = 3;
        } else {
            if (!actor->u.dog.reverse) {
                (*step)++;
                if (route[*step] == 250) {
                    *step = 0;
                } else if (route[*step] == 251) {
                    actor->u.dog.done = 2;
                    *step = 0;
                    if (D_8008DA88->level == 28 && D_8008DA88->unk03 == 1) {
                        if (actor->u.dog.part == 0) {
                            actor->u.dog.path = D_8008A0A8;
                            actor->u.dog.nearPath = D_8008A0A8;
                            actor->u.dog.farPath = 0;
                            route = D_8008A0A8;
                        } else if (actor->u.dog.part == 1) {
                            actor->u.dog.path = D_8008A0BC;
                            actor->u.dog.nearPath = D_8008A0BC;
                            actor->u.dog.farPath = 0;
                            route = D_8008A0BC;
                        }
                    }
                }
            } else {
                if (!*step) {
                    while (route[*step] != 250 && route[*step] != 251) {
                        (*step)++;
                    }
                } else {
                    (*step)--;
                }
                if (route[*step] == 250) {
                    (*step)--;
                } else if (route[*step] == 251) {
                    actor->u.dog.done = 2;
                    (*step)--;
                }
            }
            marker = findMarker(route[*step]);
            actor->u.dog.last = last;
            actor->u.dog.next = marker->id;
            actor->u.dog.target = marker;
            actor->seq = 3;
        }
    }
    yaw = faceTarget(actor, &marker->pos, 0, turn);
    if ((abs(*turn) > 1200 || actor->u.dog.turning == 1) && abs(*turn) > 100) {
        faceTarget(actor, &marker->pos, 512, turn);
        actor->u.dog.turning = 1;
    } else if (actor->u.dog.kind != 1) {
        faceTarget(actor, &marker->pos, 100, turn);
        actor->u.dog.turning = 0;
    } else if (actor->move != 2) {
        faceTarget(actor, &marker->pos, 25, turn);
        actor->u.dog.turning = 0;
    } else {
        faceTarget(actor, &marker->pos, 75, turn);
        actor->u.dog.turning = 0;
    }
    return yaw;
}

/* Catches Eliza if it is near her, or makes her go back if she is safe. */
void dogCheckCaught(Actor *actor)
{
    int most;

    if (dogCaughtEliza(actor, dogElizaPtr)) {
        if (dogElizaPtr->u.eliza.safe == 1) {
            dogElizaPtr->response(9, dogElizaPtr);
            collidedDog = actor;
        } else {
            actor->seq = 5;
            if (D_8008DA88->level == 29) {
                most = 2;
            } else {
                most = 2;
            }
            if (xaIsPlaying()) {
                xaStopNow();
            }
            switch (RTA_random(0, most)) {
            case 0:
                savDogSpeak = PSX_sfxPlayR(1, 12, 60, 0, 127, 127);
                break;
            case 1:
                savDogSpeak = PSX_sfxPlayR(1, 11, 60, 0, 127, 127);
                break;
            case 2:
                savDogSpeak = PSX_sfxPlayR(1, 10, 60, 0, 127, 127);
                break;
            }
            dogElizaPtr->response(8, dogElizaPtr);
        }
    }
}

void playAmbientDog(void)
{
    if (!xaIsPlaying()) {
        switch (RTA_random(0, 8)) {
        case 0:
            if (D_8008DA88->level != 30) {
                xaTest(1, 25, 4);
            }
            break;
        case 1:
            if (D_8008DA88->level != 30) {
                xaTest(1, 26, 4);
            }
            break;
        case 2:
            xaTest(1, 28, 3);
            break;
        case 3:
            xaTest(1, 29, 2);
            break;
        case 4:
            xaTest(1, 30, 3);
            break;
        case 5:
            xaTest(1, 31, 4);
            break;
        case 6:
            if (D_8008DA88->level == 28 || D_8008DA88->level == 29) {
                xaTest(1, 2, 3);
            }
            break;
        case 7:
            xaTest(1, 24, 3);
            break;
        case 8:
            xaTest(3, 30, 5);
            break;
        }
    }
}

/* Goes to the marker nearest to Eliza that it can see. */
int DogMoveChase(Actor *actor, unsigned char *path, unsigned char *step, short *turn)
{
    Marker *target;
    Marker *marker;
    unsigned int distance;
    unsigned char last;
    int direction;
    int yaw;

    target = actor->u.dog.target;
    if (!target) {
        target = dogElizaPtr->u.eliza.marker;
    }
    if (target) {
        distance = findDistance(&actor->pos, &target->pos);
    }
    findDistance(&actor->pos, &dogElizaPtr->pos);
    if (distance < 320) {
        last = actor->u.dog.next;
        direction = -2048;
        marker = 0;
        actor->u.dog.unkD3 = 0;
        while (!marker && direction < 2048) {
            if (canSeeCone(actor, &target->pos, &dogElizaPtr->pos, 0, 0, direction, 512)) {
                marker = dogGetNearestMarker(actor, target, direction);
            }
            direction += 1024;
        }
        if (marker) {
            actor->u.dog.target = marker;
            faceTarget(actor, &marker->pos, 100, turn);
            actor->u.dog.next = marker->id;
            actor->u.dog.last = last;
        } else {
            marker = DogMoveOffPath(actor, actor->u.dog.nearPath, actor->u.dog.farPath, step, turn);
            if (!actor->u.dog.offPath) {
                marker = findMarker(path[*step]);
            } else {
                marker = marker;
            }
            actor->u.dog.next = marker->id;
            actor->u.dog.target = findMarker(actor->u.dog.next);
            actor->u.dog.last = last;
            faceTarget(actor, &marker->pos, 0, turn);
            if ((abs(*turn) > 1700 || actor->u.dog.turning == 1) && abs(*turn) > 100) {
                faceTarget(actor, &marker->pos, 512, turn);
                actor->u.dog.turning = 1;
            } else {
                faceTarget(actor, &marker->pos, 100, turn);
                actor->u.dog.turning = 0;
            }
            actor->seq = 3;
            dogElizaPtr->u.eliza.seen = 0;
        }
    } else {
        yaw = faceTarget(actor, &target->pos, 0, turn);
        if ((abs(*turn) > 1700 || actor->u.dog.turning == 1) && abs(*turn) > 100) {
            faceTarget(actor, &target->pos, 256, turn);
            actor->u.dog.turning = 1;
        } else {
            faceTarget(actor, &target->pos, 100, turn);
            actor->u.dog.turning = 0;
        }
        return yaw;
    }
    return 0;
}

/* It stays while it can see a marker near Eliza, or until she has moved away. */
int DogCheckSit(Actor *actor, unsigned char *path, unsigned char *step, short *turn)
{
    Marker *target;
    Marker *marker;
    int distance;
    int direction;

    target = actor->u.dog.target;
    if (!target) {
        target = dogElizaPtr->u.eliza.marker;
    }
    if (target) {
        findDistance(&actor->pos, &target->pos);
    }
    distance = findDistance(&actor->pos, &dogElizaPtr->pos);
    if (D_8008D8E0 == 1) {
        D_8008D8E0 = 0;
        startDistance = distance;
    }
    direction = -2048;
    marker = 0;
    while (!marker && direction < 2048) {
        if (canSeeCone(actor, &target->pos, &dogElizaPtr->pos, 0, 0, direction, 512)) {
            marker = dogGetNearestMarker(actor, target, direction);
        }
        direction += 1024;
    }
    if (marker || abs(startDistance - distance) < 320) {
        return 1;
    }
    D_8008D8E0 = 1;
    return 0;
}

void wilddogExit(void)
{
    D_8008DC04 = 0;
}

int dogCaughtEliza(Actor *actor, Actor *eliza)
{
    unsigned int distance;

    distance = findDistance(&actor->pos, &eliza->pos);
    if (distance < 400) {
        return 1;
    }
    return 0;
}

/* Goes back to its path if the marker it is at is on it, and otherwise to any marker it can see. */
Marker *DogMoveOffPath(Actor *actor, unsigned char *path, unsigned char *farPath, unsigned char *step, short *turn)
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

    marker = findMarker(actor->u.dog.next);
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
        actor->u.dog.offPath = 0;
        *step = i;
        if (distance < 320) {
            (*step)++;
        }
        if (path[*step] >= 250) {
            *step = 0;
        }
        actor->u.dog.last = marker->id;
        marker = findMarker(path[*step]);
        actor->u.dog.next = marker->id;
    } else {
        actor->u.dog.offPath = 1;
        if (distance < 320) {
            last = actor->u.dog.next;
            count = 0;
            from = actor->u.dog.target->id;
            choice = -1;
            for (j = 0; j < 4; j++) {
                if (canSeePath[from][j]) {
                    count++;
                }
            }
            if (count == 1) {
                for (j = 0; j < 4; j++) {
                    if (canSeePath[from][j]) {
                        choice = j;
                    }
                }
            } else {
                choice = RTA_random(0, 3);
                while (!canSeePath[from][choice] || canSeePath[from][choice] == actor->u.dog.last) {
                    choice = RTA_random(0, 3);
                }
            }
            actor->u.dog.next = canSeePath[from][choice];
            actor->u.dog.last = last;
            return findMarker(actor->u.dog.next);
        }
    }
    return marker;
}

/* The marker that can be seen from this one in a direction. */
Marker *dogGetNearestMarker(Actor *actor, Marker *marker, int direction)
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
    id = canSeePath[from][side];
    if (!id) {
        return 0;
    }
    return findMarker(id);
}

/* Finds its place on path, or goes to the next marker of farPath. Always returns 0. */
Marker *dogFindOffPath(Actor *actor, unsigned char *path, unsigned char *farPath, unsigned char *step, short *turn)
{
    Marker *marker;
    unsigned char i;

    i = 0;
    while (path[i] < 250 && actor->u.dog.target->id != path[i]) {
        i++;
    }
    if (path[i] < 250) {
        actor->u.dog.offPath = 0;
        *step = i;
        findMarker(path[*step]);
    } else {
        actor->u.dog.offPath = 1;
        i = 0;
        while (farPath[i] < 250 && actor->u.dog.target->id != farPath[i]) {
            i++;
        }
        *step = i;
        (*step)++;
        if (farPath[*step] >= 250) {
            *step = 0;
        }
        marker = findMarker(farPath[*step]);
        faceTarget(actor, &marker->pos, 0, turn);
        if (abs(*turn) > 1700 || actor->u.dog.turning == 1) {
            faceTarget(actor, &marker->pos, 512, turn);
            actor->u.dog.turning = 1;
        } else {
            faceTarget(actor, &marker->pos, 100, turn);
            actor->u.dog.turning = 0;
        }
        actor->seq = 3;
    }
    return 0;
}
