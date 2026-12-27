/* A texture: where its picture and its palette are in video memory. */

#ifndef TIM_H
#define TIM_H

typedef struct Rect {
    short x;
    short y;
    unsigned short w;
    unsigned short h;
} Rect;

typedef struct Tim {
    int mode;              /* 0 for 4 bits a pixel, 1 for 8 bits */
    Rect rect;             /* 0x04 */
    unsigned long *pixels; /* 0x0C */
    Rect clutRect;         /* 0x10 */
    unsigned long *clut;  /* 0x18 */
    unsigned short page;   /* 0x1C */
    unsigned char u;
    unsigned char v;
    unsigned short clutId; /* 0x20 */
    unsigned short unk22;
    short unk24;
} Tim;

extern void RTA_timGetInfo(void *data, Tim *tim);
extern void RTA_timLoadImage(Tim *tim);
extern Tim *menuGlobGetTim(int index);
extern int DrawSync(int mode);
extern void RTA_levelRegisterDataType(char *name, int (*handler)()); /* sets the handler for a kind of chunk */
extern void RTA_memSet(void *dest, int value, int size);

#endif
