/* Changing rooms: loading a room's data, showing its backdrop and layers, the movies between
   rooms, and the password. D_8008DA88, the state of the game, belongs to this file.

   The developers' map has one more function here that the finished game does not:
   setScenarioDir. */

#define ACTOR_DATA \
    int textures;          /* 0xA4 */

#include "level.h"

/* One entry in a room's data. size leads to the next one, and the list ends at an entry whose
   first byte is zero. */
typedef struct Item {
    union {
        int size;
        unsigned char used;
    } u;
    unsigned short type;   /* 0x04 */
    char unk06[2];
    char unk08[0x18];
    unsigned short unk20;
    char unk22[0x16];
    int sprite;            /* 0x38, a sprite's file */
    char unk3C[0xC];
    unsigned short unk48;
} Item;

enum {
    ITEM_CAMERA = 2,
    ITEM_LAYER = 3,
    ITEM_ACTOR = 5,
    ITEM_BACKDROP = 6,
    ITEM_SPRITE = 16
};

typedef struct Backdrop {
    char unk00[8];
    int camera;            /* 0x08 */
    unsigned int picture;  /* 0x0C, where it is in the room's data */
    char unk10[8];
    char palette[512];     /* 0x18 */
} Backdrop;

typedef struct Camera {
    char unk00[8];
    Vector pos;            /* 0x08 */
    char unk14[8];
    int id;                /* 0x1C */
} Camera;

/* A part of the backdrop that can be in front of the actors, cut into tiles. */
typedef struct Layer {
    char unk00[8];
    Vector pos;            /* 0x08 */
    int camera;            /* 0x14 */
    char unk18[8];
    int depth;             /* 0x20 */
    char unk24[0xC];
    unsigned short tileCount; /* 0x30 */
    int tiles[256];        /* 0x34 */
    unsigned short vram[128];  /* 0x434 */
    unsigned short clut[128];  /* 0x534 */
} Layer;

typedef struct Room {
    int unk00;
    int file;              /* 0x04 */
    char *name;
    signed char scenario;  /* 0x0C */
    void (*init)(void);    /* 0x10 */
} Room;

typedef struct WDLHeader {
    unsigned int count;
    char unk04[12];
} WDLHeader;

typedef struct Chunk {
    char type[12];
    unsigned int size;
} Chunk;

typedef struct AsyncTask {
    char unk00[0x14];
    int dest;              /* 0x14 */
    int file;              /* 0x18 */
} AsyncTask;

typedef struct MemoryData {
    int unk00;             /* nothing sets this */
    int sceneFree;         /* 0x04 */
    int unk08;
    int unk0C;
    int unk10;
    int programEnd;        /* 0x14 */
    unsigned int start;    /* 0x18 */
    int unk1C;
    int end;               /* 0x20 */
    int unk24;
    int unk28;             /* or this */
} MemoryData;

typedef struct VramBlock {
    unsigned short x;
    unsigned short y;
    char unk04[14];
} VramBlock;

typedef struct Rect {
    short x;
    short y;
    short w;
    short h;
} Rect;

typedef struct TexLayer {
    int x;
    int y;
} TexLayer;

extern int D_8008D7E4[2];
extern int D_8008D804[2];
extern int D_8008D994;
extern int D_8008D998;
extern MemoryData D_800CB13C;         /* memoryData in the map */
extern unsigned short D_800CB168[150]; /* gLayerIDs */
extern TexLayer D_800CB294;           /* texLayer */
extern LevelState D_800CB29C;         /* PERMDATA_ADDRESS */
extern unsigned char D_800CBA6C[40];  /* which characters are loaded */
extern unsigned short D_800CBA94[40];
extern int D_8008DA68;                /* sceneStorage: address of the room's data */
extern int D_8008DA6C;                /* forceLogos: play the logos again */
extern int D_8008DA70;                /* sceneStorageSize */
extern int D_8008DA74;                /* endOfScene */
extern Item *D_8008DA78;              /* roomBuffer */
extern int D_8008DA7C;                /* gLayerPalID */
extern unsigned int D_8008DA80;       /* gNumLayerIDs */
extern int D_8008DA84;                /* gLayerClutID */
extern int D_8008DA8C;
extern unsigned short D_8008DA90;     /* introMoviePlayed */
extern unsigned short D_8008DA40;
extern unsigned short D_8008DAAC;
extern int D_8008DAB0;
extern int D_80094BE0;
extern unsigned short D_8008DB64;
extern unsigned short D_8008DB66;
extern int D_8008DB14;
extern char D_8008D9A4;
extern char D_8008D9A5;
extern char D_800C893A[8];
extern char D_8008D8D0;
extern volatile unsigned char D_8008DB92;
extern int D_8008DBA8;                /* a demo is playing */
extern short D_8008DDAC;              /* every chapter is done */
extern short D_8008DDB0;              /* the ending has been seen */
extern RoomColor D_800621F4[];
extern Room D_8006176C[46];
extern VramBlock D_800C2C4E[];
extern char D_800D3D08[8192];         /* for unpacking */
extern signed char D_8006175C[7];     /* roomToPassId1: the last room of each chapter */
extern signed char D_80061764[7];     /* roomToPassId2 */
extern unsigned char D_8008DA58;      /* finished chapters, one bit each, and a parity bit */
extern unsigned char D_8008DA59;
extern signed char D_8008DB80[4];     /* the password */

extern void *memset(void *dest, int value, int size);
extern int RTA_memAlloc2(int size);
extern void RTA_memFree2(int data);
extern double sqrt(double x);
extern int func_80014C34(int width, int height, int depth, int *a); /* finds room in video memory */
extern void RTA_freeVram(unsigned short block);
extern void RTA_initVram(int a);
extern void RTA_colorFreePaletteVRAM(void);
extern void RTA_colorAllocPaletteVRAM(void);
extern void RTA_colorRemovePalette(int palette);
extern int RTA_colorRequestPalette(int depth);
extern int RTA_colorGetClutId(unsigned short palette);
extern void RTA_colorLoadPalette(int palette, int count, void *colors);
extern void MDEC_Decompress(int data, int width, int height, int a, int b);
extern void func_8001BF68(int source, void *dest, int *size);
extern int LoadImage(Rect *rect, unsigned long *data);
extern int DrawSync(int mode);
extern int fileOpenBaf(int file);
extern int fileGetlength(int file);
extern int fileRead(int dest, int size, int file);
extern int fileClose(int file);
extern int asyncOpenBaf(int file);
extern int asyncGetLength(int file);
extern void asyncClose(int file);
extern void RTA_bgloadRequest(int file, int a, unsigned int sectors, int dest, int dest2,
                              int file2, void (*callback)(AsyncTask *task));
extern int RTA_levelExecuteChunkHandler(Chunk *chunk, void *data);
extern void initChar(Actor *actor);
extern void purgeAllChars(void);
extern void killChars(void);
extern void initPolyfloor(void);
extern void initAllVolumes(void);
extern void setRoomCam(int camera);
extern void audioStart(int room);
extern void RTA_setVideoMode(int mode);
extern void RTA_fmvPlayMovie(int movie);
extern void demoRestartTimer(void);
extern void RTA_shockStopVibrate(int player);
extern void func_80017774(void);
extern void func_8002A584(void);
extern int fontDataGetHandleFromId(int id);
extern void fontDataSetClutId(int handle, int clut);
extern int menuPalGetClutId(int id);
extern void startLoadScreen(void);
extern void stopLoadScreen(void);
extern void fontTaskModuleInit(void);
extern void fontTaskModuleFree(void);
extern void fontTaskModuleFreeFromVRAM(void);
extern void RTA_max3dLevelInit(void);
extern void menuLoadTim(void);

void freeCurrentLayers(void);
int WWW_levelLoadWDL(int offset);
void playWinRoomMovie(int room);
void playRoomMovie(int room);

/* The memory between the program and the levels' own code, at 0x801F6000, is for loading. */
void InitMemory(void)
{
    D_8008D998 = (D_8008D7E4[0] & ~15) + 16;
    D_8008D994 = 0x801F6000 - D_8008D998;
    D_800CB13C.programEnd = D_8008D7E4[0];
    D_800CB13C.start = D_8008D998;
    D_800CB13C.unk1C = D_8008D804[0];
    D_800CB13C.end = D_8008D998 + D_8008D994;
    D_8008DA70 = D_8008D994 - 95000;
}

void roomMemCheck(void)
{
}

void examineMemoryUsage(void)
{
    D_800CB13C.unk10 = D_800CB13C.programEnd - 0x80000000;
    D_800CB13C.unk08 = D_800CB13C.start - D_800CB13C.unk28;
    D_800CB13C.unk0C = D_800CB13C.unk28 - D_8008DA68;
    D_800CB13C.sceneFree = D_800CB13C.end - D_800CB13C.start - D_800CB13C.unk00;
}

void freeCurrentLayers(void)
{
    unsigned int i;

    for (i = 0; i < D_8008DA80; i++) {
        if (D_800CB168[i]) {
            RTA_freeVram(D_800CB168[i]);
        }
    }
    if (D_8008DA7C) {
        RTA_colorRemovePalette(D_8008DA7C);
    }
    D_8008DA7C = 0;
    D_8008DA80 = 0;
}

/* Loads a layer's tiles, 32 by 32 pixels each, into video memory. */
void newTransferLayer(Layer *layer, int *count)
{
    Rect rect;
    int size;
    int unused[2];
    int i;
    int block;

    for (i = 0; i < layer->tileCount; i++, (*count)++) {
        block = func_80014C34(32, 32, 8, unused);
        D_800CB168[D_8008DA80++] = block;
        rect.x = D_800C2C4E[block].x;
        rect.y = D_800C2C4E[block].y;
        rect.w = 16;
        rect.h = 32;
        layer->vram[i] = block;
        layer->clut[i] = D_8008DA84;
        func_8001BF68(layer->tiles[i] + D_8008DA68, D_800D3D08, &size);
        LoadImage(&rect, (unsigned long *)D_800D3D08);
        DrawSync(0);
    }
}

void transferBackdrop(Backdrop *backdrop)
{
    MDEC_Decompress(backdrop->picture + D_8008DA68, 512, 240, 0, 256);
    D_8008DA7C = RTA_colorRequestPalette(8);
    D_8008DA84 = RTA_colorGetClutId(D_8008DA7C);
    RTA_colorLoadPalette(D_8008DA7C, 256, (void *)backdrop->palette);
}

/* Reads the room's data. */
int TempfetchRTB(void)
{
    int name;
    int dest;
    int file;
    int length;

    name = D_8006176C[D_8008DA88->level].file;
    dest = D_8008DA68 + D_8008DA74;
    file = fileOpenBaf(name);
    if (file == -1) {
        return 0;
    }
    length = fileGetlength(file);
    if (length == 0) {
        return 0;
    }
    fileRead(dest, length, file);
    fileClose(file);
    *(char *)(dest + length + 1) = 0;
    return dest;
}

void TempfetchRtbAsyncCallback(AsyncTask *task)
{
    int file;
    int dest;
    int length;

    file = task->file;
    dest = task->dest;
    length = asyncGetLength(file);
    asyncClose(file);
    *(char *)(dest + length + 1) = 0;
    D_8008DA88->unk18 &= ~3;
    D_8008DA88->unk18 |= 3;
}

/* The same, but the game goes on while it is read. */
void TempfetchRtbAsyncStart(int name)
{
    int dest;
    int file;
    unsigned int sectors;

    dest = D_8008DA68 + D_8008DA74;
    file = asyncOpenBaf(name);
    sectors = asyncGetLength(file);
    sectors = (sectors + 2047) / 2048;
    RTA_bgloadRequest(file, 0, sectors, dest, dest, file,
                      TempfetchRtbAsyncCallback);
}

/* Sets up the room's actors. Each kind of character is only loaded once. */
void initAllChars(void)
{
    Item *item;
    Actor *actor;

    D_8008DAAC = 0;
    D_8008DA8C = 0;
    for (item = D_8008DA78; item->u.used; item = (Item *)((char *)item + item->u.size)) {
        if (item->type == ITEM_ACTOR) {
            actor = (Actor *)item;
            if (D_800CBA6C[actor->unk08] == 0) {
                D_800CBA6C[actor->unk08] = 1;
                WWW_levelLoadWDL(*(int *)actor->unk28);
                D_800CBA94[actor->unk08] = D_8008DA40;
                D_8008DA40++;
                actor->textures = D_8008DA8C;
            } else {
                actor->textures = 0;
            }
            initChar(actor);
        }
    }
}

/* Goes through a level file that is part of the room's data. */
int WWW_levelLoadWDL(int offset)
{
    char *data;
    char *start;
    WDLHeader *header;
    Chunk *chunks;
    unsigned int i;

    data = (char *)offset;
    data += D_8008DA68;
    header = (WDLHeader *)data;
    data += sizeof(WDLHeader);
    chunks = (Chunk *)data;
    data += header->count * sizeof(Chunk);
    for (i = 0; i < header->count; i++) {
        start = data;
        data += chunks[i].size;
        RTA_levelExecuteChunkHandler(&chunks[i], start);
    }
    return 1;
}

void initAllSprites2D(void)
{
    Item *item;

    D_8008DB64 = 0;
    D_8008DB66 = 0;
    for (item = D_8008DA78; item->u.used; item = (Item *)((char *)item + item->u.size)) {
        if (item->type == ITEM_SPRITE) {
            WWW_levelLoadWDL(item->sprite);
            item->unk48 = D_8008DB64;
            D_8008DB64++;
            item->unk20 = D_8008DB66;
            D_8008DB66 = 0;
        }
    }
}

/* Shows and hides the actors that are only there for one camera. */
void charsOnOff(void)
{
    Item *item;

    for (item = D_8008DA78; item->u.used; item = (Item *)((char *)item + item->u.size)) {
        if (item->type == ITEM_ACTOR && ((Actor *)item)->flags & 0x100000) {
            if (((Actor *)item)->unk40 != D_8008DA88->unk03) {
                ((Actor *)item)->unk42 = 0;
            } else {
                ((Actor *)item)->unk42 = 1;
            }
        }
    }
}

/* Loads what a camera sees. A layer's depth is its distance from the camera. */
void transferCurrentLayers(int camera)
{
    int count;
    Item *item;
    Camera *from;
    Backdrop *backdrop;
    Item *other;
    Layer *layer;
    float x;
    float y;
    float z;

    from = 0;
    freeCurrentLayers();
    item = D_8008DA78;
    D_800CB294.x = 768;
    D_800CB294.y = 257;
    count = 0;
    for (; item->u.used; item = (Item *)((char *)item + item->u.size)) {
        if (item->type == ITEM_CAMERA) {
            from = (Camera *)item;
            if (from->id == camera) {
                break;
            }
        }
    }
    if (from) {
        for (item = D_8008DA78; item->u.used; item = (Item *)((char *)item + item->u.size)) {
            if (item->type == ITEM_BACKDROP) {
                backdrop = (Backdrop *)item;
                if (backdrop->camera != camera) {
                    continue;
                }
                transferBackdrop(backdrop);
                for (other = D_8008DA78; other->u.used;
                     other = (Item *)((char *)other + other->u.size)) {
                    if (other->type == ITEM_LAYER) {
                        layer = (Layer *)other;
                        if (layer->camera == camera) {
                            x = layer->pos.x - from->pos.x;
                            y = layer->pos.y - from->pos.y;
                            z = layer->pos.z - from->pos.z;
                            layer->depth = (int)sqrt(x * x + y * y + z * z) >> 2;
                            newTransferLayer(layer, &count);
                        }
                    }
                }
            }
        }
    }
}

void purgeRoomMemory(void)
{
    int i;

    freeCurrentLayers();
    RTA_colorFreePaletteVRAM();
    RTA_initVram(1);
    RTA_colorAllocPaletteVRAM();
    for (i = 0; i < 40; i++) {
        if (D_800CBA6C[i] == 1) {
            D_800CBA6C[i] = 0;
        }
    }
    D_8008DA74 = 0;
}

void initGameStatus(int scenario, int camera)
{
    D_8008DA88 = &D_800CB29C;
    memset(D_8008DA88, 0, sizeof(LevelState));
    D_8008DA88->unk02 = scenario;
    D_8008DA88->unk03 = camera;
}

void setGameRoom(int room)
{
    D_8008DA88->level = room;
    D_8008DA88->unk04 = 0;
    D_80094BE0 = 0;
    D_8008DAB0 = 300;
}

void playIntroMovies(void)
{
    RTA_setVideoMode(1);
    RTA_fmvPlayMovie(0);
    RTA_fmvPlayMovie(1);
    RTA_fmvPlayMovie(3);
    RTA_fmvPlayMovie(2);
    RTA_fmvPlayMovie(4);
    RTA_setVideoMode(0);
}

/* Loads the first room when the game starts. */
void ScenarioInit(int room, int camera)
{
    int scenario;

    scenario = D_8006176C[room].scenario;
    purgeRoomMemory();
    D_8008D9A4 = 0;
    D_8008D9A5 = 0;
    initGameStatus(scenario, camera);
    D_8008DA74 = 0;
    if (D_8008DA68) {
        RTA_memFree2(D_8008DA68);
    }
    D_8008DA88->room = &D_8006176C[room];
    D_8008DA88->color = D_800621F4[0];
    audioStart(room);
    D_800C893A[0] = 2;
    D_8008DA68 = RTA_memAlloc2(D_8008DA70);
    setGameRoom(room);
    TempfetchRTB();
    D_8008DA78 = (Item *)D_8008DA68;
    setRoomCam(D_8008DA88->unk03);
    purgeAllChars();
    initAllSprites2D();
    initPolyfloor();
    initAllVolumes();
    initAllChars();
    if (D_8008DA88->room->init) {
        D_8008DA88->room->init();
    }
    roomMemCheck();
}

/* Changes rooms. roomSwitch asks for it by setting the low bits of unk18 to 1. They are 2 while
   the new room is read, and 3 when it has been. */
void switchRoom(void)
{
    if ((D_8008DA88->unk18 & 3) == 1) {
        killChars();
        RTA_shockStopVibrate(0);
        RTA_shockStopVibrate(1);
        func_80017774();
        func_8002A584();
        D_8008DA88->color = D_800621F4[0];
        /* The ending is the title room seen from its camera 2. */
        if (D_8008DDAC && D_8008DDB0 == 0) {
            D_8008DDB0 = 1;
            D_8008DA88->nextLevel = 35;
            D_8008DA88->unk1C = 2;
        }
        if (D_8008DA88->unk04) {
            playWinRoomMovie(D_8008DA88->level);
        }
        playRoomMovie(D_8008DA88->nextLevel);
        fontDataSetClutId(fontDataGetHandleFromId(0), menuPalGetClutId(35));
        startLoadScreen();
        fontTaskModuleFree();
        fontTaskModuleFreeFromVRAM();
        if (D_8008DA68) {
            RTA_memFree2(D_8008DA68);
        }
        purgeRoomMemory();
        RTA_max3dLevelInit();
        fontTaskModuleInit();
        setGameRoom(D_8008DA88->nextLevel);
        D_8008DA88->unk03 = D_8008DA88->unk1C;
        D_8008DA88->room = &D_8006176C[D_8008DA88->level];
        audioStart(D_8008DA88->level);
        D_8008DA68 = RTA_memAlloc2(D_8008DA70);
        fontDataSetClutId(fontDataGetHandleFromId(0), menuPalGetClutId(35));
        D_8008DA88->unk18 &= ~3;
        D_8008DA88->unk18 |= 2;
        TempfetchRtbAsyncStart(D_8006176C[D_8008DA88->level].file);
    }
    if ((D_8008DA88->unk18 & 3) == 3) {
        D_8008D8D0 = 8;
        while (D_8008DB92 == 1) {
        }
        stopLoadScreen();
        D_8008DB14 = 0;
        D_8008DA78 = (Item *)D_8008DA68;
        setRoomCam(D_8008DA88->unk03);
        menuLoadTim();
        purgeAllChars();
        roomMemCheck();
        initAllSprites2D();
        initPolyfloor();
        initAllVolumes();
        initAllChars();
        if (D_8008DA88->room->init) {
            D_8008DA88->room->init();
        }
        D_8008DA88->unk18 &= ~3;
    }
}

/* The movie for finishing a room. */
void playWinRoomMovie(int room)
{
    RTA_setVideoMode(1);
    switch (room) {
    case 24:
        RTA_fmvPlayMovie(12);
        break;
    case 1:
        RTA_fmvPlayMovie(15);
        break;
    case 27:
        RTA_fmvPlayMovie(16);
        break;
    case 3:
        RTA_fmvPlayMovie(17);
        break;
    case 13:
        RTA_fmvPlayMovie(19);
        break;
    case 25:
        RTA_fmvPlayMovie(23);
        break;
    case 16:
        RTA_fmvPlayMovie(26);
        break;
    case 35:
        playIntroMovies();
        break;
    case 44:
        RTA_fmvPlayMovie(22);
        break;
    }
    RTA_setVideoMode(0);
}

/* The movie for entering a room. */
void playRoomMovie(int room)
{
    if (D_8008DA90 == 0 && D_8008DBA8 == 0) {
        D_8008DA90 = 1;
        RTA_setVideoMode(1);
        switch (room) {
        case 45:
            if (D_8008DA6C) {
                D_8008DA6C = 0;
                playIntroMovies();
                demoRestartTimer();
            }
            break;
        case 28:
            RTA_fmvPlayMovie(5);
            break;
        case 18:
            RTA_fmvPlayMovie(6);
            break;
        case 25:
            RTA_fmvPlayMovie(7);
            break;
        case 2:
            RTA_fmvPlayMovie(10);
            break;
        case 27:
            RTA_fmvPlayMovie(9);
            break;
        case 0:
            RTA_fmvPlayMovie(14);
            break;
        case 26:
            RTA_fmvPlayMovie(13);
            break;
        case 4:
            RTA_fmvPlayMovie(11);
            break;
        case 5:
            RTA_fmvPlayMovie(18);
            break;
        case 31:
            RTA_fmvPlayMovie(8);
            break;
        case 17:
            RTA_fmvPlayMovie(20);
            break;
        case 33:
            RTA_fmvPlayMovie(21);
            break;
        case 16:
            RTA_fmvPlayMovie(24);
            break;
        case 32:
            RTA_fmvPlayMovie(25);
            break;
        case 42:
            break;
        }
        RTA_setVideoMode(0);
    }
}

void postRoomProcess(void)
{
    if (D_8008DA88->unk18 & 3) {
        switchRoom();
    }
}

/* Marks a chapter as finished if room is its last one, and makes the password: the bits of
   D_8008DA58 and D_8008DA59 in groups of four. The top bit of each makes the number of set
   bits even. */
void setCurrentPassword(int room)
{
    unsigned char parity1;
    unsigned char parity2;
    int i;
    int bit;

    bit = 0;
    for (i = 6; i >= 0; i--) {
        if (room == D_8006175C[i]) {
            break;
        }
        bit++;
    }
    if (i >= 0) {
        D_8008DA58 |= (unsigned char)(1 << bit);
    }
    bit = 0;
    for (i = 6; i >= 0; i--) {
        if (room == D_80061764[i]) {
            break;
        }
        bit++;
    }
    if (i >= 0) {
        D_8008DA59 |= (unsigned char)(1 << bit);
    }
    parity1 = parity2 = 0;
    for (i = 6; i >= 0; i--) {
        parity1 = parity1 ^ (D_8008DA58 & (1 << i) ? 1 : 0);
        parity2 = parity2 ^ (D_8008DA59 & (1 << i) ? 1 : 0);
    }
    D_8008DA58 &= 0x7F;
    D_8008DA59 &= 0x7F;
    D_8008DA58 |= (unsigned char)(parity1 << 7);
    D_8008DA59 |= (unsigned char)(parity2 << 7);
    D_8008DB80[0] = D_8008DA58 >> 4;
    D_8008DB80[1] = D_8008DA58 & 0xF;
    D_8008DB80[2] = D_8008DA59 >> 4;
    D_8008DB80[3] = D_8008DA59 & 0xF;
    if (D_8008DB80[0] == D_8008DB80[1] && D_8008DB80[0] == D_8008DB80[2]
        && D_8008DB80[0] == D_8008DB80[3] && D_8008DB80[0] == 15) {
        D_8008DDAC = 1;
    }
}

/* Takes a password, and returns 0 if it is not a real one. A chapter's bit in D_8008DA59 is only
   allowed when the same bit is set in D_8008DA58. A password refused for that reason is not
   cleared: its bits stay in both variables. */
int setRoomsFromPassword(signed char *password)
{
    unsigned char first;
    unsigned char second;
    int i;

    if (password[0] >= 16 || password[1] >= 16 || password[2] >= 16 || password[3] >= 16) {
        return 0;
    }
    D_8008DA58 = password[1] | password[0] << 4;
    D_8008DA59 = password[3] | password[2] << 4;
    if ((D_8008DA58 | D_8008DA59) == 0) {
        return 0;
    }
    first = D_8008DA58 & 0x7F;
    second = D_8008DA59 & 0x7F;
    if ((first & second) != second) {
        return 0;
    }
    first = second = 0;
    for (i = 6; i >= 0; i--) {
        first = first ^ (D_8008DA58 & (1 << i) ? 1 : 0);
        second = second ^ (D_8008DA59 & (1 << i) ? 1 : 0);
    }
    first = first ^ (D_8008DA58 & 0x80 ? 1 : 0);
    second = second ^ (D_8008DA59 & 0x80 ? 1 : 0);
    if (first | second) {
        D_8008DA58 = D_8008DA59 = 0;
        return 0;
    }
    return 1;
}

/* The password in letters, A to P. */
void getASCIIPassword(char *password)
{
    password[0] = D_8008DB80[0] + 'A';
    password[1] = D_8008DB80[1] + 'A';
    password[2] = D_8008DB80[2] + 'A';
    password[3] = D_8008DB80[3] + 'A';
}
