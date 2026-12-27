/* Particles: working out where they are on the screen, and drawing them. */

#include "particle.h"
#include "draw.h"
#include "gte.h"

typedef struct ScreenPoint {
    short x;
    short y;
} ScreenPoint;

/* The console's 1 KB of fast memory. */
typedef struct Scratch {
    SVector in[3];
    ScreenPoint screen[120]; /* 0x18 */
    int depth[120];        /* 0x1F8 */
} Scratch;

#define SCRATCH ((Scratch *)0x1F800000)

extern void RTA_memClear(void *dest, int size);
extern void RTA_mathMatrixCombine(Matrix *a, Matrix *b, Matrix *out);
extern void SetRotMatrix(Matrix *matrix);
extern void SetTransMatrix(Matrix *matrix);
extern void renderParticleSprite(Sprite *sprite, int depth);
extern Matrix D_8008F304;      /* swaps up and forward, and moves to the emitter */
extern Matrix D_800C9510;      /* the camera */
extern Sprite *D_8008D9B0;
extern Tile *D_8008D9FC;       /* the next free point to draw */
extern int D_80094BE0;

void npartInit(void)
{
    RTA_memClear(&D_8008F304, 20);
    D_8008F304.m[0][0] = 4096;
    D_8008F304.m[2][1] = 4096;
    D_8008F304.m[1][2] = 4096;
}

/* The depth of a point, as a place in the list of things to draw. */
#define DEPTH(i) (SCRATCH->depth[i] >> D_80094BE0)

#define PUT(i) \
    SCRATCH->in[i].x = particle->pos.x >> 10; \
    SCRATCH->in[i].y = particle->pos.z >> 10; \
    SCRATCH->in[i].z = particle->pos.y >> 10

/* Draws up to 120 particles as points, and returns the next one that is left. */
Particle *npartRenderPointSorted(Vector *pos, Particle *particle)
{
    Matrix matrix;
    Particle *rest = 0;
    SVector *in = SCRATCH->in;
    ScreenPoint *screen = SCRATCH->screen;
    int *depths = SCRATCH->depth;
    Particle *first = particle;
    unsigned int count;
    unsigned int i;
    int depth;

    D_8008F304.t.x = pos->x;
    D_8008F304.t.y = pos->y;
    D_8008F304.t.z = pos->z;
    RTA_mathMatrixCombine(&D_8008F304, &D_800C9510, &matrix);
    SetTransMatrix(&matrix);
    SetRotMatrix(&matrix);
    i = 0;
    count = 0;
    while (particle) {
        PUT(0);
        particle = particle->next;
        count++;
        if (particle) {
            PUT(1);
            particle = particle->next;
            count++;
            if (particle) {
                PUT(2);
                count++;
            }
        }
        if (particle) {
            particle = particle->next;
        }
        if (count >= 4) {
            gte_stsxy3c(&screen[i]);
            gte_stsz3c(&depths[i]);
            if (i >= 117) {
                rest = particle;
                break;
            }
            i += 3;
        }
        gte_ldv3c(in);
        gte_rtpt();
    }
    gte_stsxy3c(&screen[i]);
    gte_stsz3c(&depths[i]);
    particle = first;
    for (i = 0; i < count; i++) {
        D_8008D9FC->x0 = 512 - SCRATCH->screen[i].x;
        D_8008D9FC->y0 = 240 - SCRATCH->screen[i].y;
        *(int *)&D_8008D9FC->r0 = *(int *)&particle->color;
        setSemiTrans(D_8008D9FC, 1);
        depth = DEPTH(i);
        if (depth > 0 && DEPTH(i) < 2000) {
            AddPrim(&D_80094BE8[0][2000 - depth], D_8008D9FC);
            D_8008D9FC++;
        }
        particle = particle->next;
    }
    return rest;
}

/* The same, but draws them as sprites. */
Particle *npartRenderSprite(Vector *pos, Particle *particle)
{
    Matrix matrix;
    Particle *rest = 0;
    SVector *in = SCRATCH->in;
    ScreenPoint *screen = SCRATCH->screen;
    int *depths = SCRATCH->depth;
    Particle *first = particle;
    Sprite *sprite = D_8008D9B0;
    unsigned int count;
    unsigned int i;

    D_8008F304.t.x = pos->x;
    D_8008F304.t.y = pos->y;
    D_8008F304.t.z = pos->z;
    RTA_mathMatrixCombine(&D_8008F304, &D_800C9510, &matrix);
    SetTransMatrix(&matrix);
    SetRotMatrix(&matrix);
    i = 0;
    count = 0;
    while (particle) {
        PUT(0);
        particle = particle->next;
        count++;
        if (particle) {
            PUT(1);
            particle = particle->next;
            count++;
            if (particle) {
                PUT(2);
                count++;
            }
        }
        if (particle) {
            particle = particle->next;
        }
        if (count >= 4) {
            gte_stsxy3c(&screen[i]);
            gte_stsz3c(&depths[i]);
            if (i >= 117) {
                rest = particle;
                break;
            }
            i += 3;
        }
        gte_ldv3c(in);
        gte_rtpt();
    }
    gte_stsxy3c(&screen[i]);
    gte_stsz3c(&depths[i]);
    particle = first;
    for (i = 0; i < count; i++) {
        if (DEPTH(i) > 0 && DEPTH(i) < 2000) {
            sprite->frame = particle->life / 6;
            if (sprite->frame >= sprite->frames) {
                sprite->frame = sprite->frames - 1;
            }
            sprite->blendMode = sprite->blend = 1;
            sprite->r = sprite->g = sprite->b = 64;
            sprite->x = 512 - SCRATCH->screen[i].x;
            sprite->y = 240 - SCRATCH->screen[i].y;
            renderParticleSprite(sprite, depths[i] >> D_80094BE0);
        }
        particle = particle->next;
    }
    return rest;
}
