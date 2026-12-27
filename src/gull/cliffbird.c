/* The sea birds that harass Debbie in "Don't Be Gull-able". */

#include "level.h"

extern void RTA_mathVectorTranslateNormal(Vector *from, Vector *to, Vector *out);
extern Marker *findMarker(int id);
extern int findDistance3D(Vector *a, Vector *b);
extern void faceTarget(Actor *actor, Vector *target, int a, int b);
extern void fly(Actor *actor);

extern int D_8008DC94;    /* a bird is attacking */
extern Actor *D_8008DCB0; /* Debbie */
extern int D_8008DCB4;

void seaBirdInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2000;
    actor->flags |= 0x60000;
    actor->unkAC = 1;
    D_8008DC94 = 0;
}

void seaBird2Init(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2000;
    actor->flags |= 0x60000;
    actor->unkAC = 2;
    D_8008DC94 = 0;
}

void seaBird3Init(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2000;
    actor->flags |= 0x60000;
    actor->unkAC = 3;
    D_8008DC94 = 0;
}

void seaBird4Init(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2000;
    actor->flags |= 0x60000;
    actor->unkAC = 4;
    D_8008DC94 = 0;
}

void seaBird5Init(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2000;
    actor->flags |= 0x60000;
    actor->unkAC = 5;
    D_8008DC94 = 0;
}

void seaBird6Init(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x2000;
    actor->flags |= 0x60000;
    actor->unkAC = 6;
    D_8008DC94 = 0;
}

void seaBirdResponse(void)
{
}

/* unkA4 is the marker the bird is flying to, and unkA8 points to it. */
void seaBirdAI(Actor *actor)
{
    Marker *marker;
    short distance;
    Vector step;
    Vector back;
    Vector target;

    if (D_8008DA88->unk03 != actor->unkAC) {
        actor->flags |= 0x20;
        return;
    }
    actor->flags &= ~0x20;
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        switch (D_8008DA88->unk03) {
        case 1:
            actor->unkA4 = 2000;
            actor->unkA8 = (int)findMarker(2000);
            actor->seq = 1;
            break;
        case 2:
            actor->unkA4 = 2001;
            actor->unkA8 = (int)findMarker(2001);
            actor->seq = 1;
            break;
        case 3:
            actor->unkA4 = 2002;
            actor->unkA8 = (int)findMarker(2002);
            actor->seq = 1;
            break;
        case 4:
            actor->unkA4 = 2003;
            actor->unkA8 = (int)findMarker(2003);
            actor->seq = 1;
            break;
        case 5:
            actor->unkA4 = 2004;
            actor->unkA8 = (int)findMarker(2004);
            actor->seq = 1;
            break;
        case 6:
            actor->unkA4 = 2005;
            actor->unkA8 = (int)findMarker(2005);
            actor->seq = 1;
            break;
        }
    case 1:
        if (findDistance3D(&actor->pos, &findMarker((actor->unkA4 & 15) + 3000)->pos) < 150
            && D_8008DCB4 && !D_8008DC94 && RTA_random(0, 1000) > 300) {
            actor->seq = 2;
        }
        marker = (Marker *)actor->unkA8;
        distance = findDistance3D(&actor->pos, &marker->pos);
        goToSeq(actor, 0, -1, 0);
        if (distance < 200) {
            actor->pos = marker->pos;
            if (D_8008DCB0->pos.y + 1400 > actor->pos.y) {
                actor->unk42 = 0;
            }
            switch (D_8008DA88->unk03) {
            case 1:
                if (actor->unkA4 == 2000) {
                    actor->unkA4 = 1000;
                } else {
                    actor->unkA4 = 2000;
                }
                break;
            case 2:
                if (actor->unkA4 == 2001) {
                    actor->unkA4 = 1001;
                } else {
                    actor->unkA4 = 2001;
                }
                break;
            case 3:
                if (actor->unkA4 == 2002) {
                    actor->unkA4 = 1002;
                } else {
                    actor->unkA4 = 2002;
                }
                break;
            case 4:
                if (actor->unkA4 == 2003) {
                    actor->unkA4 = 1003;
                } else {
                    actor->unkA4 = 2003;
                }
                break;
            case 5:
                if (actor->unkA4 == 2004) {
                    actor->unkA4 = 1004;
                } else {
                    actor->unkA4 = 2004;
                }
                break;
            case 6:
                if (actor->unkA4 == 2005) {
                    actor->unkA4 = 1005;
                } else {
                    actor->unkA4 = 2005;
                }
                break;
            }
            actor->unkA8 = (int)findMarker(actor->unkA4);
        }
        marker = (Marker *)actor->unkA8;
        faceTarget(actor, &marker->pos, 2048, 0);
        fly(actor);
        break;
    case 2:
        D_8008DC94 = 1;
        target = D_8008DCB0->pos;
        target.y += 600;
        RTA_mathVectorTranslateNormal(&actor->pos, &target, &step);
        if (step.x < 0) {
            actor->seq = 1;
            break;
        }
        step.x /= 32;
        step.y /= 32;
        step.z /= 32;
        actor->pos.x += step.x;
        actor->pos.y += step.y;
        actor->pos.z += step.z;
        target = D_8008DCB0->pos;
        target.y += 600;
        if (findDistance3D(&actor->pos, &target) < 200) {
            D_8008DCB0->response(9, D_8008DCB0);
            actor->seq = 3;
            D_8008DC94 = 0;
        }
        goToSeq(actor, 3, -1, 0);
        break;
    case 3:
        marker = (Marker *)actor->unkA8;
        RTA_mathVectorTranslateNormal(&actor->pos, &marker->pos, &back);
        back.x /= 64;
        back.y /= 64;
        back.z /= 64;
        actor->pos.x += back.x;
        actor->pos.y += back.y;
        actor->pos.z += back.z;
        if (findDistance3D(&actor->pos, &marker->pos) < 400) {
            actor->seq = 1;
            actor->pos = marker->pos;
        }
        goToSeq(actor, 5, -1, 0);
        break;
    }
}

void seaBirdExit(void)
{
}
