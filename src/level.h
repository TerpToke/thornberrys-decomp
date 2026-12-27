/* Types and functions shared by the level overlays. */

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
    char unk30[0x12];
    unsigned short unk42;
    short frame;           /* 0x44 */
    short move;            /* 0x46 */
    char unk48[4];
    int unk4C;
    char unk50[0xC];
    short heading;         /* 0x5C */
    unsigned short seq;    /* 0x5E */
    char unk60[0x28];
    int flags;             /* 0x88 */
    char unk8C[0x1C];
    int unkA8;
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
    char unk00[3];
    unsigned char unk03;
    short unk04;
} LevelState;

extern int RTA_random(int min, int max);
extern void RTA_max3dPlaySequence(Object *object, short *move, short *frame, int *c);
extern int goToSeq(Actor *actor, int seq, int a, int b);
extern int PSX_sfxPlayR(int bank, int sound, int note, int fine, int left, int right);
extern int pointInVolume(void *bounds, Vector *point);
extern Volume *findVolume(Volume *after, int type, char *name);
extern LevelState *D_8008DA88;
extern Object *D_800C8AF8[]; /* indexed by Actor.object */

/* Not in the original game. This compiler's instruction order can depend on the
 * functions compiled earlier in the same file, and the first call in staDarwinAI,
 * bananaAI and bushesAI only comes out in the original order after something like
 * this.
 * The original files probably had other code here that the linker dropped, but
 * nobody knows what it was. */
static void orderHelper(Actor *actor, int *out)
{
    short object = actor->object;

    *out = *(int *)D_800C8AF8[object];
}
