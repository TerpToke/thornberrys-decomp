/* Textures. */

#include "color.h"
#include "draw.h"

/* How many pixels are in 16 bits of video memory. */
#define perWord(mode) (((mode) & 7) ? (((mode) & 1) ? 2 : 1) : 4)

extern void func_8003BAE0(int *data, Tim *tim);
extern void RTA_timInitUVTPage(Tim *tim);

void RTA_timGetPolyFT4(Tim *tim, TimDraw *draw, PolyFT4 *poly)
{
    short w;
    short h;
    short left;            /* 1 when the size is given, to leave out the last row and column */
    short below;

    if (draw->w) {
        w = draw->w;
        left = 1;
    } else {
        w = tim->rect.w * perWord(tim->mode);
        left = 0;
    }
    if (draw->h) {
        h = draw->h;
        below = 1;
    } else {
        h = tim->rect.h;
        below = 0;
    }
    setlen(poly, 9);
    setcode(poly, 0x2C);
    setSemiTrans(poly, draw->blend);
    poly->r0 = draw->r;
    poly->g0 = draw->g;
    poly->b0 = draw->b;
    poly->x0 = draw->x;
    poly->y0 = draw->y;
    poly->x1 = draw->x + w;
    poly->y1 = draw->y;
    poly->x2 = draw->x;
    poly->y2 = draw->y + h;
    poly->x3 = draw->x + w;
    poly->y3 = draw->y + h;
    poly->u0 = tim->u;
    poly->v0 = tim->v;
    poly->u1 = tim->u + tim->rect.w * perWord(tim->mode) - left;
    poly->v1 = tim->v;
    if (!poly->u1) {
        poly->u1 = 255;
    }
    poly->u2 = tim->u;
    poly->v2 = tim->v + tim->rect.h - below;
    if (!poly->v2) {
        poly->v2 = 255;
    }
    poly->u3 = tim->u + tim->rect.w * perWord(tim->mode) - left;
    poly->v3 = tim->v + tim->rect.h - below;
    if (!poly->u3) {
        poly->u3 = 255;
    }
    if (!poly->v3) {
        poly->v3 = 255;
    }
    poly->clut = tim->clutId;
    poly->tpage = tim->page;
    if (draw->blend) {
        poly->tpage = getTPage(tim->mode, draw->blendMode, tim->rect.x, tim->rect.y);
    }
}

int RTA_timGetPixelDepth(int mode)
{
    switch (mode & 7) {
    case 0:
        return 4;
    case 1:
        return 8;
    case 2:
        return 16;
    case 3:
        return 24;
    case 4:
        return 16;
    }
    return 16;
}

void RTA_timInitUVTPage(Tim *tim)
{
    tim->u = 0;
    tim->v = 0;
    tim->page = 0;
    tim->clutId = 0;
    switch (tim->mode & 7) {
    case 0:
        tim->clutId = getClut(tim->clutRect.x, tim->clutRect.y);
        tim->u = (tim->rect.x % 64) << 2;
        tim->v = tim->rect.y % 256;
        tim->page = getTPage(0, 0, tim->rect.x, tim->rect.y);
        break;
    case 1:
        tim->clutId = getClut(tim->clutRect.x, tim->clutRect.y);
        tim->u = (tim->rect.x % 128) << 1;
        tim->v = tim->rect.y % 256;
        tim->page = getTPage(1, 0, tim->rect.x, tim->rect.y);
        tim->page &= ~1;
        break;
    case 2:
    case 3:
        tim->clutId = getClut(tim->clutRect.x, tim->clutRect.y);
        tim->u = tim->rect.x % 256;
        tim->v = tim->rect.y % 256;
        tim->page = getTPage(2, 0, tim->rect.x, tim->rect.y);
        tim->page &= ~3;
        break;
    case 4:
        break;
    }
}

void RTA_timGetInfo(void *data, Tim *tim)
{
    int *file = data;

    if (*file == 16) {
        file++;
        func_8003BAE0(file, tim);
        RTA_timInitUVTPage(tim);
    }
}

/* Finds a place in video memory for a texture and its palette, and puts them there. */
void RTA_timLoadImage(Tim *tim)
{
    short depth;

    tim->unk22 = 0;
    depth = RTA_timGetPixelDepth(tim->mode);
    switch (depth) {
    case 4:
        tim->unk22 = RTA_allocVram(tim->rect.w << 2, tim->rect.h, depth, (VramPlace *)&tim->page);
        tim->unk24 = RTA_colorRequestPalette(4);
        tim->clutId = RTA_colorGetClutId(tim->unk24);
        tim->rect.x = D_800C2C40[tim->unk22].x;
        tim->rect.y = D_800C2C40[tim->unk22].y;
        tim->clutRect.x = (tim->clutId & 0x3F) << 4;
        tim->clutRect.y = (tim->clutId & 0xFFC0) >> 6;
        RTA_colorLoadPalette(tim->unk24, 16, tim->clut);
        break;
    case 8:
        tim->unk22 = RTA_allocVram(tim->rect.w << 1, tim->rect.h, depth, (VramPlace *)&tim->page);
        tim->unk24 = RTA_colorRequestPalette(8);
        tim->clutId = RTA_colorGetClutId(tim->unk24);
        tim->rect.x = D_800C2C40[tim->unk22].x;
        tim->rect.y = D_800C2C40[tim->unk22].y;
        tim->clutRect.x = (tim->clutId & 0x3F) << 4;
        tim->clutRect.y = (tim->clutId & 0xFFC0) >> 6;
        RTA_colorLoadPalette(tim->unk24, 256, tim->clut);
        break;
    case 16:
    case 24:
        tim->unk22 = RTA_allocVram(tim->rect.w, tim->rect.h, depth, (VramPlace *)&tim->page);
        tim->unk24 = 0;
        tim->clutId = 0;
        tim->rect.x = D_800C2C40[tim->unk22].x;
        tim->rect.y = D_800C2C40[tim->unk22].y;
        tim->clutRect.x = 0;
        tim->clutRect.y = 0;
        break;
    default:
        return;
    }
    tim->rect.x = D_800C2C40[tim->unk22].x;
    tim->rect.y = D_800C2C40[tim->unk22].y;
    LoadImage(&tim->rect, tim->pixels);
}
