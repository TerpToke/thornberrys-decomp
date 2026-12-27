/* Sprites, and the polygons that draw them. */

#ifndef DRAW_H
#define DRAW_H

#include "vram.h"

typedef struct PrimTag {
    unsigned addr : 24;
    unsigned len : 8;
    unsigned char r0, g0, b0, code;
} PrimTag;

#define setlen(p, l) (((PrimTag *)(p))->len = (unsigned char)(l))
#define setcode(p, c) (((PrimTag *)(p))->code = (unsigned char)(c))
#define getcode(p) (((PrimTag *)(p))->code)
#define setSemiTrans(p, blend) \
    ((blend) ? setcode(p, getcode(p) | 2) : setcode(p, getcode(p) & ~2))

typedef struct PolyFT4 {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    short x1, y1;
    unsigned char u1, v1;
    unsigned short tpage;
    short x2, y2;
    unsigned char u2, v2;
    unsigned short pad1;
    short x3, y3;
    unsigned char u3, v3;
    unsigned short pad2;
} PolyFT4;

/* A square of one color. */
typedef struct Tile {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    short w, h;
} Tile;

/* A picture that is drawn without turning or stretching it. */
typedef struct Sprt {
    unsigned long tag;
    unsigned char r, g, b, code;
    short x, y;
    unsigned char u, v;
    unsigned short clut;
    short w, h;
} Sprt;

/* A line between two points, with a color at each. */
typedef struct LineG2 {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    unsigned char r1, g1, b1, pad1;
    short x1, y1;
} LineG2;

/* Chooses the texture page for the Sprts after it. */
typedef struct DrawTPage {
    unsigned long tag;
    unsigned long code;
} DrawTPage;

typedef struct DrawEnv {
    Rect clip;
    short offset[2];       /* 0x08 */
    Rect window;
    unsigned short page;   /* 0x14 */
    unsigned char dither;
    unsigned char drawOnDisplay;
    unsigned char clear;   /* 0x18, fill with this color first */
    unsigned char r;
    unsigned char g;
    unsigned char b;
    char unk1C[0x40];
} DrawEnv;

typedef struct DispEnv {
    Rect display;
    Rect screen;
    unsigned char interlace;
    unsigned char rgb24;
    unsigned char pad[2];
} DispEnv;

/* What is drawn in one frame. */
typedef struct Frame {
    DrawEnv draw;
    DispEnv disp;          /* 0x5C */
    int ot[2001];          /* 0x70 */
    PolyFT4 polys[2000];   /* 0x1FB4 */
    Tile tiles[350];       /* 0x15834 */
    LineG2 lines[1];       /* 0x16E14 */
} Frame;

typedef struct Sprite {
    char unk00[0x20];
    unsigned short frames; /* 0x20 */
    char unk22[0x1A];
    unsigned char frame;   /* 0x3C */
    unsigned short x;      /* 0x3E */
    unsigned short y;
    unsigned char blend;   /* 0x42, see-through */
    unsigned char blendMode;
    unsigned char r;       /* 0x44 */
    unsigned char g;
    unsigned char b;
    unsigned short tims;   /* 0x48, its row in spriteTims */
} Sprite;

/* How to draw a texture. */
typedef struct TimDraw {
    short x;
    short y;
    short w;               /* 0 for the texture's own size */
    short h;
    unsigned char r;       /* 0x08 */
    unsigned char g;
    unsigned char b;
    unsigned char blend;
    unsigned char blendMode; /* 0x0C */
} TimDraw;

extern void RTA_timGetPolyFT4(Tim *tim, TimDraw *draw, PolyFT4 *poly);
extern void AddPrim(void *ot, void *prim);
extern PolyFT4 *D_80094BE4[]; /* the next free space for things to draw */
extern int *D_80094BE8[];     /* the list of things to draw, the last is the nearest */

#endif
