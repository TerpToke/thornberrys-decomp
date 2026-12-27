/* Directions from angles, and division of 20.12 fixed-point numbers. */

extern int func_80015758(int a, int b);
extern int func_800157AC(int a, int b);
extern int func_8003BBD0(int angle);
extern int func_8003BCA0(int angle);

typedef struct Vector {
    int x;
    int y;
    int z;
} Vector;

void RTA_mathRot2Dir(int pitch, int yaw, Vector *dir)
{
    int pitchCopy;
    int yawCopy;

    /* The original keeps second copies of both angles; the bytes need them. */
    dir->x = func_80015758(-func_8003BBD0(yawCopy = yaw), func_8003BCA0(pitchCopy = pitch));
    dir->y = func_8003BBD0(pitchCopy);
    dir->z = func_80015758(func_8003BCA0(pitchCopy), func_8003BCA0(yawCopy));
}

int f2012div(int a, int b)
{
    return func_800157AC(a << 4, b << 4) >> 4;
}
