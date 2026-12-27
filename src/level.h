/* Types and functions shared by the level overlays. */

/* The last part of an Actor is different for each kind of actor. A file can define its own. */
#ifndef ACTOR_DATA
#define ACTOR_DATA \
    unsigned short unkA4; \
    int unkA8; \
    unsigned char unkAC;
#endif

typedef struct Vector {
    int x;
    int y;
    int z;
} Vector;

typedef struct Actor {
    char unk00[8];
    unsigned short unk08;
    char unk0A[2];
    char name[0x10];       /* 0x0C */
    Vector pos;            /* 0x1C */
    char unk28[4];
    int object;            /* 0x2C */
    void (*ai)(struct Actor *actor);
    void (*response)(unsigned char message, struct Actor *actor); /* 0x34 */
    void (*render)(struct Actor *actor);
    void (*exit)(struct Actor *actor);
    unsigned short unk40;  /* the only camera that shows it, if flags has 0x100000 */
    unsigned short unk42;
    short frame;           /* 0x44 */
    short move;            /* 0x46 */
    unsigned short unk48;
    char unk4A[2];
    int unk4C;
    int unk50;
    int unk54;             /* goes up by 41 each step */
    unsigned char light[4]; /* 0x58, red, green and blue */
    short heading;         /* 0x5C */
    unsigned short seq;    /* 0x5E */
    char unk60[2];
    unsigned short unk62;
    char unk64[2];
    unsigned short unk66;
    unsigned short unk68;
    short unk6A;
    char unk6C[4];
    Vector lastOffset;     /* 0x70, where the animation had moved it to in the last step */
    Vector velocity;       /* 0x7C */
    int flags;             /* 0x88 */
    unsigned short poly;   /* 0x8C, the polygon it stands on */
    char unk8E;
    unsigned char unk8F;
    char unk90[0x14];
    ACTOR_DATA             /* 0xA4 */
} Actor;

/* The sides are measured from the center. */
typedef struct Bounds {
    Vector center;
    int xMin;              /* 0x0C */
    int xMax;
    int yMin;
    int yMax;
    int zMin;
    int zMax;
    int unk24;
} Bounds;

typedef struct Volume {
    char unk00[8];
    Bounds bounds;         /* 0x08 */
    int unk30;
    char name[0x18];       /* 0x34 */
    unsigned int time;     /* 0x4C */
    int unk50;
} Volume;

typedef struct Marker {
    char unk00[8];
    int id;                /* 0x08 */
    char unk0C[8];
    Vector pos;            /* 0x14 */
} Marker;

typedef struct Object {
    char unk00[0x10];
    void *unk10;
    char unk14[8];
    struct FrameOffsets *offsets; /* 0x1C */
} Object;

typedef struct Matrix {
    short m[3][3];
    Vector t;              /* 0x14 */
} Matrix;

typedef struct RoomColor {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char unk03;
} RoomColor;

typedef struct LevelState {
    char unk00;
    signed char level;     /* 0x01 */
    char unk02;
    unsigned char unk03;
    unsigned short unk04;
    char unk06[2];
    RoomColor color;       /* 0x08 */
    struct Room *room;     /* 0x0C */
    char unk10[8];
    int unk18;             /* demos wait while one of the low two bits is set */
    unsigned char unk1C;
    signed char nextLevel; /* 0x1D, set by roomSwitch */
    char unk1E[2];
    unsigned char unk20;   /* whistles left in "Cover Your Tracks" */
    unsigned char unk21;   /* zebraInit sends the zebra away when it is set */
    unsigned char unk22;
    unsigned char unk23;   /* Neil and Kip have finished talking in "Savannah Snarl" */
    unsigned char unk24;   /* the opening scene has been seen */
    signed char unk25;     /* charcoal powers left in "Savannah Snarl" */
    unsigned char unk26;   /* the furthest room reached in "Savannah Snarl" */
} LevelState;

extern int RTA_random(int min, int max);
extern void RTA_max3dPlaySequence(Object *object, short *move, short *frame, int *c);
extern int goToSeq(Actor *actor, int seq, int a, int b);
extern int PSX_sfxPlayR(int bank, int sound, int note, int fine, short left, short right);
extern int pointInVolume(Bounds *bounds, Vector *point);
extern Volume *findVolume(Volume *after, int type, char *name);
extern LevelState *D_8008DA88;
extern Object *D_800C8AF8[]; /* indexed by Actor.object */
