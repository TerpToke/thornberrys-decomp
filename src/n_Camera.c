/* The camera that the 3D models are seen from. */

#include "level.h"
#include "gte.h"

typedef struct VECTOR {
    int vx;
    int vy;
    int vz;
    int pad;
} VECTOR;

typedef struct Camera {
    char unk00[8];
    int fov;               /* 0x08, how far the eye is from the screen */
    char unk0C[0x2C];
} Camera;

extern int func_80015758(int a, int b);   /* multiplies two 20.12 numbers */
extern void RTA_memClear(void *data, int size);
extern void VectorNormal(VECTOR *in, VECTOR *out);
extern void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *out);
extern void SetBackColor(int r, int g, int b);
extern void SetGeomScreen(int distance);
void RTA_cameraResetLS(void);
void RTA_cameraSetAmbientLight(int r, int g, int b);

extern VECTOR D_800C9488;  /* the way the camera looks */
extern VECTOR D_800C9498;  /* down, for the camera */
extern VECTOR D_800C94A8;  /* right, for the camera */
extern VECTOR D_800C94B8;
extern VECTOR D_800C94C8;
extern Camera D_800C94D8;
extern Matrix D_800C9510;
extern Vector D_800C9530;  /* where the camera is */

void RTA_cameraInitModule(void)
{
    RTA_memClear(&D_800C94D8, sizeof(Camera));
    RTA_cameraResetLS();
    RTA_cameraSetAmbientLight(128, 128, 128);
}

/* Turns all lamps off. The place is cleared three times over in x, and never in y and z. */
void RTA_cameraResetLS(void)
{
    Matrix matrix;

    matrix.m[0][0] = 0;
    matrix.m[1][0] = 0;
    matrix.m[2][0] = 0;
    matrix.m[0][1] = 0;
    matrix.m[1][1] = 0;
    matrix.m[2][1] = 0;
    matrix.m[0][2] = 0;
    matrix.m[1][2] = 0;
    matrix.m[2][2] = 0;
    matrix.t.x = 0;
    matrix.t.x = 0;
    matrix.t.x = 0;
    gte_SetColorMatrix(&matrix);
    gte_SetLightMatrix(&matrix);
    SetBackColor(128, 128, 128);
}

void RTA_cameraSetAmbientLight(int r, int g, int b)
{
    SetBackColor(r, g, b);
}

void RTA_cameraSetPosition(Vector *from, Vector *to)
{
    D_800C94C8.vx = to->x - from->x;
    D_800C94C8.vy = to->y - from->y;
    D_800C94C8.vz = to->z - from->z;
    D_800C9530.x = from->x;
    D_800C9530.y = from->y;
    D_800C9530.z = from->z;
    /* Straight up or down has no right side. */
    if (D_800C94C8.vx == 0 && D_800C94C8.vz == 0) {
        D_800C94C8.vz = -1;
    }
    VectorNormal(&D_800C94C8, &D_800C9488);
    D_800C94B8.vx = D_800C94C8.vz;
    D_800C94B8.vy = 0;
    D_800C94B8.vz = -D_800C94C8.vx;
    VectorNormal(&D_800C94B8, &D_800C94A8);
    OuterProduct12(&D_800C9488, &D_800C94A8, &D_800C9498);
    /* The screen's dots aren't square, so make everything 1.6 times as wide. */
    D_800C94A8.vx = func_80015758(D_800C94A8.vx, 6553);
    D_800C94A8.vy = func_80015758(D_800C94A8.vy, 6553);
    D_800C94A8.vz = func_80015758(D_800C94A8.vz, 6553);
    D_800C9510.m[0][0] = D_800C94A8.vx;
    D_800C9510.m[1][0] = D_800C9498.vx;
    D_800C9510.m[2][0] = D_800C9488.vx;
    D_800C9510.m[0][1] = D_800C94A8.vy;
    D_800C9510.m[1][1] = D_800C9498.vy;
    D_800C9510.m[2][1] = D_800C9488.vy;
    D_800C9510.m[0][2] = D_800C94A8.vz;
    D_800C9510.m[1][2] = D_800C9498.vz;
    D_800C9510.m[2][2] = D_800C9488.vz;
    D_800C9510.t.x = -(func_80015758(from->x, D_800C94A8.vx) + func_80015758(from->y, D_800C94A8.vy) +
                       func_80015758(from->z, D_800C94A8.vz));
    D_800C9510.t.y = -(func_80015758(from->x, D_800C9498.vx) + func_80015758(from->y, D_800C9498.vy) +
                       func_80015758(from->z, D_800C9498.vz));
    D_800C9510.t.z = -(func_80015758(from->x, D_800C9488.vx) + func_80015758(from->y, D_800C9488.vy) +
                       func_80015758(from->z, D_800C9488.vz));
}

void RTA_cameraSetFOV(int fov)
{
    SetGeomScreen(D_800C94D8.fov = fov);
}
