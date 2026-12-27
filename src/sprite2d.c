/* Sprites: pictures that are drawn flat on the screen. */

#include "draw.h"

extern Tim D_800F5150[][12];  /* each sprite's frames */
extern Tim D_800F76D0;        /* the loading screen's sprite */
extern void *loadScreenAcceptData;
extern unsigned short D_8008DB64; /* the sprite that is being loaded */
extern unsigned short D_8008DB66; /* and its next frame */

int loadScreen2dChunkHandler(void *data)
{
    loadScreenAcceptData = data;
    RTA_timGetInfo(data, &D_800F76D0);
    return -1;
}

int sprite2dChunkHandler(void *data)
{
    RTA_timGetInfo(data, &D_800F5150[D_8008DB64][D_8008DB66]);
    RTA_timLoadImage(&D_800F5150[D_8008DB64][D_8008DB66]);
    D_8008DB66++;
    return -1;
}

void initSprite2dSystem(void)
{
    RTA_levelRegisterDataType("SPRITE_TIM", sprite2dChunkHandler);
    RTA_levelRegisterDataType("LOADSPRITE", loadScreen2dChunkHandler);
}

void renderSprite(Sprite *sprite)
{
    TimDraw draw;

    draw.blend = sprite->blend;
    draw.blendMode = sprite->blendMode;
    draw.x = sprite->x;
    draw.y = sprite->y;
    draw.w = 0;
    draw.h = 0;
    draw.r = sprite->r;
    draw.g = sprite->g;
    draw.b = sprite->b;
    RTA_timGetPolyFT4(&D_800F5150[sprite->tims][sprite->frame], &draw, D_80094BE4[0]);
    AddPrim(D_80094BE8[0] + 1999, D_80094BE4[0]);
    D_80094BE4[0]++;
}

/* The same, but around the sprite's middle. */
void renderParticleSprite(Sprite *sprite)
{
    TimDraw draw;
    Tim *tim;

    draw.blend = sprite->blend;
    draw.blendMode = sprite->blendMode;
    draw.x = sprite->x;
    draw.y = sprite->y;
    draw.w = 0;
    draw.h = 0;
    draw.r = sprite->r;
    draw.g = sprite->g;
    draw.b = sprite->b;
    tim = &D_800F5150[sprite->tims][sprite->frame];
    draw.x -= (short)(tim->rect.w / 2);
    draw.y -= (short)(tim->rect.h / 2);
    RTA_timGetPolyFT4(tim, &draw, D_80094BE4[0]);
    AddPrim(D_80094BE8[0] + 1999, D_80094BE4[0]);
    D_80094BE4[0]++;
}
