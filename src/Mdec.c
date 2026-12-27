/* Mdec.c: unpacks one MDEC-compressed picture into video memory. */
#include "tim.h"

#define SLICE_WIDTH 16

extern int printf(char *format, ...);
extern void DecDCTReset(int mode);
extern int DecDCTBufSize(unsigned long *bs);
extern int DecDCTvlc(unsigned long *bs, unsigned long *buf);
extern void DecDCTin(unsigned long *buf, int mode);
extern void DecDCTout(unsigned long *buf, int size);
extern int DecDCToutSync(int mode);
extern int LoadImage(Rect *rect, unsigned long *data);
extern int DrawSync(int mode);

extern Rect D_800D3D00;             /* the slice being drawn */
extern unsigned long D_800D3D08[2048];
extern unsigned long D_800D5D08[];
extern unsigned int maxSize;

/* The x given is stored, but the slices always start at 0. */
void MDEC_Decompress(unsigned long *data, int w, int h, unsigned short x, unsigned short y)
{
    D_800D3D00.x = x;
    D_800D3D00.y = y;
    D_800D3D00.w = SLICE_WIDTH;
    D_800D3D00.h = h;
    DecDCTReset(0);
    if (DecDCTBufSize(data) > maxSize) {
        maxSize = DecDCTBufSize(data);
        printf("New Max RL Buf Size (long words) for MDEC: %d\n", maxSize);
    }
    DecDCTvlc(data, D_800D5D08);
    DecDCTin(D_800D5D08, 0);
    for (D_800D3D00.x = 0; D_800D3D00.x < w; D_800D3D00.x += SLICE_WIDTH) {
        DecDCTout(D_800D3D08, SLICE_WIDTH * h / 2);
        DecDCToutSync(0);
        LoadImage(&D_800D3D00, D_800D3D08);
    }
    DrawSync(0);
}
