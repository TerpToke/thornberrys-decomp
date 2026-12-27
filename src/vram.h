/* Video memory, and how it is shared out. */

#ifndef VRAM_H
#define VRAM_H

#include "tim.h"

/* A piece of video memory. It can be split in two, and its parts are joined again when both
   are free. Pieces are known by their number, and 0 is none. */
typedef struct VramBlock {
    unsigned short size;   /* the width in 8s and the height in 16s, both less one */
    unsigned short list;   /* 0x02, which list it is in */
    unsigned short parent;
    unsigned short left;   /* 0x06, its two parts */
    unsigned short right;
    unsigned short next;   /* 0x0A, in its list */
    unsigned short prev;
    unsigned short x;      /* 0x0E */
    unsigned short y;
} VramBlock;

/* Where a picture can be drawn from. */
typedef struct VramPlace {
    unsigned short page;
    unsigned char u;
    unsigned char v;
    unsigned short clutId;
    unsigned short unk06;
} VramPlace;

#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3F))
#define getTPage(depth, blend, x, y) \
    ((((depth) & 3) << 7) | (((blend) & 3) << 5) | (((y) & 0x100) >> 4) | \
     (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2))

extern unsigned short RTA_allocVram(unsigned short w, unsigned short h, unsigned short depth, VramPlace *place);
extern int RTA_freeVram(unsigned short block);
extern void LoadImage(Rect *rect, unsigned long *pixels);
extern VramBlock D_800C2C40[1024];

#endif
