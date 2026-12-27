/* The mummies in "Sphinx Jinx", which wake up when Donnie walks into their killzone. */

#include "sphx/sphx.h"

extern short D_8008DEF8;  /* the sound it makes */

void mummyInit(Actor *actor)
{
    Volume *volume;

    goToSeq(actor, 0, -1, 0);
    actor->flags |= 0x20000;
    actor->seq = 5;
    for (volume = findVolume(0, 4, "blocker"); volume; volume = findVolume(volume, 4, "blocker")) {
        volume->unk30 |= 0x10;
    }
}

void mummyResponse(void)
{
}

/* seq 5 is the first frame, 1 asleep, 2 waking up, 3 catching Donnie, 4 done. */
void mummyAI(Actor *actor)
{
    Volume *volume;
    Actor *donnie;
    int near;

    if (actor->seq == 5) {
        actor->u.mummy.zone = 0;
        for (volume = findVolume(0, 4, "killzone"); volume; volume = findVolume(volume, 4, "killzone")) {
            if (pointInVolume(&volume->bounds, &actor->pos)) {
                actor->u.mummy.zone = volume;
                actor->heading = actor->heading - RTA_getYawToTarget(actor, &volume->bounds.center);
            }
        }
        for (volume = findVolume(0, 4, "blocker"); volume; volume = findVolume(volume, 4, "blocker")) {
            volume->unk30 |= 0x10;
        }
        actor->seq = 1;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    donnie = findCharacter(0, "sdonnie");
    if (pointInVolume(&actor->u.mummy.zone->bounds, &donnie->pos)) {
        near = 1;
    } else {
        near = 0;
    }
    switch (actor->seq) {
    case 1:
        goToSeq(actor, 0, -1, 0);
        if (near) {
            actor->seq = 2;
        }
        break;
    case 2:
        if (goToSeq(actor, 1, -1, 0) >= 2) {
            actor->seq = 3;
        }
        if (!near) {
            actor->seq = 1;
        }
        break;
    case 3:
        func_800178E4(0, 8, 7);
        if (goToSeq(actor, 3, 2, 0) >= 2) {
            actor->seq = 4;
        }
        if (actor->frame >= 5 && near) {
            if (!PSX_sfxIsPlaying(D_8008DEF8)) {
                D_8008DEF8 = PSX_sfxPlayR(0, 4, 60, 0, 80, 80);
                PSX_sfxPlayR(1, 0, 60, 0, 127, 127);
            }
            donnie->response(2, donnie);
            donnie->heading = donnie->heading - RTA_getYawToTarget(donnie, &actor->pos);
        }
        break;
    case 4:
        goToSeq(actor, 3, -1, 0);
        actor->u.mummy.zone->unk30 |= 0x10;
        break;
    case 5:
        break;
    }
}

void mummyExit(void)
{
}
