/* Darwin's climb in "In a Stalactite Spot", the whole STALAC level overlay.
 * Not written yet: staDarwinAI. */

typedef struct Vector {
    int x;
    int y;
    int z;
} Vector;

typedef struct Actor {
    char unk00[0x1C];
    Vector pos;            /* 0x1C */
    char unk28[4];
    int object;            /* 0x2C */
    char unk30[0x2C];
    short heading;         /* 0x5C */
    unsigned short seq;    /* 0x5E */
    char unk60[0x28];
    int flags;             /* 0x88 */
} Actor;

typedef struct Volume {
    char unk00[8];
    char bounds[0x44];     /* 0x08 */
    unsigned int time;     /* 0x4C */
} Volume;

typedef struct Object {
    char unk00[0x10];
    void *unk10;
} Object;

typedef struct Matrix {
    short m[3][3];
    Vector t;              /* 0x14 */
} Matrix;

typedef struct LevelState {
    char unk00[4];
    short unk04;
} LevelState;

extern void RTA_assignDefaultTrans(int a, int b);
extern void RTA_setAnalogOverideLeft(int a);
extern void RTA_setAnalogOverideRight(int a);
extern void goToSeq(Actor *actor, int seq, int a, int b);
extern void RTA_memClear(void *dest, int size);
extern void SetPosition2(Object *object, Vector *position, int heading);
extern void getObjCombinedMatrix(char *part, Object *object, void *a, Matrix *in, Matrix *out);
extern Volume *findVolume(Volume *after, int type, char *name);
extern int pointInVolume(void *bounds, Vector *point);
extern void func_8002B000(int a, int b);
extern void func_80027C7C(int a, int b);

extern short D_8008D8A4;
extern LevelState *D_8008DA88;
extern Actor *D_8008DB60;
extern int D_8008DD34;     /* checkpoint reached */
extern int D_8008DD38;     /* frames since victory */
extern int D_8008DD3C;
extern Volume *D_8008DD40; /* right hand's hold */
extern Volume *D_8008DD44; /* left hand's hold */
extern short D_8008DD50;
extern Actor *D_8008DD54;
extern int D_8008DD58;     /* right hand's time left */
extern int D_8008DD5C;     /* left hand's time left */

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
extern Object *D_800C8AF8[]; /* indexed by Actor.object */

Volume *isLeftHandHolding(Actor *actor);
Volume *isRightHandHolding(Actor *actor);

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
        if (pointInVolume(volume->bounds, &hand)) {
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
        if (pointInVolume(volume->bounds, &hand)) {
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
        if (pointInVolume(volume->bounds, &hand)) {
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
        if (pointInVolume(volume->bounds, &hand)) {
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
        if (pointInVolume(volume->bounds, &actor->pos)) {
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
        if (pointInVolume(volume->bounds, &actor->pos)) {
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
