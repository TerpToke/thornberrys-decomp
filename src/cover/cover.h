/* Actors, names and functions shared by the files of "Cover Your Tracks". */

#define ACTOR_DATA \
    union { \
        struct { \
            unsigned char room;       /* 0xA4 */ \
            unsigned char visible;    /* 0xA5 */ \
        } whistle; \
        struct { \
            unsigned short timer;     /* 0xA4, frames it has carried Eliza for */ \
        } eagle; \
        struct { \
            struct Marker *marker;    /* 0xA4, the last marker she was near */ \
            struct Actor *print;      /* 0xA8, the paw print she is sweeping */ \
            signed char markers;      /* 0xAC, how many markers she has passed */ \
            unsigned char seen;       /* 0xAD, a devil is after her */ \
            unsigned char safe;       /* 0xAE, a devil can't catch her, but nothing here sets it */ \
            int caughtTime;           /* 0xB0 */ \
        } eliza; \
        struct { \
            unsigned char unkA4; \
            unsigned char step;       /* 0xA5, how far it is along path */ \
            unsigned char *nearPath;  /* 0xA8, the same as path */ \
            unsigned char *farPath;   /* 0xAC, passed along, but nothing reads it */ \
            unsigned char *path;      /* 0xB0, markers to walk between, 250 is the end */ \
            unsigned char offPath;    /* 0xB4, it has left its path */ \
            unsigned char unkB5; \
            unsigned char room;       /* 0xB6 */ \
            short turn;               /* 0xB8, how far it still has to turn */ \
            unsigned int audioTime;   /* 0xBC */ \
            struct Marker *target;    /* 0xC0, the marker it is going to */ \
            char unkC4[4]; \
            unsigned char unkC8; \
            unsigned char unkC9; \
            unsigned char turning;    /* 0xCA, it is making a big turn */ \
            unsigned short audio;     /* 0xCC */ \
            unsigned short unkCE; \
            char unkD0[4]; \
            short last;               /* 0xD4, the marker it came from */ \
            short next;               /* 0xD6, the marker it is going to */ \
        } devil; \
        struct { \
            unsigned char room;       /* 0xA4 */ \
            unsigned char visible;    /* 0xA5 */ \
            unsigned char swept;      /* 0xA6 */ \
            unsigned char timer;      /* 0xA7, frames since it was swept */ \
        } print; \
    } u;

#include "level.h"

extern int RTA_random(int min, int max);
extern Marker *findMarker(int id);
extern Actor *findCharacter(Actor *after, char *name);
extern int findDistance(Vector *a, Vector *b);
extern int faceTarget(Actor *actor, Vector *target, int most, short *turn);
extern void walk(Actor *actor);
extern unsigned int getTime(void);
extern int PSX_sfxIsPlaying(int voice);
extern void PSX_sfxStop(int voice);
extern int xaIsPlaying(void);
extern void xaTest(int file, int channel, int seconds);
extern void func_800178E4(int a, int b, int c);   /* shakes the controller */

extern Actor *elizaTigerPtr;
extern unsigned char eagleActive;
extern Actor *eaglePtr;
extern unsigned char tigerWon;    /* hides everything, also when a devil has caught her */
extern unsigned char whistleBlown;
extern short catch_sound;
extern int activePawPrintsCount[]; /* indexed by room */

int checkCollideTiger(Actor *actor);
