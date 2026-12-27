/* Particles, and the emitters that they come from. */

#include "level.h"

typedef struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char code;    /* tells the console to draw a line */
} Color;

typedef struct Particle {
    struct Particle *next;
    struct Particle *prev;
    Vector pos;            /* 0x08, from the emitter */
    Vector lastPos;        /* 0x14 */
    Vector velocity;       /* 0x20 */
    Color color;           /* 0x2C */
    Color lastColor;       /* 0x30 */
    Color colorStep;       /* 0x34 */
    unsigned int life;     /* 0x38, frames left */
} Particle;

typedef struct Emitter {
    unsigned short id;
    char name[14];
    int flags;             /* 0x10 */
    Vector pos;            /* 0x14 */
    short pitchMin;        /* 0x20 */
    short pitchMax;
    short yawMin;
    short yawMax;
    int speedMin;          /* 0x28 */
    int speedMax;
    Vector spread;         /* 0x30, how far from the emitter they start */
    Particle *particles;   /* 0x3C */
    unsigned short max;    /* 0x40 */
    unsigned short count;
    unsigned short perStepMin; /* 0x44, how many to add in each step */
    unsigned short perStepMax;
    unsigned short lifeMin; /* 0x48 */
    unsigned short lifeMax;
    Color startMin;        /* 0x4C */
    Color startMax;
    Color endMin;          /* 0x54 */
    Color endMax;
    Vector gravity;        /* 0x5C */
} Emitter;

extern void npartInit(void);
extern Particle *npartRenderPointSorted(Vector *pos, Particle *particle);
extern Particle *npartRenderSprite(Vector *pos, Particle *particle);
extern void particleEmitterUpdate(Emitter *emitter);
extern void particleEmitterMove(Emitter *emitter, Vector *step);
extern void RTA_mathRot2Dir(int pitch, int yaw, Vector *dir);
extern int func_80015758(int a, int b); /* multiplies two 20.12 numbers */
