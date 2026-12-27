/* Actors, names and functions shared by the files of "After the Nile Crocodile". */

#define ACTOR_DATA \
    union { \
        struct { \
            unsigned char unkA4; \
            unsigned char unkA5; \
            signed char row;          /* 0xA6, 0 to 3 */ \
            signed char column;       /* 0xA7, 0 to 4 */ \
            unsigned char unkA8;      /* 0xA8 */ \
            unsigned char used;       /* 0xA9, it has a place in this room */ \
            signed char speed;        /* 0xAA */ \
            unsigned char kind;       /* 0xAB, 1 is a turtle, 2 a crocodile */ \
            unsigned short timer;     /* 0xAC, frames until a crocodile changes */ \
            unsigned char unkAE;      /* 0xAE, a crocodile that can't be stood on */ \
            unsigned char wrapped;    /* 0xAF, it has just gone back to the other side */ \
        } log; \
        struct { \
            int unkA4; \
            char unkA8[4]; \
            unsigned char unkAC; \
            char unkAD; \
            unsigned char unkAE; \
            char unkAF; \
            int time;                 /* 0xB0, when the last change of seq was */ \
            char unkB4[4]; \
            signed char caught;       /* 0xB8 */ \
            char unkB9; \
            unsigned char slide;      /* 0xBA, frames of sliding off a log */ \
        } eliza; \
    } u;

#include "level.h"

extern void RTA_assignDefaultTrans(int a, int b);
extern Actor *findCharacter(Actor *after, char *name);
extern Marker *findMarker(int id);
extern int findDistance(Vector *a, Vector *b);
extern int walk(Actor *actor);
extern int abs(int a);
extern int getTime(void);
extern void func_800178E4(int a, int b, int c);
extern int PSX_sfxIsPlaying(int voice);
extern void PSX_sfxStop(int voice);
extern void xaTest(int file, int channel, int seconds);
extern int xaIsPlaying(void);

extern Actor *D_8008DDC0;         /* the fig */
extern unsigned char D_8008DDD2;  /* Eliza is falling in, so the crocodiles stop changing */
extern unsigned char D_8008DDDA;  /* the level is ending, so everyone hides */
extern signed char D_8008DDDD;    /* Eliza's row: 0 is the near bank, 1 to 4 the logs, 5 the far bank */
extern Actor *D_8008DDE0;         /* the log Eliza is on */
extern Actor *D_8008DE04;         /* the vulture */
extern Marker *D_8008DE10;        /* one side of the river */
extern Marker *D_8008DE14;        /* the other side */
extern Actor *D_8008DE18;         /* Eliza */
extern unsigned char D_8008DE1C;  /* the logs' places have been cleared for this room */
