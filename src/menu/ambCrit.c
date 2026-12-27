/* The animals that move about on the country maps. */

#include "menu/menu.h"

/* Moves to play, in pairs that start with the last argument of goToSeq. The pair -1, -1 ends them. */
extern int D_801F90B4[]; /* marmot */
extern int D_801F90F4[]; /* bongo */
extern int D_801F912C[]; /* tiger */
extern int D_801F9154[]; /* lion */
extern int D_801F9174[]; /* fox */
extern int D_801F91BC[]; /* first tamarin */
extern int D_801F91DC[]; /* second tamarin */
extern int D_801F91FC[]; /* first tapir */
extern int D_801F9224[]; /* second tapir */
extern int D_801F9244[]; /* third tamarin, and a fourth that the level does not have */

void ambCritMarkBlockers(void)
{
    Volume *volume;

    for (volume = findVolume(0, 4, "blocker"); volume; volume = findVolume(volume, 4, "blocker")) {
        volume->unk30 |= 0x10;
    }
}

/* unkA4 is the time until the next move, unkA8 the list of moves and unkAC the place in it.
   unkB0 is the animal to react to. */
void ambCritInit(Actor *actor)
{
    Actor *other;
    int count;

    goToSeq(actor, 0, -1, 0);
    actor->flags |= 0x2000;
    switch (roomCurrent()) {
    case 37:
        actor->unkA8 = D_801F912C;
        actor->unkAC = 0;
        actor->unkA4 = RTA_random(30, 100);
        actor->heading = 128;
        break;
    case 38:
        count = 0;
        for (other = findCharacter(0, "ambcrit"); other != actor; other = findCharacter(other, "ambcrit")) {
            count++;
        }
        if (count == 0) {
            actor->unkA8 = D_801F91FC;
            actor->unkAC = 0;
            actor->unkA4 = RTA_random(30, 100);
        } else if (count == 1) {
            actor->unkA8 = D_801F9224;
            actor->unkAC = 0;
            actor->unkA4 = RTA_random(30, 100);
            actor->heading = -512;
        }
        break;
    case 39:
        actor->unkA8 = D_801F90B4;
        actor->unkAC = RTA_random(0, 4) * 2;
        actor->unkA4 = RTA_random(30, 100);
        break;
    case 40:
        count = 0;
        for (other = findCharacter(0, "ambcrit"); other != actor; other = findCharacter(other, "ambcrit")) {
            count++;
        }
        if (count == 0) {
            actor->unkB0 = 0;
            actor->unkA8 = D_801F91BC;
            actor->unkAC = 0;
            actor->unkA4 = RTA_random(30, 100);
        } else if (count == 1) {
            actor->unkB0 = findCharacter(0, "ambcrit");
            actor->unkA8 = D_801F91DC;
            actor->unkAC = 0;
            actor->unkA4 = RTA_random(30, 100);
            actor->heading = 512;
        } else if (count == 2) {
            actor->unkB0 = 0;
            actor->unkA8 = D_801F9244;
            actor->unkAC = 0;
            actor->unkA4 = RTA_random(30, 100);
            actor->heading = -512;
        } else if (count == 3) {
            actor->unkB0 = 0;
            actor->unkA8 = D_801F9244;
            actor->unkAC = 2;
            actor->unkA4 = RTA_random(30, 100);
            actor->heading = 512;
        }
        break;
    case 41:
        actor->unkA8 = D_801F9154;
        actor->unkAC = 0;
        actor->unkA4 = RTA_random(30, 100);
        actor->heading = -512;
        break;
    case 42:
        actor->unkA8 = D_801F9174;
        actor->unkAC = 0;
        actor->unkA4 = RTA_random(30, 100);
        actor->heading = 128;
        break;
    case 43:
        actor->unkA8 = D_801F90F4;
        actor->unkAC = 0;
        actor->unkA4 = RTA_random(30, 100);
        actor->heading = -512;
        break;
    }
    ambCritMarkBlockers();
}

void ambCritResponse(void)
{
}

void ambCritAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (--actor->unkA4 == 0) {
        actor->unkAC += 2;
        if (actor->unkA8[actor->unkAC] == -1) {
            actor->unkAC = 0;
        }
        actor->unkA4 = RTA_random(30, 100);
    }
    goToSeq(actor, actor->unkA8[actor->unkAC + 1], actor->unkA8[actor->unkAC], 1);
    if (roomCurrent() == 40 && actor->unkB0 && actor->unkB0->move == 1
        && (actor->move == 1 || actor->move == 2)) {
        goToSeq(actor, 3, 0, 0);
    }
}

void ambCritExit(void)
{
}
