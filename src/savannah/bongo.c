/* Bongo in "Savannah Snarl". The player steers him with Eliza on his back, and in the first
   part he walks in to talk to her. */

#include "savannah/savannah.h"

extern int prevCntrl;             /* the buttons, but nothing reads it */
extern unsigned char D_8008DBD8;  /* the voice playing before has been stopped */
extern unsigned char D_8008DBD9;  /* his line has been started */
extern Actor *elizaBongoPtr;
extern Marker *bongoWalkMarker;

void bongoInit(Actor *actor)
{
    if (D_8008DA88->level != 30) {
        goToSeq(actor, 0, -1, 0);
        actor->seq = 0;
        actor->unk62 = 0;
        actor->flags |= 0x10001000;
        actor->u.eliza.marker = 0;
        actor->u.eliza.markers = 0;
        RTA_assignDefaultTrans(0, 3);
    } else {
        goToSeq(actor, 0, -1, 0);
        actor->seq = 13;
        actor->unk62 = 0;
        actor->flags |= 0x20020;
        actor->u.eliza.marker = 0;
        actor->u.eliza.markers = 0;
        if (D_8008DA88->unk23 == 1) {
            actor->seq = 17;
            D_8008DBD8 = 1;
        } else {
            D_8008DBD9 = 0;
            D_8008DBD8 = 0;
        }
    }
    D_8008DC2E = 0;
    D_8008DC34 = 0;
    D_8008DC2A = 0;
    D_8008DBD8 = 0;
    D_8008DBD9 = 0;
    D_8008DC28 = 0;
    D_8008DC31 = 0;
}

/* 8 is a dog catching them, 9 running into a dog, 6 Eliza getting on, 2 walking in to talk,
   1 the opening scene ending. */
void bongoResponse(int message, Actor *actor)
{
    if (message == 8) {
        actor->seq = 8;
        elizaBongoPtr->response(8, elizaBongoPtr);
        goToSeq(actor, 0, -1, 0);
        D_8008DA88->unk25 = 0;
    } else if (message == 9) {
        actor->seq = 1;
        goToSeq(actor, 0, -1, 0);
        D_8008DC2E = 1;
        elizaBlockVolume();
    } else if (message == 6) {
        if (!D_8008DA88->unk22) {
            elizaBongoPtr = findCharacter(0, "elizabongo");
            goToSeq(actor, 7, -1, 0);
            actor->seq = 9;
            actor->heading = 1024;
            bongoBlockVolume();
        } else {
            actor->seq = 12;
            goToSeq(actor, 9, -1, 0);
            bongoBlockVolume();
        }
    } else if (message == 2) {
        actor->seq = 14;
        actor->flags |= 0x22000;
        actor->flags &= ~0x20;
        bongoWalkMarker = findMarker(9002);
    } else if (message == 1) {
        actor->seq = 1;
        D_8008DC2F = 5;
        goToSeq(actor, 0, -1, 0);
        elizaBongoPtr = findCharacter(0, "elizabongo");
        bongoBlockVolume();
    }
}

void bongoBlockVolume(void)
{
    char name[] = "block";

    findVolume(0, 4, name)->unk30 |= 0x10;
}

/* seq 0 is starting, 1 standing, 2 running, 5 stopping, 8 caught, 9 and 11 waiting for Eliza,
   12 her getting on, 13 hidden, 14 walking in, 15 talking, 16 walking out, 17 gone. */
void bongoAI(Actor *actor)
{
    int unused;
    int x;
    int z;
    Vector target;
    int buttons;
    short distance;
    short yaw;
    int i;
    unsigned char back;

    distance = 0;
    if (D_8008DC2B == 1) {
        actor->flags |= 0x20;
    }
    if (D_8008DA88->level != 30) {
        z = 0;
        x = 0;
        RTA_getVirtualAxis(1, &x, &z);
        buttons = RTA_getVirtualButtons(1);
        if (D_8008DC32 > 0) {
            buttons = 0;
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
        if (D_8008DC2F) {
            D_8008DC2F--;
        }
        if (buttons & 0x400 && D_8008DA88->unk25 > 0 && !D_8008DBC0 && actor->seq < 6 && actor->seq != 0
            && !D_8008DC2F) {
            D_8008DBC0 = 400;
            D_8008DA88->unk25--;
        }
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (D_8008DA88->level != 30) {
        dogElizaPtr = findCharacter(0, "bongo");
    }
    switch (actor->seq) {
    case 0:
        elizaBongoPtr = findCharacter(0, "elizabongo");
        actor->seq = 1;
        bongoBlockVolume();
    case 1:
        goToSeq(actor, 0, -1, 0);
        if (distance > 1501) {
            actor->seq = 2;
            goToSeq(actor, 1, -1, 0);
        } else if (distance > 0) {
            actor->heading += yaw;
            actor->heading &= 0xFFF;
        }
        break;
    case 2:
        actor->heading += yaw;
        actor->heading &= 0xFFF;
        if (distance > 1500) {
            goToSeq(actor, 1, -1, 1);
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
    case 8:
        goToSeq(actor, 0, -1, 0);
        D_8008DA88->unk25 = 0;
        break;
    case 9:
        if (goToSeq(actor, 7, -1, 0) >= 2) {
            actor->seq = 11;
            goToSeq(actor, 8, -1, 0);
        }
        break;
    case 11:
        goToSeq(actor, 8, -1, 0);
        break;
    case 12:
        if (goToSeq(actor, 9, -1, 0) >= 2) {
            actor->seq = 1;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    case 13:
        actor->flags |= 0x20;
        if (D_8008DC28 == 1) {
            actor->seq = 17;
        }
        break;
    case 14:
        goToSeq(actor, 1, -1, 0);
        faceTarget(actor, &bongoWalkMarker->pos, 2048, 0);
        if (findDistance(&actor->pos, &bongoWalkMarker->pos) < 50) {
            actor->pos = bongoWalkMarker->pos;
            actor->seq = 15;
        }
        if (D_8008DC28 == 1) {
            actor->seq = 16;
            goToSeq(actor, 1, -1, 0);
            bongoWalkMarker = findMarker(9003);
        }
        break;
    case 15:
        if (D_8008DBD9 != 1 && !D_8008DBD8 && xaIsPlaying() && !D_8008DC28) {
            xaStopNow();
            D_8008DBD8 = 1;
        }
        if (!xaIsPlaying() && !D_8008DBD9 && !D_8008DC28) {
            xaTest(4, 15, 12);
            D_8008DBD9 = 1;
        }
        actor->heading = 3072;
        if (goToSeq(actor, 10, -1, 0) >= 2) {
            actor->seq = 16;
            goToSeq(actor, 1, -1, 0);
            bongoWalkMarker = findMarker(9003);
        }
        if (D_8008DC28 == 1) {
            actor->seq = 16;
            goToSeq(actor, 1, -1, 0);
            bongoWalkMarker = findMarker(9003);
        }
        break;
    case 16:
        goToSeq(actor, 1, -1, 0);
        faceTarget(actor, &bongoWalkMarker->pos, 2048, 0);
        if (findDistance(&actor->pos, &bongoWalkMarker->pos) < 50) {
            actor->flags |= 0x20;
            goToSeq(actor, 0, -1, 0);
            actor->seq = 17;
        }
        break;
    case 17:
        actor->flags |= 0x20;
        return;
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
        while (findDistance(&actor->pos, &collidedDog->pos) < 400 && back < 80 && back < D_8008DC34) {
            D_8008DC2A--;
            if (D_8008DC2A < 0) {
                D_8008DC2A = 79;
            }
            actor->pos = elizaLastLocations[D_8008DC2A];
            back++;
        }
        D_8008DC2E = 0;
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
    prevCntrl = buttons;
}

void bongoExit(void)
{
}
