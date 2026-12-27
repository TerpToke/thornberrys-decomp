/* Actors, names and functions shared by the files of "Savannah Snarl". */

#define ACTOR_DATA \
    union { \
        struct { \
            unsigned char part;       /* 0xA4 */ \
            unsigned char step;       /* 0xA5, how far it is along path */ \
            unsigned char *nearPath;  /* 0xA8, the same as path */ \
            unsigned char *farPath;   /* 0xAC */ \
            unsigned char *path;      /* 0xB0, markers to walk between, 250 or 251 is the end */ \
            unsigned char offPath;    /* 0xB4, it has left its path */ \
            unsigned char unkB5; \
            unsigned char room;       /* 0xB6 */ \
            short turn;               /* 0xB8, how far it still has to turn */ \
            unsigned int audioTime;   /* 0xBC */ \
            struct Marker *target;    /* 0xC0, the marker it is going to */ \
            unsigned char *leavePath; /* 0xC4, the way out of the room */ \
            unsigned char done;       /* 0xC8, 2 at the end of its path */ \
            unsigned char kind;       /* 0xC9, 1 is Neil and 2 is Kip */ \
            unsigned char turning;    /* 0xCA, it is making a big turn */ \
            unsigned short audio;     /* 0xCC */ \
            unsigned short unkCE; \
            unsigned char reverse;    /* 0xD0, it is walking its path backwards */ \
            short last;               /* 0xD4, the marker it came from */ \
            short next;               /* 0xD6, the marker it is going to */ \
        } dog;                        /* also Neil, Kip, the zebra and the running Bongo */ \
        struct { \
            struct Marker *marker;    /* 0xA4, the last marker she was near */ \
            char unkA8[4]; \
            signed char markers;      /* 0xAC, how many markers she has passed */ \
            unsigned char seen;       /* 0xAD, a dog is after her */ \
            unsigned char safe;       /* 0xAE */ \
        } eliza; \
    } u;

#include "level.h"

extern Marker *findMarker(int id);
extern Actor *findCharacter(Actor *after, char *name);
extern int findDistance(Vector *a, Vector *b);
extern int faceTarget(Actor *actor, Vector *target, int most, short *turn);
extern void walk(Actor *actor);
extern int xaIsPlaying(void);
extern void xaStop(void);
extern void xaTest(int file, int channel, int seconds);

extern Actor *neilPtr;
extern Actor *dogElizaPtr;
extern unsigned char D_8008DC28;  /* Neil and Kip are to leave */
extern unsigned char D_8008DC2B;  /* the level is ending, so everyone hides */

void dogFaceFirstMarker(Actor *actor, unsigned char *path);
int DogMoveOnPath(Actor *actor, unsigned char *path, unsigned char *step, short *turn);
