/* Eliza, the player's character in "Cover Your Tracks", who sweeps away the tiger's paw
   prints before the Tasmanian devils find them. */

#include "cover/cover.h"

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

extern int readJoystick(int pad);
extern int RTA_getVirtualButtons(int pad);
extern void RTA_getVirtualAxis(int pad, int *x, int *y);
extern void RTA_assignDefaultTrans(int a, int b);
extern void roomSwitch(signed char room, unsigned char a);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern Marker *findChunk(Marker *after, int type);
extern void func_80027C7C(int a, int b);
extern void func_8002B000(int a, int b);          /* probably fades the picture out */
extern Sprite *findSprite(Sprite *after, char *name);
extern void renderSprite(Sprite *sprite);

extern int D_8008DAB0;
extern short hSweepSfx;
extern short collidedFlag;
extern unsigned char elizaLastCam;
extern Sprite *whistlePtr;
extern unsigned short tigerCounter;
extern Marker *destinationElizaMarker;
extern short whistle_power;       /* voice of the last line about the whistle */
extern Vector elizaTigerLastLocation;

Marker *isElizaTigerNearMarker(Actor *actor);
Marker *findElizaDestinationMarker(Actor *actor);
int tigerCheckInWin(Actor *actor);
Actor *anyElizaTigerPawPrints(Actor *actor);
void lockVolume(Actor *actor);

void elizaTigerInit(Actor *actor)
{
    actor->heading = 2048;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x10001000;
    actor->u.eliza.marker = 0;
    actor->u.eliza.markers = 0;
    actor->u.eliza.safe = 0;
    RTA_assignDefaultTrans(0, 1);
    whistleBlown = 0;
    elizaLastCam = D_8008DA88->unk03;
    tigerWon = 0;
}

/* 8 is a devil catching her, 9 one sitting close by, 10 the eagle putting her down. */
void elizaTigerResponse(int message, Actor *actor)
{
    if (message == 8 && actor->seq != 10) {
        actor->u.eliza.caughtTime = getTime();
        actor->seq = 10;
        goToSeq(actor, 22, 21, 0);
    }
    if (message == 1) {
        actor->seq = 12;
    }
    if (message == 2) {
        actor->seq = 1;
    }
    if (message == 9) {
        collidedFlag = 1;
    }
    if (message == 10) {
        actor->seq = 9;
        goToSeq(actor, 30, 29, 0);
    }
}

/* seq 0 is starting, 1 standing, 2 walking, 7 being picked up, 8 flying, 9 being put down, 10 caught,
   11 blowing the whistle, 13 walking to the next room, 14 having won, 15 flying to the next room. */
void elizaTigerAI(Actor *actor)
{
    int x;
    int z;
    Vector target;
    int buttons;
    short distance;
    short yaw;
    Marker *marker;
    Actor *print;
    Volume *volume;
    int i;

    readJoystick(0);
    if (tigerWon == 1) {
        actor->flags |= 0x20;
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
    marker = isElizaTigerNearMarker(actor);
    if (marker && marker != actor->u.eliza.marker) {
        actor->u.eliza.marker = marker;
        actor->u.eliza.markers++;
    }
    if (elizaLastCam != D_8008DA88->unk03 && D_8008DA88->unk03 >= 2 && D_8008DA88->unk03 <= 4) {
        if (actor->seq != 8) {
            actor->seq = 13;
            destinationElizaMarker = findElizaDestinationMarker(actor);
        } else {
            actor->seq = 15;
            destinationElizaMarker = findElizaDestinationMarker(actor);
        }
    } else if (D_8008DA88->unk03 == 4 && tigerCheckInWin(actor)) {
        actor->seq = 14;
        goToSeq(actor, 20, -1, 0);
    }
    elizaLastCam = D_8008DA88->unk03;
    if (actor->seq != 2 && actor->seq != 1 && actor->seq != 5 && hSweepSfx) {
        PSX_sfxStop(hSweepSfx);
        hSweepSfx = 0;
    }

    switch (actor->seq) {
    case 0:
        eaglePtr = findCharacter(0, "eagle");
        findVolume(0, 4, "cova1a")->unk30 |= 0x10;
        findVolume(0, 4, "cova1b")->unk30 |= 0x10;
        volume = findVolume(0, 4, "block");
        if (volume) {
            volume->unk30 |= 0x10;
        }
        tigerCounter = 0;
    case 1:
        print = anyElizaTigerPawPrints(actor);
        if (print) {
            actor->u.eliza.print = print;
            goToSeq(actor, 31, -1, 0);
            print->response(6, print);
        } else {
            if (hSweepSfx) {
                PSX_sfxStop(hSweepSfx);
                hSweepSfx = 0;
            }
            goToSeq(actor, 20, -1, 1);
        }
        if ((buttons & 0x400) && eagleActive != 1 && D_8008DA88->unk20) {
            actor->seq = 11;
            goToSeq(actor, 24, 23, 0);
            break;
        }
        if (!xaIsPlaying() && !PSX_sfxIsPlaying(whistle_power) && (buttons & 0x400) && eagleActive != 1
            && !D_8008DA88->unk20) {
            switch (RTA_random(0, 1)) {
            case 0:
                whistle_power = PSX_sfxPlayR(1, 9, 60, 0, 80, 80);
                break;
            case 1:
                whistle_power = PSX_sfxPlayR(1, 10, 60, 0, 80, 80);
                break;
            }
        }
        if (distance > 1501) {
            actor->seq = 2;
            goToSeq(actor, 18, -1, 0);
        } else if (distance > 0) {
            actor->heading += yaw;
            actor->heading &= 0xFFF;
        }
        break;
    case 11:
        goToSeq(actor, 24, 23, 0);
        if (actor->move == 24 && whistleBlown != 1) {
            eaglePtr->response(6, eaglePtr);
            whistleBlown = 1;
            PSX_sfxPlayR(0, 0, 60, 0, 127, 127);
        }
        if (eaglePtr->move == 1) {
            actor->seq = 7;
            goToSeq(actor, 27, 26, 0);
        }
        break;
    case 7:
        if (goToSeq(actor, 27, 26, 0) == 2) {
            actor->seq = 8;
            goToSeq(actor, 28, -1, 0);
            if (!xaIsPlaying()) {
                switch (RTA_random(0, 3)) {
                case 0:
                    PSX_sfxPlayR(1, 6, 60, 0, 80, 80);
                    break;
                case 1:
                    xaTest(2, 3, 2);
                    break;
                case 2:
                    xaTest(3, 1, 5);
                    break;
                case 3:
                    xaTest(3, 2, 4);
                    break;
                }
            }
        }
        break;
    case 8:
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        if (!xaIsPlaying()) {
            switch (RTA_random(0, 500)) {
            case 0:
                xaTest(4, 24, 3);
                break;
            case 1:
                xaTest(4, 25, 3);
                break;
            case 2:
                xaTest(4, 26, 4);
                break;
            case 3:
            case 4:
            case 5:
                xaTest(4, 20, 3);
                break;
            }
        }
        if (buttons & 0x400) {
            eaglePtr->response(10, eaglePtr);
            goToSeq(actor, 30, 29, 0);
            actor->seq = 9;
            PSX_sfxPlayR(0, 2, 60, 0, 127, 127);
            if (!xaIsPlaying()) {
                switch (RTA_random(0, 6)) {
                case 0:
                    xaTest(4, 23, 4);
                    break;
                case 1:
                    PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
                    break;
                case 2:
                    PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
                    break;
                case 3:
                    PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
                    break;
                case 4:
                    xaTest(4, 27, 3);
                    break;
                case 5:
                    xaTest(4, 28, 3);
                    break;
                case 6:
                    xaTest(4, 29, 3);
                    break;
                }
            }
        }
        break;
    case 9:
        if (goToSeq(actor, 30, 29, 0) == 2) {
            actor->seq = 1;
            goToSeq(actor, 20, -1, 0);
        }
        break;
    case 10:
        func_800178E4(0, 8, 1);
        goToSeq(actor, 22, 21, 0);
        if (!PSX_sfxIsPlaying(catch_sound)) {
            tigerCounter++;
            switch (tigerCounter) {
            case 1:
                func_8002B000(6, 20);
                break;
            case 29:
                tigerWon = 1;
                break;
            case 30:
                activePawPrintsCount[1] = 0;
                activePawPrintsCount[2] = 0;
                activePawPrintsCount[3] = 0;
                activePawPrintsCount[4] = 0;
                D_8008DA88->unk20 = 0;
                roomSwitch(D_8008DA88->level, 1);
                break;
            }
        }
        break;
    case 2:
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        if ((buttons & 0x400) && eagleActive != 1 && D_8008DA88->unk20) {
            actor->seq = 11;
            goToSeq(actor, 24, 23, 0);
            break;
        }
        if (distance > 1500) {
            print = anyElizaTigerPawPrints(actor);
            if (print) {
                actor->u.eliza.print = print;
                goToSeq(actor, 18, -1, 0);
                print->response(6, print);
                if (!hSweepSfx) {
                    hSweepSfx = PSX_sfxPlayR(0, 3, 60, 0, 127, 127);
                }
                if (activePawPrintsCount[D_8008DA88->unk03] == 4 && !xaIsPlaying()) {
                    if (!RTA_random(0, 1)) {
                        xaTest(4, 1, 2);
                    } else {
                        xaTest(4, 2, 4);
                    }
                }
            } else {
                goToSeq(actor, 19, -1, 0);
                if (hSweepSfx) {
                    PSX_sfxStop(hSweepSfx);
                    hSweepSfx = 0;
                }
            }
        } else {
            actor->seq = 1;
            goToSeq(actor, 20, -1, 0);
        }
        break;
    case 13:
        goToSeq(actor, 19, -1, 0);
        faceTarget(actor, &destinationElizaMarker->pos, 2048, 0);
        if (findDistance(&actor->pos, &destinationElizaMarker->pos) < 100) {
            goToSeq(actor, 20, -1, 0);
            lockVolume(actor);
            actor->seq = 1;
        }
        walk(actor);
        break;
    case 15:
        faceTarget(actor, &destinationElizaMarker->pos, 2048, 0);
        if (findDistance(&actor->pos, &destinationElizaMarker->pos) < 100) {
            lockVolume(actor);
            actor->seq = 8;
            eaglePtr->u.eagle.timer = 999;
        }
        walk(actor);
        break;
    case 5:
        actor->flags |= 0x800;
        if (goToSeq(actor, 20, -1, 0)) {
            actor->flags &= ~0x800;
            actor->seq = 1;
        }
        break;
    case 12:
        goToSeq(actor, 0, -1, 1);
        break;
    case 14:
        tigerCounter++;
        switch (tigerCounter) {
        case 1:
            func_80027C7C(44, 2);
            break;
        case 10:
            func_8002B000(6, 20);
            break;
        case 30:
            D_8008DA88->unk04 = 1;
            roomSwitch(44, 1);
            break;
        }
        break;
    }
    elizaTigerLastLocation = actor->pos;
    walk(actor);
    if (checkCollideTiger(actor)) {
        actor->pos = elizaTigerLastLocation;
    }
    whistlePtr = findSprite(0, "whistleicon");
    if (D_8008DA88->unk20) {
        whistlePtr->unk3C = 0;
        for (i = 0; i < D_8008DA88->unk20; i++) {
            whistlePtr->x = 24 + i * 32;
            whistlePtr->y = 16;
            whistlePtr->red = 127;
            whistlePtr->green = 127;
            whistlePtr->blue = 127;
            whistlePtr->unk42 = 0;
            whistlePtr->unk43 = 0;
            renderSprite(whistlePtr);
        }
    }
    whistlePtr->unk3C = 1;
    whistlePtr->x = 24;
    whistlePtr->y = 16;
    whistlePtr->red = 127;
    whistlePtr->green = 127;
    whistlePtr->blue = 127;
    whistlePtr->unk42 = 0;
    whistlePtr->unk43 = 0;
}

Marker *isElizaTigerNearMarker(Actor *actor)
{
    Marker *marker;

    marker = findChunk(0, 8);
    while (marker) {
        if (findDistance(&actor->pos, &marker->pos) < 320 && (unsigned int)marker->id < 255) {
            return marker;
        }
        marker = findChunk(marker, 8);
    }
    return 0;
}

Marker *findElizaDestinationMarker(Actor *actor)
{
    switch (D_8008DA88->unk03) {
    case 2:
        return findMarker(5000);
    case 3:
        return findMarker(5001);
    case 4:
        return findMarker(5002);
    }
    return 0;
}

int tigerCheckInWin(Actor *actor)
{
    char name[4] = "won";
    Volume *volume;

    volume = findVolume(0, 4, name);
    if (volume && pointInVolume(&volume->bounds, &actor->pos)) {
        return 1;
    }
    return 0;
}

/* The paw print she can sweep from here. */
Actor *anyElizaTigerPawPrints(Actor *actor)
{
    Actor *print;

    if (eaglePtr->seq == 9) {
        return 0;
    }
    print = findCharacter(0, "pawprint");
    while (print) {
        if (print->u.print.room != D_8008DA88->unk03) {
            print = findCharacter(print, "pawprint");
            continue;
        }
        if (findDistance(&actor->pos, &print->pos) < 300 && !(print->flags & 0x20)) {
            return print;
        }
        print = findCharacter(print, "pawprint");
    }
    return 0;
}

/* Shuts the way back and the way on, until the paw prints in this room are gone. */
void lockVolume(Actor *actor)
{
    Volume *volume;

    volume = findVolume(0, 4, "block");
    if (volume) {
        volume->unk30 |= 0x10;
    }
    switch (D_8008DA88->unk03) {
    case 2:
        findVolume(0, 4, "cova1a")->unk30 |= 0x10;
        findVolume(0, 4, "cova1b")->unk30 |= 0x10;
        findVolume(0, 4, "cova2a")->unk30 |= 0x10;
        findVolume(0, 4, "cova2b")->unk30 |= 0x10;
        break;
    case 3:
        findVolume(0, 4, "cova2a")->unk30 |= 0x10;
        findVolume(0, 4, "cova2b")->unk30 |= 0x10;
        findVolume(0, 4, "cova3a")->unk30 |= 0x10;
        findVolume(0, 4, "cova3b")->unk30 |= 0x10;
        break;
    case 4:
        findVolume(0, 4, "cova3a")->unk30 |= 0x10;
        findVolume(0, 4, "cova3b")->unk30 |= 0x10;
        findVolume(0, 4, "cova4a")->unk30 |= 0x10;
        break;
    }
}

void elizaTigerExit(void)
{
}
