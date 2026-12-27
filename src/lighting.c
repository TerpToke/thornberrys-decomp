/* The room's light, three lamps that can be placed in it, and the ramps that fade a color
   into another one. */

#include "level.h"
#include "gte.h"

typedef struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char pad;
} Color;

/* One step of a list of colors to go through. */
typedef struct RampScript {
    Color color;
    unsigned short steps;
    unsigned short flags;  /* 0x06, 1 if another one follows, 2 to start again, 4 to stay */
} RampScript;

/* Takes a color to another one, a bit at a time. */
typedef struct Ramp {
    Color to;
    Color now;
    Color before;          /* 0x08 */
    short add[3];          /* 0x0C, for each step, in 64ths */
    unsigned short sum[3]; /* 0x12 */
    Color *color;          /* 0x18 */
    int id;                /* 0x1C, 0 if it isn't in use */
    int steps;
    int left;              /* 0x24 */
    int flags;             /* 0x28, 1 to go back again, 8 for a script */
    RampScript *script;
    RampScript *firstScript; /* 0x30 */
} Ramp;

typedef struct Lamp {
    Vector pos;
    Color color;           /* 0x0C */
    volatile int time;     /* 0x10, the steps it stays on, or -1 for always */
    int ramp;
    unsigned short radius; /* 0x18, or 0 if it reaches everywhere */
    unsigned short flags;  /* 0x1A, 1 for a radius, 2 or 4 for how it gets weaker */
} Lamp;

typedef struct VECTOR {
    int vx;
    int vy;
    int vz;
    int pad;
} VECTOR;

/* Each row is the direction of a lamp. */
#define gte_SetLightMatrix(matrix) \
    { __evaluate(-1, (long)(matrix)); __asm_start(); \
      __I_lw(12, 0, -1); __I_lw(13, 4, -1); __I_ctc2(12, 8); __I_ctc2(13, 9); \
      __I_lw(12, 8, -1); __I_lw(13, 12, -1); __I_lw(14, 16, -1); \
      __I_ctc2(12, 10); __I_ctc2(13, 11); __I_ctc2(14, 12); __asm_end(); }

/* Each column is the color of a lamp. */
#define gte_SetColorMatrix(matrix) \
    { __evaluate(-1, (long)(matrix)); __asm_start(); \
      __I_lw(12, 0, -1); __I_lw(13, 4, -1); __I_ctc2(12, 16); __I_ctc2(13, 17); \
      __I_lw(12, 8, -1); __I_lw(13, 12, -1); __I_lw(14, 16, -1); \
      __I_ctc2(12, 18); __I_ctc2(13, 19); __I_ctc2(14, 20); __asm_end(); }

extern unsigned int findDistance(Vector *a, Vector *b);
extern int f2012div(int a, int b);
extern int func_80015758(int a, int b);  /* multiplies two numbers that are in 4096ths */
extern void VectorNormal(VECTOR *in, VECTOR *out);
extern int rayCastVolumeType(Vector *from, Vector *to, int a, int b, int type);
extern void SetBackColor(int r, int g, int b);
void lightModuleReset(void);
void lightPrivatePointSet(unsigned char index, Color *color, Vector *pos, int time, unsigned short radius, unsigned short flags);
void lightRampRawClear(Ramp *ramp);
int lightRampRegister(Color *color);
void lightRampRun(int id);
void lightRampActivate(int id, Color *color, int steps, int flags);
void lightRampFree(int id);
Ramp *lightRampFindRamp(int id);
void lightRampScriptRun(int id);
void lightRampScriptStop(int id);

extern Color D_800621F0[8];       /* the colors the screen can fade to */
extern Ramp D_800CEB88[20];
extern Lamp D_800CEF98[3];
extern int D_8008DAF4;            /* the ramp for the room's light */
extern Color D_8008DAF8;          /* the room's light */
extern int D_8008DAFC;            /* the next ramp's id */

#define ramps D_800CEB88
#define lamps D_800CEF98
#define roomLight D_8008DAF8

void lightModuleInit(void)
{
    lightModuleReset();
}

void lightModuleReset(void)
{
    unsigned char i;

    roomLight.r = roomLight.g = roomLight.b = 128;
    for (i = 0; i < 3; i++) {
        lamps[i].ramp = 0;
        lightPrivatePointSet(i, 0, 0, 0, 0, 0);
    }
    D_8008DAFC = 10;
    for (i = 0; i < 20; i++) {
        lightRampRawClear(&ramps[i]);
    }
    D_8008DAF4 = lightRampRegister(&roomLight);
}

/* Turns a lamp on, or off if time is 0. */
void lightPrivatePointSet(unsigned char index, Color *color, Vector *pos, int time, unsigned short radius, unsigned short flags)
{
    if (color) {
        lamps[index].color = *color;
    } else {
        lamps[index].color.r = lamps[index].color.b = lamps[index].color.g = 128;
    }
    if (pos) {
        lamps[index].pos = *pos;
    } else {
        lamps[index].pos.x = 0;
        lamps[index].pos.y = 0;
        lamps[index].pos.z = 0;
    }
    if (time) {
        if (!lamps[index].ramp) {
            lamps[index].ramp = lightRampRegister(&lamps[index].color);
        }
    } else if (lamps[index].ramp) {
        lightRampFree(lamps[index].ramp);
        lamps[index].ramp = 0;
    }
    if (radius) {
        lamps[index].radius = radius;
        lamps[index].flags |= 1;
        lamps[index].flags &= ~6;
    } else {
        lamps[index].radius = 0;
        lamps[index].flags &= ~7;
    }
    if (flags) {
        lamps[index].flags |= flags;
    }
    lamps[index].time = time;
}

void lightRampRawClear(Ramp *ramp)
{
    ramp->to.r = ramp->to.g = ramp->to.b = 0;
    ramp->now.r = ramp->now.g = ramp->now.b = 0;
    ramp->before.r = ramp->before.g = ramp->before.b = 0;
    ramp->add[0] = 0;
    ramp->add[1] = 0;
    ramp->add[2] = 0;
    ramp->color = 0;
    ramp->id = 0;
    ramp->steps = 0;
    ramp->flags = 0;
    ramp->script = 0;
    ramp->firstScript = 0;
}

/* Finds a ramp for a color, and returns its id, or 0 if there are none left. */
int lightRampRegister(Color *color)
{
    unsigned char i;
    Ramp *ramp;

    for (i = 0; i < 20; i++) {
        if (ramps[i].color == color) {
            return ramps[i].id;
        }
    }
    for (i = 0; i < 20; i++) {
        if (!ramps[i].id) {
            ramp = &ramps[i];
            ramp->id = D_8008DAFC;
            D_8008DAFC++;
            ramp->color = color;
            ramp->before = *color;
            ramp->now = *color;
            ramp->to = *color;
            ramp->add[0] = 0;
            ramp->add[1] = 0;
            ramp->add[2] = 0;
            ramp->steps = 0;
            ramp->flags = 0;
            ramp->left = 0;
            return ramp->id;
        }
    }
    return 0;
}

void lightUpdate(void)
{
    unsigned char i;

    for (i = 0; i < 3; i++) {
        if (lamps[i].time) {
            if (lamps[i].time != -1) {
                lamps[i].time--;
            }
            if (!lamps[i].time) {
                lightPrivatePointSet(i, 0, 0, 0, 0, 0);
            }
        }
    }
    for (i = 0; i < 20; i++) {
        if (ramps[i].id) {
            lightRampRun(ramps[i].id);
        }
    }
}

void lightRampRun(int id)
{
    Ramp *ramp = lightRampFindRamp(id);

    if (ramp && ramp->left) {
        if (--ramp->left == 0) {
            ramp->now = ramp->to;
            if (ramp->flags & 1) {
                lightRampActivate(id, &ramp->before, ramp->steps, ramp->flags &= ~1);
            }
            if (ramp->flags & 8) {
                lightRampScriptRun(id);
            }
        } else {
            ramp->sum[0] += (unsigned short)ramp->add[0];
            ramp->sum[1] += (unsigned short)ramp->add[1];
            ramp->sum[2] += (unsigned short)ramp->add[2];
            ramp->now.r = ramp->sum[0] >> 6;
            ramp->now.g = ramp->sum[1] >> 6;
            ramp->now.b = ramp->sum[2] >> 6;
        }
        ramp->color->r = ramp->now.r;
        ramp->color->g = ramp->now.g;
        ramp->color->b = ramp->now.b;
    }
}

/* Makes one part of a color brighter or darker by the same part of the room's light. */
#define mix(part) \
    own = color->part; \
    room = roomLight.part << 5; \
    mixed = (own * room) >> 12; \
    part = mixed

/* Sets the light for a 3D model: its own color, made brighter or darker by the room's. */
void lightMix(Color *color)
{
    unsigned char mixed;
    unsigned char r, g, b;
    int own, room;

    if (color) {
        mix(r);
        mix(g);
        mix(b);
    } else {
        r = roomLight.r;
        g = roomLight.g;
        b = roomLight.b;
    }
    SetBackColor(r, g, b);
}

/* The same for a flat picture. */
void lightMixSprite(Color *color, Color *out)
{
    unsigned char mixed;
    unsigned char r, g, b;
    int own, room;

    if (color) {
        mix(r);
        mix(g);
        mix(b);
    } else {
        r = roomLight.r;
        g = roomLight.g;
        b = roomLight.b;
    }
    out->r = r;
    out->g = g;
    out->b = b;
}

/* Fades the room to a color and back. */
void lightScreenFlash(int color, int steps)
{
    lightRampActivate(D_8008DAF4, &D_800621F0[color], steps, 1);
}

void lightRampActivate(int id, Color *color, int steps, int flags)
{
    Ramp *ramp = lightRampFindRamp(id);

    if (ramp) {
        ramp->to = *color;
        ramp->steps = steps;
        ramp->now = *ramp->color;
        ramp->add[0] = ((short)(ramp->to.r - ramp->now.r) << 6) / (short)ramp->steps;
        ramp->add[1] = ((short)(ramp->to.g - ramp->now.g) << 6) / (short)ramp->steps;
        ramp->add[2] = ((short)(ramp->to.b - ramp->now.b) << 6) / (short)ramp->steps;
        ramp->sum[0] = ramp->now.r << 6;
        ramp->sum[1] = ramp->now.g << 6;
        ramp->sum[2] = ramp->now.b << 6;
        ramp->flags |= flags;
        ramp->left = steps;
    }
}

/* Fades the room to a color. */
void lightScreenFade(int color, int steps)
{
    lightRampActivate(D_8008DAF4, &D_800621F0[color], steps, 0);
}

/* How strong a lamp is at a point, from 0 to 4096. If it has a radius but neither way to get
   weaker, the result is never set for a point inside the radius. */
int lightPointRadiusCheck(Lamp *lamp, Vector *pos)
{
    int strength;
    unsigned short halves = 0;
    unsigned int distance;
    unsigned short radius;

    if (lamp->flags & 1) {
        distance = findDistance(&lamp->pos, pos);
        if (lamp->flags & 4) {
            /* It halves each time the distance goes up by the radius. */
            radius = lamp->radius;
            while (distance >= radius) {
                distance -= lamp->radius;
                halves++;
            }
            distance = f2012div(distance << 12, radius << 12);
            strength = 4096;
            strength >>= halves;
            strength -= func_80015758(distance, strength << 11) >> 12;
        } else if (distance > lamp->radius) {
            strength = 0;
        } else if (lamp->flags & 2) {
            strength = f2012div((lamp->radius - distance) << 12, lamp->radius << 12);
        }
    } else {
        strength = 4096;
    }
    return strength;
}

#define lampDirection(i) \
    if (lamps[i].time) { \
        from = lamps[i].pos; \
        if (!rayCastVolumeType(&from, &to, 0, 0, 8)) { \
            strength[i] = lightPointRadiusCheck(&lamps[i], &to); \
        } else { \
            strength[i] = 0; \
        } \
        if (strength[i]) { \
            direction.vx = -(to.x - from.x) >> 1; \
            direction.vy = -(to.y - from.y) >> 1; \
            direction.vz = -(to.z - from.z) >> 1; \
            VectorNormal(&direction, &normal); \
            matrix.m[i][0] = normal.vx; \
            matrix.m[i][1] = normal.vy; \
            matrix.m[i][2] = normal.vz; \
        } \
    }

#define lampColor(i) \
    if (lamps[i].time && strength[i]) { \
        color = &lamps[i].color; \
        matrix.m[0][i] = func_80015758(color->r << 12, strength[i]) >> 8; \
        matrix.m[1][i] = func_80015758(color->g << 12, strength[i]) >> 8; \
        matrix.m[2][i] = func_80015758(color->b << 12, strength[i]) >> 8; \
    } else { \
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0; \
    }

/* Sets up the lamps for a model at pos. A wall in between puts it in the shade. */
void lightPoint(Vector *pos)
{
    VECTOR direction;
    VECTOR normal;
    Matrix matrix;
    Vector from;
    Vector to;
    int strength[3];
    Color *color;

    matrix.m[0][0] = 0;
    matrix.m[0][1] = 0;
    matrix.m[0][2] = 0;
    matrix.m[1][0] = 0;
    matrix.m[1][1] = 0;
    matrix.m[1][2] = 0;
    matrix.m[2][0] = 0;
    matrix.m[2][1] = 0;
    matrix.m[2][2] = 0;
    strength[0] = 4096;
    strength[1] = 4096;
    strength[2] = 4096;
    to = *pos;
    lampDirection(0);
    lampDirection(1);
    lampDirection(2);
    gte_SetLightMatrix(&matrix);
    lampColor(0);
    lampColor(1);
    lampColor(2);
    gte_SetColorMatrix(&matrix);
}

void lightRampFree(int id)
{
    Ramp *ramp = lightRampFindRamp(id);

    if (ramp) {
        lightRampRawClear(ramp);
    }
}

Ramp *lightRampFindRamp(int id)
{
    unsigned char i;

    for (i = 0; i < 20; i++) {
        if (ramps[i].id == id) {
            return &ramps[i];
        }
    }
    return 0;
}

/* Goes on to the next color in a ramp's script. */
void lightRampScriptRun(int id)
{
    Ramp *ramp = lightRampFindRamp(id);
    RampScript *script;

    if (ramp) {
        script = ramp->script;
        if (script) {
            if (script->flags & 1) {
                script++;
            } else if (script->flags & 2) {
                script = ramp->firstScript;
            } else if (!(script->flags & 4)) {
                script = 0;
            }
            if (!script) {
                lightRampScriptStop(id);
            } else {
                ramp->script = script;
                lightRampActivate(id, &script->color, script->steps, 0);
            }
        }
    }
}

void lightRampScriptStop(int id)
{
    Ramp *ramp = lightRampFindRamp(id);

    if (ramp && ramp->flags & 8) {
        ramp->flags &= ~8;
        ramp->firstScript = 0;
        ramp->script = 0;
        ramp->left = 0;
    }
}
