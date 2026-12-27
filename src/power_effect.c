/* The effect around the player while a power is active, for 400 steps. */

#define ACTOR_DATA \
    char unkA4[10]; \
    unsigned char powered; /* 0xAE */

#include "level.h"

#define ACTOR_HIDDEN 0x20
#define ACTOR_PLAYER 0x10000000

extern Actor *findCharacter(Actor *after, char *name);
extern int PSX_sfxIsPlaying(short voice);
extern void PSX_sfxStop(short voice);
extern int xaIsPlaying(void);
extern void xaTest(int file, int channel, int seconds);
extern Actor *gPlayerPtr;
extern int gPowerActive; /* steps left */
extern short hSfx;

void powereffInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 2;
    actor->unk62 = 2;
    actor->unk50 = 0;
    gPowerActive = 0;
    actor->flags |= ACTOR_HIDDEN;
}

void powereffResponse(unsigned char message, Actor *actor)
{
}

void powereffAI(Actor *actor)
{
    Actor *other;

    if (gPlayerPtr == 0) {
        for (other = findCharacter(0, 0); other != 0; other = findCharacter(other, 0)) {
            if (other->flags & ACTOR_PLAYER) {
                gPlayerPtr = other;
            }
        }
    }
    if (gPowerActive != 0) {
        if (gPowerActive == 400) {
            PSX_sfxPlayR(0, 4, 64, 0, 85, 85);
            switch (RTA_random(0, 4)) {
            case 0:
                if (!xaIsPlaying()) {
                    xaTest(1, 5, 2);
                }
                break;
            case 1:
                if (!xaIsPlaying()) {
                    xaTest(1, 6, 3);
                }
                break;
            case 2:
                if (!xaIsPlaying()) {
                    xaTest(1, 7, 3);
                }
                break;
            }
        }
        gPowerActive--;
        actor->pos = gPlayerPtr->pos;
        actor->heading = gPlayerPtr->heading;
        actor->flags &= ~ACTOR_HIDDEN;
        if (hSfx == 0 || !PSX_sfxIsPlaying(hSfx)) {
            hSfx = PSX_sfxPlayR(0, 0, 64, 0, 85, 85);
        }
        gPlayerPtr->powered = 1;
        RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    } else {
        if (!(actor->flags & ACTOR_HIDDEN)) {
            PSX_sfxPlayR(0, 3, 64, 0, 85, 85);
            PSX_sfxStop(hSfx);
            hSfx = 0;
            if (!xaIsPlaying()) {
                switch (RTA_random(0, 1)) {
                case 0:
                    PSX_sfxPlayR(1, 4, 60, 0, 85, 85);
                    break;
                case 1:
                    PSX_sfxPlayR(1, 3, 60, 0, 85, 85);
                    break;
                }
            }
        }
        actor->flags |= ACTOR_HIDDEN;
        gPlayerPtr->powered = 0;
    }
}

void powereffExit(void)
{
    if (PSX_sfxIsPlaying(hSfx)) {
        PSX_sfxStop(hSfx);
    }
    gPlayerPtr = 0;
    gPowerActive = 0;
}
