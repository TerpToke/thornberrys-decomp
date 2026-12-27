/* The eagle in "Cover Your Tracks". It comes when Eliza blows a whistle, and carries her
   over the paw prints and the devils for a while. */

#include "cover/cover.h"

extern void getDirFromAngle(Vector *direction, short angle);
extern int func_80015758(int a, int b);   /* multiplies two 20.12 numbers */

extern short hFlapSfx;
extern Marker *destinationMarker;

int eagleGetStartDistance(void);
Marker *eagleGetFinishMarker(Actor *actor);

void eagleInit(Actor *actor)
{
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    if (D_8008DA88->level == 2) {
        D_8008DA88->unk20 = 0;
    }
}

/* 6 calls it, 10 has it put Eliza down. */
void eagleResponse(int message, Actor *actor)
{
    if (message == 6) {
        actor->flags &= ~0x20;
        actor->seq = 3;
    }
    if (message == 10) {
        actor->seq = 9;
    }
}

/* seq 1 is starting, 2 waiting to be called, 3 appearing, 4 flying to Eliza, 5 and 6 picking her up,
   8 carrying her, 9 putting her down, 10 leaving. */
void eagleAI(Actor *actor)
{
    int unused[2];         /* nothing uses it, but the original has the space for it */
    Vector direction;
    int distance;

    if (tigerWon == 1) {
        actor->flags |= 0x20;
        return;
    }
    if (actor->flags & 0x20) {
        return;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 1:
        elizaTigerPtr = findCharacter(0, "elizacov");
        actor->seq = 2;
    case 2:
        eagleActive = 0;
        actor->flags |= 0x2000;
        actor->u.eagle.timer = 0;
        actor->flags |= 0x20;
        break;
    case 3:
        eagleActive = 1;
        D_8008DA88->unk20--;
        actor->flags |= 0x20000;
        getDirFromAngle(&direction, elizaTigerPtr->heading);
        distance = eagleGetStartDistance();
        if (D_8008DA88->level == 3 && D_8008DA88->unk03 >= 3) {
            if (elizaTigerPtr->heading < 512 || elizaTigerPtr->heading >= 3595) {
                actor->pos.x = elizaTigerPtr->pos.x + (func_80015758(direction.x, distance << 12) >> 12);
                actor->pos.y = elizaTigerPtr->pos.y;
                actor->pos.z = elizaTigerPtr->pos.z + (func_80015758(direction.z, distance << 12) >> 12);
            } else {
                actor->pos.x = elizaTigerPtr->pos.x - (func_80015758(direction.x, distance << 12) >> 12);
                actor->pos.y = elizaTigerPtr->pos.y;
                actor->pos.z = elizaTigerPtr->pos.z - (func_80015758(direction.z, distance << 12) >> 12);
            }
        } else {
            actor->pos.x = elizaTigerPtr->pos.x - (func_80015758(direction.x, distance << 12) >> 12);
            actor->pos.y = elizaTigerPtr->pos.y;
            actor->pos.z = elizaTigerPtr->pos.z - (func_80015758(direction.z, distance << 12) >> 12);
            actor->heading = elizaTigerPtr->heading;
        }
        actor->heading = elizaTigerPtr->heading;
        goToSeq(actor, 7, -1, 0);
        actor->seq = 4;
        hFlapSfx = PSX_sfxPlayR(0, 1, 61, 0, 127, 127);
    case 4:
        walk(actor);
        actor->poly = 0xFFFF;
        faceTarget(actor, &elizaTigerPtr->pos, 2048, 0);
        if (findDistance(&actor->pos, &elizaTigerPtr->pos) < 75) {
            actor->seq = 5;
            goToSeq(actor, 1, 0, 0);
        }
        break;
    case 5:
        if (goToSeq(actor, 1, 0, 0)) {
            actor->pos = elizaTigerPtr->pos;
            actor->seq = 6;
            goToSeq(actor, 3, 2, 0);
        }
        break;
    case 6:
        func_800178E4(0, 8, 1);
        if (goToSeq(actor, 3, 2, 0) == 2) {
            actor->seq = 8;
            goToSeq(actor, 4, -1, 0);
            actor->flags &= ~0x2000;
            actor->flags &= ~0x20000;
        }
        walk(actor);
        break;
    case 8:
        goToSeq(actor, 4, -1, 0);
        actor->pos = elizaTigerPtr->pos;
        actor->heading = elizaTigerPtr->heading;
        actor->u.eagle.timer++;
        if (actor->u.eagle.timer >= 150 && elizaTigerPtr->seq != 15) {
            actor->seq = 9;
            elizaTigerPtr->response(10, elizaTigerPtr);
            goToSeq(actor, 6, 5, 0);
        }
        walk(actor);
        break;
    case 9:
        func_800178E4(0, 8, 1);
        if (goToSeq(actor, 6, 5, 0) == 2) {
            actor->seq = 10;
            goToSeq(actor, 7, -1, 0);
            destinationMarker = eagleGetFinishMarker(actor);
            faceTarget(actor, &destinationMarker->pos, 2048, 0);
            actor->flags |= 0x2000;
            actor->flags |= 0x20000;
        }
        walk(actor);
        break;
    case 10:
        goToSeq(actor, 4, -1, 0);
        faceTarget(actor, &destinationMarker->pos, 2048, 0);
        walk(actor);
        if (findDistance(&actor->pos, &destinationMarker->pos) < 320) {
            if (hFlapSfx) {
                PSX_sfxStop(hFlapSfx);
                hFlapSfx = 0;
            }
            actor->seq = 2;
            whistleBlown = 0;
        }
        break;
    }
}

/* It appears behind Eliza, as far away as the marker on that side of the room. */
int eagleGetStartDistance(void)
{
    unsigned int heading;
    Marker *marker;

    heading = elizaTigerPtr->heading;
    if (heading > 512 && heading < 1536) {
        marker = findMarker(D_8008DA88->unk03 + 2999);
    } else if (heading >= 1536 && heading < 2560) {
        if (D_8008DA88->level == 3 && D_8008DA88->unk03 >= 3) {
            marker = findMarker(D_8008DA88->unk03 + 999);
        } else {
            marker = findMarker(D_8008DA88->unk03 + 3999);
        }
    } else if (heading >= 2560 && heading < 3584) {
        marker = findMarker(D_8008DA88->unk03 + 999);
    } else {
        marker = findMarker(D_8008DA88->unk03 + 1999);
    }
    return findDistance(&elizaTigerPtr->pos, &marker->pos);
}

Marker *eagleGetFinishMarker(Actor *actor)
{
    unsigned int heading;

    heading = actor->heading;
    if (heading > 512 && heading < 1536) {
        return findMarker(D_8008DA88->unk03 + 999);
    } else if (heading >= 1536 && heading < 2560) {
        if (D_8008DA88->level == 3 && D_8008DA88->unk03 >= 3) {
            return findMarker(D_8008DA88->unk03 + 999);
        } else {
            return findMarker(D_8008DA88->unk03 + 3999);
        }
    } else if (heading >= 2560 && heading < 3584) {
        return findMarker(D_8008DA88->unk03 + 2999);
    } else {
        return findMarker(D_8008DA88->unk03 + 1999);
    }
}

void eagleExit(void)
{
    if (hFlapSfx) {
        PSX_sfxStop(hFlapSfx);
        hFlapSfx = 0;
    }
}
