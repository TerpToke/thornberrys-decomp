/* Vectors and matrices. A direction is a vector 4096 long. */

#include "level.h"

typedef struct VECTOR {
    int vx;
    int vy;
    int vz;
    int pad;
} VECTOR;

extern int func_80015758(int a, int b);   /* multiplies two 20.12 numbers */
extern void VectorNormal(VECTOR *in, VECTOR *out);
extern void func_8003C080(Matrix *a, Matrix *b); /* turns b by a */

/* The direction from one point to another. */
void RTA_mathVectorTranslateNormal(Vector *from, Vector *to, Vector *normal)
{
    normal->x = to->x - from->x;
    normal->y = to->y - from->y;
    normal->z = to->z - from->z;
    VectorNormal((VECTOR *)normal, (VECTOR *)normal);
}

int RTA_mathVectorDotProduct(Vector *a, Vector *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Does b after a. Only the place goes in out: the turn is left in a. */
void RTA_mathMatrixCombine(Matrix *a, Matrix *b, Matrix *out)
{
    func_8003C080(b, a);
    out->t.x = b->t.x + ((func_80015758(b->m[0][0], a->t.x << 12) + func_80015758(b->m[0][1], a->t.y << 12) +
                          func_80015758(b->m[0][2], a->t.z << 12) + 2048) >> 12);
    out->t.y = b->t.y + ((func_80015758(b->m[1][0], a->t.x << 12) + func_80015758(b->m[1][1], a->t.y << 12) +
                          func_80015758(b->m[1][2], a->t.z << 12) + 2048) >> 12);
    out->t.z = b->t.z + ((func_80015758(b->m[2][0], a->t.x << 12) + func_80015758(b->m[2][1], a->t.y << 12) +
                          func_80015758(b->m[2][2], a->t.z << 12) + 2048) >> 12);
}

/* Where the line between two points meets a plane. */
void RTA_mathLinePlaneIntersect(Vector *normal, int distance, Vector *from, Vector *to, Vector *hit)
{
    int top;
    int bottom;
    int scale;

    *hit = *to;
    hit->x -= from->x;
    hit->y -= from->y;
    hit->z -= from->z;
    top = RTA_mathVectorDotProduct(normal, from);
    bottom = RTA_mathVectorDotProduct(normal, hit);
    top += distance;
    scale = -top / bottom;
    hit->x *= scale;
    hit->y *= scale;
    hit->z *= scale;
    hit->x += from->x;
    hit->y += from->y;
    hit->z += from->z;
}
