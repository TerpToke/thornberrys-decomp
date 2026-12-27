/* The boa in "Monkey Tales". */

#include "level.h"

extern void faceTarget(Actor *actor, Vector *target, int a, int b);
extern int findDistance(Vector *a, Vector *b);
extern Marker *findMarker(int id);
extern void PSX_sfxStop(short voice);
extern void walk(Actor *actor);

extern short D_8008DE4C;          /* voice of the sound it makes nearby, or 0 */
extern unsigned short D_8008DE4E; /* marker the boa is going to, 10 to 13 */
extern unsigned short D_8008DE50; /* stop at the next marker */
extern Marker *D_8008DE54;        /* the same marker */
extern Actor *D_8008DE58;         /* this actor */

void boaInit(Actor *actor)
{
    Marker *marker;

    if (actor->unk42) {
        D_8008DE58 = actor;
        actor->heading = 0;
        D_8008DE50 = 0;
        goToSeq(actor, 0, 0, 0);
        actor->seq = 0;
        actor->flags |= 0x2000;
        D_8008DE4E = 10;
        marker = findMarker(D_8008DE4E);
        actor->pos.x = marker->pos.x;
        actor->pos.y = marker->pos.y;
        actor->pos.z = marker->pos.z;
    }
}

void boaResponse(int message, Actor *actor)
{
    if (message == 9) {
        actor->seq = 0;
    }
    if (message == 7) {
        D_8008DE50 = 1;
    }
}

void boaAI(Actor *actor)
{
    unsigned int distance;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        goToSeq(actor, 0, -1, 0);
        if (D_8008DE4E < 13) {
            D_8008DE4E++;
        } else {
            D_8008DE4E = 10;
        }
        D_8008DE54 = findMarker(D_8008DE4E + (D_8008DA88->unk03 - 1) * 64);
        actor->seq = 1;
        faceTarget(actor, &D_8008DE54->pos, 2048, 0);
        break;
    case 1:
        goToSeq(actor, 1, -1, 0);
        distance = findDistance(&D_8008DE54->pos, &actor->pos);
        if (!D_8008DE4C && distance < 6100 && distance > 5700) {
            D_8008DE4C = PSX_sfxPlayR(0, 7, 60, 0, 120, 120);
        }
        if (D_8008DE4C && (distance > 6100 || distance < 5700)) {
            PSX_sfxStop(D_8008DE4C);
            D_8008DE4C = 0;
        }
        if (distance < 500) {
            actor->seq = 0;
            if (D_8008DE50) {
                actor->seq = 2;
            }
        }
        break;
    case 2:
        goToSeq(actor, 0, -1, 0);
        break;
    }
    walk(actor);
}

void boaExit(void)
{
}
