/* The fig that the vulture drops on Eliza. */

#include "nile/nile.h"

extern void getDirFromAngle(Vector *direction, short angle);

extern unsigned char D_8008DDBC;  /* how fast it falls */
extern short D_8008DDC4;          /* voice of Eliza being hit */
extern Vector D_801F9B30;         /* the way the vulture was going */

void figInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->unk62 = 0;
    actor->flags |= 0x22000;
    actor->flags |= 0x20;
    D_8008DDC0 = actor;
}

/* The vulture lets go of it. */
void figResponse(int message, Actor *actor)
{
    if (message == 6) {
        actor->flags &= ~0x20;
        actor->seq = 0;
        actor->pos = D_8008DE04->pos;
    }
}

void figAI(Actor *actor)
{
    if (D_8008DDDA == 1 || D_8008DA88->unk03 > 4) {
        actor->flags |= 0x20;
    }
    if (!(actor->flags & 0x20)) {
        RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
        switch (actor->seq) {
        case 0:
            getDirFromAngle(&D_801F9B30, D_8008DE04->heading);
            actor->seq = 2;
            D_8008DDBC = 0;
            D_8008DDC0 = actor;
        case 2:
            actor->pos.x += D_801F9B30.x * 45 >> 12;
            actor->pos.z += D_801F9B30.y * 80 >> 12; /* a guess: z was meant, since y is always 0 */
            D_8008DDBC += 4;
            if (D_8008DDBC > 64) {
                D_8008DDBC = 64;
            }
            actor->pos.y -= D_8008DDBC;
            if (findDistance(&actor->pos, &D_8008DE18->pos) < 500 && actor->pos.y < D_8008DE18->pos.y) {
                if (D_8008DE18->move != 5) {
                    actor->flags |= 0x20;
                    /* A turtle protects her. Nothing checks that she is on a log at all. */
                    if (D_8008DDE0->u.log.kind != 1) {
                        if (!PSX_sfxIsPlaying(D_8008DDC4) && !xaIsPlaying()) {
                            switch (RTA_random(0, 3)) {
                            case 0:
                                D_8008DDC4 = PSX_sfxPlayR(0, 2, 60, 0, 100, 100);
                                break;
                            case 1:
                                D_8008DDC4 = PSX_sfxPlayR(1, 6, 60, 0, 80, 80);
                                break;
                            case 2:
                                xaTest(2, 19, 2);
                                break;
                            case 3:
                                xaTest(2, 20, 2);
                                break;
                            }
                        }
                        D_8008DE18->response(6, D_8008DE18);
                    }
                }
            } else if (actor->pos.y < D_8008DE18->pos.y) {
                actor->flags |= 0x20;
            }
            break;
        }
    }
}

void figExit(void)
{
}
