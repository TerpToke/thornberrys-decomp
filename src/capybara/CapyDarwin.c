/* Darwin, the player's character in "Grin and Capybara It". */

#define ACTOR_DATA \
    char unkA4[0xC]; \
    short unkB0; \
    int caught;            /* 0xB4, when a capybara got him */

#include "level.h"

extern int getTime(void);
extern int RTA_getVirtualButtons(int pad);
extern void RTA_getVirtualAxis(int pad, int *x, int *y);
extern void RTA_assignDefaultTrans(int a, int b);
extern void RTA_setAnalogOverideLeft(int a);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern void func_800178E4(int a, int b, int c);
extern void func_80027C7C(int a, int b);
extern void roomSwitch(signed char room, unsigned char a);
extern Actor *findCharacter(Actor *after, char *name);
extern int findDistance(Vector *a, Vector *b);
extern int walk(Actor *actor);
extern int PSX_sfxIsPlaying(int voice);
extern void PSX_weatherModuleInit(void);
extern void PSX_weatherRainInit(int a);
extern void PSX_weatherRainDrops(int a);
extern void PSX_weatherRainFree(void);
extern int xaIsPlaying(void);
extern void xaStop(void);
extern void xaStopNow(void);
extern void xaTest(int file, int channel, int seconds);

extern short D_8008D8A4;
extern int D_8008D94C;            /* nothing reads this */
extern unsigned char D_8008D9A5;  /* it is raining */
extern int D_8008DE34;            /* he has reached the end */
extern int D_8008DE38;            /* the button to skip the opening was pressed */
extern int D_8008DE3C;            /* frames until it can be skipped */
extern unsigned char D_8008DE40;  /* the opening's voice has started */
extern short D_8008DE44;          /* voice of the second line */
extern short D_8008DE46;          /* voice of the first line */
extern int D_8008DE48;            /* the opening has been seen */

extern void capyAntsInit(void);

void capyRoomInit(void)
{
}

void capyDarwinInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->unk62 = actor->seq = 13;
    actor->flags |= 0x1000;
    actor->unkB0 = 0;
    actor->caught = 0;
    actor->heading = 2048;
    D_8008DE46 = 0;
    D_8008DE44 = 0;
    capyAntsInit();
    RTA_assignDefaultTrans(0, 3);
    RTA_setAnalogOverideLeft(0);
    D_8008D8A4 = 0;
    D_8008D94C = 1;
    D_8008DE34 = 0;
    D_8008DE38 = 0;
    D_8008DE3C = 90;
    if (D_8008DE48 == 0) {
        D_8008DE40 = 0;
    } else {
        D_8008DE40 = 1;
    }
}

void capyDarwinResponse(int message, Actor *actor)
{
    if (actor->seq != 12) {
        actor->caught = getTime();
        actor->seq = 12;
    }
}

int capyCntrl2Yaw(Actor *actor, int *distance)
{
    int x;
    int z;
    Vector target;
    int buttons;

    buttons = RTA_getVirtualButtons(1);
    RTA_getVirtualAxis(1, &x, &z);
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
    *distance = findDistance(&actor->pos, &target);
    if (*distance > 0) {
        return -RTA_getYawToTarget(actor, &target);
    }
    return 0;
}

void capyDarwinAI(Actor *actor)
{
    int distance;
    int buttons;
    int yaw;
    Volume *volume;
    Volume *gate;
    Actor *capybara;

    if (!D_8008D9A5) {
        PSX_weatherModuleInit();
        D_8008D9A5 = 1;
        PSX_weatherRainInit(50);
        PSX_weatherRainDrops(50);
    }
    buttons = RTA_getVirtualButtons(1);
    yaw = capyCntrl2Yaw(actor, &distance);
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    for (volume = findVolume(0, 4, "endzone"); volume; volume = findVolume(volume, 4, "endzone")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            if (!D_8008DE34) {
                func_80027C7C(44, 2);
            }
            D_8008DE34 = 1;
        }
    }
    for (volume = findVolume(0, 4, "triggergate"); volume; volume = findVolume(volume, 4, "triggergate")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            for (gate = findVolume(0, 4, "gate"); gate; gate = findVolume(gate, 4, "gate")) {
                if (volume->time == gate->time) {
                    gate->unk30 |= 0x10;
                }
            }
        }
    }
    if (buttons & 0x400) {
        D_8008DE38 = 1;
    }
    if (D_8008DE3C > 0) {
        D_8008DE3C--;
    }

    switch (actor->seq) {
    case 13:
        if (!D_8008DE40 && xaIsPlaying()) {
            xaStop();
            D_8008DE40 = 1;
        }
        if (actor->frame == 1 && !xaIsPlaying()) {
            xaTest(4, 5, 15);
            D_8008DE40 = 1;
        }
        if (goToSeq(actor, 67, -1, 0) > 1 || (D_8008DE38 && D_8008DE3C <= 0) || D_8008DE48 || D_8008D8A4) {
            xaStop();
            for (capybara = findCharacter(0, "capybara"); capybara; capybara = findCharacter(capybara, "capybara")) {
                capybara->response(1, capybara);
            }
            for (volume = findVolume(0, 4, "blocker"); volume; volume = findVolume(volume, 4, "blocker")) {
                volume->unk30 |= 0x10;
            }
            D_8008DE48 = 1;
            actor->seq = 1;
            actor->unk62 = 1;
            actor->heading = 2048;
        }
        break;
    case 1:
        goToSeq(actor, 0, -1, 0);
        if (distance > 1501) {
            actor->seq = 2;
            goToSeq(actor, 2, -1, 0);
        } else if (distance > 0) {
            actor->heading += (short)yaw;
            actor->heading &= 0xFFF;
        }
        break;
    case 12:
        if (xaIsPlaying()) {
            xaStopNow();
        }
        if (!D_8008DE46) {
            func_800178E4(0, 8, 10);
            switch (RTA_random(0, 6)) {
            case 0:
                D_8008DE46 = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
                break;
            case 1:
                D_8008DE46 = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
                break;
            case 2:
                D_8008DE46 = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
                break;
            case 3:
                D_8008DE46 = PSX_sfxPlayR(1, 3, 60, 0, 80, 80);
                break;
            case 4:
                D_8008DE46 = PSX_sfxPlayR(1, 4, 60, 0, 80, 80);
                break;
            case 5:
                D_8008DE46 = PSX_sfxPlayR(1, 5, 60, 0, 80, 80);
                break;
            case 6:
                D_8008DE46 = PSX_sfxPlayR(1, 6, 60, 0, 80, 80);
                break;
            }
        }
        if (!PSX_sfxIsPlaying(D_8008DE46) && !D_8008DE44 && !xaIsPlaying()) {
            switch (RTA_random(0, 6)) {
            case 0:
                D_8008DE44 = PSX_sfxPlayR(1, 7, 60, 0, 80, 80);
                break;
            case 1:
                D_8008DE44 = PSX_sfxPlayR(1, 8, 60, 0, 80, 80);
                break;
            case 2:
                D_8008DE44 = PSX_sfxPlayR(1, 9, 60, 0, 80, 80);
                break;
            case 3:
                D_8008DE44 = PSX_sfxPlayR(1, 10, 60, 0, 80, 80);
                break;
            case 4:
                D_8008DE44 = PSX_sfxPlayR(1, 11, 60, 0, 80, 80);
                break;
            case 5:
                D_8008DE44 = PSX_sfxPlayR(1, 12, 60, 0, 80, 80);
                break;
            case 6:
                D_8008DE44 = PSX_sfxPlayR(1, 13, 60, 0, 80, 80);
                break;
            }
        }
        if (goToSeq(actor, 25, 24, 0) > 4 && !PSX_sfxIsPlaying(D_8008DE46)
            && !PSX_sfxIsPlaying(D_8008DE44) && !xaIsPlaying()) {
            roomSwitch(D_8008DA88->level, 1);
        }
        break;
    case 2:
        if (!PSX_sfxIsPlaying(D_8008DE46) && !xaIsPlaying()) {
            switch (RTA_random(0, 1000)) {
            case 0:
                xaTest(2, 2, 3);
                break;
            case 1:
                xaTest(3, 0, 4);
                break;
            }
        }
        actor->heading += (short)yaw;
        actor->heading &= 0xFFF;
        if (distance > 1500) {
            goToSeq(actor, 2, -1, 1);
        } else {
            actor->seq = 3;
            goToSeq(actor, 0, -1, 0);
        }
        break;
    case 3:
        actor->flags |= 0x800;
        if (goToSeq(actor, 0, -1, 0)) {
            actor->flags &= ~0x800;
            actor->seq = 1;
        }
        break;
    }
    walk(actor);
}

void capyDarwinExit(void)
{
    PSX_weatherRainFree();
    D_8008D9A5 = 0;
}
