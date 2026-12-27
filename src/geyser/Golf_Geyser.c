/* The geyser, and the jets of steam that push the ball. */

#define ACTOR_DATA \
    int unkA4; \
    struct PartFx *fx;     /* 0xA8, its particles */

#include "level.h"

typedef struct PartFx {
    char unk00[0x20];
    short angleMin;        /* 0x20 */
    short angleMax;        /* 0x22 */
} PartFx;

extern PartFx *partfxCreate(int type, Vector *pos, int a, int b);
extern void partfxUpdate(PartFx *fx, int a);
extern int findSprite(int after, char *name);
extern char *strstr(char *text, char *part);

extern int D_8008D9B0;            /* sprite that partfxUpdate draws with, or 0 */
extern int D_8008DCD4;            /* the steam's sprite */
extern int D_8008DCD8;            /* the geyser's sprite */
extern int D_8008DCDC;            /* the geyser is erupting */

void golfGeyserInit(Actor *actor)
{
    actor->flags |= 0x20;
    actor->flags &= ~0x20000;
    actor->fx = 0;
    D_8008DCDC = 0;
    actor->fx = partfxCreate(21, &actor->pos, 0, 0);
    D_8008DCD4 = findSprite(0, "steamspr");
    D_8008DCD8 = findSprite(0, "geyserspr");
}

void golfGeyserResponse(void)
{
}

void golfGeyserAI(Actor *actor)
{
    if (D_8008DCDC) {
        D_8008D9B0 = D_8008DCD8;
        partfxUpdate(actor->fx, 0);
        D_8008D9B0 = 0;
    }
}

void golfGeyserExit(void)
{
}

/* The steam blows the way its volume's name says. */
void golfSteamInit(Actor *actor)
{
    Volume *volume;
    PartFx *fx;

    actor->flags |= 0x20;
    actor->fx = partfxCreate(5, &actor->pos, 0, 0);
    fx = actor->fx;
    for (volume = findVolume(0, 4, 0); volume; volume = findVolume(volume, 4, 0)) {
        if (strstr(volume->name, "steam") && pointInVolume(&volume->bounds, &actor->pos)) {
            if (strstr(volume->name, "west")) {
                fx->angleMin = 900;
                fx->angleMax = 1100;
            } else if (strstr(volume->name, "south")) {
                fx->angleMin = -100;
                fx->angleMax = 100;
            } else if (strstr(volume->name, "north")) {
                fx->angleMin = 1900;
                fx->angleMax = 2100;
            } else if (strstr(volume->name, "east")) {
                fx->angleMin = 3000;
                fx->angleMax = 3200;
            }
        }
    }
}

void golfSteamResponse(void)
{
}

void golfSteamAI(Actor *actor)
{
    D_8008D9B0 = D_8008DCD4;
    partfxUpdate(actor->fx, 0);
    D_8008D9B0 = 0;
}

void golfSteamExit(void)
{
}
