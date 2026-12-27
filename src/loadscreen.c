/* The loading screen: a picture, a bar that fills up, and the next level's instructions. */

#include "tim.h"
#include "font.h"

typedef struct LoadScreen {
    unsigned char stage;   /* how far loading has come */
    unsigned char active;
    unsigned short progress; /* 0 to 600 */
} LoadScreen;

typedef struct DrawTPage {
    unsigned long tag;
    unsigned long code;
} DrawTPage;

typedef struct Sprite {
    unsigned long tag;
    unsigned char r, g, b, code;
    short x, y;
    unsigned char u, v;
    unsigned short clut;
    short w, h;
} Sprite;

/* A rectangle with a color in each corner. */
typedef struct PolyG4 {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    unsigned char r1, g1, b1, pad1;
    short x1, y1;
    unsigned char r2, g2, b2, pad2;
    short x2, y2;
    unsigned char r3, g3, b3, pad3;
    short x3, y3;
} PolyG4;

typedef struct PrimTag {
    unsigned addr : 24;
    unsigned len : 8;
    unsigned char r0, g0, b0, code;
} PrimTag;

/* Where RTA_timGetPolyFT4 puts a picture. */
typedef struct TimPlace {
    short x;
    short y;
    short w;
    short h;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char unk0B;
    unsigned char unk0C;
} TimPlace;

/* What is drawn in one frame. */
typedef struct Frame {
    short x;
    char unk02[0x6E];
    int ot[2001];          /* 0x70 */
    char prims[0x13880];   /* 0x1FB4 */
    char unk15834[0x15E0];
    char unk16E14[4];
} Frame;

#define setlen(p, l) (((PrimTag *)(p))->len = (unsigned char)(l))
#define setcode(p, c) (((PrimTag *)(p))->code = (unsigned char)(c))

#define setDrawTPage(p, dfe, dtd, page) \
    (setlen(p, 1), ((unsigned long *)(p))[1] = \
        0xE1000000 | ((dtd) ? 0x200 : 0) | ((dfe) ? 0x400 : 0) | ((page) & 0x9FF))

extern int GetTPage(int depth, int blend, int x, int y);
extern int GetClut(int x, int y);
extern void AddPrim(void *ot, void *prim);
extern void SetSprt(Sprite *sprite);
extern void SetDrawTPage(DrawTPage *prim, int dfe, int dtd, int page);
extern int VSync(int mode);
extern void ClearOTag(int *ot, int size);
extern void DrawOTag(int *ot);
extern void MoveImage(SRect *rect, int x, int y);
extern void LoadImage(Rect *rect, unsigned long *pixels);
extern void memcpy(void *dest, void *source, int size);
extern void RTA_timGetPolyFT4(Tim *tim, TimPlace *place, void *poly);
extern void RTA_inputUpdate(void);
extern int RTA_getControllerValue(int pad);
extern void LoadScreenVideoUpdate(void);
extern void RTA_clearVram(void);
extern void menuLoadTim(void);
extern int menuPalGetClutId(int id);
extern int fontDataGetHandleFromId(int id);
extern void fontDataSetClutId(int handle, int clut);
extern void MDEC_Decompress(void *data, int x, int w, int h, int y);
extern void func_8003173C(char *text, int unk1, int x, int y, int w, int h, int *ot); /* aligned left */
extern void func_800312F0(char *text, int unk1, int x, int y, int w, int h, int *ot);

extern LoadScreen loadScreenData;
extern unsigned char loadScreenInited;
extern unsigned char gLoadScreenTimLoaded;
extern unsigned char gLoadScreenPauseNeeded; /* the instructions wait for a button */
extern void *loadScreenImage;
extern void *loadScreenAcceptData;           /* the picture that says which button */
extern PolyG4 statusBar;
extern DrawTPage statusBarTp;
extern Tim D_800F76D0;
extern int D_8008DA4C;
extern Frame *D_8008DA00;
extern char *D_8008D9FC;
extern char *D_8008D9F8;
extern int D_8008DBA8;                       /* a demo is playing */
extern Sprite D_800C953C[256];
extern DrawTPage D_800CA93C[256];
extern char *D_80094BE4[];                   /* the next free space for things to draw */
extern int *D_80094BE8[];
extern struct LevelState {
    char unk00[0x1D];
    signed char nextLevel;
} *D_8008DA88;

/* The instructions. Their text is not in this file. */
extern char SavHelpText[];
extern char Sav2HelpText[];
extern char BamHelpText[];
extern char D_80089EE4[];
extern char WilHelpText[];
extern char RavHelpText[];
extern char StaHelpText[];
extern char CovHelpText[];
extern char D_80089444[];
extern char NilHelpText[];
extern char D_80089834[];
extern char D_80089888[];
extern char D_800898C8[];
extern char D_80089908[];
extern char D_80089968[];
extern char D_8008999C[];
extern char D_80089A28[];
extern char WalHelpText[];
extern char Wal2HelpText[];
extern char MonHelpText[];
extern char VinHelpText[];
extern char GriHelpText[];
extern char GulHelpText[];
extern char GeyAHelpText[];
extern char D_80089BFC[];
extern char D_80089C44[];
extern char D_80089C98[];
extern char D_80089CA8[];
extern char D_80089CD0[];
extern char D_80089D14[];
extern char D_80089D40[];
extern char D_80089D64[];

int loadScreenChunkHandler(void *data)
{
    loadScreenData.active = 0;
    loadScreenImage = data;
    loadScreenInited = 0;
    loadScreenData.stage = 0;
    return -1;
}

void initLoadScreenSystem(void)
{
    RTA_levelRegisterDataType("LOADING", loadScreenChunkHandler);
}

void renderLoadScreen(void)
{
    unsigned char i;
    unsigned short page;
    unsigned short clut;
    int dfe = 1;
    int dtd = 0;
    TimPlace place;

    if (loadScreenData.active) {
        if (D_8008DA4C) {
            i = 0;
        } else {
            i = 128;
        }
        D_8008DA4C ^= 1;
        GetTPage(1, 0, 0, 256);
        page = GetTPage(2, 0, 0, 256);
        clut = GetClut(768, 256);
        SetDrawTPage(&D_800CA93C[i], 0, 0, page);
        SetSprt(&D_800C953C[i]);
        D_800C953C[i].u = 0;
        D_800C953C[i].v = 0;
        D_800C953C[i].x = 0;
        D_800C953C[i].y = 0;
        D_800C953C[i].clut = clut;
        D_800C953C[i].w = 256;
        D_800C953C[i].h = 240;
        D_800C953C[i].r = 127;
        D_800C953C[i].g = 127;
        D_800C953C[i].b = 127;
        AddPrim(D_8008DA00->ot, &D_800C953C[i]);
        AddPrim(D_8008DA00->ot, &D_800CA93C[i]);
        i++;
        GetTPage(1, 0, 128, 256);
        page = GetTPage(2, 0, 256, 256);
        SetDrawTPage(&D_800CA93C[i], 0, 0, page);
        SetSprt(&D_800C953C[i]);
        D_800C953C[i].u = 0;
        D_800C953C[i].v = 0;
        D_800C953C[i].x = 256;
        D_800C953C[i].y = 0;
        D_800C953C[i].clut = clut;
        D_800C953C[i].w = 256;
        D_800C953C[i].h = 240;
        D_800C953C[i].r = 127;
        D_800C953C[i].g = 127;
        D_800C953C[i].b = 127;
        AddPrim(D_8008DA00->ot, &D_800C953C[i]);
        AddPrim(D_8008DA00->ot, &D_800CA93C[i]);
        switch (loadScreenData.stage) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
        case 6:
            if (loadScreenData.progress < 200) {
                loadScreenData.progress = 200;
            }
            break;
        case 7:
            if (loadScreenData.progress < 400) {
                loadScreenData.progress = 400;
            }
            break;
        case 8:
            if (loadScreenData.progress < 600) {
                loadScreenData.progress = 600;
            }
            break;
        case 9:
            break;
        }
        if (loadScreenData.progress > 600) {
            loadScreenData.progress = 600;
        }
        loadScreenData.progress++;
        setlen(&statusBar, 8);
        setcode(&statusBar, 0x38);
        statusBar.r0 = 127;
        statusBar.g0 = 127;
        statusBar.b0 = 0;
        statusBar.r1 = 127;
        statusBar.g1 = 127 - loadScreenData.progress / 5;
        statusBar.b1 = 0;
        statusBar.r2 = 127;
        statusBar.g2 = 127;
        statusBar.b2 = 0;
        statusBar.r3 = 127;
        statusBar.g3 = 127 - loadScreenData.progress / 5;
        statusBar.b3 = 0;
        statusBar.x0 = 100;
        statusBar.y0 = 190;
        statusBar.x1 = (loadScreenData.progress >> 1) + 100;
        statusBar.y1 = 190;
        statusBar.x2 = 100;
        statusBar.y2 = 200;
        statusBar.x3 = (loadScreenData.progress >> 1) + 100;
        statusBar.y3 = 200;
        setDrawTPage(&statusBarTp, dfe, dtd, 0x100);
        AddPrim(&D_8008DA00->ot[1], &statusBarTp);
        AddPrim(&D_8008DA00->ot[1], &statusBar);
        if (gLoadScreenTimLoaded == 1 && gLoadScreenPauseNeeded == 1) {
            place.unk0B = 0;
            place.unk0C = 0;
            place.x = 300;
            place.y = 200;
            place.w = 0;
            place.h = 0;
            place.r = 127;
            place.g = 127;
            place.b = 127;
            RTA_timGetPolyFT4(&D_800F76D0, &place, D_80094BE4[0]);
            AddPrim(D_80094BE8[0] + 1999, D_80094BE4[0]);
            D_80094BE4[0] += 40;
            RTA_inputUpdate();
            if (RTA_getControllerValue(0) & 0x4000) {
                gLoadScreenPauseNeeded = 0;
                RTA_inputUpdate();
            }
        }
        if (gLoadScreenTimLoaded == 0 && loadScreenData.stage == 8) {
            RTA_timGetInfo(loadScreenAcceptData, &D_800F76D0);
            RTA_timLoadImage(&D_800F76D0);
            DrawSync(0);
            LoadImage(&D_800F76D0.clutRect, D_800F76D0.clut);
            gLoadScreenTimLoaded = 1;
            DrawSync(0);
        }
    }
}

void stopLoadScreen(void)
{
    loadScreenData.active = 0;
    loadScreenData.stage = 0;
    loadScreenInited = 0;
}

void startLoadScreen(void)
{
    unsigned char i;
    unsigned short page;
    int level;
    SRect rect;

    if (loadScreenInited == 1) {
        return;
    }
    loadScreenInited = 1;
    LoadScreenVideoUpdate();
    VSync(0);
    ClearOTag(D_8008DA00->ot, 2001);
    D_80094BE8[0] = D_8008DA00->ot;
    D_80094BE4[0] = D_8008DA00->prims;
    D_8008D9FC = D_8008DA00->unk15834;
    D_8008D9F8 = D_8008DA00->unk16E14;
    RTA_clearVram();
    menuLoadTim();
    fontDataSetClutId(fontDataGetHandleFromId(0), menuPalGetClutId(35));
    MDEC_Decompress(loadScreenImage, 512, 240, 0, 256);
    DrawSync(0);
    if (D_8008DA4C) {
        i = 0;
    } else {
        i = 128;
    }
    D_8008DA4C ^= 1;
    GetTPage(1, 0, 0, 256);
    page = GetTPage(2, 0, 0, 256);
    SetDrawTPage(&D_800CA93C[i], 0, 0, page);
    SetSprt(&D_800C953C[i]);
    D_800C953C[i].u = 0;
    D_800C953C[i].v = 0;
    D_800C953C[i].x = 0;
    D_800C953C[i].y = 0;
    D_800C953C[i].clut = 0;
    D_800C953C[i].w = 256;
    D_800C953C[i].h = 240;
    D_800C953C[i].r = 127;
    D_800C953C[i].g = 127;
    D_800C953C[i].b = 127;
    AddPrim(D_8008DA00->ot, &D_800C953C[i]);
    AddPrim(D_8008DA00->ot, &D_800CA93C[i]);
    i++;
    GetTPage(1, 0, 128, 256);
    page = GetTPage(2, 0, 256, 256);
    SetDrawTPage(&D_800CA93C[i], 0, 0, page);
    SetSprt(&D_800C953C[i]);
    D_800C953C[i].u = 0;
    D_800C953C[i].v = 0;
    D_800C953C[i].x = 256;
    D_800C953C[i].y = 0;
    D_800C953C[i].clut = 0;
    D_800C953C[i].w = 256;
    D_800C953C[i].h = 240;
    D_800C953C[i].r = 127;
    D_800C953C[i].g = 127;
    D_800C953C[i].b = 127;
    AddPrim(D_8008DA00->ot, &D_800C953C[i]);
    AddPrim(D_8008DA00->ot, &D_800CA93C[i]);
    level = D_8008DA88->nextLevel;
    gLoadScreenPauseNeeded = 0;
    switch (level) {
    case 28:
    case 29:
        func_8003173C(SavHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 30:
        func_8003173C(Sav2HelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 0:
        func_8003173C(BamHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 1:
        func_8003173C(D_80089EE4, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 4:
        func_8003173C(WilHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 27:
        func_8003173C(RavHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 31:
        func_8003173C(StaHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 2:
        gLoadScreenPauseNeeded = 1;
        func_8003173C(CovHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        break;
    case 3:
        gLoadScreenPauseNeeded = 1;
        func_8003173C(D_80089444, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        break;
    case 26:
        func_8003173C(NilHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 18:
        func_8003173C(D_80089834, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 19:
        func_8003173C(D_80089888, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 20:
        func_8003173C(D_800898C8, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 21:
        func_8003173C(D_80089908, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 22:
        func_8003173C(D_80089968, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 23:
        func_8003173C(D_8008999C, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 24:
        func_8003173C(D_80089A28, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 33:
        func_8003173C(WalHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 34:
        func_8003173C(Wal2HelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 25:
        func_8003173C(MonHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 32:
        func_8003173C(VinHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 16:
        func_8003173C(GriHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 17:
        func_8003173C(GulHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 5:
        /* The text already starts with this, so it changes nothing. */
        memcpy(GeyAHelpText, "HOLE 1", 6);
        func_800312F0(GeyAHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 6:
        func_800312F0(D_80089BFC, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 7:
        func_800312F0(D_80089C44, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 8:
        func_800312F0(D_80089C98, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 9:
        func_800312F0(D_80089CA8, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 10:
        func_800312F0(D_80089CD0, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 11:
        func_800312F0(D_80089D14, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 12:
        func_800312F0(D_80089D40, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 13:
        func_800312F0(D_80089D64, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    case 14:
    case 15:
        func_8003173C(GeyAHelpText, 0, 50, 53, 400, 137, D_80094BE8[0] + 1999);
        gLoadScreenPauseNeeded = 1;
        break;
    }
    if (D_8008DBA8 == 1) {
        gLoadScreenPauseNeeded = 0;
    }
    DrawOTag(D_8008DA00->ot);
    DrawSync(0);
    VSync(1);
    ClearOTag(D_8008DA00->ot, 2001);
    D_80094BE8[0] = D_8008DA00->ot;
    D_80094BE4[0] = D_8008DA00->prims;
    D_8008D9FC = D_8008DA00->unk15834;
    D_8008D9F8 = D_8008DA00->unk16E14;
    if (D_8008DA00->x == 0) {
        rect.x = 512;
    } else {
        rect.x = 0;
    }
    rect.y = 0;
    rect.w = 512;
    rect.h = 240;
    MoveImage(&rect, 0, 256);
    DrawSync(0);
    loadScreenData.stage = 1;
    loadScreenData.progress = 0;
    gLoadScreenTimLoaded = 0;
    loadScreenData.active = 1;
}
