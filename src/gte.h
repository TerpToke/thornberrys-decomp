/* The console's 3D math unit. These are built into the compiler; -1 is the value given to
   __evaluate. */

typedef struct SVector {
    short x;
    short y;
    short z;
    short pad;
} SVector;

/* Load three points. */
#define gte_ldv3c(points) \
    { __evaluate(-1, (long)(points)); __asm_start(); \
      __I_lwc2(0, 0, -1); __I_lwc2(1, 4, -1); __I_lwc2(2, 8, -1); \
      __I_lwc2(3, 12, -1); __I_lwc2(4, 16, -1); __I_lwc2(5, 20, -1); __asm_end(); }

/* Work out where they are on the screen. */
#define gte_rtpt() \
    { __asm_start(); __I_nop(); __I_nop(); __I_word(0x4A280030); __asm_end(); }

/* Store their three places on the screen, and their three depths. */
#define gte_stsxy3c(out) \
    { __evaluate(-1, (long)(out)); __asm_start(); \
      __I_swc2(12, 0, -1); __I_swc2(13, 4, -1); __I_swc2(14, 8, -1); __asm_end(); }
#define gte_stsz3c(out) \
    { __evaluate(-1, (long)(out)); __asm_start(); \
      __I_swc2(17, 0, -1); __I_swc2(18, 4, -1); __I_swc2(19, 8, -1); __asm_end(); }

/* Each row is the direction of a lamp. */
#define gte_SetLightMatrix(matrix) \
    { __evaluate(-1, (long)(matrix)); __asm_start(); \
      __I_lw(12, 0, -1); __I_lw(13, 4, -1); __I_ctc2(12, 8); __I_ctc2(13, 9); \
      __I_lw(12, 8, -1); __I_lw(13, 12, -1); __I_lw(14, 16, -1); \
      __I_ctc2(12, 10); __I_ctc2(13, 11); __I_ctc2(14, 12); __asm_end(); }

/* Each column is the color of a lamp. */
#define gte_SetColorMatrix(matrix) \
    { __evaluate(-1, (long)(matrix)); __asm_start(); \
      __I_lw(12, 0, -1); __I_lw(13, 4, -1); __I_ctc2(12, 16); __I_ctc2(13, 17); \
      __I_lw(12, 8, -1); __I_lw(13, 12, -1); __I_lw(14, 16, -1); \
      __I_ctc2(12, 18); __I_ctc2(13, 19); __I_ctc2(14, 20); __asm_end(); }
