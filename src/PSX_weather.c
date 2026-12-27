/* Snow and rain, drawn flat on the screen. Lightning was planned too, but all that is left of
   it is the function that frees it. */

#include "draw.h"

typedef struct PolyF4 {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    short x1, y1;
    short x2, y2;
    short x3, y3;
} PolyF4;

typedef struct LineF2 {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    short x1, y1;
} LineF2;

/* kinds has a number from 0 to 7 for each flake or drop. The higher ones are further away:
   smaller, darker and slower. */
typedef struct Snow {
    PolyF4 *flakes;
    signed char *kinds;
    DrawTPage *pages;
    int shown;             /* 0x0C */
    int max;
} Snow;

typedef struct Rain {
    LineF2 *drops;
    signed char *kinds;
    DrawTPage *pages;
    int shown;             /* 0x0C */
    int max;
} Rain;

typedef struct Lightning {
    void *unk00;
    void *unk04;
    int unk08;
    int max;               /* 0x0C */
} Lightning;

typedef struct Weather {
    Snow snow;
    Rain rain;             /* 0x14 */
    Lightning lightning;   /* 0x28 */
    int ready;             /* 0x38 */
} Weather;

#define setPolyF4(p) (setlen(p, 5), setcode(p, 0x28))
#define setLineF2(p) (setlen(p, 3), setcode(p, 0x40))
#define setRGB0(p, r, g, b) ((p)->r0 = (r), (p)->g0 = (g), (p)->b0 = (b))
#define setXY2(p, ax, ay, bx, by) \
    ((p)->x0 = (ax), (p)->y0 = (ay), (p)->x1 = (bx), (p)->y1 = (by))
#define setXY4(p, ax, ay, bx, by, cx, cy, dx, dy) \
    ((p)->x0 = (ax), (p)->y0 = (ay), (p)->x1 = (bx), (p)->y1 = (by), \
     (p)->x2 = (cx), (p)->y2 = (cy), (p)->x3 = (dx), (p)->y3 = (dy))
#define setDrawTPage(p, dfe, dtd, page) \
    (setlen(p, 1), \
     ((unsigned long *)(p))[1] = 0xE1000000 | ((dtd) ? 0x200 : 0) | ((dfe) ? 0x400 : 0) | ((page) & 0x9FF))

extern void *RTA_memAlloc2(int size);
extern void RTA_memFree2(void *block);
extern void RTA_memSet(void *to, int value, int size);
extern int RTA_random(int low, int high);
extern int pauseGet(void);
void PSX_weatherLightningFree(void);
void PSX_weatherRainFree(void);
void PSX_weatherSnowFree(void);
extern Weather D_800CE704;

#define weather D_800CE704

void PSX_weatherModuleFree(void)
{
    if (weather.lightning.max > 0) {
        PSX_weatherLightningFree();
    }
    if (weather.rain.max > 0) {
        PSX_weatherRainFree();
    }
    if (weather.snow.max > 0) {
        PSX_weatherSnowFree();
    }
    RTA_memSet(&weather, 0, sizeof(weather));
}

void PSX_weatherLightningFree(void)
{
    if (weather.lightning.unk00) {
        RTA_memFree2(weather.lightning.unk00);
        weather.lightning.unk00 = 0;
    }
    if (weather.lightning.unk04) {
        RTA_memFree2(weather.lightning.unk04);
        weather.lightning.unk04 = 0;
    }
    RTA_memSet(&weather.lightning, 0, sizeof(weather.lightning));
}

void PSX_weatherRainFree(void)
{
    if (weather.rain.drops) {
        RTA_memFree2(weather.rain.drops);
        weather.rain.drops = 0;
    }
    if (weather.rain.kinds) {
        RTA_memFree2(weather.rain.kinds);
        weather.rain.kinds = 0;
    }
    if (weather.rain.pages) {
        RTA_memFree2(weather.rain.pages);
        weather.rain.pages = 0;
    }
    RTA_memSet(&weather.rain, 0, sizeof(weather.rain));
}

void PSX_weatherSnowFree(void)
{
    if (weather.snow.flakes) {
        RTA_memFree2(weather.snow.flakes);
        weather.snow.flakes = 0;
    }
    if (weather.snow.kinds) {
        RTA_memFree2(weather.snow.kinds);
        weather.snow.kinds = 0;
    }
    if (weather.snow.pages) {
        RTA_memFree2(weather.snow.pages);
        weather.snow.pages = 0;
    }
    RTA_memSet(&weather.snow, 0, sizeof(weather.snow));
}

void PSX_weatherModuleInit(void)
{
    PSX_weatherModuleFree();
    RTA_memSet(&weather, 0, sizeof(weather));
    weather.ready = 1;
}

/* Sets how many flakes are falling. */
void PSX_weatherSnowFlakes(int count)
{
    if (count < 0) {
        count = 0;
    }
    if (count > weather.snow.max) {
        count = weather.snow.max;
    }
    weather.snow.shown = count;
}

void PSX_weatherSnowInit(int max)
{
    int i;
    unsigned short x, y;
    int color;

    if (max <= 0) {
        max = 128;
    }
    weather.snow.max = max;
    weather.snow.shown = 0;
    if (!weather.snow.flakes) {
        weather.snow.flakes = RTA_memAlloc2(weather.snow.max * sizeof(PolyF4));
    }
    if (!weather.snow.kinds) {
        weather.snow.kinds = RTA_memAlloc2(weather.snow.max);
    }
    if (!weather.snow.pages) {
        weather.snow.pages = RTA_memAlloc2(weather.snow.max * sizeof(DrawTPage));
    }
    for (i = 0; i < weather.snow.max; i++) {
        weather.snow.kinds[i] = RTA_random(0, 7);
        setPolyF4(&weather.snow.flakes[i]);
        x = RTA_random(0, 512);
        y = RTA_random(0, 240);
        setXY4(&weather.snow.flakes[i], x, y, x + 2, y + 1, x + 1, y + 2, x - 1, y + 1);
        color = 255 - weather.snow.kinds[i] * 16;
        setRGB0(&weather.snow.flakes[i], color, color, color);
        setSemiTrans(&weather.snow.flakes[i], 1);
    }
}

/* Moves the flakes and draws them. */
void PSX_weatherSnowRender(int *ot)
{
    int i;
    int x, y;
    int dx, dy;
    signed char kind;
    int page = getTPage(2, 3, 0, 0);
    int dtd = 0;
    int dfe = 1;

    if (weather.snow.shown > 0) {
        for (i = 0; i < weather.snow.shown; i++) {
            x = weather.snow.flakes[i].x0;
            y = weather.snow.flakes[i].y0;
            dx = RTA_random(-2, 2);
            dy = RTA_random(0, 4);
            if (!(pauseGet() & 1)) {
                if ((kind = weather.snow.kinds[i]) >= 4) {
                    x += (dx + 4) / (kind >> 1);
                    y += (dy + 4) / (kind >> 1);
                } else {
                    x += dx + 4;
                    y += dy + 4;
                }
                if (x > 512) {
                    x -= 512;
                }
                if (y > 240) {
                    y -= 240;
                }
                switch (kind) {
                case 0:
                    setXY4(&weather.snow.flakes[i], x, y, x + 2, y + 1, x + 1, y + 2, x - 1, y + 1);
                    /* The diamond above is never seen, because there is no break here. */
                case 1:
                    setXY4(&weather.snow.flakes[i], x, y, x + 2, y, x, y + 2, x + 2, y + 2);
                    break;
                case 2:
                case 3:
                case 4:
                    setXY4(&weather.snow.flakes[i], x, y, x + 1, y, x, y + 2, x + 1, y + 2);
                    break;
                default:
                    setXY4(&weather.snow.flakes[i], x, y, x + 1, y, x, y + 1, x + 1, y + 1);
                    break;
                }
            }
            setDrawTPage(&weather.snow.pages[i], dfe, dtd, page);
            AddPrim(ot, &weather.snow.pages[i]);
            AddPrim(ot, &weather.snow.flakes[i]);
        }
    }
}

/* Sets how many drops are falling. */
void PSX_weatherRainDrops(int count)
{
    if (count < 0) {
        count = 0;
    }
    if (count > weather.rain.max) {
        count = weather.rain.max;
    }
    weather.rain.shown = count;
}

void PSX_weatherRainInit(int max)
{
    int i;
    int color;

    if (max <= 0) {
        max = 64;
    }
    weather.rain.max = max;
    weather.rain.shown = 0;
    if (!weather.rain.drops) {
        weather.rain.drops = RTA_memAlloc2(weather.rain.max * sizeof(LineF2));
    }
    if (!weather.rain.kinds) {
        weather.rain.kinds = RTA_memAlloc2(weather.rain.max);
    }
    if (!weather.rain.pages) {
        weather.rain.pages = RTA_memAlloc2(weather.rain.max * sizeof(DrawTPage));
    }
    for (i = 0; i < weather.rain.max; i++) {
        weather.rain.kinds[i] = RTA_random(0, 7);
        setLineF2(&weather.rain.drops[i]);
        color = 255 - weather.rain.kinds[i] * 16;
        setRGB0(&weather.rain.drops[i], color, color, color);
        setSemiTrans(&weather.rain.drops[i], 1);
        weather.rain.drops[i].x0 = RTA_random(0, 512);
        weather.rain.drops[i].y0 = RTA_random(0, 240);
    }
}

/* Moves the drops and draws them. */
void PSX_weatherRainRender(int *ot)
{
    int i;
    int x, y;
    int speed;
    int length;
    signed char kind;
    int page = getTPage(2, 3, 0, 0);
    int dtd = 0;
    int dfe = 1;

    if (weather.rain.shown > 0) {
        for (i = 0; i < weather.rain.shown; i++) {
            x = weather.rain.drops[i].x0;
            y = weather.rain.drops[i].y0;
            speed = weather.rain.kinds[i] >> 1;
            if (!(pauseGet() & 1)) {
                if ((kind = weather.rain.kinds[i]) >= 4) {
                    y += (speed + 16) / (kind >> 1);
                } else {
                    y += speed + 16;
                }
                if (x > 512) {
                    x -= 512;
                }
                if (y > 240) {
                    y -= 240;
                }
                length = kind >= 4 ? kind << 1 : 6;
                setXY2(&weather.rain.drops[i], x, y, x, y + length);
            }
            setDrawTPage(&weather.rain.pages[i], dfe, dtd, page);
            AddPrim(ot, &weather.rain.pages[i]);
            AddPrim(ot, &weather.rain.drops[i]);
        }
    }
}
