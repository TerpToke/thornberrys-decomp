/* The vulture, which drops a fig on Eliza. */

#include "nile/nile.h"

extern short D_8008DDF4;          /* voice of the vulture */
extern unsigned char D_8008DDF8;  /* the room it was in last */
extern Marker *D_8008DDFC;        /* where it stops */
extern Marker *D_8008DE00;        /* where it starts */

void vultureInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x22000;
    actor->flags &= ~0x20;
    D_8008DDF8 = 1;
}

void vultureResponse(int message, Actor *actor)
{
}

/* seq 0 and 2 are going back to the start, 3 flying, 4 dropping the fig, 5 flying away. */
void vultureAI(Actor *actor)
{
    if (D_8008DA88->unk03 > 4 || D_8008DDDA == 1) {
        actor->flags |= 0x20;
    } else {
        actor->flags &= ~0x20;
        if (D_8008DDF8 != D_8008DA88->unk03) {
            actor->seq = 2;
        }
        D_8008DDF8 = D_8008DA88->unk03;
        D_8008DE04 = actor;
        RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
        switch (actor->seq) {
        case 0:
        case 2:
            switch (D_8008DA88->unk03) {
            case 1:
                D_8008DE00 = findMarker(5000);
                D_8008DDFC = findMarker(5001);
                break;
            case 2:
                D_8008DE00 = findMarker(6000);
                D_8008DDFC = findMarker(6001);
                break;
            case 3:
                D_8008DE00 = findMarker(7000);
                D_8008DDFC = findMarker(7001);
                break;
            case 4:
                D_8008DE00 = findMarker(8000);
                D_8008DDFC = findMarker(8001);
                break;
            }
            actor->pos.x = RTA_random(D_8008DE14->pos.x + 3000, D_8008DE10->pos.x - 3000);
            actor->pos.z = D_8008DE00->pos.z;
            actor->pos.y = D_8008DE18->pos.y + 1000;
            goToSeq(actor, 0, -1, 0);
            actor->seq = 3;
            actor->heading = 2048;
            break;
        case 3:
            if (!PSX_sfxIsPlaying(D_8008DDF4)) {
                if ((actor->pos.z > 6500 && actor->pos.z < 7000) || (actor->pos.z > 1300 && actor->pos.z < 1450)
                    || (actor->pos.z > -3579 && actor->pos.z < -3000)
                    || (actor->pos.z > -8700 && actor->pos.z < 8400)) {
                    switch (RTA_random(0, 1)) {
                    case 0:
                        D_8008DDF4 = PSX_sfxPlayR(0, 5, 60, 0, 80, 80);
                        break;
                    case 1:
                        D_8008DDF4 = PSX_sfxPlayR(0, 5, 60, 0, 50, 50);
                        break;
                    }
                }
            }
            if (actor->pos.z < D_8008DDFC->pos.z) {
                actor->seq = 2;
            }
            if (abs(actor->pos.z - D_8008DE18->pos.z) < 300 && abs(actor->pos.x - D_8008DE18->pos.x) < 1000
                && actor->pos.z > D_8008DE18->pos.z && D_8008DDDD != 0 && D_8008DDDD < 4) {
                actor->seq = 4;
                goToSeq(actor, 1, -1, 0);
                D_8008DDC0->response(6, D_8008DDC0);
            }
            break;
        case 4:
            if (!xaIsPlaying()) {
                xaTest(2, 31, 3);
            }
            if (goToSeq(actor, 1, -1, 0) > 1) {
                actor->seq = 5;
                goToSeq(actor, 2, -1, 0);
            }
            break;
        case 5:
            if (actor->pos.z < D_8008DDFC->pos.z) {
                actor->seq = 2;
            }
            break;
        }
        walk(actor);
    }
}

void vultureExit(void)
{
}
