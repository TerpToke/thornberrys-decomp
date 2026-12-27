/* The fonts. */

#include "font.h"

typedef struct Glyph {
    unsigned char w;
    unsigned char h;
    signed char top;
    signed char bottom;
    char *pixels;          /* an offset from the start of the font until it is loaded */
} Glyph;

/* A font as it is stored in the FONT chunk. */
typedef struct FontInfo {
    unsigned char id;
    unsigned char size;
    unsigned char unk02;
    unsigned char unk03;
    signed char spacing;
    signed char lineSpacing;
    unsigned short flags;  /* 1 for 4 bits a pixel, 2 for 8 bits */
    Glyph glyphs[256];     /* 0x08 */
} FontInfo;

typedef struct Font {
    struct Font *prev;
    struct Font *next;
    FontInfo *info;
    short clut;            /* 0x0C */
    short handle;          /* 0x0E */
} Font;

typedef struct FontData {
    Font *list;
    short lastHandle;
    Font *last;
} FontData;

extern void RTA_levelRegisterDataType(char *name, int (*handler)());
extern int fontDataModuleChunkHandler(FontInfo *info);
extern void fontDataInfoAdd(FontInfo *info);
extern void fontDataListAdd(Font *font);
extern Font *fontDataListGetPtr(short handle);
extern FontInfo *fontDataInfoGetPtr(short handle);

extern FontData fontData;

void fontDataModuleInit(void)
{
    RTA_memSet(&fontData, 0, sizeof(fontData));
    RTA_levelRegisterDataType("FONT", fontDataModuleChunkHandler);
}

short fontDataGetHandleFromId(int id)
{
    return id + 1;
}

/* With flag 0x100 every character is as wide as the font's size, and with 0x200 every digit
   is as wide as the widest one. */
void fontDataGetCharInfo(short handle, char c, int flags, CharInfo *out)
{
    FontInfo *info;
    short i;
    short w;

    RTA_memSet(out, 0, sizeof(CharInfo));
    info = fontDataInfoGetPtr(handle);
    if (info) {
        if (flags & 0x100) {
            out->w = info->size;
        } else if ((flags & 0x200) && c >= '0' && c <= '9') {
            for (i = 0; i < 10; i++) {
                w = info->glyphs['0' + i].w;
                if (out->w < w) {
                    out->w = w;
                }
            }
        } else {
            out->w = info->glyphs[c].w;
        }
        out->h = info->glyphs[c].h;
        out->top = info->glyphs[c].top;
        out->bottom = info->glyphs[c].bottom;
    }
}

void fontDataGetFontInfo(short handle, FontMetrics *out)
{
    FontInfo *info;

    RTA_memSet(out, 0, sizeof(FontMetrics));
    info = fontDataInfoGetPtr(handle);
    if (info) {
        out->unk00 = info->unk02;
        out->size = info->size;
        out->spacing = info->spacing;
        out->lineSpacing = info->lineSpacing;
        out->unk08 = info->unk03;
        if (info->flags & 1) {
            out->depth = 4;
        } else if (info->flags & 2) {
            out->depth = 8;
        } else {
            out->depth = 16;
        }
    }
}

short fontDataGetClutId(short handle)
{
    short clut = 0;
    Font *font;

    font = fontDataListGetPtr(handle);
    if (font) {
        clut = font->clut;
    }
    return clut;
}

void fontDataSetClutId(short handle, short clut)
{
    Font *font;

    font = fontDataListGetPtr(handle);
    if (font) {
        font->clut = clut;
    }
}

/* Draws a character in a word's picture. y is where its line is. */
void fontDataTextureDrawCharacter(short handle, char c, short x, short y, Word *word)
{
    FontInfo *info;
    short w, h, top;
    short row, col;
    short first, last;
    short pos;
    char *src;
    char *dest;
    unsigned char pixel;
    unsigned char old;
    char color;

    info = fontDataInfoGetPtr(handle);
    if (info) {
        w = info->glyphs[c].w;
        h = info->glyphs[c].h;
        top = info->glyphs[c].top;
        if (x < 0 || x + w > word->w) {
            return;
        }
        first = 0;
        if (y - top < 0) {
            first = -(y - top);
            if (h < first) {
                return;
            }
        }
        last = h;
        if (h + (y - top) >= word->h) {
            last = h - (h + (y - top) - word->h);
            if (first >= last) {
                return;
            }
        }
        src = info->glyphs[c].pixels;
        dest = word->pixels;
        pos = x + word->w * (y - top);
        if (info->flags & 1) {
            for (row = 0; row < h; row++) {
                for (col = 0; col < w; col++) {
                    pixel = *src;
                    if (col & 1) {
                        pixel &= 0xF;
                        src++;
                    } else {
                        pixel >>= 4;
                    }
                    if (pixel) {
                        old = dest[pos / 2];
                        if (pos & 1) {
                            old = (old & 0xF) | (pixel << 4);
                        } else {
                            old = (old & 0xF0) | pixel;
                        }
                        if (row >= first && row < last) {
                            dest[pos / 2] = old;
                        }
                    }
                    pos++;
                }
                pos += word->w - w;
                if (w & 1) {
                    src++;
                }
            }
        } else {
            dest += pos;
            for (row = 0; row < h; row++) {
                for (col = 0; col < w; col++) {
                    if ((color = *src) != 0) {
                        if (row >= first && row < last) {
                            *dest = color;
                        }
                        dest++;
                        src++;
                    } else {
                        src++;
                        dest++;
                    }
                }
                dest += word->w - w;
            }
        }
    }
}

int fontDataModuleChunkHandler(FontInfo *info)
{
    FontInfo *font = info;
    short i;

    if (info) {
        for (i = 0; i < 256; i++) {
            if (info->glyphs[i].w == 0 || info->glyphs[i].h == 0) {
                info->glyphs[i].pixels = 0;
            } else {
                info->glyphs[i].pixels = (char *)info + (int)info->glyphs[i].pixels;
            }
        }
        fontDataInfoAdd(font);
    }
    return -1;
}

void fontDataInfoAdd(FontInfo *info)
{
    Font *font;

    if (info) {
        font = RTA_memCAlloc2(sizeof(Font));
        if (font) {
            font->info = info;
            font->handle = info->id + 1;
            fontDataListAdd(font);
        }
    }
}

FontInfo *fontDataInfoGetPtr(short handle)
{
    FontInfo *info = 0;
    Font *font;

    if (handle) {
        if (handle == fontData.lastHandle) {
            font = fontData.last;
            fontData.lastHandle = handle;
            fontData.last = font;
        } else {
            font = fontDataListGetPtr(handle);
        }
        if (font) {
            info = font->info;
        }
    }
    return info;
}

/* The last font found is meant to be remembered, but it is only stored when it was already
   the last one, so nothing is ever remembered. */
Font *fontDataListGetPtr(short handle)
{
    Font *font = 0;

    if (handle) {
        if (handle == fontData.lastHandle) {
            font = fontData.last;
            fontData.lastHandle = handle;
            fontData.last = font;
        } else {
            for (font = fontData.list; font; font = font->next) {
                if (font->handle == handle) {
                    break;
                }
            }
        }
    }
    return font;
}

void fontDataListAdd(Font *font)
{
    if (font) {
        if (fontData.list == 0) {
            fontData.list = font;
            font->prev = 0;
            fontData.list->next = 0;
        } else {
            font->prev = 0;
            font->next = fontData.list;
            fontData.list->prev = font;
            fontData.list = font;
        }
    }
}
