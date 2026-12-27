#include "level.h"

/* The table of rooms and helpers for the room being played: switching rooms and cameras,
   and whether one point can be seen from another. */

typedef struct Room {
    int unk00;
    int unk04;
    char *name;            /* 0x08 */
    int unk0C;
    int unk10;
} Room;

/* One entry in the list of things in a room's volume data. size leads to the next one, and
   the list ends at an entry whose first byte is zero. */
typedef struct Item {
    union {
        int size;
        unsigned char used;
    } u;
    unsigned short type;   /* 0x04: 2 is a camera, 4 is its target, 6 is a backdrop */
    char unk06[2];
    Vector pos;            /* 0x08, a backdrop has its number in x */
    int id;                /* 0x14, the camera that a target belongs to */
    char unk18[4];
    int camera;            /* 0x1C, a camera's own number */
} Item;

typedef struct Overlay {
    char unk00[0x14];
    struct { char unk00[0x16]; unsigned short unk16; } *unk14;
} Overlay;

extern Room D_8006176C[46];
extern Item *D_8008DA78;
extern int D_8008DA50;     /* a new camera is waiting */
extern int D_8008DA54;     /* which one */
extern int D_8008DB20;     /* the polygons of the room's floor */

extern int strlen(char *s);
extern int strcmp(char *a, char *b);
extern char toupper(char c);
extern int xaIsPlaying(void);
extern void xaStopNow(void);
extern void RTA_colorCycleFreeAll(void);
extern int DrawSync(int mode);
extern void transferCurrentLayers(int camera);
extern void charsOnOff(void);
extern void RTA_cameraSetPosition(Vector *from, Vector *to);
extern int polyfloorQuery(Vector *point, int *poly);
extern int func_80015758(int a, int b);   /* multiplies two 20.12 numbers */
extern int func_8003BCA0(int angle);      /* cosine */
extern int rayCastVolumes(Vector *from, Vector *to, int a, int b);
extern int traceLine(Vector *from, Vector *to, int a);
extern int traceLinePSX(Vector *from, Vector *to, int poly);
extern void getDirFromAngle(Vector *direction, short heading);
extern void RTA_mathVectorTranslateNormal(Vector *from, Vector *to, Vector *normal);

void roomModuleInit(void)
{
}

int roomCurrent(void)
{
    return D_8008DA88->level;
}

/* Finds a room by its name, which is changed to capitals. */
Room *roomGetFromName(char *name)
{
    int i;
    int next;
    short c;

    for (i = 0; i < 46; i = next) {
        for (c = 0; c < strlen(name); c++) {
            name[c] = toupper(name[c]);
        }
        if (strcmp(D_8006176C[i].name, name) == 0) {
            return &D_8006176C[i];
        }
        next = i + 1;
    }
    return 0;
}

void roomSwitch(signed char room, unsigned char a)
{
    if (xaIsPlaying()) {
        xaStopNow();
    }
    D_8008DA88->unk18 &= ~3;
    D_8008DA88->unk18 |= 1;
    D_8008DA88->nextLevel = room;
    D_8008DA88->unk1C = a;
    RTA_colorCycleFreeAll();
}

/* Finds what a camera looks at. */
Item *findTarget(int camera)
{
    Item *item;

    for (item = D_8008DA78; item->u.used; item = (Item *)((char *)item + item->u.size)) {
        if (item->type == 4 && item->id == camera) {
            return item;
        }
    }
    return 0;
}

Item *findThisBackdrop(int backdrop)
{
    Item *item;

    for (item = D_8008DA78; item->u.used; item = (Item *)((char *)item + item->u.size)) {
        if (item->type == 6 && item->pos.x == backdrop) {
            return item;
        }
    }
    return 0;
}

void setRoomCam(int camera)
{
    D_8008DA50 = 1;
    D_8008DA54 = camera;
}

/* Moves to the camera that setRoomCam asked for. */
void updateRoomCam(void)
{
    int camera;
    Item *item;
    Item *found;

    if (D_8008DA88->unk18 & 3) {
        D_8008DA50 = 0;
        return;
    }
    if (D_8008DA50) {
        D_8008DA50 = 0;
        DrawSync(0);
        camera = D_8008DA88->unk03 = D_8008DA54;
        transferCurrentLayers(camera);
        charsOnOff();
        for (item = D_8008DA78; item->u.used; item = (Item *)((char *)item + item->u.size)) {
            if (item->type == 2) {
                found = item;
                if (found->camera == camera) {
                    RTA_cameraSetPosition(&found->pos, &findTarget(found->camera)->pos);
                    return;
                }
            }
        }
    }
}

void camOverlayAsyncCallback(Overlay *overlay)
{
    overlay->unk14->unk16 = 0;
}

/* Whether a point is on the floor, trying the polygon in poly first and setting it to the one
   found. A room without floor polygons is all floor. */
int OnFloorQuery(Vector *point, int *poly)
{
    if (D_8008DB20) {
        return polyfloorQuery(point, poly);
    }
    return 1;
}

/* Where a ray meets a box. This is Andrew Woo's "Fast Ray-Box Intersection" from the book
   Graphics Gems (1990), changed to whole numbers. Woo divides each distance by the direction,
   but this only uses the direction's sign, so the result is wrong for a slanted ray. */
int getRayIntersect(int *min, int *max, int *origin, int *direction, int *hit)
{
    int side[3];           /* 0 above max, 1 below min, 2 between them */
    int distance[3];
    int plane[3];
    unsigned int i;
    int farthest;
    int along;
    int inside;

    inside = 1;
    for (i = 0; i < 3; i++) {
        if (origin[i] < min[i]) {
            side[i] = 1;
            plane[i] = min[i];
            inside = 0;
        } else if (origin[i] > max[i]) {
            side[i] = 0;
            plane[i] = max[i];
            inside = 0;
        } else {
            side[i] = 2;
        }
    }
    if (inside) {
        hit[0] = origin[0];
        hit[1] = origin[1];
        hit[2] = origin[2];
        return 1;
    }
    for (i = 0; i < 3; i++) {
        if (side[i] != 2 && direction[i] != 0) {
            distance[i] = (plane[i] - origin[i]) << 12;
            if (direction[i] < 0) {
                distance[i] = -distance[i];
            }
        } else {
            distance[i] = -4096;
        }
    }
    farthest = 0;
    for (i = 0; i < 3; i++) {
        if (distance[farthest] < distance[i]) {
            farthest = i;
        }
    }
    along = distance[farthest];
    if (along < 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (farthest != i) {
            hit[i] = origin[i] + (func_80015758(along, direction[i]) >> 12);
            if (hit[i] < min[i] || hit[i] > max[i]) {
                return 0;
            }
        } else {
            hit[i] = plane[i];
        }
    }
    return 1;
}

int canSeeSimple(Vector *from, Vector *to)
{
    if (rayCastVolumes(from, to, 0, 0) == 0 && traceLine(from, to, 0) == -1) {
        return 1;
    }
    return 0;
}

int canSee(Actor *actor, Vector *from, Vector *to, int a, int b)
{
    if (traceLinePSX(from, to, actor->poly) == -1) {
        return 1;
    }
    return 0;
}

/* Whether an actor facing one way can see a point no more than width to either side. */
unsigned char canSeeCone(Actor *actor, Vector *from, Vector *to, int a, int b, short heading, int width)
{
    Vector normal;
    Vector direction;
    int dot;

    if (actor->poly == 0xFFFF) {
        return 0;
    }
    getDirFromAngle(&direction, heading);
    RTA_mathVectorTranslateNormal(from, to, &normal);
    dot = func_80015758(direction.x, normal.x) + func_80015758(direction.y, normal.y)
        + func_80015758(direction.z, normal.z);
    if (dot < func_8003BCA0(width)) {
        return 0;
    }
    return canSee(actor, from, to, a, b);
}
