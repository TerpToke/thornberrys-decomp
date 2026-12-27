/* Darwin's climb in "In a Stalactite Spot", the whole STALAC level overlay. */

#include "level.h"

extern void RTA_assignDefaultTrans(int a, int b);
extern void RTA_setAnalogOverideLeft(int a);
extern void RTA_setAnalogOverideRight(int a);
extern void RTA_memClear(void *dest, int size);
extern void SetPosition2(Object *object, Vector *position, int heading);
extern void getObjCombinedMatrix(char *part, Object *object, void *a, Matrix *in, Matrix *out);
extern int RTA_getVirtualButtons(int pad);
extern int PSX_sfxIsPlaying(int voice);
extern int xaIsPlaying(void);
extern void xaStopNow(void);
extern void xaStop(void);
extern void xaTest(int file, int channel, int seconds);
extern void climb(Actor *actor);
extern void func_800178E4(int a, int b, int c);
extern void func_8002B000(int a, int b);
extern void func_80027C7C(int a, int b);

extern short D_8008D8A4;
extern Actor *D_8008DB60;
extern int D_8008DD34;     /* checkpoint reached */
extern int D_8008DD38;     /* frames since victory */
extern int D_8008DD3C;
extern Volume *D_8008DD40; /* right hand's hold */
extern Volume *D_8008DD44; /* left hand's hold */
extern unsigned char D_8008DD48;
extern short D_8008DD4C;    /* voice of the last fall sound */
extern short D_8008DD4E;    /* voice of the last idle sound */
extern short D_8008DD50;
extern Actor *D_8008DD54;
extern int D_8008DD58;     /* right hand's time left */
extern int D_8008DD5C;     /* left hand's time left */
extern unsigned char D_8008DD60;

/* Sequence tables. The first sequence in the per-sequence ones is 27. */
extern int D_801F71B0[39];
extern int D_801F724C[39];
extern int D_801F72E8[39];
extern int D_801F7384[39];
extern int D_801F7420[16];
extern int D_801F7460[16];
extern int D_801F74A0[16];
extern int D_801F74E0[16];
extern int D_801F7520[16];
extern int D_801F7560[39];
extern Vector D_801F7670;

Volume *isLeftHandHolding(Actor *actor);
Volume *isRightHandHolding(Actor *actor);
Volume *grabLeftHandHold(Actor *actor);
Volume *grabRightHandHold(Actor *actor);
int seq2fallSeqLeftRight(Actor *actor);
int seq2fallSeqLeft(Actor *actor);
int seq2fallSeqRight(Actor *actor);
int seq2hand(Actor *actor);
int dynamic2static(Actor *actor);
int checkVictory(Actor *actor);
int checkCheckpoint(Actor *actor);
int button2Sequence(Actor *actor, unsigned int buttons);


void staDarwinInit(Actor *actor)
{
    actor->heading = 0;
    actor->flags |= 0x2000;
    RTA_assignDefaultTrans(0, 2);
    RTA_setAnalogOverideLeft(0);
    RTA_setAnalogOverideRight(0);
    goToSeq(actor, 58, -1, 0);
    actor->seq = 58;
    D_8008DD5C = -1;
    D_8008DD44 = (Volume *)1;
    D_8008DD40 = 0;
    D_8008DD58 = 0;
    D_801F7670.x = D_801F7670.z = 0;
    actor->pos.y = D_801F7670.y = 4000;
    D_8008DD54 = actor;
    D_8008DD3C = 0;
    D_8008DD38 = 0;
    D_8008DD34 = 0;
    D_8008DD50 = 1;
    D_8008D8A4 = 0;
}

void staDarwinResponse(int message)
{
    if (message == 9) {
        D_8008DD3C = 1;
    }
}

void staDarwinAI(Actor *actor)
{
    int seq;
    int buttons;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);

    if (D_8008DD50 == 2) {
        if (!D_8008DD48 && xaIsPlaying()) {
            xaStopNow();
            D_8008DD48 = 1;
        }
        if (!xaIsPlaying()) {
            xaTest(4, 19, 17);
        }
        if (goToSeq(actor, 29, 68, 1)) {
            D_8008DD50 = 0;
        }
        if (RTA_getVirtualButtons(1) == 0x800 || D_8008D8A4) {
            xaStop();
            goToSeq(actor, 29, -1, 0);
            D_8008DD50 = 0;
        }
        return;
    }

    if (D_8008DD3C && goToSeq(actor, -1, -1, 0)) {
        func_800178E4(0, 8, 5);
        if (!PSX_sfxIsPlaying(D_8008DD4C)) {
            switch (RTA_random(0, 9)) {
            case 0:
                D_8008DD4C = PSX_sfxPlayR(1, 8, 60, 0, 75, 75);
                break;
            case 1:
                D_8008DD4C = PSX_sfxPlayR(1, 9, 60, 0, 75, 75);
                break;
            case 2:
                D_8008DD4C = PSX_sfxPlayR(1, 10, 60, 0, 75, 75);
                break;
            case 3:
                D_8008DD4C = PSX_sfxPlayR(1, 6, 60, 0, 75, 75);
                break;
            case 4:
                D_8008DD4C = PSX_sfxPlayR(1, 7, 60, 0, 75, 75);
                break;
            }
        }
        seq = seq2fallSeqLeftRight(actor);
        goToSeq(actor, seq, -1, 0);
        actor->seq = seq;
        D_801F7670 = actor->pos;
        D_8008DD3C = 0;
    } else if (goToSeq(actor, -1, -1, 0)) {
        seq = 0;
        switch (seq2hand(actor)) {
        case 0:
            func_800178E4(0, 5, 1);
            D_8008DD44 = grabLeftHandHold(actor);
            D_8008DD40 = 0;
            seq = dynamic2static(actor);
            break;
        case 1:
            func_800178E4(0, 5, 1);
            D_8008DD40 = grabRightHandHold(actor);
            D_8008DD44 = 0;
            seq = dynamic2static(actor);
            break;
        case 2:
            D_8008DD44 = grabLeftHandHold(actor);
            D_8008DD40 = grabRightHandHold(actor);
            seq = dynamic2static(actor);
            break;
        default:
            if (D_8008DD44) {
                D_8008DD44 = isLeftHandHolding(actor);
            }
            if (D_8008DD40) {
                D_8008DD40 = isRightHandHolding(actor);
            }
            if (D_8008DD60 == 1) {
                func_800178E4(0, 8, 1);
                switch (RTA_random(0, 2)) {
                case 0:
                    PSX_sfxPlayR(1, 4, 60, 0, 80, 80);
                    break;
                case 1:
                    PSX_sfxPlayR(1, 5, 60, 0, 80, 80);
                    break;
                }
                D_8008DD60 = 0;
            }
            if (!PSX_sfxIsPlaying(D_8008DD4E)) {
                switch (RTA_random(0, 1200)) {
                case 0:
                    D_8008DD4E = PSX_sfxPlayR(1, 0, 60, 0, 75, 75);
                    break;
                case 500:
                    D_8008DD4E = PSX_sfxPlayR(1, 1, 60, 0, 75, 75);
                    break;
                case 1000:
                    D_8008DD4E = PSX_sfxPlayR(1, 2, 60, 0, 75, 75);
                    break;
                }
            }
            break;
        }

        if (!D_8008DD44 && D_8008DD40 && seq2fallSeqLeft(actor)) {
            seq = seq2fallSeqLeft(actor);
            if (RTA_random(0, 3) == 0 && !PSX_sfxIsPlaying(D_8008DD4C) && !PSX_sfxIsPlaying(D_8008DD4E)) {
                PSX_sfxPlayR(1, 3, 60, 0, 50, 50);
            }
        }
        if (!D_8008DD40 && D_8008DD44 && seq2fallSeqRight(actor)) {
            seq = seq2fallSeqRight(actor);
            if (RTA_random(0, 3) == 0 && !PSX_sfxIsPlaying(D_8008DD4C) && !PSX_sfxIsPlaying(D_8008DD4E)) {
                PSX_sfxPlayR(1, 3, 60, 0, 50, 50);
            }
        }
        if (!D_8008DD40 && !D_8008DD44 && seq2fallSeqLeftRight(actor)) {
            seq = seq2fallSeqLeftRight(actor);
            D_8008DD60 = 1;
            func_800178E4(0, 8, 15);
            switch (RTA_random(0, 10)) {
            case 0:
            case 2:
                PSX_sfxPlayR(0, 8, 60, 0, 75, 75);
                break;
            case 1:
            case 3:
                PSX_sfxPlayR(0, 9, 60, 0, 75, 75);
                break;
            case 4:
                if (!PSX_sfxIsPlaying(D_8008DD4C) && !PSX_sfxIsPlaying(D_8008DD4E)) {
                    PSX_sfxPlayR(1, 6, 60, 0, 75, 75);
                }
                break;
            case 5:
                if (!PSX_sfxIsPlaying(D_8008DD4C) && !PSX_sfxIsPlaying(D_8008DD4E)) {
                    PSX_sfxPlayR(1, 7, 60, 0, 75, 75);
                }
                break;
            }
        }

        if (!checkVictory(actor) && !checkCheckpoint(actor)) {
            buttons = RTA_getVirtualButtons(1);
        } else {
            buttons = 0;
        }
        if (D_8008DD50 == 0 && seq == 0 && seq != 49 && seq != 47) {
            seq = button2Sequence(actor, buttons);
        }
        if (seq) {
            goToSeq(actor, seq, -1, 0);
            actor->seq = seq;
            D_801F7670 = actor->pos;
        }
    }
    climb(actor);
}

int seq2fallSeqLeftRight(Actor *actor)
{
    return D_801F7384[actor->seq - 27];
}

int seq2hand(Actor *actor)
{
    return D_801F71B0[actor->seq - 27];
}

Volume *grabLeftHandHold(Actor *actor)
{
    Object *object = D_800C8AF8[actor->object];
    Volume *volume;
    Matrix matrix;
    Vector hand;

    if (actor->pos.y > 400 && D_8008DD50 != 0) {
        return 0;
    }
    if (D_8008DD50 == 1) {
        D_8008DD50 = 2;
    }
    actor->flags |= 0x1000;
    RTA_memClear(&matrix, sizeof(matrix));
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    SetPosition2(D_800C8AF8[actor->object], &D_801F7670, actor->heading);
    getObjCombinedMatrix("Left Hand", object, object->unk10, &matrix, &matrix);
    hand = matrix.t;

    volume = findVolume(0, 4, "ghold");
    do {
        if (pointInVolume(&volume->bounds, &hand)) {
            break;
        }
        volume = findVolume(volume, 4, "ghold");
    } while (volume);
    if (volume) {
        D_8008DD5C = -1;
        return volume;
    }

    volume = findVolume(0, 4, "bhold");
    do {
        if (pointInVolume(&volume->bounds, &hand)) {
            break;
        }
        volume = findVolume(volume, 4, "bhold");
    } while (volume);
    if (volume == D_8008DD44) {
        return isLeftHandHolding(actor);
    }
    if (volume) {
        if (volume->time >= 6 && volume->time < 30) {
            D_8008DD5C = volume->time;
        } else {
            D_8008DD5C = 10;
        }
        return volume;
    }
    D_8008DD5C = 0;
    return 0;
}

int dynamic2static(Actor *actor)
{
    return D_801F7560[actor->seq - 27];
}

Volume *grabRightHandHold(Actor *actor)
{
    Object *object = D_800C8AF8[actor->object];
    Volume *volume;
    Matrix matrix;
    Vector hand;

    if (actor->pos.y > 400 && D_8008DD50 != 0) {
        return 0;
    }
    RTA_memClear(&matrix, sizeof(matrix));
    matrix.m[0][0] = 4096;
    matrix.m[1][1] = 4096;
    matrix.m[2][2] = 4096;
    SetPosition2(D_800C8AF8[actor->object], &D_801F7670, actor->heading);
    getObjCombinedMatrix("Right Hand", object, object->unk10, &matrix, &matrix);
    hand = matrix.t;

    volume = findVolume(0, 4, "ghold");
    do {
        if (pointInVolume(&volume->bounds, &hand)) {
            break;
        }
        volume = findVolume(volume, 4, "ghold");
    } while (volume);
    if (volume) {
        D_8008DD58 = -1;
        return volume;
    }

    volume = findVolume(0, 4, "bhold");
    do {
        if (pointInVolume(&volume->bounds, &hand)) {
            break;
        }
        volume = findVolume(volume, 4, "bhold");
    } while (volume);
    if (volume) {
        if (volume == D_8008DD40) {
            return isRightHandHolding(actor);
        }
        if (volume->time >= 6 && volume->time < 30) {
            D_8008DD58 = volume->time;
        } else {
            D_8008DD58 = 10;
        }
        return volume;
    }
    D_8008DD58 = 0;
    return 0;
}

Volume *isLeftHandHolding(Actor *actor)
{
    if (D_8008DD5C < 0) {
        return D_8008DD44;
    }
    if (D_8008DD5C == 0) {
        return 0;
    }
    if (--D_8008DD5C == 0) {
        if (D_8008DB60->seq == 0) {
            D_8008DB60->seq = 1;
            D_8008DB60->pos = actor->pos;
        }
        return 0;
    }
    return D_8008DD44;
}

Volume *isRightHandHolding(Actor *actor)
{
    if (D_8008DD58 < 0) {
        return D_8008DD40;
    }
    if (D_8008DD58 == 0) {
        return 0;
    }
    if (--D_8008DD58 == 0) {
        if (D_8008DB60->seq == 0) {
            D_8008DB60->seq = 1;
            D_8008DB60->pos = actor->pos;
        }
        return 0;
    }
    return D_8008DD40;
}

int seq2fallSeqLeft(Actor *actor)
{
    return D_801F724C[actor->seq - 27];
}

int seq2fallSeqRight(Actor *actor)
{
    return D_801F72E8[actor->seq - 27];
}

int checkVictory(Actor *actor)
{
    Volume *volume = findVolume(0, 4, "win");

    do {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            break;
        }
        volume = findVolume(volume, 4, "win");
    } while (volume);

    if (!volume && !D_8008DD38) {
        return 0;
    }
    switch (++D_8008DD38) {
    case 1:
        func_8002B000(6, 10);
        break;
    case 11:
        D_8008DA88->unk04 = 1;
        func_80027C7C(2, 2);
        break;
    }
    return 1;
}

int checkCheckpoint(Actor *actor)
{
    Volume *volume;

    if (D_8008DD34 == 1) {
        return 0;
    }
    volume = findVolume(0, 4, "checkpoint");
    do {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            break;
        }
        volume = findVolume(volume, 4, "checkpoint");
    } while (volume);

    if (!volume) {
        return 0;
    }
    D_8008DD34 = 1;
    func_80027C7C(2, 1);
    return 1;
}

int button2Sequence(Actor *actor, unsigned int buttons)
{
    int seq;
    unsigned int bit;

    if (buttons == 0) {
        return buttons;
    }
    for (bit = 0; bit < 16; bit++) {
        buttons >>= 1;
        if (buttons == 0) {
            break;
        }
    }
    switch (actor->seq) {
    case 27:
        seq = D_801F7420[bit];
        break;
    case 32:
        seq = D_801F7460[bit];
        break;
    case 29:
        seq = D_801F74A0[bit];
        break;
    case 35:
    case 38:
        seq = D_801F74E0[bit];
        break;
    case 41:
    case 44:
        seq = D_801F7520[bit];
        break;
    }
    if (actor->pos.x == -1500 && seq == 34) {
        seq = 0;
    }
    if (actor->pos.x == 1500 && seq == 37) {
        seq = 0;
    }
    if (actor->pos.y == 250 && (seq == 60 || seq == 61)) {
        seq = 0;
    }
    return seq;
}

void staDarwinExit(void)
{
}
