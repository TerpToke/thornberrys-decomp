/* Sets up the screen, and shows each frame once it has been drawn. */

#include "draw.h"

typedef struct LoadScreenFlags {
    unsigned char stage;
    unsigned char active;
} LoadScreenFlags;

typedef struct LevelState {
    char unk00[0x18];
    int flags;
} LevelState;

extern void ClearImage(Rect *rect, int r, int g, int b);
extern int DrawSync(int mode);
extern int VSync(int mode);
extern int VSyncCallback(void (*callback)(void));
extern int ResetGraph(int mode);
extern int SetGraphDebug(int level);
extern void SetDispMask(int on);
extern void InitGeom(void);
extern void SetGeomScreen(int distance);
extern void SetGeomOffset(int x, int y);
extern DrawEnv *SetDefDrawEnv(DrawEnv *env, int x, int y, int w, int h);
extern DispEnv *SetDefDispEnv(DispEnv *env, int x, int y, int w, int h);
extern DrawEnv *PutDrawEnv(DrawEnv *env);
extern DispEnv *PutDispEnv(DispEnv *env);
extern void SetPolyFT4(PolyFT4 *poly);
extern void SetTile(Tile *tile);
extern void SetLineG2(LineG2 *line);
extern int *ClearOTag(int *ot, int count);
extern void DrawOTag(int *ot);
extern int SetRCnt(unsigned int spec, unsigned short target, int mode);
extern int StartRCnt(unsigned int spec);
extern void renderLoadScreen(void);
void LoadScreenVideoUpdate(void);
void enableVblank(void);

extern LoadScreenFlags loadScreenData;
extern LevelState *D_8008DA88;
extern Frame D_80094BEC[2];       /* one is drawn while the other is shown */
extern PolyFT4 *D_8008D9EC;       /* where this frame's polygons start */
extern int D_8008D9F0;
extern int D_8008D9F4;
extern LineG2 *D_8008D9F8;
extern Tile *D_8008D9FC;
extern Frame *D_8008DA00;         /* the one to draw into */
extern int D_8008DA04;            /* goes up by one each time the TV starts a new picture */

#define setBackground(env) \
    ((env)->clear = 1, (env)->r = 0, (env)->g = 0, (env)->b = 0)

#define swapFrames(length) \
    D_8008DA00 = D_8008DA00 == &D_80094BEC[0] ? &D_80094BEC[1] : &D_80094BEC[0]; \
    ClearOTag(D_8008DA00->ot, length); \
    D_80094BE8[0] = D_8008DA00->ot; \
    D_80094BE4[0] = D_8008D9EC = D_8008DA00->polys; \
    D_8008D9FC = D_8008DA00->tiles; \
    D_8008D9F8 = D_8008DA00->lines

/* Blacks out all of video memory. It takes three goes, because one can't cover the last
   column and row. */
void RTA_clearVram(void)
{
    Rect rect;

    rect.x = 0;
    rect.y = 0;
    rect.w = 1024;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    rect.x = 1023;
    rect.y = 0;
    rect.w = 1;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    rect.x = 0;
    rect.y = 511;
    rect.w = 1024;
    rect.h = 1;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
}

void vBlankHandler(void)
{
    D_8008DA04++;
    if (loadScreenData.stage && loadScreenData.active == 1) {
        renderLoadScreen();
        LoadScreenVideoUpdate();
    }
}

void RTA_videoInitModule(void)
{
    unsigned int i, j;

    ResetGraph(0);
    SetGraphDebug(0);
    InitGeom();
    SetGeomScreen(440);
    SetGeomOffset(256, 120);
    SetDefDrawEnv(&D_80094BEC[0].draw, 0, 0, 512, 240);
    SetDefDrawEnv(&D_80094BEC[1].draw, 512, 0, 512, 240);
    SetDefDispEnv(&D_80094BEC[0].disp, 512, 0, 512, 240);
    SetDefDispEnv(&D_80094BEC[1].disp, 0, 0, 512, 240);
    setBackground(&D_80094BEC[0].draw);
    setBackground(&D_80094BEC[1].draw);
    RTA_clearVram();
    SetDispMask(1);
    VSyncCallback(vBlankHandler);
    enableVblank();
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2000; j++) {
            SetPolyFT4(&D_80094BEC[i].polys[j]);
            D_80094BEC[i].polys[j].r0 = 80;
            D_80094BEC[i].polys[j].g0 = 80;
            D_80094BEC[i].polys[j].b0 = 80;
        }
        for (j = 0; j < 350; j++) {
            SetTile(&D_80094BEC[i].tiles[j]);
            D_80094BEC[i].tiles[j].w = 3;
            D_80094BEC[i].tiles[j].h = 2;
        }
        for (j = 0; j < 1; j++) {
            SetLineG2(&D_80094BEC[i].lines[j]);
            D_80094BEC[i].lines[j].r0 = 128;
            D_80094BEC[i].lines[j].g0 = 128;
            D_80094BEC[i].lines[j].b0 = 128;
            D_80094BEC[i].lines[j].r1 = 128;
            D_80094BEC[i].lines[j].g1 = 128;
            D_80094BEC[i].lines[j].b1 = 128;
        }
    }
    swapFrames(2000);
}

/* Counts the lines of the TV picture, with an interrupt after each picture. */
void enableVblank(void)
{
    SetRCnt(0xF2000003, 1, 0x1000);
    StartRCnt(0xF2000003);
}

/* 0 is for the game: 512 dots wide, with two frames that take turns. 1 and 2 are for movies:
   320 dots wide, with one frame below the other. */
void RTA_setVideoMode(int mode)
{
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    switch (mode) {
    case 0:
        SetDefDrawEnv(&D_80094BEC[0].draw, 0, 0, 512, 240);
        SetDefDrawEnv(&D_80094BEC[1].draw, 512, 0, 512, 240);
        SetDefDispEnv(&D_80094BEC[0].disp, 512, 0, 512, 240);
        SetDefDispEnv(&D_80094BEC[1].disp, 0, 0, 512, 240);
        setBackground(&D_80094BEC[0].draw);
        setBackground(&D_80094BEC[1].draw);
        RTA_clearVram();
        break;
    case 1:
    case 2:
        SetDefDrawEnv(&D_80094BEC[0].draw, 0, 0, 320, 240);
        SetDefDrawEnv(&D_80094BEC[1].draw, 0, 240, 320, 240);
        SetDefDispEnv(&D_80094BEC[0].disp, 0, 240, 320, 240);
        SetDefDispEnv(&D_80094BEC[1].disp, 0, 0, 320, 240);
        setBackground(&D_80094BEC[0].draw);
        setBackground(&D_80094BEC[1].draw);
        RTA_clearVram();
        break;
    }
    SetDispMask(1);
}

/* Shows the frame that has just been drawn, and starts the next one. */
void RTA_videoUpdate(void)
{
    if (loadScreenData.stage && loadScreenData.active == 1) {
        return;
    }
    DrawSync(0);
    VSync(2);
    PutDispEnv(&D_8008DA00->disp);
    PutDrawEnv(&D_8008DA00->draw);
    DrawOTag(D_8008DA00->ot);
    if (D_8008DA88->flags & 3) {
        D_8008D9F0 = 1;
    } else if (D_8008D9F0 > 0) {
        D_8008D9F0--;
    } else {
        swapFrames(2001);
    }
}

/* The same for the loading screen, which runs while the disc is being read. */
void LoadScreenVideoUpdate(void)
{
    DrawSync(0);
    VSync(1);
    PutDispEnv(&D_8008DA00->disp);
    PutDrawEnv(&D_8008DA00->draw);
    DrawOTag(D_8008DA00->ot);
    if (D_8008D9F4 > 0) {
        D_8008D9F4--;
    } else {
        swapFrames(2001);
    }
}
