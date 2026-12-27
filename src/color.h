/* Color palettes. */

#ifndef COLOR_H
#define COLOR_H

#include "vram.h"

/* A run of colors that takes turns, such as for moving water. */
typedef struct ColorCycle {
    unsigned short flags;  /* 1 is stopped, 2 is backward */
    unsigned short delay;
    unsigned short time;   /* 0x04 */
    unsigned short start;
    unsigned short end;    /* 0x08 */
    unsigned short current;
    struct ColorCycle *next; /* 0x0C */
} ColorCycle;

/* A slow change from some colors to others. */
typedef struct ColorTween {
    unsigned int time;     /* what is left of it */
    unsigned int start;
    unsigned int count;
    short *target;
} ColorTween;

/* There are 16 rows of 256 colors. */
typedef struct Colors {
    unsigned short *colors;
    int flags[16];         /* 0x04 */
    unsigned short used[16]; /* 0x44, a bit for each 16 colors of the row */
    ColorTween tween;      /* 0x64 */
    ColorCycle *cycles;    /* 0x74 */
    unsigned short block;  /* 0x78, their place in video memory */
    unsigned short rows[16]; /* 0x7A */
    unsigned short clutIds[256]; /* 0x9A */
    int unk29C;
    int unk2A0;
} Colors;

enum {
    ROW_CHANGED = 1,
    ROW_4BIT = 4,          /* shared by palettes of 16 colors */
    ROW_8BIT = 8,
    ROW_KEEP = 0x10
};

extern void colorTweenSlots(ColorTween *tween, unsigned int step);
extern void RTA_colorUpdatePaletteVRAM(int row);
extern void RTA_colorLoadPalette(unsigned int start, unsigned int count, void *data);
extern void RTA_colorRemoveAllPalettes(void);
extern int RTA_colorRequestPalette(int depth);
extern unsigned short RTA_colorGetClutId(unsigned short color);
extern Colors D_8009493C;

#endif
