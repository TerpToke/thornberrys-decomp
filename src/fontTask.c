/* Text on the screen. Each piece of text is a task, and is drawn word by word. */

#include "tim.h"
#include "font.h"

/* Flags of a task:
   0x10       has to be laid out again
   0x20       has its own copy of the text
   0x40       has been drawn in this frame
   0x80       is freed once a frame goes by without it being drawn
   0x100      every character is as wide as the font's size
   0x200      every digit is as wide as the widest one
   0x400, 0x800 and 0x1000 for dark, normal and bright
   0x10000    starts a new line when a line is full
   0x20000, 0x40000, 0x200000 and 0x2000000 for left, right, centered and justified
   0x80000, 0x100000, 0x400000 and 0x1000000 for the same from top to bottom
   0x800000   is centered as a whole */
typedef struct FontTask {
    struct FontTask *next;
    struct FontTask *prev;
    char *text;            /* 0x08 */
    SRect rect;            /* 0x0C */
    short xOffset;         /* 0x14 */
    short yOffset;
    SRect clip;            /* 0x18, nothing is drawn outside it */
    Word **words;          /* 0x20 */
    short wordCount;       /* 0x24 */
    short font;            /* 0x26 */
    short handle;          /* 0x28 */
    short clut;            /* 0x2A */
    short r;               /* 0x2C */
    short g;
    short b;
    int flags;             /* 0x34 */
    short canvas;          /* 0x38, 1 to draw a rectangle behind the text */
    short canvasR;
    short canvasG;
    short canvasB;
    short canvasBlend;     /* 0x40, 1 for see-through */
    short unk42;
} FontTask;

typedef struct FontTasks {
    FontTask *list;
    short nextHandle;
    short lastHandle;
    FontTask *last;
} FontTasks;

typedef struct WordInfo {
    char *start;
    char *end;
    short space;           /* 0x08, the width of the spaces before it */
    short w;
    short h;
    short newline;         /* 0x0E */
    short top;             /* 0x10 */
    short y;               /* 0x12 */
    int flags;             /* 0x14 */
} WordInfo;

typedef struct PolyFT4 {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    unsigned char u0, v0;
    unsigned short clut;
    short x1, y1;
    unsigned char u1, v1;
    unsigned short tpage;
    short x2, y2;
    unsigned char u2, v2;
    unsigned short pad1;
    short x3, y3;
    unsigned char u3, v3;
    unsigned short pad2;
} PolyFT4;

typedef struct PolyF4 {
    unsigned long tag;
    unsigned char r0, g0, b0, code;
    short x0, y0;
    short x1, y1;
    short x2, y2;
    short x3, y3;
} PolyF4;

typedef struct DrawTPage {
    unsigned long tag;
    unsigned long code;
} DrawTPage;

typedef struct PrimTag {
    unsigned addr : 24;
    unsigned len : 8;
    unsigned char r0, g0, b0, code;
} PrimTag;

typedef struct VramBlock {
    unsigned short x;
    unsigned short y;
    char unk04[14];
} VramBlock;

#define setlen(p, l) (((PrimTag *)(p))->len = (unsigned char)(l))
#define setcode(p, c) (((PrimTag *)(p))->code = (unsigned char)(c))
#define getcode(p) (((PrimTag *)(p))->code)
#define setSemiTrans(p, blend) \
    ((blend) ? setcode(p, getcode(p) | 2) : setcode(p, getcode(p) & ~2))

extern void AddPrim(void *ot, void *prim);
extern void LoadImage(Rect *rect, unsigned long *pixels);
extern int strlen(char *s);
extern char *strcpy(char *dest, char *src);
extern void *RTA_memAlloc2(int size);
extern void RTA_memFree2(void *data);
extern int RTA_allocVram(unsigned short w, unsigned short h, int depth, unsigned short *page);
extern void RTA_freeVram(unsigned short block);
extern short menuPalGetClutId(int id);

extern short fontDataGetHandleFromId(int id);
extern void fontDataGetCharInfo(short handle, char c, int flags, CharInfo *out);
extern void fontDataGetFontInfo(short handle, FontMetrics *out);
extern short fontDataGetClutId(short handle);
extern void fontDataSetClutId(short handle, short clut);
extern void fontDataTextureDrawCharacter(short handle, char c, short x, short y, Word *word);

extern void fontTaskDataFree(FontTask *task);
extern void fontTaskWordVRAMFree(Word *word);
extern FontTask *fontTaskDataGetPtr(short handle);
extern short fontTaskWordCount(char *text);
extern void fontTaskWordGetInfo(short font, char *text, int flags, WordInfo *info);
extern Word *fontTaskWordAlloc(short font, char *text, int flags);
extern short fontTaskNewHandle(void);
extern void fontTaskDataAdd(FontTask *task);
extern SRect fontTaskReformatOrGetStringRect(short handle, short font, char *text, short width, int flags);
extern void fontTaskAlignLine(FontTask *task, short width, short first, short last, int flags);
extern void fontTaskAlignCanvas(FontTask *task, SRect *rect, int flags);
extern void fontTaskWordTextureRender(FontTask *task, short index, int *ot);
extern void fontTaskRenderBkCanvas(FontTask *task, int *ot);
extern void fontTaskRenderFullCanvas(FontTask *task, int *ot);
extern void fontTaskDataRemove(FontTask *task);
extern void fontTaskWordFree(Word *word);
extern void fontTaskWordTextureAlloc(FontTask *task, short index);
extern void fontTaskWordTextureFree(Word *word);
extern void fontTaskWordVRAMLoad(Word *word);
extern SRect fontTaskGetStringRect(short font, char *text, short width, int flags);
extern void fontTaskSetFlags(short handle, int flags);
extern void fontTaskSetIntensity(short handle, short r, short g, short b);

extern FontTasks fontTask;
extern PolyFT4 *D_80094BE4[]; /* the next free space for things to draw */
extern VramBlock D_800C2C4E[];
extern short D_8008DB08; /* the tasks of the three functions that draw at once */
extern short D_8008DB0A;
extern short D_8008DB0C;

void fontTaskModuleInit(void)
{
    RTA_memSet(&fontTask, 0, sizeof(fontTask));
}

void fontTaskModuleFree(void)
{
    while (fontTask.list) {
        fontTaskDataFree(fontTask.list);
    }
}

void fontTaskModuleFreeFromVRAM(void)
{
    FontTask *task;
    short i;

    for (task = fontTask.list; task; task = task->next) {
        for (i = 0; i < task->wordCount; i++) {
            if (task->words[i]->flags & 1) {
                fontTaskWordVRAMFree(task->words[i]);
            }
        }
    }
}

/* The task is only marked. fontTaskUpdateAll frees it later. */
void fontTaskFree(short *handle)
{
    FontTask *task;

    task = fontTaskDataGetPtr(*handle);
    if (task) {
        task->flags |= 0x80;
        *handle = 0;
    }
}

/* Without rect the text's own size is used, and without clip the same as rect. With neither,
   it copies the clip from address 0. A text without words leaves its task allocated. */
short fontTaskNew(short font, char *text, SRect *rect, SRect *clip, short clut, int flags)
{
    short handle = 0;
    FontTask *task;
    short count;
    short i;
    WordInfo info;

    task = RTA_memCAlloc2(sizeof(FontTask));
    if (task) {
        count = fontTaskWordCount(text);
        if (count > 0) {
            task->next = 0;
            task->prev = 0;
            task->flags = flags;
            task->flags |= 0x10;
            if (task->flags & 0x20) {
                task->text = RTA_memAlloc2(strlen(text) + 1);
                strcpy(task->text, text);
            } else {
                task->text = text;
            }
            task->words = RTA_memCAlloc2(count * 4);
            task->wordCount = count;
            info.start = task->text;
            for (i = 0; i < task->wordCount;) {
                fontTaskWordGetInfo(0, info.start, task->flags, &info);
                if (info.newline) {
                    info.end++;
                } else if (*info.start) {
                    task->words[i] = fontTaskWordAlloc(font, info.start, task->flags);
                    i++;
                }
                info.start = info.end;
            }
            task->flags |= task->words[0]->flags;
            if (rect == 0) {
                task->rect = fontTaskGetStringRect(font, task->text, 0, task->flags);
            } else {
                task->rect = *rect;
            }
            if (clip == 0) {
                clip = rect;
            }
            task->clip = *clip;
            task->font = font;
            task->handle = fontTaskNewHandle();
            task->clut = clut;
            task->r = 128;
            task->g = 128;
            task->b = 128;
            fontTaskDataAdd(task);
            fontTaskSetFlags(task->handle, task->flags);
            handle = task->handle;
        }
    }
    return handle;
}

SRect fontTaskGetStringRect(short font, char *text, short width, int flags)
{
    SRect rect = fontTaskReformatOrGetStringRect(0, font, text, width, flags);

    return rect;
}

void fontTaskSetFlags(short handle, int flags)
{
    FontTask *task;

    task = fontTaskDataGetPtr(handle);
    if (task) {
        if (flags & 0x1C00) {
            if (flags & 0x400) {
                task->flags &= ~0x1800;
            } else if (flags & 0x800) {
                task->flags &= ~0x1400;
            } else if (flags & 0x1000) {
                task->flags &= ~0xC00;
            }
        }
        task->flags |= flags;
        if (task->flags & 0x1C00) {
            if (task->flags & 0x400) {
                fontTaskSetIntensity(task->handle, 64, 64, 64);
            } else if (task->flags & 0x800) {
                fontTaskSetIntensity(task->handle, 128, 128, 128);
            } else if (task->flags & 0x1000) {
                fontTaskSetIntensity(task->handle, 255, 255, 255);
            }
        }
    }
}

void fontTaskReformat(short handle)
{
    fontTaskReformatOrGetStringRect(handle, 0, 0, 0, 0);
}

void fontTaskRender(short handle, int *ot)
{
    FontTask *task;
    short i;

    task = fontTaskDataGetPtr(handle);
    if (task) {
        if (task->flags & 0x10) {
            fontTaskReformat(handle);
        }
        for (i = 0; i < task->wordCount; i++) {
            fontTaskWordTextureRender(task, i, ot);
        }
        fontTaskRenderBkCanvas(task, ot);
        task->flags |= 0x40;
    }
}

/* The same, but its canvas covers the whole screen. */
void fontTaskRenderPause(short handle, int *ot)
{
    FontTask *task;
    short i;

    task = fontTaskDataGetPtr(handle);
    if (task) {
        if (task->flags & 0x10) {
            fontTaskReformat(handle);
        }
        for (i = 0; i < task->wordCount; i++) {
            fontTaskWordTextureRender(task, i, ot);
        }
        fontTaskRenderFullCanvas(task, ot);
        task->flags |= 0x40;
    }
}

void fontTaskUpdateAll(void)
{
    FontTask *task;
    FontTask *next;

    for (task = fontTask.list; task; task = next) {
        next = task->next;
        if ((task->flags & 0x80) && !(task->flags & 0x40)) {
            fontTaskDataFree(task);
        } else {
            task->flags &= ~0x40;
        }
    }
}

/* Without a task the result is whatever was in the register. */
short fontTaskGetClutId(short handle)
{
    FontTask *task;
    short clut;

    task = fontTaskDataGetPtr(handle);
    if (task) {
        clut = task->clut;
        if (clut == 0) {
            clut = fontDataGetClutId(task->font);
        }
    }
    return clut;
}

void fontTaskSetRects(short handle, SRect *rect, SRect *clip)
{
    FontTask *task;

    task = fontTaskDataGetPtr(handle);
    if (task) {
        if (rect) {
            if (task->rect.w != rect->w || task->rect.h != rect->h) {
                task->flags |= 0x10;
            }
            task->rect = *rect;
        }
        if (clip) {
            task->clip = *clip;
        }
    }
}

void fontTaskSetIntensity(short handle, short r, short g, short b)
{
    FontTask *task;

    task = fontTaskDataGetPtr(handle);
    if (task) {
        task->r = r;
        task->g = g;
        task->b = b;
    }
}

void fontTaskSetBkCanvas(short handle, short on, short r, short g, short b, short blend, short unk)
{
    FontTask *task;

    task = fontTaskDataGetPtr(handle);
    if (task) {
        task->canvas = on;
        task->canvasR = r;
        task->canvasG = g;
        task->canvasB = b;
        task->canvasBlend = blend;
        task->unk42 = unk;
    }
}

/* Draws centered text for one frame, on a see-through canvas if canvas is set. */
void func_800312F0(char *text, short canvas, short x, short y, short w, short h, int *ot)
{
    short font;
    SRect rect;

    font = fontDataGetHandleFromId(0);
    rect.x = x;
    rect.y = y;
    rect.w = w;
    rect.h = h;
    fontDataSetClutId(font, menuPalGetClutId(35));
    D_8008DB08 = fontTaskNew(font, text, &rect, &rect, 0, 0x210000);
    fontTaskSetBkCanvas(D_8008DB08, canvas, 0, 0, 0, 1, 0);
    fontTaskSetRects(D_8008DB08, &rect, &rect);
    fontTaskRender(D_8008DB08, ot);
    fontTaskFree(&D_8008DB08);
}

/* The same, on a solid black canvas. */
void displayFont(char *text, short x, short y, short w, short h, int *ot)
{
    short font;
    SRect rect;

    font = fontDataGetHandleFromId(0);
    rect.x = x;
    rect.y = y;
    rect.w = w;
    rect.h = h;
    fontDataSetClutId(font, menuPalGetClutId(35));
    D_8008DB0A = fontTaskNew(font, text, &rect, &rect, 0, 0x210000);
    fontTaskSetBkCanvas(D_8008DB0A, 1, 0, 0, 0, 0, 0);
    fontTaskSetRects(D_8008DB0A, &rect, &rect);
    fontTaskRender(D_8008DB0A, ot);
    fontTaskFree(&D_8008DB0A);
}

/* Makes a task that stays. Kind 1 is not centered, 2 is on a see-through canvas and 3 on a
   solid one. */
short func_80031500(char *text, short x, short y, short w, short h, int kind)
{
    short task = 0;
    short font;
    SRect rect;
    SRect screen;

    font = fontDataGetHandleFromId(0);
    switch (kind) {
    case 1:
        screen.x = 0;
        rect.x = x;
        rect.y = y;
        rect.w = w;
        screen.y = 0;
        screen.w = 512;
        screen.h = 240;
        rect.h = h;
        fontDataSetClutId(font, menuPalGetClutId(35));
        task = fontTaskNew(font, text, &rect, &rect, 0, 0x10000);
        fontTaskSetBkCanvas(task, 1, 0, 0, 0, 1, 0);
        fontTaskSetRects(task, &rect, &screen);
        break;
    case 2:
        rect.x = x;
        rect.y = y;
        rect.w = w;
        rect.h = h;
        fontDataSetClutId(font, menuPalGetClutId(35));
        task = fontTaskNew(font, text, &rect, &rect, 0, 0x210000);
        fontTaskSetBkCanvas(task, 1, 0, 0, 0, 1, 0);
        fontTaskSetRects(task, &rect, &rect);
        break;
    case 3:
        rect.x = x;
        rect.y = y;
        rect.w = w;
        rect.h = h;
        fontDataSetClutId(font, menuPalGetClutId(35));
        task = fontTaskNew(font, text, &rect, &rect, 0, 0x210000);
        fontTaskSetBkCanvas(task, 1, 0, 0, 0, 0, 0);
        fontTaskSetRects(task, &rect, &rect);
        break;
    }
    return task;
}

/* Draws text for one frame that is not centered, on a green canvas if canvas is set. */
void func_8003173C(char *text, short canvas, short x, short y, short w, short h, int *ot)
{
    short font;
    SRect rect;

    font = fontDataGetHandleFromId(0);
    rect.x = x;
    rect.y = y;
    rect.w = w;
    rect.h = h;
    fontDataSetClutId(font, menuPalGetClutId(35));
    D_8008DB0C = fontTaskNew(font, text, &rect, &rect, 0, 0x10000);
    fontTaskSetBkCanvas(D_8008DB0C, canvas, 20, 50, 20, 1, 0);
    fontTaskSetRects(D_8008DB0C, &rect, &rect);
    fontTaskRender(D_8008DB0C, ot);
    fontTaskFree(&D_8008DB0C);
}

void fontTaskDataFree(FontTask *task)
{
    short i;

    if (task) {
        if (task == fontTask.last) {
            fontTask.last = 0;
            fontTask.lastHandle = 0;
        }
        fontTaskDataRemove(task);
        if ((task->flags & 0x20) && task->text) {
            RTA_memFree2(task->text);
            task->text = 0;
            task->flags &= ~0x20;
        }
        if (task->words) {
            for (i = 0; i < task->wordCount; i++) {
                fontTaskWordFree(task->words[i]);
            }
            RTA_memFree2(task->words);
            task->words = 0;
            task->wordCount = 0;
        }
        RTA_memFree2(task);
    }
    /* Goes through the list and does nothing with it. */
    for (task = fontTask.list; task; task = task->next) {
    }
}

void fontTaskWordVRAMFree(Word *word)
{
    if (word->flags & 1) {
        RTA_freeVram(word->block);
        word->flags &= ~1;
    }
}

FontTask *fontTaskDataGetPtr(short handle)
{
    FontTask *task;

    if (handle == fontTask.lastHandle) {
        return fontTask.last;
    }
    for (task = fontTask.list; task; task = task->next) {
        if (task->handle == handle) {
            break;
        }
    }
    fontTask.lastHandle = handle;
    fontTask.last = task;
    return task;
}

short fontTaskWordCount(char *text)
{
    short count = 0;
    WordInfo info;

    while (*text) {
        fontTaskWordGetInfo(0, text, 0, &info);
        text = info.end;
        if (info.newline) {
            text++;
        } else if (*info.start) {
            count++;
        }
    }
    return count;
}

/* Finds the next word. Its size is only worked out if there is a font. */
void fontTaskWordGetInfo(short font, char *text, int flags, WordInfo *info)
{
    CharInfo character;
    FontMetrics metrics;
    short min, max;
    short low, high;
    short top;
    char c;
    char next;

    RTA_memSet(info, 0, sizeof(WordInfo));
    if (font == 0) {
        while ((c = *text) == ' ' && c != '\n' && c != 0) {
            text++;
        }
        info->start = text;
        while ((c = *text) != ' ' && c != '\n' && c != 0) {
            text++;
        }
        info->end = text;
    } else {
        max = min = -1;
        fontDataGetFontInfo(font, &metrics);
        if ((c = *text) == ' ' && c != '\n' && c != 0) {
            fontDataGetCharInfo(font, c, flags, &character);
            min = metrics.size - character.h + character.bottom;
            max = metrics.size + character.bottom;
            while ((c = *text) == ' ' && c != '\n' && c != 0) {
                info->space += character.w + metrics.spacing;
                text++;
            }
        }
        info->start = text;
        while ((c = *text) != ' ' && c != '\n' && c != 0) {
            fontDataGetCharInfo(font, c, flags, &character);
            info->w += character.w + metrics.spacing;
            low = metrics.size - character.h + character.bottom;
            high = metrics.size + character.bottom;
            if (low < min || min == -1) {
                min = low;
            }
            if (max < high || max == -1) {
                max = high;
            }
            if ((top = character.top) > info->top) {
                info->top = top;
            }
            text++;
        }
        info->end = text;
        info->h = max - min;
        info->y = metrics.size - info->top;
        if (info->w > 0) {
            info->w -= metrics.spacing;
            switch (metrics.depth) {
            case 4:
                if (info->w % 4) {
                    info->w += 4 - info->w % 4;
                }
                info->flags |= 2;
                break;
            case 8:
                if (info->w % 2) {
                    info->w++;
                }
                info->flags |= 4;
                break;
            default:
                info->flags |= 8;
                break;
            }
        }
    }
    if (info->start == info->end) {
        if (((next = *text) == '\n' || next == 0) && next != 0) {
            info->newline = 1;
        } else if (next != 0) {
            text++;
            info->start = text;
            info->end = text;
        }
    }
}

Word *fontTaskWordAlloc(short font, char *text, int flags)
{
    Word *word = 0;
    WordInfo info;

    if (text) {
        fontTaskWordGetInfo(font, text, flags, &info);
        word = RTA_memCAlloc2(sizeof(Word));
        if (word) {
            word->x = 0;
            word->y = 0;
            word->h = info.h;
            word->w = info.w;
            word->text = text;
            word->pixels = 0;
            word->flags |= info.flags;
        }
    }
    return word;
}

/* 0 is never used. */
short fontTaskNewHandle(void)
{
    fontTask.nextHandle++;
    if (fontTask.nextHandle == 0) {
        fontTask.nextHandle++;
    }
    return fontTask.nextHandle;
}

void fontTaskDataAdd(FontTask *task)
{
    if (task) {
        if (fontTask.list == 0) {
            fontTask.list = task;
            task->next = 0;
            fontTask.list->prev = 0;
        } else {
            task->prev = 0;
            task->next = fontTask.list;
            fontTask.list->prev = task;
            fontTask.list = task;
        }
    }
}

/* Lays out a task's words, or finds the size of a text if there is no task. */
SRect fontTaskReformatOrGetStringRect(short handle, short font, char *text, short width, int flags)
{
    SRect rect = { 0, 0, 0, 0 };
    WordInfo info;
    FontMetrics metrics;
    FontTask *task = 0;
    short x = 0;
    short count = 0;
    short line = 0;
    short first = 0;

    if (handle) {
        task = fontTaskDataGetPtr(handle);
        if (task) {
            flags = task->flags;
            text = task->text;
            font = task->font;
            if (flags & 0x10000) {
                width = task->rect.w;
            }
        }
    }
    fontDataGetFontInfo(font, &metrics);
    while (*text) {
        fontTaskWordGetInfo(font, text, flags, &info);
        text = info.end;
        if (*info.start) {
            if (task) {
                task->words[count]->y = info.y;
            }
            if (info.w > 0 || info.newline) {
                if ((width <= 0 || info.w + (x + info.space) <= width) && !info.newline) {
                    if (x == 0 && rect.w != 0) {
                        info.space = 0;
                    }
                    x += info.space;
                    if (task) {
                        task->words[count]->x = x;
                        task->words[count]->line = line;
                    }
                    x += info.w;
                } else {
                    if (task) {
                        fontTaskAlignLine(task, x, first, count - 1, flags);
                        task->words[count]->x = 0;
                        task->words[count]->line = line + 1;
                        for (; first < count; first++) {
                            task->words[first]->y += rect.h;
                        }
                    }
                    if (rect.w < x) {
                        rect.w = x;
                    }
                    x = info.w;
                    rect.h += metrics.lineSpacing;
                    line++;
                }
                if (info.newline) {
                    text++;
                } else {
                    count++;
                }
            }
        }
    }
    if (rect.w < x) {
        rect.w = x;
    }
    if (task) {
        fontTaskAlignLine(task, x, first, count - 1, flags);
        for (; first < count; first++) {
            task->words[first]->y += rect.h;
        }
    }
    rect.h += metrics.lineSpacing;
    if (task) {
        fontTaskAlignCanvas(task, &rect, flags);
        task->flags &= ~0x10;
    }
    return rect;
}

void fontTaskAlignLine(FontTask *task, short width, short first, short last, int flags)
{
    short offset = 0;
    short i;
    short total;
    short x;
    short full;
    short gap;

    task->words[first]->x = 0;
    if (!(flags & 0x20000)) {
        if (flags & 0x40000) {
            offset = task->rect.w - width;
        } else if (flags & 0x200000) {
            offset = (task->rect.w - width) / 2;
        } else if (flags & 0x2000000) {
            total = 0;
            for (i = first; i <= last; i++) {
                total += task->words[i]->w;
            }
            if (total < (full = task->rect.w)) {
                gap = full - total;
                if (first < last) {
                    gap = (full - total) / (last - first);
                }
                x = 0;
                for (i = first; i <= last; i++) {
                    task->words[i]->x = x;
                    x += gap + task->words[i]->w;
                }
            }
        }
    }
    if (offset) {
        for (i = first; i <= last; i++) {
            task->words[i]->x += offset;
        }
    }
}

void fontTaskAlignCanvas(FontTask *task, SRect *rect, int flags)
{
    short total;
    short i;
    short j;
    short tallest;
    short gap;
    short line;
    short y;

    task->xOffset = task->yOffset = 0;
    if (!(flags & 0x80000)) {
        if (flags & 0x100000) {
            task->yOffset = task->rect.h - rect->h;
        } else if (flags & 0x400000) {
            task->yOffset = (task->rect.h - rect->h) / 2;
        } else if (flags & 0x1000000) {
            if (task->rect.h > rect->h) {
                if (task->wordCount > 0) {
                    total = 0;
                    i = 0;
                    while (i < task->wordCount) {
                        tallest = 0;
                        line = task->words[i]->line;
                        while (line == task->words[i]->line && i < task->wordCount) {
                            if (tallest < task->words[i]->h) {
                                tallest = task->words[i]->h;
                            }
                            i++;
                        }
                        total += tallest;
                    }
                    gap = task->rect.h - total;
                    line = task->words[task->wordCount - 1]->line + 1;
                    if (line > 1) {
                        gap /= line - 1;
                    }
                    i = 0;
                    y = 0;
                    while (i < task->wordCount) {
                        tallest = 0;
                        j = i;
                        line = task->words[i]->line;
                        while (line == task->words[i]->line && i < task->wordCount) {
                            if (tallest < task->words[i]->h) {
                                tallest = task->words[i]->h;
                            }
                            i++;
                        }
                        for (; j < i; j++) {
                            task->words[j]->y = y + gap * task->words[j]->line;
                        }
                        y += tallest;
                    }
                    rect->h = task->rect.h;
                }
            }
        }
    }
    if (flags & 0x800000) {
        task->xOffset = (task->rect.w - rect->w) / 2;
    }
}

/* Not matching yet, so it is left out of the build. One instruction differs:
   at 0x8002FC30 the original adds rect.x and xOffset the other way around. */
#if 0
/* Draws a word. One that is off the canvas is taken out of video memory. */
void fontTaskWordTextureRender(FontTask *task, short index, int *ot)
{
    SRect cut = { 0, 0, 0, 0 };
    Word *word = task->words[index];
    SRect *clip = &task->clip;
    short x = task->xOffset + task->rect.x + word->x;
    short y = task->rect.y + task->yOffset + word->y;
    short w = word->w;
    short h = word->h;

    if (clip->x + clip->w < x || x + w < clip->x || y > clip->y + clip->h || y + h < clip->y) {
        if (word->flags & 1) {
            fontTaskWordVRAMFree(word);
            if (word->pixels) {
                fontTaskWordTextureFree(word);
            }
        }
    } else {
        if (!(word->flags & 1)) {
            if (word->pixels == 0) {
                fontTaskWordTextureAlloc(task, index);
            }
            fontTaskWordVRAMLoad(word);
        }
        if (x < clip->x) {
            cut.x = clip->x - x;
            cut.w -= cut.x;
        }
        if (clip->x + clip->w < x + w) {
            cut.w -= x + w - (clip->x + clip->w);
        }
        if (y < clip->y) {
            cut.y = clip->y - y;
            cut.h -= cut.y;
        }
        if (clip->y + clip->h < y + h) {
            cut.h -= y + h - (clip->y + clip->h);
        }
        setlen(D_80094BE4[0], 9);
        setcode(D_80094BE4[0], 0x2C);
        D_80094BE4[0]->r0 = task->r;
        D_80094BE4[0]->g0 = task->g;
        D_80094BE4[0]->b0 = task->b;
        D_80094BE4[0]->x0 = x + cut.x;
        D_80094BE4[0]->y0 = y + cut.y;
        D_80094BE4[0]->x1 = x + cut.x + w + cut.w;
        D_80094BE4[0]->y1 = y + cut.y;
        D_80094BE4[0]->x2 = x + cut.x;
        D_80094BE4[0]->y2 = y + cut.y + h + cut.h;
        D_80094BE4[0]->x3 = x + cut.x + w + cut.w;
        D_80094BE4[0]->y3 = y + cut.y + h + cut.h;
        D_80094BE4[0]->clut = fontTaskGetClutId(task->handle);
        D_80094BE4[0]->tpage = word->page;
        D_80094BE4[0]->u0 = word->u + cut.x;
        D_80094BE4[0]->v0 = word->v + cut.y;
        D_80094BE4[0]->u1 = word->u + cut.x + w + cut.w;
        D_80094BE4[0]->v1 = word->v + cut.y;
        D_80094BE4[0]->u2 = word->u + cut.x;
        D_80094BE4[0]->v2 = word->v + cut.y + h + cut.h;
        D_80094BE4[0]->u3 = word->u + cut.x + w + cut.w;
        D_80094BE4[0]->v3 = word->v + cut.y + h + cut.h;
        setSemiTrans(D_80094BE4[0], 0);
        AddPrim(ot, D_80094BE4[0]);
        D_80094BE4[0]++;
    }
}
#endif

/* Draws the part of the canvas that is inside the clip. */
void fontTaskRenderBkCanvas(FontTask *task, int *ot)
{
    SRect rect;
    short cut;

    if (task && task->canvas) {
        if (!(task->rect.x > task->clip.x + task->clip.w || task->rect.x + task->rect.w < task->clip.x || task->rect.y > task->clip.y + task->clip.h || task->rect.y + task->rect.h < task->clip.y)) {
            rect = task->rect;
            if (task->clip.x > task->rect.x) {
                cut = task->clip.x - task->rect.x;
                rect.x += cut;
                rect.w -= cut;
            }
            if (task->clip.x + task->clip.w < task->rect.x + task->rect.w) {
                rect.w -= task->rect.x + task->rect.w - (task->clip.x + task->clip.w);
            }
            if (task->clip.y > task->rect.y) {
                cut = task->clip.y - task->rect.y;
                rect.y += cut;
                rect.h -= cut;
            }
            if (task->clip.y + task->clip.h < task->rect.y + task->rect.h) {
                rect.h -= task->rect.y + task->rect.h - (task->clip.y + task->clip.h);
            }
            setlen(D_80094BE4[0], 5);
            setcode(D_80094BE4[0], 0x28);
            ((PolyF4 *)D_80094BE4[0])->r0 = task->canvasR;
            ((PolyF4 *)D_80094BE4[0])->g0 = task->canvasG;
            ((PolyF4 *)D_80094BE4[0])->b0 = task->canvasB;
            ((PolyF4 *)D_80094BE4[0])->x0 = rect.x;
            ((PolyF4 *)D_80094BE4[0])->y0 = rect.y;
            ((PolyF4 *)D_80094BE4[0])->x1 = rect.x + rect.w;
            ((PolyF4 *)D_80094BE4[0])->y1 = rect.y;
            ((PolyF4 *)D_80094BE4[0])->x2 = rect.x;
            ((PolyF4 *)D_80094BE4[0])->y2 = rect.y + rect.h;
            ((PolyF4 *)D_80094BE4[0])->x3 = rect.x + rect.w;
            ((PolyF4 *)D_80094BE4[0])->y3 = rect.y + rect.h;
            setSemiTrans(D_80094BE4[0], task->canvasBlend);
            AddPrim(ot, D_80094BE4[0]);
            D_80094BE4[0]++;
            setlen(D_80094BE4[0], 1);
            ((DrawTPage *)D_80094BE4[0])->code = 0xE1000000;
            AddPrim(ot, D_80094BE4[0]);
            D_80094BE4[0]++;
        }
    }
}

void fontTaskRenderFullCanvas(FontTask *task, int *ot)
{
    if (task && task->canvas) {
        setlen(D_80094BE4[0], 5);
        setcode(D_80094BE4[0], 0x28);
        ((PolyF4 *)D_80094BE4[0])->r0 = task->canvasR;
        ((PolyF4 *)D_80094BE4[0])->g0 = task->canvasG;
        ((PolyF4 *)D_80094BE4[0])->b0 = task->canvasB;
        ((PolyF4 *)D_80094BE4[0])->x0 = 0;
        ((PolyF4 *)D_80094BE4[0])->y0 = 0;
        ((PolyF4 *)D_80094BE4[0])->x1 = 511;
        ((PolyF4 *)D_80094BE4[0])->y1 = 0;
        ((PolyF4 *)D_80094BE4[0])->x2 = 0;
        ((PolyF4 *)D_80094BE4[0])->y2 = 239;
        ((PolyF4 *)D_80094BE4[0])->x3 = 511;
        ((PolyF4 *)D_80094BE4[0])->y3 = 239;
        setSemiTrans(D_80094BE4[0], task->canvasBlend);
        AddPrim(ot, D_80094BE4[0]);
        D_80094BE4[0]++;
        setlen(D_80094BE4[0], 1);
        ((DrawTPage *)D_80094BE4[0])->code = 0xE1000000;
        AddPrim(ot, D_80094BE4[0]);
        D_80094BE4[0]++;
    }
}

/* Taking out the only task writes to address 4, because there is no next one. */
void fontTaskDataRemove(FontTask *task)
{
    if (task) {
        if (fontTask.list == task) {
            fontTask.list = task->next;
            fontTask.list->prev = 0;
        }
        if (task->next) {
            task->next->prev = task->prev;
        }
        if (task->prev) {
            task->prev->next = task->next;
        }
        task->next = 0;
        task->prev = 0;
    }
}

void fontTaskWordFree(Word *word)
{
    if (word) {
        if (word->pixels) {
            fontTaskWordTextureFree(word);
        }
        if (word->flags & 1) {
            fontTaskWordVRAMFree(word);
            word->flags &= ~1;
        }
        RTA_memFree2(word);
    }
}

/* Draws a word's picture in memory. */
void fontTaskWordTextureAlloc(FontTask *task, short index)
{
    CharInfo character;
    FontMetrics metrics;
    WordInfo info;
    Word *word;
    char *text;
    short size;
    short x;
    char c;

    if (task) {
        word = task->words[index];
        size = word->w * word->h;
        switch (task->flags & 0xE) {
        case 2:
            size /= 2;
            break;
        case 4:
            break;
        default:
            size *= 2;
            break;
        }
        if (size > 0) {
            word->pixels = RTA_memCAlloc2(size);
            if (word->pixels) {
                text = word->text;
                fontDataGetFontInfo(task->font, &metrics);
                fontTaskWordGetInfo(task->font, text, task->flags, &info);
                x = 0;
                while ((c = *text) != '\n' && c != 0 && c != ' ') {
                    fontDataTextureDrawCharacter(task->font, c, x, info.top, word);
                    fontDataGetCharInfo(task->font, *text, task->flags, &character);
                    x += character.w + metrics.spacing;
                    text++;
                }
            }
        }
    }
}

void fontTaskWordTextureFree(Word *word)
{
    if (word) {
        if (word->pixels) {
            RTA_memFree2(word->pixels);
            word->pixels = 0;
        }
    }
}

/* Moves a word's picture to video memory. */
void fontTaskWordVRAMLoad(Word *word)
{
    Rect rect;

    if (!(word->flags & 1)) {
        if (word->flags & 2) {
            word->block = RTA_allocVram(word->w + 4, word->h + 1, 4, &word->page);
            rect.w = word->w / 4;
        } else if (word->flags & 4) {
            word->block = RTA_allocVram(word->w + 2, word->h + 1, 8, &word->page);
            rect.w = word->w / 2;
        } else if (word->flags & 8) {
            word->block = RTA_allocVram(word->w + 1, word->h + 1, 16, &word->page);
            rect.w = word->w;
        }
        rect.x = D_800C2C4E[word->block].x;
        rect.y = D_800C2C4E[word->block].y;
        rect.h = word->h;
        LoadImage(&rect, (unsigned long *)word->pixels);
        word->flags |= 1;
    }
}
