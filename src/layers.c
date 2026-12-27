/* The room's backdrop, and the layers that are drawn in front of it. */

#include "draw.h"

/* One entry in the room's list. size leads to the next one, and the list ends at an entry
   whose first byte is zero. */
typedef struct Layer {
    union {
        int size;
        unsigned char used;
    } u;
    unsigned short type;   /* 0x04, 3 for a layer */
    char unk06[14];
    int camera;            /* 0x14, the only one that shows it */
    int id;
    int on;                /* 0x1C */
    int depth;             /* 0x20 */
    char unk24[12];
    unsigned short count;  /* 0x30, how many tiles it has */
    char unk32[0x202];
    unsigned short x[128]; /* 0x234 */
    unsigned short y[128];
    unsigned short block[128]; /* 0x434, the tile's place in video memory */
    unsigned short clut[128];
} Layer;

typedef struct LayerColor {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char unk03;
} LayerColor;

typedef struct LevelState {
    char unk00[3];
    unsigned char camera;
} LevelState;

extern int GetTPage(int depth, int blend, int x, int y);
extern int GetClut(int x, int y);
extern void SetSprt(Sprt *sprt);
extern void SetDrawTPage(DrawTPage *prim, int dfe, int dtd, int page);
extern void lightMixSprite(void *a, LayerColor *color);
extern Layer *D_8008DA78;
extern LevelState *D_8008DA88;
extern Frame *D_8008DA00;
extern int D_8008DA4C;            /* which half of the sprites to use, they take turns */
extern int Glob_OT_Offset;
extern Sprt D_800C953C[256];
extern DrawTPage D_800CA93C[256];

void turnLayerOff(int camera, int id)
{
    Layer *layer;

    for (layer = D_8008DA78; layer->u.used; layer = (Layer *)((char *)layer + layer->u.size)) {
        if (layer->type == 3 && layer->camera == camera && layer->id == id) {
            layer->on = 0;
            break;
        }
    }
}

void turnLayerOn(int camera, int id)
{
    Layer *layer;

    for (layer = D_8008DA78; layer->u.used; layer = (Layer *)((char *)layer + layer->u.size)) {
        if (layer->type == 3 && layer->camera == camera && layer->id == id) {
            layer->on = 1;
            break;
        }
    }
}

void renderLayers(int n, LayerColor *color)
{
    Layer *layer;
    Layer *tiles;
    int i;
    int x;
    int y;
    unsigned short page;
    unsigned short clut;

    for (layer = D_8008DA78; layer->u.used; layer = (Layer *)((char *)layer + layer->u.size)) {
        if (layer->type == 3) {
            tiles = layer;
            if (layer->camera == D_8008DA88->camera && layer->on) {
            for (i = 0; i < layer->count; i++) {
                x = D_800C2C40[layer->block[i]].x;
                y = D_800C2C40[layer->block[i]].y;
                page = GetTPage(1, 0, x & 0xFF80, y & 0xFFFF00);
                clut = layer->clut[i];
                SetDrawTPage(&D_800CA93C[n], 0, 0, page);
                SetSprt(&D_800C953C[n]);
                D_800C953C[n].u = (x & 0x7F) << 1;
                D_800C953C[n].v = y;
                D_800C953C[n].x = layer->x[i];
                D_800C953C[n].y = layer->y[i];
                D_800C953C[n].clut = clut;
                D_800C953C[n].w = 32;
                D_800C953C[n].h = 32;
                D_800C953C[n].r = color->r;
                D_800C953C[n].g = color->g;
                D_800C953C[n].b = color->b;
                AddPrim(&D_8008DA00->ot[2000 - tiles->depth] + Glob_OT_Offset, &D_800C953C[n]);
                AddPrim(&D_8008DA00->ot[2000 - tiles->depth] + Glob_OT_Offset, &D_800CA93C[n]);
                n++;
            }
            }
        }
    }
}

void displayLayers(void)
{
    int n;
    unsigned short page;
    unsigned short clut;
    LayerColor color;

    if (D_8008DA4C) {
        n = 0;
    } else {
        n = 128;
    }
    D_8008DA4C ^= 1;
    lightMixSprite(0, &color);
    GetTPage(1, 0, 0, 256);
    page = GetTPage(2, 0, 0, 256);
    clut = GetClut(768, 256);
    SetDrawTPage(&D_800CA93C[n], 0, 0, page);
    SetSprt(&D_800C953C[n]);
    D_800C953C[n].u = 0;
    D_800C953C[n].v = 0;
    D_800C953C[n].x = 0;
    D_800C953C[n].y = 0;
    D_800C953C[n].clut = clut;
    D_800C953C[n].w = 256;
    D_800C953C[n].h = 240;
    D_800C953C[n].r = color.r;
    D_800C953C[n].g = color.g;
    D_800C953C[n].b = color.b;
    AddPrim(D_8008DA00->ot, &D_800C953C[n]);
    AddPrim(D_8008DA00->ot, &D_800CA93C[n]);
    n++;
    GetTPage(1, 0, 128, 256);
    page = GetTPage(2, 0, 256, 256);
    SetDrawTPage(&D_800CA93C[n], 0, 0, page);
    SetSprt(&D_800C953C[n]);
    D_800C953C[n].u = 0;
    D_800C953C[n].v = 0;
    D_800C953C[n].x = 256;
    D_800C953C[n].y = 0;
    D_800C953C[n].clut = clut;
    D_800C953C[n].w = 256;
    D_800C953C[n].h = 240;
    D_800C953C[n].r = color.r;
    D_800C953C[n].g = color.g;
    D_800C953C[n].b = color.b;
    AddPrim(D_8008DA00->ot, &D_800C953C[n]);
    AddPrim(D_8008DA00->ot, &D_800CA93C[n]);
    n++;
    renderLayers(n, &color);
}
