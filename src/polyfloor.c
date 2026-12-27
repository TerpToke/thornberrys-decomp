/* The floor of a room, which is made of triangles: which one a point is on, how high the floor
   is there, and what happens when an actor walks off its edge. A corner number, and the number
   of the edge that starts there, is 0 to 2. 0xFFFF is no triangle. */

#include "level.h"

typedef struct VECTOR {
    int vx;
    int vy;
    int vz;
    int pad;
} VECTOR;

typedef struct Face {
    Vector corners[3];
    unsigned short neighborCount; /* 0x24 */
    unsigned short neighbors[15];
    Vector edges[3];       /* 0x44, the way each edge goes */
    Vector edgeNormals[3]; /* 0x68, for a wall standing on each edge */
    Vector normal;         /* 0x8C */
    int edgeDistances[3];  /* 0x98 */
    int distance;          /* 0xA4 */
    int unkA8;
} Face;

/* One of the things in a room. */
typedef struct Floor {
    union {
        int size;
        unsigned char used;
    } u;
    unsigned short type;   /* 0x04, 13 for a floor */
    char unk06[2];
    unsigned short faceCount; /* 0x08 */
    Face faces[1];         /* 0x0C */
} Floor;

extern int printf(char *format, ...);
extern int OnFloorQuery(Vector *point, int *poly);
extern void VectorNormal(VECTOR *in, VECTOR *out);
extern int RTA_mathVectorDotProduct(Vector *a, Vector *b);
extern void RTA_mathLinePlaneIntersect(Vector *normal, int distance, Vector *from, Vector *to, Vector *hit);
void adjustLocation(Vector *move, Vector *edge, Vector *from, Vector *out, int face, int edgeNumber);
int findFloorCrossingNeighbor(Vector *to, Vector *from, unsigned short poly, Vector *crossing);
int findFaceForPoint(Vector *point, unsigned short face);

extern Floor *D_8008DA78;         /* the list of things in the room */
extern Floor *D_8008DB20;         /* the room's floor, or 0 */
extern unsigned short D_8008DB24; /* how many are in D_800D28B0. Nothing is ever put there. */
extern unsigned char D_8008DB28;
extern int D_8008DB2C;            /* how many edges are in D_800D2A40 */
extern unsigned short D_800D28B0[200];
extern Vector D_800D2A40[];       /* the two ends of each edge around the floor */

void initPolyfloor(void)
{
    Floor *item;

    D_8008DB20 = 0;
    D_8008DB24 = 0;
    for (item = D_8008DA78; item->u.used; item = (Floor *)((char *)item + item->u.size)) {
        if (item->type == 13) {
            D_8008DB20 = item;
        }
    }
}

int findMin(int a, int b, int c)
{
    int min = a;

    if (min > b) {
        min = b;
    }
    if (min > c) {
        min = c;
    }
    return min;
}

int findMax(int a, int b, int c)
{
    int max = a;

    if (max < b) {
        max = b;
    }
    if (max < c) {
        max = c;
    }
    return max;
}

/* Which side of an edge a point is on, seen from above: 1, -1, or 0 for right on it. */
int findFacing(unsigned short face, unsigned char edge, Vector *point)
{
    Vector *along = &D_8008DB20->faces[face].edges[edge];
    Vector offset;
    int side;

    offset.x = point->x - D_8008DB20->faces[face].corners[edge].x;
    offset.z = point->z - D_8008DB20->faces[face].corners[edge].z;
    side = offset.z * along->x - offset.x * along->z;
    if (side > 0) {
        return 1;
    }
    if (side < 0) {
        return -1;
    }
    return 0;
}

int doesLineCrossEdge(Vector *from, Vector *to, unsigned short face, unsigned short edge, Vector *hit)
{
    Vector start;
    Vector end;
    Vector normal;
    Vector point;
    int xMin;
    int zMin;
    int xMax;
    int zMax;
    int distance;

    if (hit) {
        hit->x = hit->y = hit->z = 0;
    }
    switch (edge) {
        case 0:
            start = D_8008DB20->faces[face].corners[0];
            end = D_8008DB20->faces[face].corners[1];
            break;
        case 1:
            start = D_8008DB20->faces[face].corners[1];
            end = D_8008DB20->faces[face].corners[2];
            break;
        case 2:
            start = D_8008DB20->faces[face].corners[2];
            end = D_8008DB20->faces[face].corners[0];
            break;
    }
    xMin = start.x < end.x ? start.x : end.x;
    zMin = start.z < end.z ? start.z : end.z;
    xMax = start.x > end.x ? start.x : end.x;
    zMax = start.z > end.z ? start.z : end.z;
    if (from->x < xMin && to->x < xMin) {
        return 0;
    }
    if (from->x > xMax && to->x > xMax) {
        return 0;
    }
    if (from->z < zMin && to->z < zMin) {
        return 0;
    }
    if (from->z > zMax && to->z > zMax) {
        return 0;
    }
    if (findFacing(face, edge, from) == findFacing(face, edge, to)) {
        return 0;
    }
    normal = D_8008DB20->faces[face].edgeNormals[edge];
    distance = D_8008DB20->faces[face].edgeDistances[edge];
    RTA_mathLinePlaneIntersect(&normal, distance, from, to, &point);
    if ((point.x < xMax && point.x > xMin) || (point.z < zMax && point.z > zMin)) {
        if (hit) {
            *hit = point;
        }
        return 1;
    }
    return 0;
}

/* Seen from above. */
int isPointInFace(Vector *point, unsigned short face)
{
    Vector flat;

    flat.x = point->x;
    flat.z = point->z;
    if (face == 0xFFFF) {
        return 0;
    }
    if (findMin(D_8008DB20->faces[face].corners[0].x, D_8008DB20->faces[face].corners[1].x,
                D_8008DB20->faces[face].corners[2].x) > flat.x) {
        return 0;
    }
    if (findMin(D_8008DB20->faces[face].corners[0].z, D_8008DB20->faces[face].corners[1].z,
                D_8008DB20->faces[face].corners[2].z) > flat.z) {
        return 0;
    }
    if (findMax(D_8008DB20->faces[face].corners[0].x, D_8008DB20->faces[face].corners[1].x,
                D_8008DB20->faces[face].corners[2].x) < flat.x) {
        return 0;
    }
    if (findMax(D_8008DB20->faces[face].corners[0].z, D_8008DB20->faces[face].corners[1].z,
                D_8008DB20->faces[face].corners[2].z) < flat.z) {
        return 0;
    }
    if (findFacing(face, 0, &flat) == 1) {
        return 0;
    }
    if (findFacing(face, 1, &flat) == 1) {
        return 0;
    }
    if (findFacing(face, 2, &flat) == 1) {
        return 0;
    }
    return 1;
}

/* Whether a triangle has a corner in the same place. */
int isSharedVert(Vector *corner, unsigned short face)
{
    Vector *corners = D_8008DB20->faces[face].corners;
    unsigned char i;

    for (i = 0; i < 3; i++) {
        if (corner->x == corners[i].x && corner->y == corners[i].y && corner->z == corners[i].z) {
            return 1;
        }
    }
    return 0;
}

/* Which edge of a triangle is shared with another one, or 3 for none. */
int isFaceNeighbor(unsigned short face, unsigned short other)
{
    if (isSharedVert(&D_8008DB20->faces[face].corners[0], other)) {
        if (isSharedVert(&D_8008DB20->faces[face].corners[1], other)) {
            return 0;
        }
        if (isSharedVert(&D_8008DB20->faces[face].corners[2], other)) {
            return 2;
        }
    } else if (isSharedVert(&D_8008DB20->faces[face].corners[1], other) &&
               isSharedVert(&D_8008DB20->faces[face].corners[2], other)) {
        return 1;
    }
    return 3;
}

/* Whether an edge has no other triangle on it, so the floor ends there. */
int isFaceEdgeWorldEdge(unsigned short face, unsigned char edge)
{
    unsigned short i;

    for (i = 0; i < D_8008DB20->faces[face].neighborCount && i < 3; i++) {
        if (edge == isFaceNeighbor(face, D_8008DB20->faces[face].neighbors[i])) {
            return 0;
        }
    }
    return 1;
}

/* The other way around than its name: 1 if there is a triangle on all three edges. */
int isFaceOnWorldEdge(unsigned short face)
{
    unsigned short shared[3];
    int edge;
    unsigned short i;

    shared[0] = shared[1] = shared[2] = 0;
    for (i = 0; i < D_8008DB20->faces[face].neighborCount && i < 3; i++) {
        edge = (unsigned short)isFaceNeighbor(face, D_8008DB20->faces[face].neighbors[i]);
        if (edge != 3) {
            shared[edge] = 1;
        }
    }
    for (i = 0; i < 3; i++) {
        if (!shared[i]) {
            return 0;
        }
    }
    return 1;
}

/* Follows a line over the floor from one triangle to the next. Returns -1 if it gets there, and
   the last triangle if the floor ends first. */
int traceLine(Vector *from, Vector *to, int unused)
{
    unsigned short start;
    unsigned short end;
    unsigned short face;
    unsigned short previous;
    unsigned short next;
    unsigned short n;
    unsigned char edge;
    unsigned char i;
    int crossed;

    D_8008DB24 = 0;
    D_8008DB28 = 0;
    for (n = 0; n < 200; n++) {
        D_800D28B0[n] = 0xFFFF;
    }
    start = findFaceForPoint(from, 0xFFFF);
    end = findFaceForPoint(to, 0xFFFF);
    if (start == 0xFFFF || end == 0xFFFF) {
        return 0;
    }
    face = start;
    previous = 0xFFFF;
    while (face != end) {
        crossed = 0;
        for (i = 0; i < D_8008DB20->faces[face].neighborCount && !crossed; i++) {
            next = D_8008DB20->faces[face].neighbors[i];
            edge = isFaceNeighbor(face, next);
            if (edge != 3 && next != previous) {
                if (D_8008DB28 > 10 || D_8008DB24 == 200) {
                    if (D_8008DB28 > 10) {
                        printf("!! CANSEE STACK LOOP!!\n");
                    } else {
                        printf("!! CANSEE STACK OVERFLOW!!\n");
                    }
                    printf("CanseeStack Dump:\n");
                    for (n = 0; n < D_8008DB24; n++) {
                        printf("%d == %d\n", n, D_800D28B0[n]);
                    }
                    return face;
                }
                if (next == end) {
                    return -1;
                }
                if (doesLineCrossEdge(from, to, face, edge, 0)) {
                    previous = face;
                    face = next;
                    crossed = 1;
                }
            }
        }
        if (crossed != 1) {
            return face;
        }
    }
    return -1;
}

/* The triangle that a point is on. Tries face first, then the ones next to it, then all. */
int findFaceForPoint(Vector *point, unsigned short face)
{
    unsigned short i;

    if (face != 0xFFFF) {
        if (isPointInFace(point, face)) {
            return face;
        }
        for (i = 0; i < D_8008DB20->faces[face].neighborCount; i++) {
            if (isPointInFace(point, D_8008DB20->faces[face].neighbors[i])) {
                return D_8008DB20->faces[face].neighbors[i];
            }
        }
    }
    for (i = 0; i < D_8008DB20->faceCount; i++) {
        if (isPointInFace(point, i)) {
            return i;
        }
    }
    return 0xFFFF;
}

/* Where an actor ends up that tries to walk off the floor. Returns 0, and stays where it was,
   if there is no place for it. */
int findFloorCrossing2(Vector *to, Vector *from, unsigned short poly, Vector *crossing)
{
    Vector start;
    Vector end;
    Vector move;
    Vector hit;
    int found;
    int face;
    int i;
    int n;
    unsigned short next;

    found = face = poly;
    move = *to;
    for (i = 0; i < 3; i++) {
        if (isFaceEdgeWorldEdge(poly, i)) {
            switch (i) {
                case 0:
                    start = D_8008DB20->faces[face].corners[0];
                    end = D_8008DB20->faces[face].corners[1];
                    if (doesLineCrossEdge(to, from, poly, i, &hit)) {
                        end.x -= start.x;
                        end.y -= start.y;
                        end.z -= start.z;
                        move.x -= from->x;
                        move.y -= from->y;
                        move.z -= from->z;
                        adjustLocation(&move, &end, from, crossing, face, i);
                        if (OnFloorQuery(crossing, &found)) {
                            return 1;
                        }
                    }
                    break;
                case 1:
                    start = D_8008DB20->faces[face].corners[1];
                    end = D_8008DB20->faces[face].corners[2];
                    if (doesLineCrossEdge(to, from, poly, i, &hit)) {
                        end.x -= start.x;
                        end.y -= start.y;
                        end.z -= start.z;
                        move.x -= from->x;
                        move.y -= from->y;
                        move.z -= from->z;
                        adjustLocation(&move, &end, from, crossing, face, i);
                        if (OnFloorQuery(crossing, &found)) {
                            return 1;
                        }
                    }
                    break;
                case 2:
                    start = D_8008DB20->faces[face].corners[2];
                    end = D_8008DB20->faces[face].corners[0];
                    if (doesLineCrossEdge(to, from, poly, i, &hit)) {
                        end.x -= start.x;
                        end.y -= start.y;
                        end.z -= start.z;
                        move.x -= from->x;
                        move.y -= from->y;
                        move.z -= from->z;
                        adjustLocation(&move, &end, from, crossing, face, i);
                        if (OnFloorQuery(crossing, &found)) {
                            return 1;
                        }
                    }
                    break;
            }
        }
    }
    for (n = 0; n < D_8008DB20->faces[face].neighborCount; n++) {
        next = D_8008DB20->faces[face].neighbors[n];
        if (findFloorCrossingNeighbor(to, from, next, crossing)) {
            return 1;
        }
    }
    crossing->x = from->x;
    crossing->y = from->y;
    crossing->z = from->z;
    return 0;
}

/* Takes a small step along an edge instead of over it. If that still crosses the edge, it tries
   four other steps. */
void adjustLocation(Vector *move, Vector *edge, Vector *from, Vector *out, int face, int edgeNumber)
{
    Vector unit;
    Vector hit;
    int along;

    move->y = 0;
    VectorNormal((VECTOR *)edge, (VECTOR *)&unit);
    along = RTA_mathVectorDotProduct(&unit, move);
    if (along > 0) {
        out->z = from->z + (unit.z >> 7);
        out->x = from->x + (unit.x >> 7);
    } else {
        out->z = from->z - (unit.z >> 7);
        out->x = from->x - (unit.x >> 7);
    }
    if (doesLineCrossEdge(out, from, face, edgeNumber, &hit)) {
        if (along > 0) {
            out->z = from->z + 10;
            out->x = from->x + (unit.x >> 7);
        } else {
            out->z = from->z + 10;
            out->x = from->x - (unit.x >> 7);
        }
        if (doesLineCrossEdge(out, from, face, edgeNumber, &hit)) {
            if (along > 0) {
                out->z = from->z + (unit.z >> 7);
                out->x = from->x + 10;
            } else {
                out->z = from->z - (unit.z >> 7);
                out->x = from->x + 10;
            }
            if (doesLineCrossEdge(out, from, face, edgeNumber, &hit)) {
                along = -along;
                if (along > 0) {
                    out->z = from->z + (unit.z >> 7);
                    out->x = from->x + 10;
                } else {
                    out->z = from->z - (unit.z >> 7);
                    out->x = from->x + 10;
                }
                if (doesLineCrossEdge(out, from, face, edgeNumber, &hit)) {
                    /* unit.z for x is surely a mistake. */
                    if (along > 0) {
                        out->z = from->z + 10;
                        out->x = from->x + (unit.z >> 7);
                    } else {
                        out->z = from->z + 10;
                        out->x = from->x - (unit.z >> 7);
                    }
                }
            }
        }
    }
}

/* The first half of findFloorCrossing2, for a triangle next to the one the actor was on. */
int findFloorCrossingNeighbor(Vector *to, Vector *from, unsigned short poly, Vector *crossing)
{
    Vector start;
    Vector end;
    Vector move;
    Vector hit;
    int found;
    int face;
    int i;

    found = face = poly;
    move = *to;
    for (i = 0; i < 3; i++) {
        if (isFaceEdgeWorldEdge(poly, i)) {
            switch (i) {
                case 0:
                    start = D_8008DB20->faces[face].corners[0];
                    end = D_8008DB20->faces[face].corners[1];
                    if (doesLineCrossEdge(to, from, poly, i, &hit)) {
                        end.x -= start.x;
                        end.y -= start.y;
                        end.z -= start.z;
                        move.x -= from->x;
                        move.y -= from->y;
                        move.z -= from->z;
                        adjustLocation(&move, &end, from, crossing, face, i);
                        if (OnFloorQuery(crossing, &found)) {
                            return 1;
                        }
                    }
                    break;
                case 1:
                    start = D_8008DB20->faces[face].corners[1];
                    end = D_8008DB20->faces[face].corners[2];
                    if (doesLineCrossEdge(to, from, poly, i, &hit)) {
                        end.x -= start.x;
                        end.y -= start.y;
                        end.z -= start.z;
                        move.x -= from->x;
                        move.y -= from->y;
                        move.z -= from->z;
                        adjustLocation(&move, &end, from, crossing, face, i);
                        if (OnFloorQuery(crossing, &found)) {
                            return 1;
                        }
                    }
                    break;
                case 2:
                    start = D_8008DB20->faces[face].corners[2];
                    end = D_8008DB20->faces[face].corners[0];
                    if (doesLineCrossEdge(to, from, poly, i, &hit)) {
                        end.x -= start.x;
                        end.y -= start.y;
                        end.z -= start.z;
                        move.x -= from->x;
                        move.y -= from->y;
                        move.z -= from->z;
                        adjustLocation(&move, &end, from, crossing, face, i);
                        if (OnFloorQuery(crossing, &found)) {
                            return 1;
                        }
                    }
                    break;
            }
        }
    }
    return 0;
}

/* How high a plane is at a point. */
int computeYonPlane(Vector *normal, int distance, Vector *point)
{
    return -(distance + (normal->x * point->x + normal->z * point->z)) / normal->y;
}

int findAltitudeAtPoint(Vector *pos, unsigned short poly)
{
    Vector point;
    Vector copy;
    unsigned short face;

    face = findFaceForPoint(pos, poly);
    if (face == 0xFFFF) {
        return pos->y;
    }
    point = copy = *pos;
    return computeYonPlane(&D_8008DB20->faces[face].normal, D_8008DB20->faces[face].distance, &point);
}

/* Which way the floor goes down at a point. Not used. */
void findPolySlope(Vector *slope, Vector *point, unsigned short poly)
{
    unsigned short face;

    face = findFaceForPoint(point, poly);
    if (face == 0xFFFF) {
        slope->x = 0;
        slope->z = 0;
        slope->y = 0;
    } else {
        slope->x = D_8008DB20->faces[face].normal.x;
        slope->z = D_8008DB20->faces[face].normal.z;
        slope->y = 0;
    }
}

/* Whether a point is on the floor. poly is the triangle to try first, and is set to the one
   that was found. */
int polyfloorQuery(Vector *point, int *poly)
{
    if (isPointInFace(point, *poly)) {
        return 1;
    }
    *poly = findFaceForPoint(point, *poly);
    if (*poly == 0xFFFF) {
        return 0;
    }
    return 1;
}

/* The same as traceLine, but knows where to start looking. */
int traceLinePSX(Vector *from, Vector *to, unsigned short poly)
{
    unsigned short start;
    unsigned short end;
    unsigned short face;
    unsigned short previous;
    unsigned short next;
    unsigned short n;
    unsigned char edge;
    unsigned char i;
    int crossed;

    D_8008DB24 = 0;
    D_8008DB28 = 0;
    start = findFaceForPoint(from, poly);
    end = findFaceForPoint(to, 0xFFFF);
    if (start == 0xFFFF || end == 0xFFFF) {
        return 0;
    }
    face = start;
    previous = 0xFFFF;
    while (face != end) {
        crossed = 0;
        for (i = 0; i < D_8008DB20->faces[face].neighborCount && !crossed; i++) {
            next = D_8008DB20->faces[face].neighbors[i];
            edge = isFaceNeighbor(face, next);
            if (edge != 3 && next != previous) {
                if (D_8008DB28 > 10 || D_8008DB24 == 200) {
                    if (D_8008DB28 > 10) {
                        printf("!! CANSEE STACK LOOP!!\n");
                    } else {
                        printf("!! CANSEE STACK OVERFLOW!!\n");
                    }
                    printf("CanseeStack Dump:\n");
                    for (n = 0; n < D_8008DB24; n++) {
                        printf("%d == %d\n", n, D_800D28B0[n]);
                    }
                    return face;
                }
                if (next == end) {
                    return -1;
                }
                if (doesLineCrossEdge(from, to, face, edge, 0)) {
                    previous = face;
                    face = next;
                    crossed = 1;
                }
            }
        }
        if (crossed != 1) {
            return face;
        }
    }
    return -1;
}

/* Where two lines cross, seen from above. This is Franklin Antonio's "Faster Line Segment
   Intersection" from the book Graphics Gems III (1992). Returns 0 if they don't cross, 1 if they
   do, and 2 if they are in line with each other. */
int intersect(Vector *a, Vector *b, Vector *c, Vector *d, int *hit)
{
    int x1 = a->x;
    int y1 = a->z;
    int x2 = b->x;
    int y2 = b->z;
    int x3 = c->x;
    int y3 = c->z;
    int x4 = d->x;
    int y4 = d->z;
    int ax, bx, cx, ay, by, cy, dd, e, f, num, offset;
    short x1lo, x1hi, y1lo, y1hi;

    ax = x2 - x1;
    bx = x3 - x4;
    if (ax < 0) {
        x1lo = x2;
        x1hi = x1;
    } else {
        x1hi = x2;
        x1lo = x1;
    }
    if (bx > 0) {
        if (x1hi < (short)x4 || (short)x3 < x1lo) {
            return 0;
        }
    } else {
        if (x1hi < (short)x3 || (short)x4 < x1lo) {
            return 0;
        }
    }
    ay = y2 - y1;
    by = y3 - y4;
    if (ay < 0) {
        y1lo = y2;
        y1hi = y1;
    } else {
        y1hi = y2;
        y1lo = y1;
    }
    if (by > 0) {
        if (y1hi < (short)y4 || (short)y3 < y1lo) {
            return 0;
        }
    } else {
        if (y1hi < (short)y3 || (short)y4 < y1lo) {
            return 0;
        }
    }
    cx = x1 - x3;
    cy = y1 - y3;
    dd = by * cx - bx * cy;
    f = ay * bx - ax * by;
    if (f > 0) {
        if (dd < 0 || dd > f) {
            return 0;
        }
    } else {
        if (dd > 0 || dd < f) {
            return 0;
        }
    }
    e = ax * cy - ay * cx;
    if (f > 0) {
        if (e < 0 || e > f) {
            return 0;
        }
    } else {
        if (e > 0 || e < f) {
            return 0;
        }
    }
    if (f == 0) {
        return 2;
    }
    if (hit) {
        num = dd * ax;
        offset = (num ^ f) >= 0 ? f / 2 : -f / 2;
        hit[0] = x1 + (num + offset) / f;
        num = dd * ay;
        offset = (num ^ f) >= 0 ? f / 2 : -f / 2;
        hit[1] = y1 + (num + offset) / f;
    }
    return 1;
}

/* Lists the edges around the floor. Not used, and neither are the two below. */
void buildPathEdgeList(void)
{
    Vector *start;
    Vector *end;
    int face;
    int edge;

    D_8008DB2C = 0;
    for (face = 0; face < D_8008DB20->faceCount; face++) {
        if (!isFaceOnWorldEdge(face)) {
            for (edge = 0; edge < 3; edge++) {
                if (isFaceEdgeWorldEdge(face, edge)) {
                    switch (edge) {
                        case 0:
                            start = &D_8008DB20->faces[face].corners[0];
                            end = &D_8008DB20->faces[face].corners[1];
                            break;
                        case 1:
                            start = &D_8008DB20->faces[face].corners[1];
                            end = &D_8008DB20->faces[face].corners[2];
                            break;
                        case 2:
                            start = &D_8008DB20->faces[face].corners[2];
                            end = &D_8008DB20->faces[face].corners[0];
                            break;
                    }
                    D_800D2A40[D_8008DB2C * 2].x = start->x;
                    D_800D2A40[D_8008DB2C * 2].y = 0;
                    D_800D2A40[D_8008DB2C * 2].z = start->z;
                    D_800D2A40[D_8008DB2C * 2 + 1].x = end->x;
                    D_800D2A40[D_8008DB2C * 2 + 1].y = 0;
                    D_800D2A40[D_8008DB2C * 2 + 1].z = end->z;
                    D_8008DB2C++;
                }
            }
        }
    }
}

/* The first edge around the floor that a line crosses, or -1. */
int lineCrossesPathEdge(Vector *from, Vector *to, int *hit)
{
    int i;

    for (i = 0; i < D_8008DB2C; i++) {
        if (intersect(from, to, &D_800D2A40[i * 2], &D_800D2A40[i * 2 + 1], hit)) {
            return i;
        }
    }
    return -1;
}

void getPathEdgeNormal(int edge, Vector *normal)
{
    Vector *start = &D_800D2A40[edge * 2];
    Vector *end = &D_800D2A40[edge * 2 + 1];

    normal->z = -(end->x - start->x);
    normal->y = 0;
    normal->x = end->z - start->z;
}
