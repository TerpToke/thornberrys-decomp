/* Donnie, the player's character in "Wild Things". */

#include "level.h"

extern void RTA_assignDefaultTrans(int a, int b);
extern void RTA_setAnalogOverideLeft(int a);
extern void RTA_setAnalogOverideRight(int a);
extern int RTA_getVirtualButtons(int pad);
extern void func_800178E4(int a, int b, int c);
extern void func_80027C7C(int a, int b);
extern Actor *findCharacter(Actor *after, char *name);
extern void walk(Actor *actor);

extern short D_8008DB00;          /* beat */
extern unsigned short D_8008DEFC;
extern unsigned short D_8008DEFE;
extern int D_8008DF00;            /* last buttons pressed */
extern unsigned short D_8008DF04; /* step Donnie is on */
extern int D_8008DF08;            /* buttons on the frame before */
extern unsigned short D_8008DF0C;
extern unsigned short D_8008DF0E;
extern short D_8008DF10;
extern Actor *D_8008DF14;         /* this actor */
extern unsigned short D_8008DF2C; /* length of the dance */
extern unsigned short D_8008DF30; /* the last dance is done */
extern unsigned short D_8008DF34; /* round */
extern unsigned char D_801F75C0[]; /* dance step to sequence */
extern unsigned char D_801F7830[]; /* the dance */

int rightButtonPressed(int step, int buttons, int before);
int danceToStumbleSeq(int step);

void wdonnieInit(Actor *actor)
{
    actor->heading = 0;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 4;
    actor->unk66 = 0;
    actor->flags |= 0x10001000;
    RTA_assignDefaultTrans(0, 2);
    RTA_setAnalogOverideLeft(0);
    RTA_setAnalogOverideRight(0);
    D_8008DEFE = 0;
    D_8008DEFC = 0;
    D_8008DF14 = actor;
    D_8008DF10 = 0;
    PSX_sfxPlayR(0, 8, 60, 0, 40, 40);
}

void wdonnieResponse(int message, Actor *actor)
{
    if (message == 4) {
        D_8008DEFE = 0;
        if (actor->seq == 1 && D_8008DB00 % 4 == 0) {
            actor->seq = 2;
            D_8008DF04 = 0;
            D_8008DF00 = 0;
        }
    }
    if (message == 11) {
        actor->seq = 2;
        D_8008DF04 = 0;
        D_8008DF00 = 0;
    }
    if (message == 6) {
        actor->seq = 1;
        goToSeq(actor, 40, -1, 0);
    }
    if (message == 2) {
        actor->seq = 5;
    }
}

void wdonnieAI(Actor *actor)
{
    Actor *pebbles;
    Actor *raven;
    int buttons;

    pebbles = findCharacter(0, "pebbles");
    raven = findCharacter(0, "wraven");
    D_8008DEFE++;
    buttons = RTA_getVirtualButtons(1);
    buttons &= 0xFF;
    if (buttons) {
        D_8008DF00 = buttons;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 1:
        goToSeq(actor, 0, -1, 1);
        break;
    case 4:
        if (goToSeq(actor, 29, 35, 1)) {
            if (D_8008DF34 == 7 && D_8008DF10 == 0) {
                func_80027C7C(27, 1);
                D_8008DF10 = 1;
            }
            actor->seq = 6;
            D_8008DF0E = RTA_random(0, 1);
            if (D_8008DF0E) {
                D_8008DF0C = 37;
            } else {
                D_8008DF0C = 38;
            }
        }
        break;
    case 6:
        goToSeq(actor, D_8008DF0C, -1, 1);
        break;
    case 5:
        if (goToSeq(actor, 39, 36, 1)) {
            actor->seq = 7;
        }
        break;
    case 7:
        goToSeq(actor, 0, -1, 1);
        break;
    case 2:
        if (D_8008DF04 < D_8008DF2C + 1) {
            if (goToSeq(actor, D_801F75C0[D_801F7830[D_8008DF04]], -1, D_8008DF04 == 0 ? 0 : 1)) {
                if (D_8008DF04 % 2 && !rightButtonPressed(D_801F75C0[D_801F7830[D_8008DF04]], buttons, D_8008DF08)) {
                    actor->seq = 3;
                    goToSeq(actor, danceToStumbleSeq(D_801F75C0[D_801F7830[D_8008DF04]]), -1, 0);
                    if (RTA_random(0, 1)) {
                        PSX_sfxPlayR(0, 5, 60, 0, 40, 40);
                    } else {
                        PSX_sfxPlayR(0, 4, 60, 0, 20, 20);
                    }
                    if (RTA_random(0, 50) >= 50) {
                        PSX_sfxPlayR(0, 9, 60, 0, 50, 50);
                    }
                }
                D_8008DF04++;
            }
        } else {
            actor->seq = 4;
            if (pebbles) {
                pebbles->response(6, pebbles);
            }
        }
        break;
    case 3:
        func_800178E4(0, 8, 4);
        if (goToSeq(actor, 0, -1, 1)) {
            actor->seq = 4;
            if (pebbles) {
                pebbles->response(9, pebbles);
            }
            if (raven) {
                raven->response(9, raven);
            }
        }
        break;
    }
    walk(actor);
    D_8008DF08 = buttons;
}

int rightButtonPressed(int step, int buttons, int before)
{
    if (D_8008DF30) {
        buttons = RTA_getVirtualButtons(1);
        if (buttons & 0x800) {
            func_80027C7C(27, 2);
        }
        return 1;
    }
    if (!buttons && D_8008DF00) {
        buttons = D_8008DF00;
    }
    D_8008DF00 = 0;
    switch (step) {
    case 1:
    case 5:
    case 13:
    case 17:
    case 18:
    case 23:
        PSX_sfxPlayR(1, 1, 60, 0, 60, 60);
        if (buttons == 8 || before == 8 || buttons == 0x80 || before == 0x80) {
            return 1;
        }
        return 0;
    case 2:
    case 7:
    case 14:
    case 19:
    case 22:
    case 24:
        PSX_sfxPlayR(1, 2, 60, 0, 60, 60);
        if (buttons == 2 || before == 2 || buttons == 0x20 || before == 0x20) {
            return 1;
        }
        return 0;
    case 3:
    case 9:
    case 15:
    case 20:
    case 25:
    case 27:
        PSX_sfxPlayR(1, 4, 60, 0, 60, 60);
        if (buttons == 4 || before == 4 || buttons == 0x40 || before == 0x40) {
            return 1;
        }
        return 0;
    case 4:
    case 11:
    case 16:
    case 21:
    case 26:
    case 28:
        PSX_sfxPlayR(1, 7, 60, 0, 60, 60);
        if (buttons == 1 || before == 1 || buttons == 0x10 || before == 0x10) {
            return 1;
        }
        return 0;
    }
    return 0;
}

int danceToStumbleSeq(int step)
{
    switch (step) {
    case 1:
    case 5:
    case 13:
    case 17:
    case 18:
    case 23:
        return 32;
    case 2:
    case 7:
    case 14:
    case 19:
    case 22:
    case 24:
        return 31;
    case 3:
    case 9:
    case 15:
    case 20:
    case 25:
    case 27:
        return 33;
    case 4:
    case 11:
    case 16:
    case 21:
    case 26:
    case 28:
        return 34;
    }
    return 32;
}

void wdonnieExit(void)
{
}
