/* Actors, names and functions shared by the files of "Raven Lunatics". */

#define ACTOR_DATA \
    union { \
        struct { \
            unsigned char unkA4; \
            unsigned char unkA5; \
            signed char row;          /* 0xA6, 0 to 3 */ \
            signed char column;       /* 0xA7, 0 to 3 */ \
            unsigned char special;    /* 0xA8, a log that spins, or an iceberg that goes under */ \
            unsigned char used;       /* 0xA9, it has a place in this room */ \
            signed char speed;        /* 0xAA */ \
            unsigned char kind;       /* 0xAB, 1 is a log, 2 an iceberg */ \
            unsigned short timer;     /* 0xAC, frames until an iceberg goes under or comes up */ \
            unsigned char sunk;       /* 0xAE */ \
            unsigned char wrapped;    /* 0xAF, it has just gone back to the other side */ \
        } log; \
        struct { \
            int unkA4; \
            char unkA8[4]; \
            unsigned char unkAC; \
            char unkAD; \
            unsigned char hasFish;    /* 0xAE */ \
            char unkAF; \
            int time;                 /* 0xB0, when the last change of seq was */ \
            struct Actor *fish;       /* 0xB4, the fish that jumped to her */ \
            signed char caught;       /* 0xB8, she is in the water */ \
            char unkB9; \
            unsigned char slide;      /* 0xBA, frames of sliding off a log */ \
            unsigned char unkBB; \
        } eliza; \
        struct { \
            unsigned char unkA4; \
            unsigned char unkA5; \
            unsigned char row;        /* 0xA6, 0 is between the bank and the first log */ \
            char unkA7; \
            unsigned char used;       /* 0xA8 */ \
            int distance;             /* 0xAC, how far to swim, only used for target */ \
            unsigned char direction;  /* 0xB0, 0 none, 1 and 2 sideways, 3 and 4 along z, 5 on a log */ \
            int target;               /* 0xB4, where to swim to, but nothing reads it */ \
            unsigned char speed;      /* 0xB8 */ \
            struct Actor *log;        /* 0xBC, the log or iceberg it is on */ \
            short z;                  /* 0xC0, where it swims */ \
            unsigned char carried;    /* 0xC2, the one that Eliza carries, but nothing reads it */ \
        } fish; \
    } u;

#include "level.h"

extern Actor *findCharacter(Actor *after, char *name);
extern Marker *findMarker(int id);
extern int findDistance(Vector *a, Vector *b);
extern int abs(int a);

/* The developers' names for these are known from their linker map. */
extern unsigned char D_8008DEA0;  /* icebergStaySunk */
extern unsigned char D_8008DEA2;  /* ravenWon: the level is ending, so everyone hides */
extern signed char D_8008DEAC;    /* elizaRavenRow: 0 is the near bank, 1 to 4 the logs, 5 the far bank */
extern Actor *D_8008DEB0;         /* elizaLog: the log or iceberg Eliza is on */
extern Marker *D_8008DEB8;        /* elizaRavenMarker: the near bank of the next room */
extern Actor *D_8008DECC;         /* elizaFish: the one she carries */
extern Marker *D_8008DEDC;        /* rightMarker */
extern Marker *D_8008DEE0;        /* leftMarker */
extern Actor *D_8008DEE4;         /* elizaRav */
extern unsigned char D_8008DEE8;  /* logSystemInited: the logs' places have been cleared for this room */

extern Actor *findLogInRow(void);
