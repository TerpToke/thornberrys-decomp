/* Color palettes: which are in use, and the effects that change them. */

#include "color.h"

extern void func_80010640(void *dest, void *source, int size);
extern void RTA_memClear(void *dest, int size);
extern void *RTA_memCAlloc2(int size);
extern int colorCheck4Bit(int row);
extern void RTA_colorRGBFade(int r, int g, int b, int time);

/* The color that fades. Nothing in the finished game starts a fade. */
extern int D_8008D9BC;            /* how long to take to go back to normal */
extern unsigned int D_8008D9C0;   /* what is left of it */
extern short D_8008D9C4;          /* blue, green and red now */
extern short D_8008D9C8;
extern short D_8008D9CA;
extern int D_8008D9CC;            /* and where they are going */
extern int D_8008D9D0;
extern int D_8008D9D4;
extern int D_8008D9D8;            /* the same as now, with 16 bits after the point */
extern int D_8008D9DC;
extern int D_8008D9E0;
extern short D_8008D9E4;          /* normal */
extern short D_8008D9E6;
extern short D_8008D9E8;

int palettesChunkHandler(unsigned short *data)
{
    int size = 32;
    unsigned int i;

    for (i = 0; i < 16; i++) {
        if (data[i]) {
            D_8009493C.used[i] = data[i];
            D_8009493C.flags[i] |= ROW_4BIT;
        }
    }
    RTA_colorLoadPalette(0, 4096, (char *)data + size);
    return 0;
}

void colorSetFlags(unsigned int start, unsigned int count, int flags)
{
    unsigned int last = (start + count - 1) >> 8;
    unsigned int i;

    for (i = start >> 8; i <= last; i++) {
        D_8009493C.flags[i] |= flags;
    }
}

void colorRGBUpdate(int step)
{
    if (step >= D_8008D9C0) {
        D_8008D9CA = D_8008D9D4 >> 16;
        D_8008D9C8 = D_8008D9D0 >> 16;
        D_8008D9C4 = D_8008D9CC >> 16;
        if (D_8008D9BC) {
            RTA_colorRGBFade(D_8008D9E8, D_8008D9E6, D_8008D9E4, D_8008D9BC);
        } else {
            D_8008D9C0 = 0;
        }
    } else {
        D_8008D9E0 += step * ((D_8008D9D4 - D_8008D9E0) / (int)D_8008D9C0);
        D_8008D9DC += step * ((D_8008D9D0 - D_8008D9DC) / (int)D_8008D9C0);
        D_8008D9D8 += step * ((D_8008D9CC - D_8008D9D8) / (int)D_8008D9C0);
        D_8008D9CA = D_8008D9E0 >> 16;
        D_8008D9C8 = D_8008D9DC >> 16;
        D_8008D9C4 = D_8008D9D8 >> 16;
        D_8008D9C0 -= step;
    }
}

void colorCycleUpdate(unsigned int step)
{
    ColorCycle *cycle;
    unsigned short *color;
    int saved;
    int count;

    for (cycle = D_8009493C.cycles; cycle; cycle = cycle->next) {
        if (cycle->delay && !(cycle->flags & 1)) {
            if (step >= cycle->delay) {
                cycle->time = cycle->delay;
            } else {
                cycle->time += step;
            }
            if (cycle->time >= cycle->delay) {
                cycle->time -= cycle->delay;
                if (cycle->flags & 2) {
                    color = &D_8009493C.colors[cycle->end];
                    func_80010640((unsigned short *)&saved, color, 2);
                    count = cycle->end - cycle->start;
                    color -= count;
                    func_80010640(color + 1, color, count * 2);
                    func_80010640(color, (unsigned short *)&saved, 2);
                    if (cycle->current > cycle->start) {
                        cycle->current--;
                    } else {
                        cycle->current = cycle->end;
                    }
                } else {
                    color = &D_8009493C.colors[cycle->start];
                    func_80010640((unsigned short *)&saved, color, 2);
                    count = cycle->end - cycle->start;
                    func_80010640(color, (void *)(color + 1), count * 2);
                    color += count;
                    func_80010640(color, (unsigned short *)&saved, 2);
                    if (cycle->current < cycle->end) {
                        cycle->current++;
                    } else {
                        cycle->current = cycle->start;
                    }
                }
                colorSetFlags(cycle->start, count, ROW_CHANGED);
            }
        }
    }
}

/* Nothing in the finished game starts one of these either. */
void colorTweenUpdate(unsigned int step)
{
    if (D_8009493C.tween.time) {
        if (step > D_8009493C.tween.time) {
            step = D_8009493C.tween.time;
        }
        colorTweenSlots(&D_8009493C.tween, step);
        colorSetFlags(D_8009493C.tween.start, D_8009493C.tween.count, ROW_CHANGED);
        D_8009493C.tween.time -= step;
    }
}

void colorPaletteUpdate(void)
{
    unsigned int i;

    for (i = 0; i < 16; i++) {
        if (D_8009493C.flags[i] & ROW_CHANGED) {
            RTA_colorUpdatePaletteVRAM(i);
            D_8009493C.flags[i] &= ~ROW_CHANGED;
        }
    }
}

void RTA_colorInitModule(void)
{
    RTA_levelRegisterDataType("PALETTES", palettesChunkHandler);
    RTA_memClear(&D_8009493C, sizeof(D_8009493C));
    D_8009493C.colors = RTA_memCAlloc2(8192);
    D_8008D9CA = 128;
    D_8008D9C8 = 128;
    D_8008D9C4 = 128;
    D_8008D9BC = D_8008D9C0 = 0;
}

void RTA_colorLoadPalette(unsigned int start, unsigned int count, void *data)
{
    func_80010640(&D_8009493C.colors[start], data, count * 2);
    colorSetFlags(start, count, ROW_CHANGED);
}

void RTA_colorRemoveAllPalettes(void)
{
    unsigned int i;

    for (i = 0; i < 16; i++) {
        D_8009493C.used[i] = 0;
        D_8009493C.flags[i] &= ~(ROW_4BIT | ROW_8BIT);
    }
}

void RTA_colorRemovePalette(unsigned int start)
{
    unsigned int row = start >> 8;
    int bit;

    if (D_8009493C.flags[row] & ROW_4BIT) {
        bit = 1 << ((start >> 4) & 15);
        if (D_8009493C.used[row] & bit) {
            D_8009493C.used[row] &= ~bit;
            if (!D_8009493C.used[row]) {
                D_8009493C.flags[row] &= ~ROW_4BIT;
            }
        }
    } else if (D_8009493C.flags[row] & ROW_8BIT) {
        D_8009493C.flags[row] &= ~ROW_8BIT;
        D_8009493C.used[row] = 0;
    }
}

/* Finds room for a palette of 4 or 8 bits, and returns its first color. */
int RTA_colorRequestPalette(int depth)
{
    unsigned int i;
    int start;

    switch (depth) {
    case 4:
        for (i = 0; i < 16; i++) {
            if (D_8009493C.used[i] != 0xFFFF && !(D_8009493C.flags[i] & ROW_KEEP) && D_8009493C.used[i]) {
                start = colorCheck4Bit(i);
                if (start != -1) {
                    return start;
                }
            }
        }
        for (i = 0; i < 16; i++) {
            if (D_8009493C.used[i] != 0xFFFF && !(D_8009493C.flags[i] & ROW_KEEP)) {
                start = colorCheck4Bit(i);
                if (start != -1) {
                    return start;
                }
            }
        }
        break;
    case 8:
        for (i = 0; i < 16; i++) {
            if (!D_8009493C.used[i] && !(D_8009493C.flags[i] & ROW_KEEP)) {
                D_8009493C.used[i] = 0xFFFF;
                D_8009493C.flags[i] |= ROW_8BIT;
                return i << 8;
            }
        }
        break;
    }
    return 0;
}

int colorCheck4Bit(int row)
{
    unsigned int i;
    int bit = 1;

    for (i = 0; i < 16; i++) {
        if (!(bit & D_8009493C.used[row])) {
            D_8009493C.used[row] |= bit;
            D_8009493C.flags[row] |= ROW_4BIT;
            return (row << 8) + (i << 4);
        }
        bit <<= 1;
    }
    return -1;
}

void RTA_colorCycleLoad(unsigned int count, ColorCycle *cycles)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        cycles[i].current = cycles[i].start;
        if (i == count - 1) {
            cycles[i].next = D_8009493C.cycles;
        } else {
            cycles[i].next = &cycles[i + 1];
        }
    }
    D_8009493C.cycles = cycles;
}

void RTA_colorCycleFreeAll(void)
{
    D_8009493C.cycles = 0;
}

void RTA_colorRGBFade(int r, int g, int b, int time)
{
    D_8008D9E0 = D_8008D9CA << 16;
    D_8008D9DC = D_8008D9C8 << 16;
    D_8008D9D8 = D_8008D9C4 << 16;
    D_8008D9D4 = r << 16;
    D_8008D9D0 = g << 16;
    D_8008D9CC = b << 16;
    D_8008D9C0 = time == 0 ? 1 : time;
    D_8008D9BC = 0;
}

void RTA_colorUpdate(int step)
{
    if (D_8008D9C0) {
        colorRGBUpdate(step);
    }
    colorCycleUpdate(step);
    colorTweenUpdate(step);
    colorPaletteUpdate();
}
