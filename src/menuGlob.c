/* The textures shared by the menus. */

#include "tim.h"

/* A texture as it is stored in the MENU_GDAT chunk. */
typedef struct GlobTim {
    int mode;
    Rect rect;
    int pixels;
    Rect clutRect;
    int clut;
    unsigned short page;
    unsigned char u;
    unsigned char v;
    unsigned short clutId;
    unsigned short unk22;
} GlobTim;

typedef struct MenuGlob {
    GlobTim *table;
    Tim tim;
} MenuGlob;

extern void memcpy(void *dest, void *source, int size);
extern void LoadImage(Rect *rect, unsigned long *pixels);
extern void RTA_timInitUVTPage(Tim *tim);

extern MenuGlob D_800CF994;
extern unsigned short D_800CF9C0[256]; /* the palettes' last line */
extern unsigned short D_8008DB04;      /* where that line is */

int menuGlobChunkHandlerDat(GlobTim *data)
{
    D_800CF994.table = data;
    return -2;
}

int menuGlobChunkHandlerTim(void *data)
{
    Tim tim;
    int lastLine;

    RTA_timGetInfo(data, &tim);
    lastLine = (int)tim.pixels + (tim.rect.h - 1) * (tim.rect.w * 2);
    D_8008DB04 = tim.rect.y + tim.rect.h - 1;
    memcpy(D_800CF9C0, (void *)lastLine, 512);
    LoadImage(&tim.rect, tim.pixels);
    while (DrawSync(1)) {
    }
    return 0;
}

void menuGlobModuleInit(void)
{
    RTA_levelRegisterDataType("MENU_GTIM", menuGlobChunkHandlerTim);
    RTA_levelRegisterDataType("MENU_GDAT", menuGlobChunkHandlerDat);
    RTA_memSet(&D_800CF994, 0, sizeof(D_800CF994));
}

Tim *menuGlobGetTim(int index)
{
    Tim tim;

    if (index >= 0 && index < 29) {
        D_800CF994.tim.mode = D_800CF994.table[index].mode;
        D_800CF994.tim.rect.x = D_800CF994.table[index].rect.x;
        D_800CF994.tim.rect.y = D_800CF994.table[index].rect.y;
        D_800CF994.tim.rect.w = D_800CF994.table[index].rect.w;
        D_800CF994.tim.rect.h = D_800CF994.table[index].rect.h;
        D_800CF994.tim.pixels = 0;
        D_800CF994.tim.clutRect.x = D_800CF994.table[index].clutRect.x;
        D_800CF994.tim.clutRect.y = D_800CF994.table[index].clutRect.y;
        D_800CF994.tim.clutRect.w = D_800CF994.table[index].clutRect.w;
        D_800CF994.tim.clutRect.h = D_800CF994.table[index].clutRect.h;
        D_800CF994.tim.clut = 0;
        D_800CF994.tim.page = D_800CF994.table[index].page;
        D_800CF994.tim.u = D_800CF994.table[index].u;
        D_800CF994.tim.v = D_800CF994.table[index].v;
        D_800CF994.tim.clutId = D_800CF994.table[index].clutId;
        D_800CF994.tim.unk22 = 0xFFFF;
        D_800CF994.tim.unk24 = -1;
        tim = D_800CF994.tim;
        RTA_timInitUVTPage(&tim);
    } else {
        return 0;
    }
    return &D_800CF994.tim;
}

/* Puts the palettes' last line back into video memory. */
void menuLoadTim(void)
{
    Rect rect;

    rect.x = 768;
    rect.y = D_8008DB04;
    rect.w = 256;
    rect.h = 1;
    LoadImage(&rect, (unsigned long *)D_800CF9C0);
    while (DrawSync(1)) {
    }
}
