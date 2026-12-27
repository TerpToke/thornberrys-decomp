/* The actors in a room: running them each step, moving them by their animations, turning them
   and finding them. A room's data is one list of items: actors, markers, sprites and more. */

#include "level.h"

#define ACTOR_LIGHTING 0x2      /* its light has to be worked out again */
#define ACTOR_HIDDEN 0x20
#define ACTOR_FLYING 0x2000     /* is not kept on the floor */
#define ACTOR_UNLIT 0x4000
#define ACTOR_UNMIXED 0x8000
#define ACTOR_MOVED 0x10000
#define ACTOR_NO_VOLUMES 0x20000
#define ACTOR_KEEP_HEIGHT 0x40000

#define SEQ_FINISHED 0x10000    /* in Actor.unk4C */
#define NO_POLY 0xFFFF
#define TIMER 0xF2000002

/* One entry in a room's data. size leads to the next one, and the list ends at an entry whose
   first byte is zero. */
typedef struct Item {
    union {
        int size;
        unsigned char used;
    } u;
    unsigned short type;   /* 0x04 */
    char unk06[2];
    int id;                /* 0x08 */
    char unk0C[4];
    int path;              /* 0x10 */
} Item;

enum {
    ITEM_ACTOR = 5,
    ITEM_MARKER = 8,
    ITEM_SPRITE = 16
};

typedef struct AiEntry {
    char name[12];
    int file;              /* 0x0C, the level code it needs, or 0 */
    void (*init)(Actor *actor);
    void (*ai)(Actor *actor);
    void (*response)(unsigned char message, Actor *actor);
    void (*exit)(Actor *actor);
} AiEntry;

/* Where each frame of an object's animations has moved it to. */
typedef struct FrameOffsets {
    unsigned int count;
    Vector offsets[1];
} FrameOffsets;

/* Sony's own vector types. */
typedef struct VECTOR {
    long vx, vy, vz, pad;
} VECTOR;

typedef struct SVECTOR {
    short vx, vy, vz, pad;
} SVECTOR;

typedef struct Sprite {
    char unk00[10];
    char name[1];          /* 0x0A */
} Sprite;

typedef struct MATRIX {
    short m[3][3];
    long t[3];
} MATRIX;

extern AiEntry ThornAI[];
extern Item *D_8008DA78;
extern int IsAiLoaded; /* never set, so the check in initChar does nothing */
extern int timeSinceStart;
extern unsigned int TimeCount;
extern int currentTime;
extern unsigned short stopChars;
extern int Glob_OT_Offset;
extern unsigned int averageTime;
extern unsigned char uniqeActID;
extern unsigned char residentChars[40];
extern unsigned short charAsset[40];

extern int abs(int x);
extern int strcmp(char *a, char *b);
extern int ratan2(int y, int x);
extern Matrix *RotMatrix(SVECTOR *angles, Matrix *matrix);
extern void ApplyMatrix(MATRIX *matrix, SVECTOR *in, VECTOR *out);
extern void VectorNormal(VECTOR *in, VECTOR *out);
extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *out);
extern int GetRCnt(unsigned int counter);
extern int StartRCnt(unsigned int counter);
extern int ResetRCnt(unsigned int counter);

extern int pauseGet(void);
extern int checkVolumes(Actor *actor, Vector *pos);
extern int lightRampRegister(void *color);
extern void lightRampActivate(int ramp, RoomColor *color, int steps, int a);
extern void lightMix(void *color);
extern void lightPoint(Vector *pos);
extern void RTA_max3dSetAnim(Object *object, short move, short frame);
extern void RTA_max3dRender(Object *object, int depth);
extern int RTA_getRawFrameIdx(Object *object, short move, short frame);
extern int RTA_getControllerValue(unsigned short pad);
extern int GetAiIndex(char *name);
extern int overlayLoad(int file, void *dest);
extern int findAltitudeAtPoint(Vector *pos, unsigned short poly);
extern int findFloorCrossing2(Vector *to, Vector *from, unsigned short poly, Vector *crossing);
extern int OnFloorQuery(Vector *point, int *poly);

void runTime(void);
void getDirFromAngle(VECTOR *dir, short angle);
void SetPosition(Object *object, Actor *actor);
int goToSeq(Actor *actor, int seq, int first, int wait);
int getCharacterOffset(Actor *actor, Vector *offset);
int moveCharacter(Actor *actor, Vector *velocity);
int findDistance3D(Vector *a, Vector *b);
Item *findChunk(Item *after, int type);
short RTA_getYawToTarget(Actor *actor, Vector *target);

void runChars(void)
{
    Item *item;
    Actor *actor;

    runTime();
    for (item = D_8008DA78; item->u.used; item = (Item *)((char *)item + item->u.size)) {
        if (item->type == ITEM_ACTOR && (actor = (Actor *)item)->unk42) {
            actor->unk54 += 41;
            if (!(pauseGet() & 1)) {
                actor->ai(actor);
            }
            if (actor->flags & ACTOR_MOVED) {
                if (actor->flags & ACTOR_LIGHTING) {
                    actor->flags &= ~ACTOR_LIGHTING;
                    checkVolumes(actor, &actor->pos);
                    if (!(actor->flags & ACTOR_LIGHTING)) {
                        lightRampActivate(lightRampRegister(actor->light), &D_8008DA88->color, 5, 0);
                    }
                } else if (!(actor->flags & ACTOR_NO_VOLUMES)) {
                    checkVolumes(actor, &actor->pos);
                }
            }
            if (!(actor->flags & ACTOR_HIDDEN) && actor->render) {
                actor->render(actor);
                actor->flags &= ~ACTOR_MOVED;
            }
        }
    }
}

void runTime(void)
{
    if (TimeCount == 0) {
        ResetRCnt(TIMER);
        StartRCnt(TIMER);
        timeSinceStart = 0;
        TimeCount++;
    } else {
        currentTime = GetRCnt(TIMER) / 543;
        ResetRCnt(TIMER);
        timeSinceStart += currentTime;
        averageTime = timeSinceStart / TimeCount;
        TimeCount++;
    }
}

void killChars(void)
{
    Item *item;
    Actor *actor;

    for (item = D_8008DA78; item->u.used; item = (Item *)((char *)item + item->u.size)) {
        if (item->type == ITEM_ACTOR) {
            actor = (Actor *)item;
            if (actor->exit) {
                actor->exit(actor);
            }
            actor->unk42 = 0;
        }
    }
    stopChars = 1;
}

void SetPosition(Object *object, Actor *actor)
{
    Matrix *matrix = (Matrix *)((char *)object->unk10 + 0x1C);
    Vector *pos = &actor->pos;
    VECTOR dir;
    VECTOR side;
    VECTOR up;
    VECTOR front;
    VECTOR flat;

    getDirFromAngle(&dir, actor->heading);
    if (dir.vx == 0 && dir.vz == 0) {
        dir.vz = -1;
    }
    VectorNormal(&dir, &front);
    flat.vx = front.vz;
    flat.vy = 0;
    flat.vz = -front.vx;
    VectorNormal(&flat, &side);
    OuterProduct12(&front, &side, &up);
    matrix->m[0][0] = side.vx;
    matrix->m[1][0] = side.vy;
    matrix->m[2][0] = side.vz;
    matrix->m[0][1] = up.vx;
    matrix->m[1][1] = up.vy;
    matrix->m[2][1] = up.vz;
    matrix->m[0][2] = front.vx;
    matrix->m[1][2] = front.vy;
    matrix->m[2][2] = front.vz;
    matrix->t.x = pos->x;
    matrix->t.y = pos->y;
    matrix->t.z = pos->z;
}

void getDirFromAngle(VECTOR *dir, short angle)
{
    Matrix matrix;
    SVECTOR forward;
    SVECTOR angles;

    forward.vx = 0;
    angles.vx = 0;
    angles.vy = angle;
    forward.vy = 0;
    forward.vz = 4096;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    ApplyMatrix((MATRIX *)&matrix, &forward, dir);
}

void SetPosition2(Object *object, Vector *pos, short angle)
{
    Matrix *matrix = (Matrix *)((char *)object->unk10 + 0x1C);
    VECTOR dir;
    VECTOR side;
    VECTOR up;
    VECTOR front;
    VECTOR flat;

    getDirFromAngle(&dir, angle);
    if (dir.vx == 0 && dir.vz == 0) {
        dir.vz = -1;
    }
    VectorNormal(&dir, &front);
    flat.vx = front.vz;
    flat.vy = 0;
    flat.vz = -front.vx;
    VectorNormal(&flat, &side);
    OuterProduct12(&front, &side, &up);
    matrix->m[0][0] = side.vx;
    matrix->m[1][0] = side.vy;
    matrix->m[2][0] = side.vz;
    matrix->m[0][1] = up.vx;
    matrix->m[1][1] = up.vy;
    matrix->m[2][1] = up.vz;
    matrix->m[0][2] = front.vx;
    matrix->m[1][2] = front.vy;
    matrix->m[2][2] = front.vz;
    matrix->t.x = pos->x;
    matrix->t.y = pos->y;
    matrix->t.z = pos->z;
}

void renderCharacter(Actor *character)
{
    Actor *actor = character;

    if (!(character->flags & ACTOR_UNMIXED)) {
        lightMix(actor->light);
    }
    if (!(character->flags & ACTOR_UNLIT)) {
        lightPoint(&actor->pos);
    }
    RTA_max3dSetAnim(D_800C8AF8[actor->object], actor->move, actor->frame);
    SetPosition(D_800C8AF8[actor->object], actor);
    RTA_max3dRender(D_800C8AF8[actor->object], Glob_OT_Offset);
}

void purgeAllChars(void)
{
    int i;

    for (i = 0; i < 40; i++) {
        residentChars[i] = 0;
    }
}

void initChar(Actor *actor)
{
    int i;
    void (*init)(Actor *actor);

    i = GetAiIndex(actor->name);
    if (IsAiLoaded == 0 && ThornAI[i].file != 0) {
        overlayLoad(ThornAI[i].file, (void *)0x801F6000);
    }
    actor->unk42 = 0;
    actor->object = charAsset[actor->unk08];
    actor->ai = ThornAI[i].ai;
    actor->response = ThornAI[i].response;
    actor->exit = ThornAI[i].exit;
    actor->render = renderCharacter;
    actor->frame = 0;
    actor->move = 0;
    actor->unk4C = 2048;
    actor->heading = 0;
    actor->unk54 = 0;
    actor->unk6A = -1;
    actor->light[0] = 128;
    actor->light[1] = 128;
    actor->light[2] = 128;
    actor->flags = ACTOR_MOVED;
    actor->velocity.x = actor->velocity.y = actor->velocity.z = 0;
    actor->lastOffset.x = actor->lastOffset.y = actor->lastOffset.z = 0;
    if (uniqeActID == 0) {
        uniqeActID++;
    }
    actor->unk8F = uniqeActID;
    uniqeActID++;
    if (actor->unk40 != 0 && actor->unk40 != D_8008DA88->unk03) {
        actor->unk42 = 0;
        actor->unk8F = 0;
    } else {
        actor->unk42 = 1;
    }
    init = ThornAI[i].init;
    init(actor);
}

int readJoystick(int pad)
{
    return RTA_getControllerValue(pad);
}

/* Goes to the animation seq, playing the animation first before it unless first is -1. With wait
   set, the one that is playing now can finish. Returns 0 until seq has started, and then how many
   times it has played, plus 1. A seq of -1 only asks whether the current one has finished. */
int goToSeq(Actor *actor, int seq, int first, int wait)
{
    if (seq == -1) {
        if (actor->unk4C & SEQ_FINISHED) {
            actor->unk4C = 0;
            return 1;
        }
        return 0;
    }
    if (actor->move == seq) {
        if (actor->unk4C & SEQ_FINISHED) {
            actor->unk48++;
        }
        actor->unk4C = 0;
        return actor->unk48 + 1;
    }
    actor->unk48 = 0;
    if (first == -1) {
        if (wait) {
            if (actor->unk4C & SEQ_FINISHED) {
                actor->move = seq;
                actor->frame = 0;
            }
        } else {
            actor->move = seq;
            actor->frame = 0;
        }
    } else if (actor->move == first) {
        if (actor->unk4C & SEQ_FINISHED) {
            actor->move = seq;
            actor->frame = 0;
        }
    } else if (wait) {
        if (actor->unk4C & SEQ_FINISHED) {
            actor->frame = 0;
            actor->move = first;
        }
    } else {
        actor->frame = 0;
        actor->move = first;
    }
    actor->unk4C = 0;
    return 0;
}

int getCharacterOffset(Actor *actor, Vector *offset)
{
    Object *object = D_800C8AF8[actor->object];
    int i;

    i = (unsigned short)RTA_getRawFrameIdx(object, actor->move, actor->frame);
    if (object->offsets == 0) {
        return 0;
    }
    if (object->offsets->count < i) {
        return 0;
    }
    offset->x = object->offsets->offsets[i].x;
    offset->y = object->offsets->offsets[i].y;
    offset->z = object->offsets->offsets[i].z;
    return 1;
}

int moveCharacter(Actor *actor, Vector *velocity)
{
    if (velocity) {
        actor->pos.x += velocity->x;
        actor->pos.y += velocity->y;
        actor->pos.z += velocity->z;
    }
    actor->flags |= ACTOR_MOVED;
    return 1;
}

void moveDistanceDir(short angle, Vector *pos, short distance)
{
    Matrix matrix;
    SVECTOR forward;
    SVECTOR angles;
    Vector move;

    forward.vx = 0;
    angles.vx = 0;
    angles.vy = angle;
    forward.vy = 0;
    forward.vz = distance;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    ApplyMatrix((MATRIX *)&matrix, &forward, (VECTOR *)&move);
    pos->x += move.x;
    pos->y += move.y;
    pos->z += move.z;
}

int walk(Actor *actor)
{
    SVECTOR angles;
    Matrix matrix;
    SVECTOR delta;
    Vector move;
    Vector step;
    Vector target;
    int poly;
    Vector offset;
    Vector origin = {0, 0, 0};
    Vector crossing;
    Vector point;
    int length;
    int distance;
    int scale;

    if (!getCharacterOffset(actor, &offset)) {
        delta.vx = 0;
        delta.vy = 0;
        delta.vz = 0;
    } else {
        if (offset.x == 0 && offset.y == 0 && offset.z == 0) {
            actor->lastOffset.x = 0;
            actor->lastOffset.y = 0;
            actor->lastOffset.z = 0;
            delta.vx = actor->velocity.x;
            delta.vy = actor->velocity.y;
            delta.vz = actor->velocity.z;
            actor->velocity.x = 0;
            actor->velocity.y = 0;
            actor->velocity.z = 0;
        } else {
            actor->velocity.x = delta.vx = offset.x - actor->lastOffset.x;
            actor->velocity.y = delta.vy = offset.y - actor->lastOffset.y;
            actor->velocity.z = delta.vz = offset.z - actor->lastOffset.z;
        }
        actor->lastOffset.x = offset.x;
        actor->lastOffset.y = offset.y;
        actor->lastOffset.z = offset.z;
    }
    length = findDistance3D(&origin, &actor->velocity);
    angles.vx = 0;
    angles.vy = actor->heading;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    ApplyMatrix((MATRIX *)&matrix, &delta, (VECTOR *)&move);
    if (length > 0) {
        step = move;
        target = move;
        target.x += actor->pos.x;
        target.y += actor->pos.y;
        target.z += actor->pos.z;
        if (!(actor->flags & ACTOR_FLYING) && !(actor->flags & ACTOR_KEEP_HEIGHT)) {
            target.y = findAltitudeAtPoint(&target, actor->poly);
        }
        distance = findDistance3D(&actor->pos, &target);
        if (distance != length) {
            scale = abs((length << 12) / distance);
            step.x *= scale;
            step.x >>= 12;
            step.z *= scale;
            step.z >>= 12;
            move.x = step.x;
            move.z = step.z;
        }
    }
    move.x += actor->pos.x;
    move.y += actor->pos.y;
    move.z += actor->pos.z;
    poly = actor->poly;
    if (!(actor->flags & ACTOR_NO_VOLUMES) && !checkVolumes(actor, &move)) {
        return 0;
    }
    if ((actor->flags & ACTOR_FLYING) || OnFloorQuery(&move, &poly) || actor->poly == NO_POLY) {
        actor->unk6A = -1;
        angles.vx = 0;
        angles.vy = actor->heading;
        angles.vz = 0;
        move.x -= actor->pos.x;
        move.y -= actor->pos.y;
        move.z -= actor->pos.z;
        OnFloorQuery(&actor->pos, &poly);
        actor->poly = poly;
        if (poly != NO_POLY) {
            actor->poly = poly;
            if (!(actor->flags & ACTOR_FLYING)) {
                move.y = findAltitudeAtPoint(&actor->pos, actor->poly) - actor->pos.y;
            }
        }
        moveCharacter(actor, &move);
        return 1;
    }
    findFloorCrossing2(&move, &actor->pos, actor->poly, &crossing);
    point = actor->pos;
    point = crossing;
    point.y = findAltitudeAtPoint(&point, actor->poly);
    if (!checkVolumes(actor, &point)) {
        return 0;
    }
    if (OnFloorQuery(&crossing, &poly)) {
        if (poly != NO_POLY) {
            actor->poly = poly;
        }
        crossing.x -= actor->pos.x;
        crossing.y -= actor->pos.y;
        crossing.z -= actor->pos.z;
        if (poly != NO_POLY) {
            if (!(actor->flags & ACTOR_KEEP_HEIGHT)) {
                crossing.y = findAltitudeAtPoint(&actor->pos, actor->poly) - actor->pos.y;
            } else {
                crossing.y = actor->pos.y;
            }
        }
        moveCharacter(actor, &crossing);
    }
    return 0;
}

/* About the length of the line from a to b, without a square root. */
int findDistance3D(Vector *a, Vector *b)
{
    int x;
    int y;
    int z;

    x = abs(a->x - b->x);
    z = abs(a->z - b->z);
    y = abs(a->y - b->y);
    if (x < z) {
        x ^= z;
        z ^= x;
        x ^= z;
    }
    if (x < y) {
        x ^= y;
        y ^= x;
        x ^= y;
    }
    if (z < y) {
        z ^= y;
        y ^= z;
        z ^= y;
    }
    x += y >> 2;
    x += (z >> 2) + ((z >> 5) + (z >> 4));
    return x;
}

int fly(Actor *actor)
{
    SVECTOR angles;
    Matrix matrix;
    SVECTOR delta;
    Vector move;
    Vector step;
    Vector target;
    Vector offset;
    Vector origin = {0, 0, 0};
    int length;
    int distance;
    int scale;

    if (!getCharacterOffset(actor, &offset)) {
        delta.vx = 0;
        delta.vy = 0;
        delta.vz = 0;
    } else {
        if (offset.x == 0 && offset.y == 0 && offset.z == 0) {
            actor->lastOffset.x = 0;
            actor->lastOffset.y = 0;
            actor->lastOffset.z = 0;
            delta.vx = actor->velocity.x;
            delta.vy = actor->velocity.y;
            delta.vz = actor->velocity.z;
            actor->velocity.x = 0;
            actor->velocity.y = 0;
            actor->velocity.z = 0;
        } else {
            actor->velocity.x = delta.vx = offset.x - actor->lastOffset.x;
            actor->velocity.y = delta.vy = offset.y - actor->lastOffset.y;
            actor->velocity.z = delta.vz = offset.z - actor->lastOffset.z;
        }
        actor->lastOffset.x = offset.x;
        actor->lastOffset.y = offset.y;
        actor->lastOffset.z = offset.z;
    }
    length = findDistance3D(&origin, &actor->velocity);
    angles.vx = 0;
    angles.vy = actor->heading;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    ApplyMatrix((MATRIX *)&matrix, &delta, (VECTOR *)&move);
    if (length > 0) {
        step = move;
        target = move;
        target.x += actor->pos.x;
        target.y += actor->pos.y;
        target.z += actor->pos.z;
        distance = findDistance3D(&actor->pos, &target);
        if (distance != length) {
            scale = abs((length << 12) / distance);
            step.x *= scale;
            step.x >>= 12;
            step.z *= scale;
            step.z >>= 12;
            move.x = step.x;
            move.z = step.z;
        }
    }
    move.x += actor->pos.x;
    move.y += actor->pos.y;
    move.z += actor->pos.z;
    actor->unk6A = -1;
    angles.vx = 0;
    angles.vy = actor->heading;
    angles.vz = 0;
    move.x -= actor->pos.x;
    move.y -= actor->pos.y;
    move.z -= actor->pos.z;
    moveCharacter(actor, &move);
    return 1;
}

int nightWalk(Actor *actor)
{
    SVECTOR angles;
    Matrix matrix;
    SVECTOR delta;
    Vector move;
    Vector step;
    Vector target;
    int poly;
    Vector offset;
    Vector origin = {0, 0, 0};
    int length;
    int distance;
    int scale;

    if (!getCharacterOffset(actor, &offset)) {
        delta.vx = 0;
        delta.vy = 0;
        delta.vz = 0;
    } else {
        if (offset.x == 0 && offset.y == 0 && offset.z == 0) {
            actor->lastOffset.x = 0;
            actor->lastOffset.y = 0;
            actor->lastOffset.z = 0;
            if (!(actor->flags & 0x80000)) {
                delta.vx = actor->velocity.x;
                delta.vy = actor->velocity.y;
                delta.vz = actor->velocity.z;
            } else {
                delta.vx = 0;
                delta.vy = 0;
                delta.vz = 0;
            }
            actor->velocity.x = 0;
            actor->velocity.y = 0;
            actor->velocity.z = 0;
        } else {
            actor->velocity.x = delta.vx = offset.x - actor->lastOffset.x;
            actor->velocity.y = delta.vy = offset.y - actor->lastOffset.y;
            actor->velocity.z = delta.vz = offset.z - actor->lastOffset.z;
        }
        actor->lastOffset.x = offset.x;
        actor->lastOffset.y = offset.y;
        actor->lastOffset.z = offset.z;
    }
    length = findDistance3D(&origin, &actor->velocity);
    angles.vx = 0;
    angles.vy = actor->heading;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    ApplyMatrix((MATRIX *)&matrix, &delta, (VECTOR *)&move);
    if (length > 0) {
        step = move;
        target = move;
        target.x += actor->pos.x;
        target.y += actor->pos.y;
        target.z += actor->pos.z;
        if (!(actor->flags & ACTOR_FLYING) && !(actor->flags & ACTOR_KEEP_HEIGHT)) {
            target.y = findAltitudeAtPoint(&target, actor->poly);
        }
        distance = findDistance3D(&actor->pos, &target);
        if (distance != length) {
            scale = abs((length << 12) / distance);
            step.x *= scale;
            step.x >>= 12;
            step.z *= scale;
            step.z >>= 12;
            move.x = step.x;
            move.z = step.z;
        }
    }
    move.x += actor->pos.x;
    move.y += actor->pos.y;
    move.z += actor->pos.z;
    poly = actor->poly;
    if (!(actor->flags & ACTOR_NO_VOLUMES) && !checkVolumes(actor, &move)) {
        return 0;
    }
    if ((actor->flags & ACTOR_FLYING) || OnFloorQuery(&move, &poly)) {
        actor->unk6A = -1;
        angles.vx = 0;
        angles.vy = actor->heading;
        angles.vz = 0;
        move.x -= actor->pos.x;
        move.y -= actor->pos.y;
        move.z -= actor->pos.z;
        OnFloorQuery(&actor->pos, &poly);
        actor->poly = poly;
        if (poly != NO_POLY) {
            actor->poly = poly;
            if (!(actor->flags & ACTOR_FLYING)) {
                move.y = findAltitudeAtPoint(&actor->pos, actor->poly) - actor->pos.y;
            }
        }
        moveCharacter(actor, &move);
        return 1;
    }
    return 0;
}

int climb(Actor *actor)
{
    SVECTOR angles;
    Matrix matrix;
    SVECTOR delta;
    Vector move;
    Vector step;
    Vector target;
    Vector offset;
    Vector origin = {0, 0, 0};
    int length;
    int distance;
    int scale;

    if (!getCharacterOffset(actor, &offset)) {
        delta.vx = 0;
        delta.vy = 0;
        delta.vz = 0;
    } else {
        if (offset.x == 0 && offset.y == 0 && offset.z == 0) {
            actor->lastOffset.x = 0;
            actor->lastOffset.y = 0;
            actor->lastOffset.z = 0;
            delta.vx = 0;
            delta.vy = 0;
            delta.vz = 0;
            actor->velocity.x = 0;
            actor->velocity.y = 0;
            actor->velocity.z = 0;
        } else {
            actor->velocity.x = delta.vx = offset.x - actor->lastOffset.x;
            actor->velocity.y = delta.vy = offset.y - actor->lastOffset.y;
            actor->velocity.z = delta.vz = offset.z - actor->lastOffset.z;
        }
        actor->lastOffset.x = offset.x;
        actor->lastOffset.y = offset.y;
        actor->lastOffset.z = offset.z;
    }
    length = findDistance3D(&origin, &actor->velocity);
    angles.vx = 0;
    angles.vy = actor->heading;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    ApplyMatrix((MATRIX *)&matrix, &delta, (VECTOR *)&move);
    if (length > 0) {
        step = move;
        target = move;
        target.x += actor->pos.x;
        target.y += actor->pos.y;
        target.z += actor->pos.z;
        distance = findDistance3D(&actor->pos, &target);
        if (distance != length) {
            scale = abs((length << 12) / distance);
            step.x *= scale;
            step.x >>= 12;
            step.z *= scale;
            step.z >>= 12;
            move.x = step.x;
            move.z = step.z;
        }
    }
    actor->unk6A = -1;
    angles.vx = 0;
    angles.vy = actor->heading;
    angles.vz = 0;
    checkVolumes(actor, &move);
    moveCharacter(actor, &move);
    return 1;
}

/* The next actor called name after another one, or the first with 0. Without a name, any actor. */
Actor *findCharacter(Item *after, char *name)
{
    char *item;
    Actor *found;

    if (after == 0) {
        item = (char *)D_8008DA78;
    } else {
        item = (char *)after;
        item += ((Item *)item)->u.size;
    }
    for (; ((Item *)item)->u.used; item += ((Item *)item)->u.size) {
        if (((Item *)item)->type == ITEM_ACTOR) {
            if (name == 0) {
                return (Actor *)item;
            }
            found = (Actor *)item;
            if (strcmp(name, found->name) == 0) {
                return (Actor *)item;
            }
        }
    }
    return 0;
}

/* The next item of a type after another one, or the first with 0. */
Item *findChunk(Item *after, int type)
{
    if (after == 0) {
        after = D_8008DA78;
    } else {
        after = (Item *)((char *)after + after->u.size);
    }
    for (; after->u.used; after = (Item *)((char *)after + after->u.size)) {
        if (after->type == type) {
            return after;
        }
    }
    return 0;
}

Item *findMarker(int id)
{
    Item *item;

    for (item = findChunk(0, ITEM_MARKER); item != 0; item = findChunk(item, ITEM_MARKER)) {
        if (item->id == id) {
            return item;
        }
    }
    return 0;
}

Item *findMarkerAI(int id, int path)
{
    Item *item;

    for (item = findChunk(0, ITEM_MARKER); item != 0; item = findChunk(item, ITEM_MARKER)) {
        if (item->id == id && item->path == path) {
            return item;
        }
    }
    return 0;
}

Sprite *findSprite(Item *after, char *name)
{
    char *item;
    Sprite *found;

    if (after == 0) {
        item = (char *)D_8008DA78;
    } else {
        item = (char *)after;
        item += ((Item *)item)->u.size;
    }
    for (; ((Item *)item)->u.used; item += ((Item *)item)->u.size) {
        if (((Item *)item)->type == ITEM_SPRITE) {
            if (name == 0) {
                return (Sprite *)item;
            }
            found = (Sprite *)item;
            if (strcmp(name, found->name) == 0) {
                return (Sprite *)item;
            }
        }
    }
    return 0;
}

short RTA_getYawToTarget(Actor *actor, Vector *target)
{
    int x;
    int z;
    short yaw;

    x = actor->pos.x - target->x;
    z = -(actor->pos.z - target->z);
    yaw = ratan2(x, z);
    yaw += actor->heading;
    while (yaw < -2048) {
        yaw += 4096;
    }
    while (yaw > 2048) {
        yaw -= 4096;
    }
    return yaw;
}

short RTA_getYawToTarget2(Vector *from, Vector *to)
{
    int x;
    int z;
    short yaw;

    x = -(from->x - to->x);
    z = -(from->z - to->z);
    yaw = ratan2(x, z);
    while (yaw < -2048) {
        yaw += 4096;
    }
    while (yaw > 2048) {
        yaw -= 4096;
    }
    return yaw;
}

short RTA_getYawToTargetNight(Vector *from, Vector *to)
{
    int x;
    int z;
    short yaw;

    x = from->x - to->x;
    z = -(from->z - to->z);
    yaw = ratan2(x, z);
    while (yaw < -2048) {
        yaw += 4096;
    }
    while (yaw > 2048) {
        yaw -= 4096;
    }
    return yaw;
}

/* Whether actor faces target to within step. If not and turn is set, it turns by step, or all the
   way when step is 0. */
int RTA_computeDirTo(Actor *actor, Vector *target, short step, int turn)
{
    short yaw;

    yaw = RTA_getYawToTarget(actor, target);
    if (abs(yaw) <= step) {
        return 1;
    }
    if (turn) {
        if (yaw < 0) {
            if (step) {
                actor->heading = actor->heading + step;
            } else {
                actor->heading = actor->heading - yaw;
            }
        } else {
            if (step) {
                actor->heading = actor->heading - step;
            } else {
                actor->heading = actor->heading - yaw;
            }
        }
        while (actor->heading > 2048) {
            actor->heading -= 4096;
        }
        while (actor->heading < -2048) {
            actor->heading += 4096;
        }
    }
    return 0;
}

/* Turns to face target, at most step at a time. left gets the angle that is left, but it is
   wrong: the step is added to the angle where it should be taken off. */
int faceTarget(Actor *actor, Vector *target, short step, short *left)
{
    short yaw;

    yaw = RTA_getYawToTarget(actor, target);
    if (step) {
        if (abs(yaw) <= step) {
            step = abs(yaw);
        }
        if (yaw < 0) {
            actor->heading += step;
            yaw -= step;
        } else {
            actor->heading -= step;
            yaw += step;
        }
        while (actor->heading > 2048) {
            actor->heading -= 4096;
        }
        while (actor->heading < -2048) {
            actor->heading += 4096;
        }
    }
    if (left) {
        *left = yaw;
    }
    return yaw == 0 ? 1 : 0;
}

/* The same as findDistance3D, but without the height. */
int findDistance(Vector *a, Vector *b)
{
    int x;
    int z;

    x = abs(a->x - b->x);
    z = abs(a->z - b->z);
    if (x < z) {
        x ^= z;
        z ^= x;
        x ^= z;
    }
    x += (z >> 2) + ((z >> 5) + (z >> 4));
    return x;
}

int getTime(void)
{
    return timeSinceStart;
}
