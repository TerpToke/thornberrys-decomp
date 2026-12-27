/* The ants in the capybara level. They are set up, but nothing ever moves or draws them. */

#include "level.h"

typedef struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char unk03;
} Color;

typedef struct Ant {
    Marker *from;
    Marker *to;
    short unk08;
    short part;            /* 0x0A, part of the level, from its shot zone */
    int delay;             /* 0x0C */
    short used;            /* 0x10 */
} Ant;

typedef struct Line {
    struct Line *next;
    struct Line *prev;
    Vector a;              /* 0x08 */
    Vector b;              /* 0x14 */
    int unk20;
    int unk24;
    int unk28;
    Color colorA;          /* 0x2C */
    Color colorB;          /* 0x30 */
    Color colorC;          /* 0x34 */
    int unk38;
} Line;

extern Marker *findMarker(int id);

extern int D_8008DAA8;            /* time the last update took */
extern Line D_801F7750[100];
extern Ant D_801F8EC0[100];

void capyAntsInit(void)
{
    Volume *volume;
    int i;

    for (i = 0; i < 100; i++) {
        D_801F8EC0[i].from = findMarker(i * 2 + 1);
        D_801F8EC0[i].to = findMarker(i * 2 + 2);
        if (!D_801F8EC0[i].from || !D_801F8EC0[i].to) {
            D_801F8EC0[i].used = 0;
            break;
        }
        D_801F8EC0[i].unk08 = D_801F8EC0[i].used = 1;
        D_801F8EC0[i].delay = D_8008DAA8 + i % 8 * 3;
        D_801F8EC0[i].part = 0;
        for (volume = findVolume(0, 4, "shotzone"); volume; volume = findVolume(volume, 4, "shotzone")) {
            if (pointInVolume(&volume->bounds, &D_801F8EC0[i].from->pos)) {
                D_801F8EC0[i].part = volume->time;
            }
        }
    }
    for (i = 0; i < 100; i++) {
        D_801F7750[i].next = &D_801F7750[i + 1];
        D_801F7750[i].prev = &D_801F7750[i - 1];
        D_801F7750[i].a.x = 0;
        D_801F7750[i].a.y = 0;
        D_801F7750[i].a.z = 0;
        D_801F7750[i].b.x = 0;
        D_801F7750[i].b.y = 0;
        D_801F7750[i].b.z = 0;
        D_801F7750[i].unk20 = 0;
        D_801F7750[i].unk24 = 0;
        D_801F7750[i].unk28 = 0;
        D_801F7750[i].colorA.r = D_801F7750[i].colorA.g = D_801F7750[i].colorA.b = 0;
        D_801F7750[i].colorB.r = D_801F7750[i].colorB.g = D_801F7750[i].colorB.b = 0;
        D_801F7750[i].colorC.r = D_801F7750[i].colorC.g = D_801F7750[i].colorC.b = 0;
        D_801F7750[i].unk38 = 0;
    }
    D_801F7750[0].prev = 0;
    D_801F7750[99].next = 0;
}
