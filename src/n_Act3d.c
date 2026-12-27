/* The 3D models: getting them ready when they are loaded, choosing the pose they are in, and
   drawing them. The triangles themselves are drawn by the assembly in n_Act3d.asm. */

#include "color.h"
#include "gte.h"

typedef struct Vector {
    int x;
    int y;
    int z;
} Vector;

typedef struct Matrix {
    short m[3][3];
    Vector t;              /* 0x14 */
} Matrix;

typedef struct ShortRect {
    short x;
    short y;
    short w;
    short h;
} ShortRect;

/* A corner of a model. Those that parts have in common are only worked out once. */
typedef struct Corner {
    short x;
    short y;
    short z;
    unsigned char flags;   /* 0x06, 2 if it is shared */
    unsigned char shared;  /* its number in sharedFieldXY */
} Corner;

/* How far a corner moves in one frame. */
typedef int CornerMove;    /* 11 bits for x, 10 for y and 11 for z */

typedef struct Texture {
    VramPlace place;       /* its piece of video memory is in unk06 */
    char unk08[8];
    unsigned short w;      /* 0x10 */
    unsigned short h;
    unsigned char palette; /* 0x14 */
    unsigned char depth;   /* 4, 8 or 16 bits for each pixel */
    unsigned char users;
    unsigned char flags;   /* 0x17, 1 to load it with the model, 2 if it is loaded, and in the
                              high 4 bits how it is packed */
    unsigned long pixels[1]; /* 0x18 */
} Texture;

/* One piece of a model, such as a hand. Other pieces can hang on it. */
typedef struct Part {
    char name[8];
    unsigned short cornerCount; /* 0x08 */
    unsigned short faceCount;
    char unk0C[2];
    unsigned short matrixCount; /* 0x0E */
    unsigned short *matrices; /* 0x10, the number of each frame's matrix, then the matrices */
    unsigned int moveCount;
    Texture **textures;    /* 0x18 */
    Matrix matrix;
    int *moves;            /* 0x3C, for each frame where its corners' moves start */
    unsigned char *shown;  /* 0x40, for each frame, or -1 for always */
    Corner *corners;       /* 0x44, the faces come after them */
    unsigned short childCount;
    struct Part *children[1]; /* 0x4C */
} Part;

typedef struct Frame {
    unsigned short pose;   /* the frame number in each part */
    unsigned char unk02;
    unsigned char opaque;
} Frame;

typedef struct Sequence {
    unsigned short length;
    unsigned short flags;  /* 1 to stay on the last frame */
    char *frames;
} Sequence;

typedef struct SequenceList {
    unsigned int count;
    char unk04[2];
    unsigned short frameSize; /* 0x06 */
    int unk08;
    int unk0C;
    Sequence sequences[1]; /* 0x10 */
} SequenceList;

typedef struct PaletteData {
    unsigned short colors[16];
    ColorCycle cycle;      /* 0x20 */
} PaletteData;

typedef struct Object {
    int flags;             /* 1 if the first part always faces the camera */
    unsigned int partCount;
    int textureCount;      /* 0x08, or -1 to use another model's textures */
    unsigned int paletteCount;
    Part *root;            /* 0x10 */
    short move;            /* 0x14 */
    short frame;
    SequenceList *sequences; /* 0x18 */
    int offsets;
    int matrixData;        /* 0x20 */
    int unk24;
    int moveData;          /* 0x28 */
    int shownData;
    int unk30;
    PaletteData *palettes; /* 0x34 */
    int cornerData;
    Part *parts[1];        /* 0x3C, the textures come after them */
} Object;

/* The console's fast memory, as it is used while a part is drawn. */
typedef struct Scratch {
    SVector corners[3];
    long xy[120];          /* 0x18 */
    long z[120];           /* 0x1F8 */
    char unk3D8[0x10];
    unsigned short clut;   /* 0x3E8, of a white texture */
    unsigned char u;
    unsigned char v;
    char unk3EC[4];
    SequenceList *sequences; /* 0x3F0 */
    char *frame;
    int faceCount;         /* 0x3F8 */
    int depth;
} Scratch;

#define SCRATCH ((Scratch *)0x1F800000)

/* Read back the direction of each lamp, and the light that is always there. */
#define gte_ReadLightMatrix(matrix) \
    { __evaluate(-1, (long)(matrix)); __asm_start(); \
      __I_cfc2(12, 8); __I_cfc2(13, 9); __I_sw(12, 0, -1); __I_sw(13, 4, -1); \
      __I_cfc2(12, 10); __I_cfc2(13, 11); __I_cfc2(14, 12); \
      __I_sw(12, 8, -1); __I_sw(13, 12, -1); __I_sw(14, 16, -1); \
      __I_cfc2(12, 13); __I_cfc2(13, 14); __I_cfc2(14, 15); \
      __I_sw(12, 20, -1); __I_sw(13, 24, -1); __I_sw(14, 28, -1); __asm_end(); }

extern int func_80015758(int a, int b);   /* multiplies two 20.12 numbers */
extern void func_80010640(void *dest, void *source, int size); /* copies */
extern int func_800320F0(char *a, char *b, int size);          /* strncmp */
extern void func_8003C080(Matrix *a, Matrix *b);               /* turns b by a */
extern void func_8003C190(Matrix *a, Matrix *b);               /* turns a by b */
extern void SetRotMatrix(Matrix *matrix);
extern void SetTransMatrix(Matrix *matrix);
extern void RTA_memClear(void *data, int size);
extern void *RTA_bufferDecompress(void *source, int size, int *outSize, int reserve, unsigned char type);
extern void RTA_colorCycleLoad(unsigned int count, ColorCycle *cycles);
extern void func_80017EA8(Texture **textures, int opaque, unsigned short faceCount, void *faces);

int max3dTextureChunkHandler(int data);
int max3dModelChunkHandler(Object *object);
int max3dChunkHandler(Object *object);
void RTA_act3dTexturePreLoad(Texture *texture);
void max3dRenderObject(Object *object, Part *part, Matrix *view, Matrix *light, int depth);
void nAct3dCalcAnimVertex(Corner *corners, unsigned int count, CornerMove *moves, int unused, long *xy, long *z);
void nAct3dCalcVertex(Corner *corners, unsigned int count, long *xy, long *z);
void max3dMatrixCombine(Matrix *a, Matrix *b, Matrix *out);
void max3dSet3dSpriteMatrix(Matrix *matrix, Part *part);
int max3dGetOpaqueLevel(Object *object);
int max3dGetFrameIdx(Object *object);
short *max3dGetVertexAnimFrame(Part *part, int pose);

extern VramPlace *D_8008D878;    /* the white texture */
extern Object *D_8008DA3C;       /* the model that was loaded last */
extern unsigned short D_8008DA40; /* how many models there are */
extern Texture **D_8008DA44;     /* the textures for models that have none of their own */
extern int D_8008DA48;
extern Object *D_8008DA8C;
extern Object *D_800C8AF8[100];
extern long D_800C8C88[256];     /* sharedFieldXY, -1 for those that aren't worked out yet */
extern long D_800C9088[256];     /* sharedFieldZ */
extern Matrix D_800C9510;        /* the camera */

void act3dPatchSequenceData(Object *object)
{
    unsigned int i;

    if (object->sequences) {
        object->sequences = (SequenceList *)((int)object + (int)object->sequences);
        for (i = 0; i < object->sequences->count; i++) {
            object->sequences->sequences[i].frames = (char *)((int)object->sequences + (int)object->sequences->sequences[i].frames);
        }
        if (object->sequences->unk08) {
            object->sequences->unk08 = (int)object->sequences + object->sequences->unk08;
        }
        if (object->sequences->unk0C) {
            object->sequences->unk0C = (int)object->sequences + object->sequences->unk0C;
        }
    }
}

/* In the file, places are counted from the start of the model or of one of its lists. */
void act3dPatchObjectData(Object *object)
{
    Texture **textures;
    Part *part;
    unsigned int count;
    unsigned int i;
    int j;
    Part *p;

    if (object->textureCount == -1) {
        textures = D_8008DA44;
    } else {
        textures = (Texture **)object->parts + object->partCount;
    }
    if (object->offsets) {
        object->offsets = object->offsets + (int)object;
    }
    count = object->partCount;
    for (i = 0; i < count; i++) {
        object->parts[i] = (Part *)((int)object + (int)object->parts[i]);
        p = object->parts[i];
        p->textures = textures;
        part = p;
        if ((int)part->corners == -1) {
            part->corners = 0;
        } else {
            part->corners = (Corner *)((int)part->corners + ((int)object + object->cornerData));
        }
        if (part->matrixCount) {
            part->matrices = (unsigned short *)((int)part->matrices + ((int)object + object->matrixData));
        }
        if (part->moveCount) {
            part->moves = (int *)((int)part->moves + ((int)object + object->moveData));
        }
        if ((int)part->shown != -1) {
            part->shown = (unsigned char *)((int)part->shown + ((int)object + object->shownData));
        }
    }
    object->root = object->parts[(int)object->root];
    for (i = 0; i < count; i++) {
        part = object->parts[i];
        for (j = 0; j < part->childCount; j++) {
            part->children[j] = object->parts[(int)part->children[j]];
        }
    }
}

void act3dPatchTextureData(Object *object, int data)
{
    int rows[256];
    Texture **textures;
    unsigned int count;
    unsigned int i;
    unsigned int palette;

    count = object->textureCount;
    if (count == -1) {
        textures = D_8008DA44;
    } else {
        textures = (Texture **)object->parts + object->partCount;
        object->palettes = (PaletteData *)((int)object + (int)object->palettes);
    }
    if (count != -1) {
        if (object->paletteCount) {
            for (i = 0; i < object->paletteCount; i++) {
                palette = RTA_colorRequestPalette(4);
                rows[i] = palette >> 4;
                RTA_colorLoadPalette(palette, 16, &object->palettes[i]);
                if (object->palettes[i].cycle.delay && object->palettes[i].cycle.start != object->palettes[i].cycle.end) {
                    object->palettes[i].cycle.start += palette;
                    object->palettes[i].cycle.end += palette;
                    RTA_colorCycleLoad(1, &object->palettes[i].cycle);
                }
            }
        }
        for (i = 0; i < count; i++) {
            textures[i] = (Texture *)(data + (int)textures[i]);
            if (textures[i]->depth == 4) {
                textures[i]->palette = rows[textures[i]->palette];
            }
            if (textures[i]->flags & 1) {
                RTA_act3dTexturePreLoad(textures[i]);
            }
        }
    }
}

int max3dTextureChunkHandler(int data)
{
    act3dPatchTextureData(D_8008DA3C, data);
    return -1;
}

int max3dModelChunkHandler(Object *data)
{
    Object *object = data;

    act3dPatchSequenceData(object);
    D_8008DA3C = data;
    D_800C8AF8[D_8008DA40] = data;
    D_8008DA8C = data;
    act3dPatchObjectData(object);
    return -1;
}

/* A model and its textures in one. */
int max3dChunkHandler(Object *data)
{
    Object *object = data;

    D_8008DA3C = data;
    act3dPatchSequenceData(object);
    act3dPatchObjectData(object);
    act3dPatchTextureData(object, (int)data);
    D_800C8AF8[D_8008DA40] = data;
    D_8008DA8C = data;
    return -1;
}

void RTA_max3dInitModule(void)
{
    RTA_levelRegisterDataType("3DACTOR_MAX", max3dChunkHandler);
    RTA_levelRegisterDataType("3DA MODEL", max3dModelChunkHandler);
    RTA_levelRegisterDataType("3DA TEXTURE", max3dTextureChunkHandler);
}

void RTA_max3dLevelInit(void)
{
    unsigned short i;

    for (i = 0; i < 100; i++) {
        D_800C8AF8[i] = 0;
    }
    D_8008DA40 = 0;
}

/* Puts a texture in video memory for as long as the level is played. */
void RTA_act3dTexturePreLoad(Texture *texture)
{
    ShortRect rect;
    unsigned long *pixels;

    texture->place.unk06 = RTA_allocVram(texture->w, texture->h, texture->depth, &texture->place);
    switch (texture->depth) {
        case 16:
            rect.w = texture->w;
            break;
        case 8:
            texture->place.clutId = D_8009493C.rows[texture->palette];
            rect.w = texture->w / 2;
            break;
        case 4:
            texture->place.clutId = D_8009493C.clutIds[texture->palette];
            rect.w = texture->w / 4;
            break;
    }
    pixels = texture->pixels;
    rect.x = D_800C2C40[texture->place.unk06].x;
    rect.y = D_800C2C40[texture->place.unk06].y;
    rect.h = texture->h;
    LoadImage((Rect *)&rect, pixels);
    texture->flags |= 2;
    texture->users = 255;
}

/* The same for one that is only needed for a while. It can be packed. */
void RTA_act3dTextureLoad(Texture *texture)
{
    ShortRect rect;
    int size;
    void *pixels;

    texture->place.unk06 = RTA_allocVram(texture->w, texture->h, texture->depth, &texture->place);
    switch (texture->depth) {
        case 16:
            rect.w = texture->w;
            break;
        case 8:
            texture->place.clutId = D_8009493C.rows[texture->palette];
            rect.w = texture->w / 2;
            break;
        case 4:
            texture->place.clutId = D_8009493C.clutIds[texture->palette];
            rect.w = texture->w / 4;
            break;
    }
    rect.x = D_800C2C40[texture->place.unk06].x;
    rect.y = D_800C2C40[texture->place.unk06].y;
    rect.h = texture->h;
    if ((texture->flags & 0xF0) >> 4 == 0) {
        pixels = texture->pixels;
    } else {
        size = rect.w * rect.h * 2;
        pixels = RTA_bufferDecompress(texture->pixels, size, &size, size, (texture->flags & 0xF0) >> 4);
    }
    LoadImage((Rect *)&rect, pixels);
    texture->flags |= 2;
    texture->users++;
}

void RTA_max3dRender(Object *object, int depth)
{
    Matrix light;
    Object *model;
    Part *root;

    RTA_memSet(&light, 0, sizeof(Matrix));
    light.m[0][0] = 4096;
    light.m[1][1] = 4096;
    light.m[2][2] = 4096;
    model = object;
    RTA_memSet(D_800C8C88, 255, sizeof(D_800C8C88));
    D_8008DA48 = 0;
    root = object->root;
    max3dRenderObject(model, root, &D_800C9510, &light, depth);
}

/* Draws a part and those that hang on it. A part with more than 120 corners isn't drawn, and
   neither is anything on it. */
void max3dRenderObject(Object *object, Part *part, Matrix *view, Matrix *light, int depth)
{
    int opaque;
    CornerMove *moves;
    long *xy;
    Matrix turned;
    Matrix lamps;
    Matrix oldLamps;
    Matrix place;
    unsigned int i;
    Corner *faces;
    short *start;
    int unused;
    int moving;
    int pose;
    char *frame;
    SequenceList *sequences;
    long *z;

    xy = SCRATCH->xy;
    z = SCRATCH->z;
    SCRATCH->depth = depth;
    if (part->cornerCount <= 120) {
        max3dMatrixCombine(&part->matrix, view, &place);
        max3dMatrixCombine(&part->matrix, light, &turned);
        if ((object->flags & 1) && object->root == part) {
            max3dSet3dSpriteMatrix(&place, part);
        }
        gte_ReadLightMatrix(&lamps);
        gte_ReadLightMatrix(&oldLamps);
        if (part->corners) {
            func_8003C190(&lamps, (void *)&turned);
            gte_SetLightMatrix(&lamps);
            SetTransMatrix(&place);
            SetRotMatrix(&place);
            sequences = object->sequences;
            frame = sequences->sequences[object->move].frames;
            frame += object->frame * sequences->frameSize;
            opaque = max3dGetOpaqueLevel(object);
            SCRATCH->u = D_8008D878->u;
            SCRATCH->v = D_8008D878->v;
            SCRATCH->clut = D_8008D878->page;
            moving = 0;
            pose = max3dGetFrameIdx(object);
            if (sequences && part->moveCount && pose < part->moveCount) {
                moving = 1;
            }
            if (moving) {
                start = max3dGetVertexAnimFrame(part, pose);
                moves = (CornerMove *)start + 1;
                unused = *start;
                if (!unused) {
                    moving = 0;
                }
            }
            if ((int)part->shown == -1 || (part->shown[pose] & 1)) {
                if (moving) {
                    nAct3dCalcAnimVertex(part->corners, (unsigned short)part->cornerCount, moves, unused, xy, z);
                } else {
                    nAct3dCalcVertex(part->corners, (unsigned short)part->cornerCount, xy, z);
                }
                faces = &part->corners[part->cornerCount];
                SCRATCH->sequences = sequences;
                SCRATCH->frame = frame;
                SCRATCH->faceCount = part->faceCount;
                func_80017EA8(part->textures, opaque, part->faceCount, faces);
            }
        }
        gte_SetLightMatrix(&oldLamps);
        for (i = 0; i < part->childCount; i++) {
            max3dRenderObject(object, part->children[i], &place, &turned, depth);
        }
    }
}

/* Not matching yet, so these two are left out of the build. In both, the original swaps the
   registers of p and of the corner's number for the first corner stored in the loop. The first
   one also does the third MOVE_CORNER in a slightly different order. */
#if 0
/* Takes a shared corner from where another part left it, or leaves it for the others. */
#define SHARE(n) \
    if (D_800C8C88[corners[n].shared] != -1) { \
        xy[n] = D_800C8C88[corners[n].shared]; \
        z[n] = D_800C9088[corners[n].shared]; \
    } else { \
        D_800C8C88[corners[n].shared] = xy[n]; \
        D_800C9088[corners[n].shared] = z[n]; \
    }

#define SHARE1(n) \
    if (D_800C8C88[corners[n].shared] != -1) { \
        *p = D_800C8C88[corners[n].shared]; \
        z[n] = D_800C9088[corners[n].shared]; \
    } else { \
        D_800C8C88[corners[n].shared] = *p; \
        D_800C9088[corners[n].shared] = z[n]; \
    }

#define LOAD_CORNERS() \
    *(long *)&SCRATCH->corners[0].x = *(long *)&corners[i].x; \
    SCRATCH->corners[0].z = corners[i].z; \
    *(long *)&SCRATCH->corners[1].x = *(long *)&corners[i + 1].x; \
    SCRATCH->corners[1].z = corners[i + 1].z; \
    *(long *)&SCRATCH->corners[2].x = *(long *)&corners[i + 2].x; \
    SCRATCH->corners[2].z = corners[i + 2].z;

#define MOVE_CORNER(n) \
    SCRATCH->corners[n].x += (short)(*moves >> 21); \
    SCRATCH->corners[n].y += (short)(*moves << 11 >> 22); \
    SCRATCH->corners[n].z += (short)(*moves << 21 >> 21); \
    moves++;

/* Where a part's corners are on the screen, three at a time. The console starts on the next three
   while the last ones are stored. */
void nAct3dCalcAnimVertex(Corner *corners, unsigned int count, CornerMove *moves, int unused, long *xy, long *z)
{
    unsigned int i;
    unsigned int n;
    SVector *points;

    points = SCRATCH->corners;
    n = 0;
    for (i = 0; i < count; i += 3) {
        LOAD_CORNERS();
        MOVE_CORNER(0);
        MOVE_CORNER(1);
        MOVE_CORNER(2);
        if (i != 0) {
            long *p;

            gte_stsxy3c(p = &xy[n]);
            gte_stsz3c(&z[n]);
            if (corners[n].flags & 2) {
                SHARE1(n);
            }
            n++;
            if (corners[n].flags & 2) {
                SHARE(n);
            }
            n++;
            if (corners[n].flags & 2) {
                SHARE(n);
            }
            n++;
        }
        gte_ldv3c(points);
        gte_rtpt();
    }
    {
        long *p;

        gte_stsxy3c(p = &xy[n]);
        gte_stsz3c(&z[n]);
        if (corners[n].flags & 2) {
            SHARE1(n);
        }
        n++;
        if (corners[n].flags & 2) {
            SHARE(n);
        }
        n++;
        if (corners[n].flags & 2) {
            SHARE(n);
        }
    }
}

void nAct3dCalcVertex(Corner *corners, unsigned int count, long *xy, long *z)
{
    unsigned int i;
    unsigned int n;
    SVector *points;

    points = SCRATCH->corners;
    n = 0;
    for (i = 0; i < count; i += 3) {
        LOAD_CORNERS();
        if (i != 0) {
            long *p;

            gte_stsxy3c(p = &xy[n]);
            gte_stsz3c(&z[n]);
            if (corners[n].flags & 2) {
                SHARE1(n);
            }
            n++;
            if (corners[n].flags & 2) {
                SHARE(n);
            }
            n++;
            if (corners[n].flags & 2) {
                SHARE(n);
            }
            n++;
        }
        gte_ldv3c(points);
        gte_rtpt();
    }
    {
        long *p;

        gte_stsxy3c(p = &xy[n]);
        gte_stsz3c(&z[n]);
        if ((corners[n].flags & 2) && n < count) {
            SHARE1(n);
        }
        n++;
        if ((corners[n].flags & 2) && n < count) {
            SHARE(n);
        }
        n++;
        if ((corners[n].flags & 2) && n < count) {
            SHARE(n);
        }
    }
}
#endif

/* The same as RTA_mathMatrixCombine. */
void max3dMatrixCombine(Matrix *a, Matrix *b, Matrix *out)
{
    func_8003C080(b, a);
    out->t.x = b->t.x + ((func_80015758(b->m[0][0], a->t.x << 12) + func_80015758(b->m[0][1], a->t.y << 12) +
                          func_80015758(b->m[0][2], a->t.z << 12) + 2048) >> 12);
    out->t.y = b->t.y + ((func_80015758(b->m[1][0], a->t.x << 12) + func_80015758(b->m[1][1], a->t.y << 12) +
                          func_80015758(b->m[1][2], a->t.z << 12) + 2048) >> 12);
    out->t.z = b->t.z + ((func_80015758(b->m[2][0], a->t.x << 12) + func_80015758(b->m[2][1], a->t.y << 12) +
                          func_80015758(b->m[2][2], a->t.z << 12) + 2048) >> 12);
}

/* Faces the camera. */
void max3dSet3dSpriteMatrix(Matrix *matrix, Part *part)
{
    RTA_memClear(matrix, 20);
    matrix->m[0][0] = 4096;
    matrix->m[2][1] = 4096;
    matrix->m[1][2] = 4096;
}

int max3dGetOpaqueLevel(Object *object)
{
    SequenceList *list;
    char *frames;

    if (!object->sequences) {
        return 31;
    }
    list = object->sequences;
    frames = list->sequences[object->move].frames;
    frames += object->frame * list->frameSize;
    return ((Frame *)frames)->opaque;
}

int max3dGetFrameIdx(Object *object)
{
    SequenceList *list;
    char *frames;

    if (!object->sequences) {
        return 0;
    }
    list = object->sequences;
    frames = list->sequences[object->move].frames;
    frames += object->frame * list->frameSize;
    return ((Frame *)frames)->pose;
}

short *max3dGetVertexAnimFrame(Part *part, int pose)
{
    return (short *)((char *)part->moves + part->moves[pose]);
}

/* Finds the part with a name, and where it is. */
int getObjCombinedMatrix(char *name, Object *object, Part *part, Matrix *in, Matrix *out)
{
    Matrix matrix;
    unsigned int i;

    max3dMatrixCombine(&part->matrix, in, &matrix);
    if (func_800320F0(name, part->name, 8) == 0) {
        func_80010640(out, &matrix, sizeof(Matrix));
        return 1;
    }
    for (i = 0; i < part->childCount; i++) {
        if (getObjCombinedMatrix(name, object, part->children[i], &matrix, out) == 1) {
            return 1;
        }
    }
    return 0;
}

int RTA_getRawFrameIdx(Object *object, short move, short frame)
{
    SequenceList *list;
    char *frames;

    if (!object->sequences) {
        return 0;
    }
    list = object->sequences;
    frames = list->sequences[move].frames;
    frames += frame * list->frameSize;
    return ((Frame *)frames)->pose;
}

/* Puts a model in the pose for one frame. */
void RTA_max3dSetAnim(Object *object, short move, short frame)
{
    unsigned int pose;
    unsigned int i;
    unsigned int n;
    unsigned int count;
    Matrix *matrix;
    Matrix *matrices;
    Part *part;

    if (object->sequences) {
        object->move = move;
        object->frame = frame;
        pose = max3dGetFrameIdx(object);
    } else {
        pose = 0;
    }
    for (i = 0; i < object->partCount; i++) {
        part = object->parts[i];
        if (part != object->root) {
            matrix = &part->matrix;
            if (part->matrixCount) {
                count = part->matrixCount;
                n = pose >= part->matrixCount ? count - 1 : pose;
                matrices = (Matrix *)(part->matrices + count);
                matrices += part->matrices[n];
                func_80010640(matrix, matrices, sizeof(Matrix));
            }
        }
    }
}

/* Goes to the next frame. 0x800 in flags waits for one step, and 0x10000 is set at the end. */
void RTA_max3dPlaySequence(Object *object, short *move, short *frame, int *flags)
{
    if (*flags & 0x800) {
        *flags &= ~0x800;
    } else {
        if (*frame >= object->sequences->sequences[*move].length - 1) {
            if (!(object->sequences->sequences[*move].flags & 1)) {
                *frame = 0;
            }
            *flags |= 0x10000;
        } else {
            (*frame)++;
            *flags = 0;
        }
    }
}
