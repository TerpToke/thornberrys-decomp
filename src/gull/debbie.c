/* Debbie, the player's character in "Don't Be Gull-able". */

#include "level.h"

extern void RTA_mathVectorTranslateNormal(Vector *from, Vector *to, Vector *out);
extern int RTA_getVirtualButtons(int pad);
extern void RTA_getVirtualAxis(int pad, int *x, int *y);
extern void RTA_assignDefaultTrans(int a, int b);
extern void RTA_setAnalogOverideLeft(int a);
extern void func_800178E4(int a, int b, int c);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern void walk(Actor *actor);
extern int findDistance(Vector *a, Vector *b);
extern int findDistance3D(Vector *a, Vector *b);
extern Marker *findMarker(int id);
extern int PSX_sfxIsPlaying(int voice);
extern void func_80027C7C(int a, int b);
extern void PSX_weatherModuleInit(void);
extern void PSX_weatherSnowInit(int a);
extern void PSX_weatherSnowFlakes(int a);
extern void PSX_weatherSnowFree(void);

extern unsigned char D_8008D9A4;  /* it is snowing */
extern short D_8008DC98;          /* voice of the last line */
extern unsigned int D_8008DC9C;   /* frames spent standing */
extern short D_8008DCA0;
extern Marker *D_8008DCA4;        /* where the jump lands */
extern unsigned char D_8008DCA8;  /* the jump's sounds have played */
extern unsigned char D_8008DCA9;  /* last line picked for a jump */
extern int D_8008DCAC;            /* marker of the jump, or -1 */
extern Actor *D_8008DCB0;         /* this actor */
extern int D_8008DCB4;            /* the birds may attack */
extern Vector D_801F7850;         /* step of the jump */

int cntrl2Yaw(Actor *actor, int *distance);
int gulCheckWin(Actor *actor);

void debbieInit(Actor *actor)
{
    D_8008DCB0 = actor;
    actor->heading = 1024;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 0;
    actor->flags |= 0x1000;
    RTA_assignDefaultTrans(0, 1);
    RTA_setAnalogOverideLeft(0);
    actor->seq = 0;
    D_8008DCA4 = 0;
    D_8008DCA0 = 0;
    D_8008DC9C = 0;
    PSX_weatherModuleInit();
    D_8008D9A4 = 1;
    PSX_weatherSnowInit(50);
    PSX_weatherSnowFlakes(50);
}

void debbieResponse(int message, Actor *actor)
{
    if (message == 9 && actor->seq != 3) {
        actor->seq = 7;
        switch (RTA_random(0, 4)) {
        case 0:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 3, 60, 0, 80, 80);
            }
            break;
        case 1:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
            }
            break;
        case 2:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 11, 60, 0, 80, 80);
            }
            break;
        case 3:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 5, 60, 0, 80, 80);
            }
            break;
        case 4:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 6, 60, 0, 80, 80);
            }
            break;
        }
    }
}

void debbieAI(Actor *actor)
{
    Volume *volume;
    int yaw;
    int buttons;
    int distance;
    unsigned char line;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);

    volume = findVolume(0, 4, "block");
    do {
        if (volume->time == D_8008DA88->unk03) {
            volume->unk30 |= 0x10;
            break;
        }
        volume = findVolume(volume, 4, "block");
    } while (volume);

    yaw = cntrl2Yaw(actor, &distance);
    buttons = RTA_getVirtualButtons(1);
    if (actor->seq) {
        D_8008DC9C = 0;
    }
    switch (actor->seq) {
    case 0:
        D_8008DC9C++;
        if (D_8008DCA8 == 1) {
            PSX_sfxPlayR(0, 2, 60, 0, 80, 80);
            D_8008DCA8 = 0;
        }
        if (D_8008DC9C % 70 == 0) {
            goToSeq(actor, 3, -1, 0);
        } else {
            goToSeq(actor, 0, -1, 1);
        }
        if (D_8008DC9C > 10) {
            D_8008DCB4 = 1;
        } else {
            D_8008DCB4 = 0;
        }
        if (gulCheckWin(actor)) {
            actor->seq = 6;
            goToSeq(actor, 0, -1, 0);
            break;
        }
        if (distance > 1501) {
            actor->seq = 1;
            goToSeq(actor, 1, -1, 1);
        } else if (distance > 0) {
            actor->heading += (short)yaw;
            actor->heading &= 0xFFF;
        }
        if (buttons & 0x400) {
            actor->seq = 5;
            goToSeq(actor, 12, -1, 0);
        } else if (buttons == 0x800) {
            actor->seq = 3;
            goToSeq(actor, 4, -1, 0);
        }
        D_8008DCAC = -1;
        break;
    case 1:
        actor->heading += (short)yaw;
        actor->heading &= 0xFFF;
        switch (RTA_random(0, 2500)) {
        case 0:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 7, 60, 0, 80, 80);
            }
            break;
        case 1:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 8, 60, 0, 80, 80);
            }
            break;
        case 2:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 9, 60, 0, 80, 80);
            }
            break;
        case 3:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 10, 60, 0, 80, 80);
            }
            break;
        case 4:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 12, 60, 0, 80, 80);
            }
            break;
        case 5:
            if (!PSX_sfxIsPlaying(D_8008DC98)) {
                D_8008DC98 = PSX_sfxPlayR(1, 13, 60, 0, 80, 80);
            }
            break;
        }
        if (gulCheckWin(actor)) {
            actor->seq = 6;
            goToSeq(actor, 0, -1, 0);
            break;
        }
        if (distance > 1500) {
            goToSeq(actor, 1, -1, 1);
        } else {
            actor->seq = 0;
            goToSeq(actor, 0, -1, 0);
        }
        if (buttons & 0x400) {
            goToSeq(actor, 2, -1, 0);
            actor->seq = 2;
        }
        D_8008DCAC = -1;
        break;
    case 2:
        if (goToSeq(actor, 1, -1, 1)) {
            func_800178E4(0, 5, 5);
            actor->seq = 1;
            PSX_sfxPlayR(0, 2, 60, 0, 80, 80);
            switch (RTA_random(0, 4)) {
            case 0:
                if (!PSX_sfxIsPlaying(D_8008DC98)) {
                    D_8008DC98 = PSX_sfxPlayR(0, 6, 60, 0, 80, 80);
                }
                break;
            case 1:
                if (!PSX_sfxIsPlaying(D_8008DC98)) {
                    D_8008DC98 = PSX_sfxPlayR(0, 7, 60, 0, 80, 80);
                }
                break;
            }
        }
        D_8008DCAC = -1;
        break;
    case 5:
        if (goToSeq(actor, 0, -1, 1)) {
            func_800178E4(0, 5, 5);
            actor->seq = 0;
        }
        D_8008DCAC = -1;
        break;
    case 3:
        if (buttons != 0x800) {
            actor->seq = 0;
            goToSeq(actor, 6, -1, 0);
        } else {
            goToSeq(actor, 5, -1, 0);
        }
        D_8008DCAC = -1;
        break;
    case 4:
        goToSeq(actor, 8, -1, 1);
        if (!D_8008DCA8) {
            line = 0;
            while (line == D_8008DCA9) {
                line = RTA_random(0, 5);
            }
            D_8008DCA9 = line;
            func_800178E4(0, 8, 15);
            switch (line) {
            case 0:
                if (!PSX_sfxIsPlaying(D_8008DC98)) {
                    D_8008DC98 = PSX_sfxPlayR(1, 0, 60, 0, 80, 80);
                }
                D_8008DCA8 = 1;
                break;
            case 1:
                if (!PSX_sfxIsPlaying(D_8008DC98)) {
                    D_8008DC98 = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
                }
                D_8008DCA8 = 1;
                break;
            case 2:
                if (!PSX_sfxIsPlaying(D_8008DC98)) {
                    D_8008DC98 = PSX_sfxPlayR(1, 4, 60, 0, 80, 80);
                }
                D_8008DCA8 = 1;
                break;
            case 3:
                if (!PSX_sfxIsPlaying(D_8008DC98)) {
                    D_8008DC98 = PSX_sfxPlayR(0, 6, 60, 0, 80, 80);
                }
                D_8008DCA8 = 1;
                break;
            case 4:
                if (!PSX_sfxIsPlaying(D_8008DC98)) {
                    D_8008DC98 = PSX_sfxPlayR(0, 7, 60, 0, 80, 80);
                }
                D_8008DCA8 = 1;
                break;
            }
            switch (RTA_random(0, 1)) {
            case 0:
                PSX_sfxPlayR(0, 4, 60, 0, 80, 80);
                break;
            case 1:
                PSX_sfxPlayR(0, 5, 60, 0, 80, 80);
                break;
            }
        }
        actor->pos.x += D_801F7850.x;
        actor->pos.y += D_801F7850.y;
        actor->pos.z += D_801F7850.z;
        if (findDistance3D(&actor->pos, &D_8008DCA4->pos) < 100) {
            D_8008DCAC = -1;
            D_8008DCA4 = 0;
            actor->seq = 0;
            goToSeq(actor, 9, -1, 0);
        }
        break;
    case 6:
        func_80027C7C(5, 2);
        actor->seq = 8;
        break;
    case 7:
        func_800178E4(0, 8, 5);
        if (actor->heading > 0 && actor->heading < 2048) {
            if (goToSeq(actor, 11, -1, 0)) {
                actor->seq = 0;
            }
        } else {
            if (goToSeq(actor, 10, -1, 0)) {
                actor->seq = 0;
            }
        }
        break;
    }

    if (actor->seq != 2 && actor->seq != 4) {
        volume = findVolume(0, 4, "jump");
        do {
            if (pointInVolume(&volume->bounds, &actor->pos)) {
                break;
            }
            volume = findVolume(volume, 4, "jump");
        } while (volume);
        if (volume) {
            D_8008DCAC = volume->time;
            actor->seq = 4;
            goToSeq(actor, 7, -1, 0);
            D_8008DCA4 = findMarker(D_8008DCAC);
            RTA_mathVectorTranslateNormal(&actor->pos, &D_8008DCA4->pos, &D_801F7850);
            D_801F7850.x /= 64;
            D_801F7850.y /= 64;
            D_801F7850.z /= 64;
            actor->heading = 4095;
        }
    }
    if (D_8008DCAC == -1) {
        walk(actor);
    }
}

/* The turn to face the way the pad points, and how far it is pushed. */
int cntrl2Yaw(Actor *actor, int *distance)
{
    int buttons;
    int x;
    int z;
    Vector target;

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

int gulCheckWin(Actor *actor)
{
    char name[] = "win";

    if (pointInVolume(&findVolume(0, 4, name)->bounds, &actor->pos)) {
        return 1;
    }
    return 0;
}

void debbieExit(void)
{
    PSX_weatherSnowFree();
    D_8008D9A4 = 0;
}
