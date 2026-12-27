/* n_Fmv.c: plays the movies. A finished frame is shown while the next one is unpacked,
   16 (or 24) pixels at a time, straight into video memory. */
#define TIMEOUT 2000
#define DECODE_TIMEOUT 0x800000
#define VLC_SIZE 100000             /* bytes */
#define IMAGE_SIZE 11520            /* one slice: 24 x 240 pixels */
#define RING_SECTORS 32
#define PAD_CROSS 0x4000
#define PAD_START 8

/* Width in video memory: 24-bit pixels take one and a half times the room. */
#define PPW(x) (movie->is24bit ? (x) * 3 / 2 : (x))
#define BOUND(h) ((((h) - 1) / 16 + 1) * 16)

typedef struct {
    short x;
    short y;
    short w;
    short h;
} Rect;

typedef struct CdPos {
    unsigned char minute;
    unsigned char second;
    unsigned char sector;
    unsigned char track;
} CdPos;

typedef struct CdFile {
    CdPos pos;
    int size;
    char name[16];
} CdFile;

typedef struct {
    Rect disp;
    Rect screen;
    unsigned char isinter;
    unsigned char isrgb24;
    unsigned char pad[2];
} DispEnv;

typedef struct {
    char *name;
    int is24bit;
    short startFrame;
    short endFrame;
    short x;
    short y;
    short w;
    short h;
} MovieInfo;

typedef struct {
    unsigned long *vlcbuf[2];
    int vlcid;
    unsigned long *imgbuf[2];
    int imgid;
    Rect rect[2];
    int rectid;
    Rect slice;
    int isdone;
    int is24bit;
} DecEnv;

typedef struct {
    unsigned short id;
    unsigned short type;
    unsigned short secCount;
    unsigned short nSectors;
    unsigned int frameCount;
    unsigned int frameSize;
    unsigned short width;
    unsigned short height;
} StHeader;

extern int printf(char *format, ...);
extern int VSync(int mode);
extern int ResetGraph(int mode);
extern int StopCallback(void);
extern void SetDispMask(int mask);
extern int LoadImage(Rect *rect, unsigned long *data);
extern int ClearImage(Rect *rect, unsigned char r, unsigned char g, unsigned char b);
extern DispEnv *SetDefDispEnv(DispEnv *env, int x, int y, int w, int h);
extern DispEnv *PutDispEnv(DispEnv *env);
extern CdFile *CdSearchFile(CdFile *file, char *name);
extern int CdControl(unsigned char command, void *param, unsigned char *result);
extern int CdControlB(unsigned char command, void *param, unsigned char *result);
extern int CdRead2(int mode);
extern void StSetRing(unsigned long *ring, int sectors);
extern void StUnSetRing(void);
extern void StSetStream(int mode, int start, int end, void (*func1)(void), void (*func2)(void));
extern int StFreeRing(unsigned long *base);
extern int StGetNext(unsigned long **addr, StHeader **header);
extern int StGetBackloc(CdPos *pos);
extern void DecDCTReset(int mode);
extern void DecDCTvlcBuild(unsigned short *table);
extern int DecDCTvlc2(unsigned long *bs, unsigned long *buf, unsigned short *table);
extern void DecDCTin(unsigned long *buf, int mode);
extern void DecDCTout(unsigned long *buf, int size);
extern int DecDCToutCallback(void (*func)(void));
extern void SsStart(void);
extern void SsEnd(void);
extern void PSX_audioLevelInit(void);
extern void PSX_cdMasterVolumeGet(int *left, int *right);
extern void PSX_cdMasterVolumeSet(short left, short right);
extern void PSX_midiMasterVolumeGet(int *left, int *right);
extern void PSX_midiMasterVolumeSet(short left, short right);
extern void PSX_sfxMasterVolumeGet(int *left, int *right);
extern void PSX_sfxMasterVolumeSet(short left, short right);
extern int RTA_getControllerValue(int port);

extern int D_8008DA68;              /* memory shared with the level's scene */
extern int fmvIsFirst;
extern int fmvDone;
extern int fmvFirstSlice;
extern unsigned long *fmvRing;
extern unsigned long *fmvImage1;
extern unsigned long *fmvImage0;
extern unsigned long *fmvVlc1;
extern unsigned long *fmvVlc0;
extern int fmvWidth;
extern int fmvHeight;
extern unsigned short *fmvVlcTable;
extern MovieInfo movieInfo[27];
extern DecEnv fmvDec;

static void fmvKickCD(CdPos *pos);
static unsigned long *fmvGetNextFrame(DecEnv *dec, MovieInfo *movie);

/* A slice has been unpacked: start the next one and draw this one. */
static void fmvCallback(void)
{
    Rect rect;
    int id;
    int rest;

    id = fmvDec.imgid;
    rect = fmvDec.slice;
    fmvDec.imgid = fmvDec.imgid ? 0 : 1;
    rest = fmvDec.rect[fmvDec.rectid].w % fmvDec.slice.w;
    if (fmvFirstSlice && rest) {
        fmvDec.slice.x += (short)rest;
        fmvFirstSlice = 0;
    } else {
        fmvDec.slice.x += fmvDec.slice.w;
    }
    if (fmvDec.slice.x < fmvDec.rect[fmvDec.rectid].x + fmvDec.rect[fmvDec.rectid].w) {
        DecDCTout(fmvDec.imgbuf[fmvDec.imgid], fmvDec.slice.w * BOUND(fmvDec.slice.h) / 2);
    } else {
        fmvDec.isdone = 1;
        fmvFirstSlice = 1;
        fmvDec.rectid = fmvDec.rectid ? 0 : 1;
        fmvDec.slice.x = fmvDec.rect[fmvDec.rectid].x;
        fmvDec.slice.y = fmvDec.rect[fmvDec.rectid].y;
    }
    LoadImage(&rect, fmvDec.imgbuf[id]);
}

static void fmvAllocateMemory(void)
{
    fmvVlc0 = (unsigned long *)(D_8008DA68 + VLC_SIZE);
    fmvVlc1 = (unsigned long *)((int)fmvVlc0 + VLC_SIZE);
    fmvImage0 = (unsigned long *)((int)fmvVlc1 + VLC_SIZE);
    fmvImage1 = (unsigned long *)((int)fmvImage0 + IMAGE_SIZE);
    fmvRing = (unsigned long *)((int)fmvImage1 + IMAGE_SIZE);
    fmvVlcTable = (unsigned short *)((int)fmvRing + RING_SECTORS * 2048);
}

static void fmvSetDecEnviroment(DecEnv *dec, int x0, int y0, int x1, int y1, MovieInfo *movie)
{
    if (fmvIsFirst == 1) {
        dec->vlcbuf[0] = fmvVlc0;
        dec->vlcbuf[1] = fmvVlc1;
        dec->vlcid = 0;
        dec->imgbuf[0] = fmvImage0;
        dec->imgbuf[1] = fmvImage1;
        dec->imgid = 0;
        dec->rectid = 0;
        dec->isdone = 0;
        fmvIsFirst = 0;
    }
    dec->rect[0].x = x0;
    dec->rect[0].y = y0;
    dec->rect[1].x = x1;
    dec->rect[1].y = y1;
    dec->slice.w = movie->is24bit ? 24 : 16;
    dec->is24bit = movie->is24bit;
    if (dec->rectid == 0) {
        dec->slice.x = x0;
        dec->slice.y = y0;
    } else {
        dec->slice.x = x1;
        dec->slice.y = y1;
    }
}

static void fmvInitStreaming(CdPos *pos, void (*callback)(void), MovieInfo *movie)
{
    DecDCTReset(0);
    DecDCToutCallback(callback);
    StSetRing(fmvRing, RING_SECTORS);
    StSetStream(movie->is24bit, movie->startFrame, -1, 0, 0);
    fmvKickCD(pos);
}

static void fmvKickCD(CdPos *pos)
{
    unsigned char mode = 0x80;      /* double speed */

    do {
        while (!CdControl(2, pos, 0)) {
        }
        while (!CdControl(14, &mode, 0)) {
        }
        VSync(3);
    } while (!CdRead2(0x1E0));
}

static int fmvDecodeFrame(DecEnv *dec, MovieInfo *movie)
{
    int tries = TIMEOUT;
    unsigned long *frame;

    while (!(frame = fmvGetNextFrame(dec, movie))) {
        if (--tries == 0) {
            return -1;
        }
    }
    dec->vlcid = dec->vlcid ? 0 : 1;
    DecDCTvlc2(frame, dec->vlcbuf[dec->vlcid], fmvVlcTable);
    StFreeRing(frame);
    return 0;
}

static void fmvDecodeSync(DecEnv *dec)
{
    volatile int tries = DECODE_TIMEOUT;

    while (!dec->isdone) {
        if (--tries == 0) {
            printf("time out in decoding !\n");
            dec->isdone = 1;
            dec->rectid = dec->rectid ? 0 : 1;
            dec->slice.x = dec->rect[dec->rectid].x;
            dec->slice.y = dec->rect[dec->rectid].y;
        }
    }
    dec->isdone = 0;
}

static void fmvDeallocateMemory(void)
{
    fmvVlc0 = 0;
    fmvVlc1 = 0;
    fmvImage0 = 0;
    fmvImage1 = 0;
    fmvRing = 0;
    fmvVlcTable = 0;
}

static unsigned long *fmvGetNextFrame(DecEnv *dec, MovieInfo *movie)
{
    unsigned long *frame;
    StHeader *header;
    Rect rect;
    int tries = TIMEOUT;

    while (StGetNext(&frame, &header)) {
        if (--tries == 0) {
            return 0;
        }
    }
    if (header->frameCount >= movie->endFrame) {
        fmvDone = 1;
    }
    if (fmvWidth != header->width || fmvHeight != header->height) {
        rect.x = 0;
        rect.y = 0;
        rect.w = PPW(movie->w);
        rect.h = movie->h * 2;
        ClearImage(&rect, 0, 0, 0);
        fmvWidth = header->width;
        fmvHeight = header->height;
    }
    dec->rect[0].w = dec->rect[1].w = PPW(fmvWidth);
    dec->rect[0].h = dec->rect[1].h = fmvHeight;
    dec->slice.h = fmvHeight;
    return frame;
}

/* Cross or Start fades the sound out over four frames and ends the movie. */
int RTA_fmvPlayMovie(int number)
{
    MovieInfo *movie = &movieInfo[number];
    DispEnv disp;
    CdFile file;
    Rect rect;
    CdPos pos;
    short cdVolume;
    short midiVolume;
    short sfxVolume;
    short volume;
    int fade;
    short step;
    int buttons;
    int frame;
    int id;

    PSX_audioLevelInit();
    PSX_cdMasterVolumeGet((int *)&cdVolume, (int *)&cdVolume);
    PSX_midiMasterVolumeGet((int *)&midiVolume, (int *)&midiVolume);
    PSX_sfxMasterVolumeGet((int *)&sfxVolume, (int *)&sfxVolume);
    PSX_midiMasterVolumeSet(0, 0);
    PSX_sfxMasterVolumeSet(0, 0);
    SsEnd();
    fmvFirstSlice = 1;
    fade = -1;
    if (!CdSearchFile(&file, movie->name)) {
        printf("File %s not found!\n", movie->name);
        ResetGraph(3);
        StopCallback();
        return 0;
    }
    fmvAllocateMemory();
    fmvSetDecEnviroment(&fmvDec, PPW(movie->x), movie->y, PPW(movie->x + movie->w), movie->y, movie);
    fmvInitStreaming(&file.pos, fmvCallback, movie);
    DecDCTvlcBuild(fmvVlcTable);
    while (fmvDecodeFrame(&fmvDec, movie) == -1) {
        pos = file.pos;
        fmvKickCD(&pos);
    }
    fmvDone = 0;
    SetDispMask(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = PPW(movie->w);
    rect.h = movie->h * 2;
    ClearImage(&rect, 0, 0, 0);
    for (;;) {
        DecDCTin(fmvDec.vlcbuf[fmvDec.vlcid], movie->is24bit ? 3 : 2);
        DecDCTout(fmvDec.imgbuf[fmvDec.imgid], fmvDec.slice.w * BOUND(fmvDec.slice.h) / 2);
        while (fmvDecodeFrame(&fmvDec, movie) == -1) {
            frame = StGetBackloc(&pos);
            printf("time out in fmvGetNextFrame() %d\n", frame);
            if (frame > movie->endFrame || frame <= 0) {
                pos = file.pos;
            }
            fmvKickCD(&pos);
        }
        fmvDecodeSync(&fmvDec);
        VSync(0);
        id = fmvDec.rectid ? 0 : 1;
        SetDefDispEnv(&disp, fmvDec.rect[id].x - PPW(movie->x), fmvDec.rect[id].y - movie->y,
                      PPW(movie->w), movie->h);
        if (movie->is24bit) {
            disp.isrgb24 = movie->is24bit;
            disp.disp.w = disp.disp.w * 2 / 3;
        }
        PutDispEnv(&disp);
        SetDispMask(1);
        if (fmvDone == 1) {
            break;
        }
        if (fade == -1) {
            buttons = RTA_getControllerValue(0);
        } else {
            buttons = 0;
        }
        if ((buttons & PAD_CROSS) || (buttons & PAD_START)) {
            fade = 4;
            PSX_cdMasterVolumeGet((int *)&cdVolume, (int *)&cdVolume);
            step = cdVolume / 4;
        }
        if (fade > 0) {
            fade--;
            if (fade == 0) {
                fmvDone = 1;
                break;
            }
            PSX_cdMasterVolumeGet((int *)&volume, (int *)&volume);
            volume -= step;
            PSX_cdMasterVolumeSet(volume, volume);
        }
    }
    PSX_cdMasterVolumeSet(0, 0);
    DecDCToutCallback(0);
    StUnSetRing();
    CdControlB(9, 0, 0);
    fmvDeallocateMemory();
    VSync(3);
    PSX_cdMasterVolumeSet(cdVolume, cdVolume);
    PSX_midiMasterVolumeSet(midiVolume, midiVolume);
    PSX_sfxMasterVolumeSet(sfxVolume, sfxVolume);
    SsStart();
    return 1;
}
