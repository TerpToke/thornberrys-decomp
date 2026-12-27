/* A buffer for unpacked data. It starts over from the beginning when it is full. */

extern void func_80010640(void *dest, void *source, int size);
extern void func_8001BF68(void *source, void *dest, int *size);

extern unsigned int D_8008DA5C; /* next free offset */
extern unsigned int D_8008DA60; /* buffer size */
extern char *D_8008DA64;        /* buffer start */

void *bufferLocate(int size);

void *RTA_bufferDecompress(void *source, int size, int *outSize, int reserve, unsigned char type)
{
    void *dest = bufferLocate(reserve);

    switch (type) {
    case 0:
        func_80010640(dest, source, size);
        *outSize = size;
        break;
    case 2:
        func_8001BF68(source, dest, outSize);
        break;
    default:
        *outSize = 0;
        break;
    }
    return dest;
}

/* Reserves space, starting over from the beginning when the end is reached. */
void *bufferLocate(int size)
{
    void *start;

    if (D_8008DA5C + size > D_8008DA60) {
        D_8008DA5C = 0;
    }
    start = D_8008DA64 + D_8008DA5C;
    D_8008DA5C += size;
    return start;
}
