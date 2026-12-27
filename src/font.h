/* Fonts, and the words that are drawn with them. */

typedef struct SRect {
    short x;
    short y;
    short w;
    short h;
} SRect;

/* The size of one character. */
typedef struct CharInfo {
    short w;
    short h;
    short top;             /* how far it reaches above the line */
    short bottom;
} CharInfo;

typedef struct FontMetrics {
    short unk00;
    short size;
    short spacing;         /* between characters */
    short lineSpacing;
    short unk08;
    short depth;           /* 4, 8 or 16 bits a pixel */
} FontMetrics;

/* A word, and its own picture. */
typedef struct Word {
    short x;
    short y;
    unsigned char w;
    unsigned char h;
    short line;            /* 0x06 */
    char *text;            /* 0x08 */
    char *pixels;          /* 0x0C, before it goes to video memory */
    unsigned short page;   /* 0x10 */
    unsigned char u;
    unsigned char v;
    unsigned short unk14;
    unsigned short block;  /* 0x16, its place in video memory */
    int flags;             /* 0x18, 1 when in video memory; 2, 4 or 8 for 4, 8 or 16 bits */
} Word;

extern void RTA_memSet(void *dest, int value, int size);
extern void *RTA_memCAlloc2(int size);
