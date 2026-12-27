/* Pebbles, who leads the dance in "Wild Things". */

#include "level.h"

extern int RTA_getVirtualButtons(int pad);
extern void roomSwitch(int room, int a);
extern int findThisBackdrop(int room);
extern void setRoomCam(int room);
extern void func_80027C7C(int a, int b);
extern void func_8002B000(int a, int b);
extern Actor *findCharacter(Actor *after, char *name);
extern void walk(Actor *actor);

extern short D_8008DB00;          /* beat */
extern unsigned short D_8008DF18; /* length of the last dance */
extern unsigned short D_8008DF1A;
extern unsigned short D_8008DF1C;
extern unsigned short D_8008DF1E;
extern int D_8008DF20;            /* frames until the next dance */
extern unsigned short D_8008DF24; /* frames into the ending */
extern unsigned short D_8008DF28;
extern unsigned short D_8008DF2A;
extern unsigned short D_8008DF2C; /* length of the dance */
extern unsigned short D_8008DF30; /* the last dance is done */
extern unsigned short D_8008DF32; /* step Pebbles is on */
extern unsigned short D_8008DF34; /* round */
extern Actor *D_8008DF3C;         /* the HUD */
extern unsigned char D_801F75F0[]; /* dance step to sequence */
extern unsigned char D_801F7620[]; /* moves in each round */
extern unsigned char D_801F7830[]; /* the dance */

void generateRandomMove(int round, unsigned char *dance)
{
    unsigned int i;
    unsigned int last = 0;
    unsigned char move;

    D_8008DF2C = D_801F7620[round] * 2;
    if (D_8008DF18 < D_8008DF2C) {
        for (i = 0; i < D_8008DF2C; i += 2) {
            if (round == 0 || i >= D_8008DF2C - 2) {
                move = RTA_random(1, 4);
            } else {
                last = i + 1;
                continue;
            }
            dance[i] = move + dance[last] + 1;
            dance[i + 1] = move * 6;
            last = i + 1;
        }
        dance[i] = dance[last] + 1;
    }
    D_8008DF18 = D_8008DF2C;
}

void pebblesInit(Actor *actor)
{
    actor->heading = 0;
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    D_8008DF20 = 20;
    D_8008DF34 = 0;
    D_8008DF32 = 0;
    D_8008DF18 = 0;
    D_8008DF1E = 0;
    D_8008DF1C = 0;
    D_8008DF30 = 0;
    D_8008DF2C = 0;
    D_8008DF1A = 0;
    D_801F7830[0] = 0;
}

void pebblesResponse(int message, Actor *actor)
{
    Actor *other;

    if (message == 6) {
        if (D_8008DF30 && D_8008DF34 == 13) {
            actor->seq = 7;
            other = findCharacter(0, "wraven");
            if (other) {
                other->response(2, other);
            }
            other = findCharacter(0, "wdonnie");
            if (other) {
                other->response(2, other);
            }
        } else {
            if (actor->seq == 3 || actor->seq == 9) {
                goToSeq(actor, 33, -1, 0);
            }
            actor->seq = 1;
            D_8008DF20 = 20;
        }
    }
    if (message == 4) {
        D_8008DF1C++;
    }
    if (message == 9) {
        actor->seq = 6;
        D_8008DF1A++;
        if (RTA_random(0, 1)) {
            PSX_sfxPlayR(0, 7, 60, 0, 40, 40);
        } else {
            PSX_sfxPlayR(0, 6, 60, 0, 20, 20);
        }
    }
    if (message == 4 && D_8008DF20 < 0 && actor->seq == 1 && D_8008DB00 % 4 == 0 && D_8008DF34 != 13) {
        generateRandomMove(D_8008DF34, D_801F7830);
        D_8008DF32 = 0;
        D_8008DF34++;
        actor->seq = 2;
        other = findCharacter(0, "wraven");
        if (other) {
            other->response(4, other);
        }
        if (D_8008DF34 == 13) {
            D_8008DF30 = 1;
            other = findCharacter(0, "wdonnie");
            if (other) {
                other->response(11, other);
            }
        }
    }
}

void playDirectionSFX(int step)
{
    switch (step) {
    case 1:
    case 5:
    case 13:
    case 17:
    case 18:
    case 23:
        PSX_sfxPlayR(0, 0, 60, 0, 40, 40);
        break;
    case 2:
    case 7:
    case 14:
    case 19:
    case 22:
    case 24:
        PSX_sfxPlayR(0, 1, 60, 0, 40, 40);
        break;
    case 3:
    case 9:
    case 15:
    case 20:
    case 25:
    case 27:
        PSX_sfxPlayR(0, 2, 60, 0, 40, 40);
        break;
    case 4:
    case 11:
    case 16:
    case 21:
    case 26:
    case 28:
        PSX_sfxPlayR(0, 3, 60, 0, 40, 40);
        break;
    }
}

void pebblesAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 1:
        D_8008DF20--;
        goToSeq(actor, 0, -1, 1);
        break;
    case 3:
        if (goToSeq(actor, 29, 32, 1)) {
            actor->seq = 9;
            D_8008DF2A = RTA_random(0, 1);
            if (D_8008DF2A) {
                D_8008DF28 = 30;
            } else {
                D_8008DF28 = 31;
            }
        }
        break;
    case 9:
        goToSeq(actor, D_8008DF28, -1, 1);
        break;
    case 6:
        D_8008DF20 = 20;
        if (goToSeq(actor, 34, -1, 0)) {
            D_8008DF34--;
            pebblesResponse(6, actor);
        }
        break;
    case 10:
        goToSeq(actor, 0, -1, 1);
        D_8008DF24++;
        switch (D_8008DF24) {
        case 30:
            func_8002B000(6, 20);
            break;
        case 50:
            findThisBackdrop(3);
            setRoomCam(3);
            break;
        case 53:
            func_8002B000(1, 5);
            break;
        case 210:
            func_8002B000(6, 10);
            break;
        case 225:
            roomSwitch(4, 1);
            break;
        }
        break;
    case 7:
        if (goToSeq(actor, 35, -1, 1)) {
            actor->seq = 8;
        }
        D_8008DF24 = 0;
        break;
    case 8:
        goToSeq(actor, 0, -1, 1);
        D_8008DA88->unk04 = 1;
        D_8008DF24++;
        if (RTA_getVirtualButtons(1) & 0x800) {
            D_8008DF24 = 90;
        }
        switch (D_8008DF24) {
        case 90:
            func_80027C7C(27, 2);
            break;
        case 30:
            break;
        }
        break;
    case 2:
        if (D_8008DF32 < D_8008DF2C + 1) {
            if (goToSeq(actor, D_801F75F0[D_801F7830[D_8008DF32]], -1, D_8008DF32 == 0 ? 0 : 1)) {
                if (D_8008DF32 % 2) {
                    playDirectionSFX(D_801F75F0[D_801F7830[D_8008DF32]]);
                }
                D_8008DF32++;
            }
        } else {
            actor->seq = 3;
            D_8008DF3C->response(6, D_8008DF3C);
        }
        break;
    }
    walk(actor);
}

void pebblesExit(void)
{
}
