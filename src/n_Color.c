/* Color palettes: the part that deals with video memory. */

#include "color.h"

unsigned short RTA_colorGetClutId(unsigned short color)
{
    return D_8009493C.clutIds[color / 16];
}

void RTA_colorAllocPaletteVRAM(void)
{
    VramPlace place;
    short x;
    short y;
    int i;
    int j;

    if (!D_8009493C.block) {
        D_8009493C.block = RTA_allocVram(256, 16, 16, &place);
    }
    x = D_800C2C40[D_8009493C.block].x;
    y = D_800C2C40[D_8009493C.block].y;
    for (i = 0; i < 16; i++) {
        D_8009493C.rows[i] = getClut(x, y + i);
        for (j = 0; j < 16; j++) {
            D_8009493C.clutIds[i * 16 + j] = getClut(x + j * 16, y + i);
        }
    }
    D_8009493C.unk29C = 158;
}

void RTA_colorUpdatePaletteVRAM(int row)
{
    Rect rect;

    rect.x = D_800C2C40[D_8009493C.block].x;
    rect.y = row + D_800C2C40[D_8009493C.block].y;
    rect.w = 256;
    rect.h = 1;
    LoadImage(&rect, (unsigned long *)(D_8009493C.colors + row * 256));
}

void RTA_colorFreePaletteVRAM(void)
{
    if (D_8009493C.block) {
        RTA_freeVram(D_8009493C.block);
        D_8009493C.block = 0;
    }
    D_8009493C.unk29C = 158;
    RTA_colorRemoveAllPalettes();
}

/* Not matching yet, so it is left out of the build. Two instructions differ:
   in the first loop the original moves color on before target. */
#if 0
/* Moves the colors one step closer to their targets. */
void colorTweenSlots(ColorTween *tween, unsigned int step)
{
    unsigned int i;
    short *color = (short *)D_8009493C.colors + tween->start;
    short *target = tween->target;
    short time = tween->time;
    short r, g, b;

    if (step >= time) {
        for (i = 0; i < tween->count; i++, color++) {
            *color = *target++ | (unsigned short)(*color & 0x8000);
        }
    } else {
        for (i = 0; i < tween->count; i++) {
            if ((*color & ~0x8000) != *target) {
                r = (*color << 8) & 0x1F00;
                r += (short)((short)step * ((((*target << 8) & 0x1F00) - r) / time));
                g = (*color << 3) & 0x1F00;
                g += (short)((short)step * ((((*target << 3) & 0x1F00) - g) / time));
                b = (*color >> 2) & 0x1F00;
                b += (short)((short)step * ((((*target >> 2) & 0x1F00) - b) / time));
                *color = (unsigned short)(*color & 0x8000) |
                    (((b & 0x1F00) << 2) | (((r & 0x1F00) >> 8) | ((g & 0x1F00) >> 3)));
            }
            color++;
            target++;
        }
    }
}
#endif
