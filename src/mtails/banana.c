/* The bananas in "Monkey Tales". */

#include "level.h"

extern char *strcpy(char *dest, char *source);

void bananaInit(Actor *actor)
{
    char name[12];

    if (actor->unk42) {
        actor->heading = 0;
        goToSeq(actor, 0, -1, 0);
        actor->seq = 1;
        switch (D_8008DA88->unk03) {
        case 1:
            strcpy(name, "banana");
            break;
        case 2:
            strcpy(name, "banana2");
            break;
        case 3:
            strcpy(name, "banana3");
            break;
        }
        if (pointInVolume(&findVolume(0, 4, name)->bounds, &actor->pos)) {
            actor->seq = 0;
        }
    }
}

void bananaResponse(int message, Actor *actor)
{
    if (message == 9) {
        actor->seq = 1;
        PSX_sfxPlayR(0, 0, 60, 0, 100, 100);
    }
    if (message == 6) {
        actor->seq = 0;
    }
}

void bananaAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 0:
        actor->flags &= ~0x20;
        break;
    case 1:
        actor->flags |= 0x20;
        break;
    }
}

void bananaExit(void)
{
}
