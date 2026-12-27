/* Eliza, the player's character in "Savannah Snarl", who picks up the charcoal in each room to
   get Neil and Kip to leave. Her actor is called "test". */

#include "savannah/savannah.h"

extern unsigned char D_8008DC29;  /* the voice playing before has been stopped */
extern unsigned char D_8008DC30;  /* it was Neil or Kip, or the running Bongo */
extern unsigned char D_8008DC38;  /* the room she was in */
extern Marker *D_8008DC3C;        /* where she goes in the opening scene */
extern Actor *D_8008DC40;         /* the running Bongo of this room */
extern Actor *D_8008DC48;         /* a dog, but nothing reads it later */
extern Actor *D_8008DC4C;         /* the zebra */
extern unsigned char D_8008DC50;  /* she has just come into a room, and walks on by herself */

void bongoLockAllVolumes(void);
Marker *isElizaNearMarker(Actor *actor);
int elizaCheckInWin(Actor *actor);
void bongoUnlockAllVolumes(void);
Actor *anyElizaCharcoal(Actor *actor);

void elizaInit(Actor *actor)
{
    actor->heading = 2048;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x10041000;
    actor->u.eliza.marker = 0;
    actor->u.eliza.markers = 0;
    actor->u.eliza.safe = 0;
    RTA_assignDefaultTrans(0, 3);
    D_8008DC38 = 1;
    D_8008DC2B = 0;
    D_8008DC2E = 0;
    D_8008DC2A = 0;
    D_8008DC34 = 0;
    D_8008DC31 = 0;
    if (D_8008DA88->level == 28) {
        D_8008DA88->unk25 = 0;
    }
    if (D_8008DA88->level == 28 && !D_8008DA88->unk21) {
        D_8008DC32 = 90;
        D_8008DC29 = 0;
    } else if (D_8008DA88->level == 29 && !D_8008DA88->unk22) {
        D_8008DC32 = 90;
        D_8008DC29 = 0;
    } else if (D_8008DA88->level == 30 && !D_8008DA88->unk23) {
        D_8008DC32 = 90;
        D_8008DC29 = 0;
    } else {
        D_8008DC32 = 0;
        D_8008DC29 = 1;
    }
    func_8002B000(6, 0);
}

/* 8 is being caught, 2 stopping, 9 running into a dog, 6 walking in to talk to Bongo,
   1 running into Neil, Kip or Bongo. */
void elizaResponse(int message, Actor *actor)
{
    if (message == 8) {
        if (actor->seq != 8) {
            actor->u.eliza.caughtTime = getTime();
            actor->seq = 8;
        }
        elizaBlockVolume();
    }
    if (message == 2) {
        actor->seq = 1;
        elizaBlockVolume();
    }
    if (message == 9) {
        D_8008DC2E = 1;
        elizaBlockVolume();
    }
    if (message == 6) {
        actor->seq = 12;
        actor->flags |= 0x20000;
        actor->flags &= ~0x20;
        D_8008DC3C = findMarker(9001);
    }
    if (message == 1) {
        D_8008DC2E = 1;
        D_8008DC30 = 1;
        elizaBlockVolume();
    }
}

void elizaBlockVolume(void)
{
    char name[] = "block";
    Volume *volume;

    volume = findVolume(0, 4, name);
    if (volume) {
        volume->unk30 |= 0x10;
    }
}

/* seq 0 is starting, 1 standing, 2 running, 5 stopping, 7 picking up charcoal, 8 caught, 10 having
   won, 11 watching the zebra, 12 walking to Bongo, 13 talking to him, 14 hidden while Neil and Kip
   talk. */
void elizaAI(Actor *actor)
{
    int unused;
    int x;
    int z;
    Vector target;
    int buttons;
    short distance;
    short yaw;
    Volume *volume;
    Marker *marker;
    Actor *coal;
    int i;
    signed char back;

    z = 0;
    x = 0;
    RTA_getVirtualAxis(1, &x, &z);
    buttons = RTA_getVirtualButtons(1);
    if (D_8008DC32 > 0) {
        D_8008DC32--;
        if (D_8008DC32 < 75 && buttons & 0x400) {
            D_8008DC31 = 1;
        }
        buttons = 0;
    } else if (D_8008DC31 == 1) {
        buttons |= 0x400;
        D_8008DC31 = 0;
    }
    if (D_8008DC2B == 1) {
        actor->flags |= 0x20;
    }
    if (D_8008DC50 == 1) {
        switch (D_8008DA88->unk03) {
        case 2:
            volume = findVolume(0, 4, "block1");
            break;
        case 3:
            volume = findVolume(0, 4, "block2");
            break;
        case 4:
            volume = findVolume(0, 4, "block3");
            break;
        }
        buttons = 1;
        if (!pointInVolume(&volume->bounds, &actor->pos)) {
            D_8008DC50 = 0;
            bongoLockAllVolumes();
        }
    }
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
    if (D_8008DA88->level == 30 && D_8008DA88->unk26 < D_8008DA88->unk03) {
        D_8008DA88->unk26 = D_8008DA88->unk03;
    }
    if (D_8008DA88->level == 30 && D_8008DC38 != D_8008DA88->unk03) {
        D_8008DC50 = 1;
        D_8008DC40 = 0;
    }
    marker = isElizaNearMarker(actor);
    dogElizaPtr = findCharacter(0, "test");
    if (marker && marker != actor->u.eliza.marker) {
        actor->u.eliza.marker = marker;
        actor->u.eliza.markers++;
    }
    if (D_8008DA88->unk03 == 4 && elizaCheckInWin(actor)) {
        actor->seq = 10;
        goToSeq(actor, 0, -1, 0);
    }
    if (D_8008DC2F) {
        D_8008DC2F--;
    }
    if (buttons & 0x400 && D_8008DA88->unk25 > 0 && actor->seq != 8 && !D_8008DBC0 && actor->seq < 8
        && actor->seq != 0 && !D_8008DC2F) {
        D_8008DBC0 = 400;
        D_8008DA88->unk25--;
    }
    if (neilPtr && D_8008DA88->level == 30 && !activeCoalCount[D_8008DA88->unk03 - 1] && neilPtr->u.dog.done == 2
        && !D_8008DC40) {
        switch (D_8008DA88->unk03) {
        case 1:
            D_8008DC40 = findCharacter(0, "bongorun0");
            break;
        case 2:
            D_8008DC40 = findCharacter(0, "bongorun1");
            break;
        case 3:
            D_8008DC40 = findCharacter(0, "bongorun2");
            break;
        case 4:
            D_8008DC40 = findCharacter(0, "bongorun3");
            break;
        }
        if (!xaIsPlaying()) {
            switch (RTA_random(0, 3)) {
            case 0:
                xaTest(1, 15, 3);
                break;
            case 1:
                xaTest(1, 16, 3);
                break;
            case 2:
                xaTest(2, 0, 3);
                break;
            case 3:
                xaTest(2, 1, 2);
                break;
            }
        }
        neilPtr = 0;
        D_8008DC40->response(6, D_8008DC40);
    }
    D_8008DC38 = D_8008DA88->unk03;

    switch (actor->seq) {
    case 0:
        actor->seq = 1;
        if (D_8008DA88->level == 30) {
            D_8008DC40 = 0;
            bongoLockAllVolumes();
            if (D_8008DA88->unk26 > D_8008DA88->unk03) {
                func_8002B000(6, 0);
                setRoomCam(D_8008DA88->unk26);
                switch (D_8008DA88->unk26) {
                case 2:
                    marker = findMarker(17);
                    break;
                case 3:
                    marker = findMarker(40);
                    break;
                case 4:
                    marker = findMarker(58);
                    break;
                }
                actor->pos = marker->pos;
                actor->heading = 2048;
            }
        }
        D_8008DC2C = 0;
        elizaBlockVolume();
        if (D_8008DA88->level == 28 && !D_8008DA88->unk21) {
            D_8008DC2F = 1;
            D_8008D8A4 = 0;
            D_8008DC4C = findCharacter(0, "zebra");
            goToSeq(actor, 81, -1, 0);
            actor->seq = 11;
            if (!D_8008DC29 && xaIsPlaying()) {
                xaStop();
                D_8008DC29 = 1;
            }
            if (!xaIsPlaying()) {
                xaTest(4, 18, 24);
            }
            actor->unk62 = 0;
            faceTarget(actor, &D_8008DC4C->pos, 2048, 0);
            D_8008DA88->unk21 = 1;
            break;
        }
        if (D_8008DA88->level == 30 && !D_8008DA88->unk23) {
            actor->seq = 14;
            actor->flags |= 0x20020;
            D_8008D8A4 = 0;
            break;
        }
        if (D_8008DA88->level == 30 && D_8008DA88->unk23 == 1) {
            if (D_8008DA88->unk26 == 1) {
                D_8008DC3C = findMarker(9001);
                actor->pos = D_8008DC3C->pos;
                actor->heading = 1024;
            }
            D_8008DC2F = 0;
        }
        D_8008DC2F = 0;
    case 1:
        goToSeq(actor, 0, -1, 1);
        D_8008DC2F = 0;
        if (distance > 1501) {
            actor->seq = 2;
            goToSeq(actor, 2, -1, 0);
        } else if (distance > 0) {
            actor->heading += yaw;
            actor->heading &= 0xFFF;
        }
        break;
    case 7:
        if (actor->frame == 9) {
            coal = actor->u.eliza.coal;
            coal->u.coal.active = 0;
            PSX_sfxPlayR(0, 2, 64, 0, 120, 120);
            activeCoalCount[coal->u.coal.room - 1]--;
            if (activeCoalCount[coal->u.coal.room - 1] == 1 && !xaIsPlaying()) {
                switch (RTA_random(0, 2)) {
                case 0:
                    xaTest(2, 22, 3);
                    break;
                case 1:
                    xaTest(2, 23, 2);
                    break;
                }
            }
            if (!activeCoalCount[coal->u.coal.room - 1]) {
                bongoUnlockAllVolumes();
            }
            actor->seq = 2;
            goToSeq(actor, 2, -1, 0);
        }
        break;
    case 8:
        func_800178E4(0, 8, 1);
        goToSeq(actor, 15, 14, 0);
        D_8008DA88->unk25 = 0;
        if (!PSX_sfxIsPlaying(savDogSpeak)) {
            D_8008DC2C++;
            switch (D_8008DC2C) {
            case 1:
                func_8002B000(6, 20);
                break;
            case 29:
                D_8008DC2B = 1;
                break;
            case 30:
                roomSwitch(D_8008DA88->level, 1);
                break;
            }
        }
        break;
    case 2:
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        if (distance > 1500) {
            goToSeq(actor, 2, -1, 1);
            coal = anyElizaCharcoal(actor);
            if (coal) {
                actor->u.eliza.coal = coal;
                actor->seq = 7;
                goToSeq(actor, 11, -1, 0);
            }
        } else {
            actor->seq = 5;
        }
        break;
    case 5:
        actor->flags |= 0x800;
        if (goToSeq(actor, 0, -1, 0)) {
            actor->flags &= ~0x800;
            actor->seq = 1;
        }
        break;
    case 6:
        actor->flags |= 0x800;
        break;
    case 9:
        goToSeq(actor, 0, -1, 1);
        break;
    case 11:
        if (goToSeq(actor, 81, -1, 0) >= 2) {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
        }
        if (buttons & 0x400 || D_8008D8A4 == 1) {
            xaStop();
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
            D_8008DC4C->response(6, D_8008DC4C);
            D_8008DC2F = 5;
        }
        break;
    case 10:
        D_8008DC2C++;
        switch (D_8008DC2C) {
        case 1:
            func_80027C7C(0, 2);
            break;
        case 10:
            func_8002B000(6, 20);
            break;
        case 29:
            D_8008DC2B = 1;
            break;
        case 30:
            D_8008DA88->unk04 = 1;
            roomSwitch(44, 1);
            break;
        }
        break;
    case 14:
        actor->flags |= 0x20;
        if (buttons & 0x400 || D_8008D8A4 == 1) {
            xaStop();
            D_8008DC28 = 1;
            D_8008DA88->unk23 = 1;
            actor->seq = 1;
            actor->flags &= ~0x20;
            actor->flags &= ~0x2000;
            actor->flags &= ~0x20000;
            D_8008DC3C = findMarker(9001);
            actor->pos = D_8008DC3C->pos;
            D_8008DC2F = 5;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    case 12:
        goToSeq(actor, 2, -1, 0);
        faceTarget(actor, &D_8008DC3C->pos, 2048, 0);
        if (findDistance(&actor->pos, &D_8008DC3C->pos) < 50) {
            actor->pos = D_8008DC3C->pos;
            actor->seq = 13;
        }
        if (buttons & 0x400 || D_8008D8A4 == 1) {
            xaStop();
            D_8008DC28 = 1;
            D_8008DA88->unk23 = 1;
            actor->seq = 1;
            actor->flags &= ~0x20;
            actor->flags &= ~0x2000;
            actor->flags &= ~0x20000;
            D_8008DC3C = findMarker(9001);
            actor->pos = D_8008DC3C->pos;
            goToSeq(actor, 0, -1, 0);
            D_8008DC2F = 5;
        }
        break;
    case 13:
        actor->heading = 1024;
        if (goToSeq(actor, 85, -1, 0) >= 2) {
            xaStop();
            actor->heading = 1024;
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
            actor->flags &= ~0x20000;
            D_8008DC48 = findCharacter(0, "wilddog0c");
            D_8008DC48->response(6, D_8008DC48);
            D_8008DA88->unk23 = 1;
            D_8008DC2F = 5;
        }
        if (buttons & 0x400 || D_8008D8A4 == 1) {
            xaStop();
            D_8008DC28 = 1;
            D_8008DA88->unk23 = 1;
            actor->seq = 1;
            actor->flags &= ~0x20;
            actor->flags &= ~0x2000;
            actor->flags &= ~0x20000;
            D_8008DC3C = findMarker(9001);
            actor->pos = D_8008DC3C->pos;
            D_8008DC2F = 5;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    }
    D_8008DC44 = findSprite(0, "acadiaicon");
    if (D_8008DA88->unk25 > 0) {
        D_8008DC44->unk3C = 0;
        for (i = 0; i < D_8008DA88->unk25; i++) {
            D_8008DC44->x = i * 32 + 24;
            D_8008DC44->y = 16;
            D_8008DC44->red = 127;
            D_8008DC44->green = 127;
            D_8008DC44->blue = 127;
            D_8008DC44->unk42 = 0;
            D_8008DC44->unk43 = 0;
            renderSprite(D_8008DC44);
        }
    }
    back = 0;
    if (D_8008DC2E == 1) {
        if (!D_8008DC30) {
            while (findDistance(&actor->pos, &collidedDog->pos) < 400 && back < 80 && back < D_8008DC34) {
                D_8008DC2A--;
                if (D_8008DC2A < 0) {
                    D_8008DC2A = 79;
                }
                actor->pos = elizaLastLocations[D_8008DC2A];
                back++;
            }
        } else if (!D_8008DC54) {
            while (findDistance(&actor->pos, &neilPtr->pos) < 400 && back < 80 && back < D_8008DC34) {
                D_8008DC2A--;
                if (D_8008DC2A < 0) {
                    D_8008DC2A = 79;
                }
                actor->pos = elizaLastLocations[D_8008DC2A];
                back++;
            }
        } else if (D_8008DC40) {
            while (findDistance(&actor->pos, &D_8008DC40->pos) < 400 && back < 80 && back < D_8008DC34) {
                D_8008DC2A--;
                if (D_8008DC2A < 0) {
                    D_8008DC2A = 79;
                }
                actor->pos = elizaLastLocations[D_8008DC2A];
                back++;
            }
        }
        D_8008DC2E = 0;
        D_8008DC30 = 0;
        D_8008DC54 = 0;
    }
    if (D_8008DC34 < 80) {
        D_8008DC34++;
    }
    elizaLastLocations[D_8008DC2A] = actor->pos;
    D_8008DC2A++;
    if (D_8008DC2A >= 80) {
        D_8008DC2A = 0;
    }
    walk(actor);
}

/* Shuts the ways out of the rooms. */
void bongoLockAllVolumes(void)
{
    findVolume(0, 4, "block1")->unk30 |= 0x10;
    findVolume(0, 4, "block2")->unk30 |= 0x10;
    findVolume(0, 4, "block3")->unk30 |= 0x10;
    findVolume(0, 4, "block4")->unk30 |= 0x10;
}

Marker *isElizaNearMarker(Actor *actor)
{
    Marker *marker;

    marker = findChunk(0, 8);
    while (marker) {
        if (findDistance(&actor->pos, &marker->pos) < 320) {
            return marker;
        }
        marker = findChunk(marker, 8);
    }
    return 0;
}

int elizaCheckInWin(Actor *actor)
{
    char name[] = "won";
    Volume *volume;

    volume = findVolume(0, 4, name);
    if (volume && pointInVolume(&volume->bounds, &actor->pos)) {
        return 1;
    }
    return 0;
}

/* Opens the way out of this room. */
void bongoUnlockAllVolumes(void)
{
    switch (D_8008DA88->unk03) {
    case 1:
        findVolume(0, 4, "block1")->unk30 &= ~0x10;
        break;
    case 2:
        findVolume(0, 4, "block2")->unk30 &= ~0x10;
        break;
    case 3:
        findVolume(0, 4, "block3")->unk30 &= ~0x10;
        break;
    case 4:
        findVolume(0, 4, "block4")->unk30 &= ~0x10;
        break;
    }
}

/* The piece of charcoal she can reach from here. */
Actor *anyElizaCharcoal(Actor *actor)
{
    Actor *coal;

    coal = findCharacter(0, "coal");
    while (coal) {
        if (coal->u.coal.room != D_8008DA88->unk03) {
            coal = findCharacter(coal, "coal");
            continue;
        }
        if (findDistance(&actor->pos, &coal->pos) < 300 && !(coal->flags & 0x20)) {
            return coal;
        }
        coal = findCharacter(coal, "coal");
    }
    return 0;
}

void elizaExit(void)
{
}
