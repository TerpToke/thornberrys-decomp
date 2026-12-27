/* The boxes in a room that do something to the actors in them, such as changing the camera or
   the light, or leading to another room. */

#include "level.h"

typedef struct Room {
    int unk00;             /* its number is in the first byte */
    int unk04;
    char *name;            /* 0x08 */
} Room;

/* A picture behind the actors, for one camera. */
typedef struct Backdrop {
    char unk00[8];
    int camera;            /* 0x08 */
    unsigned int picture;  /* 0x0C, where it is in the room's data */
    char unk10[4];
    unsigned short stale;  /* 0x14, 1 if another picture was loaded over it */
    unsigned short loading; /* 0x16 */
} Backdrop;

typedef struct VolumeKind {
    int flags;
    int (*call)(Actor *actor, Volume *volume);
    int next;              /* the number of the next kind */
} VolumeKind;

extern int strcmp(char *a, char *b);
extern int strlen(char *s);
extern char toupper(char c);
extern int sprintf(char *dest, char *format, ...);
extern unsigned int findDistance(Vector *a, Vector *b);
extern int lightRampRegister(void *color);
extern void lightRampActivate(int ramp, RoomColor *color, int steps, int flags);
extern Backdrop *findThisBackdrop(int backdrop);
extern signed char *roomGetFromName(char *name);
extern void setRoomCam(int camera);
extern void roomSwitch(signed char room, unsigned char camera);
extern int bafGetIndexFromName(char *name);
extern int asyncOpenBaf(int file);
extern int asyncGetLength(int file);
extern void RTA_bgloadRequest(int file, int a, unsigned int sectors, int dest, Backdrop *backdrop,
                              int file2, void *callback);
extern void camOverlayAsyncCallback(void *overlay);
extern void RTA_mathVectorTranslateNormal(Vector *from, Vector *to, Vector *normal);
extern int getRayIntersect(int *min, int *max, int *origin, int *direction, int *hit);

extern int D_8008DA68;     /* the room's data */
extern Volume *D_8008DA78; /* the list of things in the room */
extern VolumeKind D_8007E578[];

int vcallBlock(Actor *actor, Volume *volume)
{
    return 0;
}

int vcallZone(Actor *actor, Volume *volume)
{
    if (volume->unk30 & 0x10) {
        return 0;
    }
    return 1;
}

/* Fades an actor to the light in this place, once. */
void vcallLight(Actor *actor, Volume *volume)
{
    RoomColor color;

    if (!(actor->flags & 2)) {
        color.r = volume->time;
        color.g = volume->unk50;
        color.b = volume->unk54;
        lightRampActivate(lightRampRegister(actor->light), &color, 5, 0);
        actor->flags |= 2;
    }
}

/* Changes to another camera, or to another room if the volume has a room's name. */
int vcallSwitch(Actor *actor, Volume *volume)
{
    Backdrop *backdrop;
    signed char *room;

    if (actor->flags & 0x1000) {
        if (*(unsigned char *)volume->name == 0) {
            if (volume->time != D_8008DA88->unk03) {
                backdrop = findThisBackdrop(volume->time);
                if (backdrop && backdrop->loading) {
                    return 0;
                }
                setRoomCam(volume->time);
                return 1;
            }
        } else {
            room = roomGetFromName(volume->name);
            if (room && !(D_8008DA88->unk18 & 3)) {
                roomSwitch(*room, volume->time);
            }
        }
    }
    return 1;
}

/* Loads the picture for one camera over the picture for another. */
int vcallLoad(Actor *actor, Volume *volume)
{
    char name[24];
    Backdrop *backdrop;
    Backdrop *old;
    int file;
    int i;
    int length;
    unsigned int sectors;

    if (actor->flags & 0x1000) {
        backdrop = findThisBackdrop(volume->time);
        if (backdrop && backdrop->stale) {
            backdrop->stale = 0;
            backdrop->loading = 1;
            old = findThisBackdrop(volume->unk50);
            sprintf(name, "%s_C%1.1d.CAM", D_8008DA88->room->name, volume->time);
            length = strlen(name);
            for (i = 0; i < length; i++) {
                name[i] = toupper(name[i]);
            }
            file = asyncOpenBaf(bafGetIndexFromName(name));
            sectors = asyncGetLength(file);
            sectors = (sectors + 2047) >> 11;
            RTA_bgloadRequest(file, 0, sectors, old->picture + D_8008DA68, backdrop, file,
                              camOverlayAsyncCallback);
            if (volume->unk50 != volume->time) {
                old->stale = 1;
            }
        }
    }
    return 1;
}

int pointInVolume(Bounds *bounds, Vector *point)
{
    if (point->x < bounds->xMin + bounds->center.x) {
        return 0;
    }
    if (point->x > bounds->xMax + bounds->center.x) {
        return 0;
    }
    if (point->y < bounds->yMin + bounds->center.y) {
        return 0;
    }
    if (point->y > bounds->yMax + bounds->center.y) {
        return 0;
    }
    if (point->z < bounds->zMin + bounds->center.z) {
        return 0;
    }
    if (point->z > bounds->zMax + bounds->center.z) {
        return 0;
    }
    return 1;
}

/* Whether the line between two points goes through a box, and where it goes in. */
int lineVolumeIntersect(Vector *from, Vector *to, Bounds *bounds, Vector *hit)
{
    Vector min;
    Vector max;
    Vector direction;
    Vector point;

    if (from->x < bounds->xMin + bounds->center.x && to->x < bounds->xMin + bounds->center.x) {
        return 0;
    }
    if (from->x > bounds->xMax + bounds->center.x && to->x > bounds->xMax + bounds->center.x) {
        return 0;
    }
    if (from->y < bounds->yMin + bounds->center.y && to->y < bounds->yMin + bounds->center.y) {
        return 0;
    }
    if (from->y > bounds->yMax + bounds->center.y && to->y > bounds->yMax + bounds->center.y) {
        return 0;
    }
    if (from->z < bounds->zMin + bounds->center.z && to->z < bounds->zMin + bounds->center.z) {
        return 0;
    }
    if (from->z > bounds->zMax + bounds->center.z && to->z > bounds->zMax + bounds->center.z) {
        return 0;
    }
    if (pointInVolume(bounds, from)) {
        return 1;
    }
    if (pointInVolume(bounds, to)) {
        return 1;
    }
    min = max = bounds->center;
    min.x += bounds->xMin;
    min.z += bounds->zMin;
    min.y += bounds->yMin;
    max.x += bounds->xMax;
    max.y += bounds->yMax;
    max.z += bounds->zMax;
    point = *to;
    RTA_mathVectorTranslateNormal(from, to, &direction);
    if (getRayIntersect((int *)&min, (int *)&max, (int *)from, (int *)&direction, (int *)&point)) {
        if (hit) {
            *hit = point;
        }
        return 1;
    }
    return 0;
}

/* The first volume that the line between two points goes through. Without 1 in flags, only the
   ones that block sight count. */
Volume *rayCastVolumes(Vector *from, Vector *to, Vector *hit, int flags)
{
    Volume *volume;
    Volume *nearest;
    unsigned int distance;
    unsigned int least;
    Vector point;
    Vector best;

    volume = findVolume(0, 0, 0);
    least = -1;
    nearest = 0;
    for (; volume; volume = findVolume(volume, 0, 0)) {
        if (lineVolumeIntersect(from, to, &volume->bounds, &point) && ((flags & 1) || (volume->unk30 & 8))) {
            distance = findDistance(from, &point);
            if (distance < least) {
                best = point;
                least = distance;
                nearest = volume;
            }
        }
    }
    if (hit && nearest) {
        *hit = best;
    }
    return nearest;
}

/* The next volume after one, or the first for 0. kind and name can be 0 for any. */
Volume *findVolume(Volume *after, int kind, char *name)
{
    Volume *volume;
    Volume *found;

    if (!after) {
        volume = D_8008DA78;
    } else {
        volume = after;
        ((char *)volume) += volume->u.size;
    }
    for (; volume->u.used; volume = (Volume *)((char *)volume + volume->u.size)) {
        if (volume->type == 14) {
            found = volume;
            if ((!kind || kind == found->bounds.kind) && (!name || strcmp(name, found->name) == 0)) {
                return found;
            }
        }
    }
    return 0;
}

/* The same as rayCastVolumes, for one kind of volume. */
Volume *rayCastVolumeType(Vector *from, Vector *to, Vector *hit, int flags, signed char kind)
{
    int type = kind;
    Volume *volume;
    Volume *nearest;
    unsigned int distance;
    unsigned int least;
    Vector point;
    Vector best;

    volume = findVolume(0, type, 0);
    least = -1;
    nearest = 0;
    for (; volume; volume = findVolume(volume, type, 0)) {
        if (lineVolumeIntersect(from, to, &volume->bounds, &point) && ((flags & 1) || (volume->unk30 & 8))) {
            distance = findDistance(from, &point);
            if (distance < least) {
                best = point;
                least = distance;
                nearest = volume;
            }
        }
    }
    if (hit && nearest) {
        *hit = best;
    }
    return nearest;
}

/* Gives each volume the function for its kind. */
void initAllVolumes(void)
{
    Volume *volume;
    unsigned short i;
    unsigned short kind;

    for (volume = findVolume(0, 0, 0); volume; volume = findVolume(volume, 0, 0)) {
        for (i = 0; (int)i < 9; i++) {
            if (i == volume->bounds.kind) {
                kind = i;
            }
        }
        volume->unk30 = D_8007E578[kind].flags;
        volume->call = D_8007E578[kind].call;
        volume->unk30 |= 1;
    }
}

/* Lets the volumes that a place is in act on an actor. Returns 0 if one of them is in the way. */
int checkVolumes(Actor *actor, Vector *pos)
{
    Volume *volume;
    int clear;

    clear = 1;
    for (volume = findVolume(0, 0, 0); volume; volume = findVolume(volume, 0, 0)) {
        if (pointInVolume(&volume->bounds, pos) && volume->call && !volume->call(actor, volume)) {
            clear = 0;
        }
    }
    return clear;
}
