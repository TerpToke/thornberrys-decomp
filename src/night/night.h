/* Actors, names and functions shared by the files of "The Nightwalkers". */

#define ACTOR_DATA \
    union { \
        struct { \
            unsigned char taken;      /* 0xA4 */ \
            unsigned char kind;       /* 0xA5, 1 is red, 2 green, but nothing reads it */ \
        } gem; \
        struct { \
            unsigned char hand;       /* 0xA4, which climbing move is next */ \
            unsigned char place;      /* 0xA5, the marker it is going to */ \
            struct Marker *target;    /* 0xA8, the same marker */ \
            unsigned char last;       /* 0xAC, the marker it came from */ \
            unsigned char kind;       /* 0xAD, 1 and 2 are nightwalkers, 3 Kinka, 4 a howler monkey */ \
            unsigned char unkAE; \
            unsigned char unkAF; \
            int directions;           /* 0xB0, 1 is up, 2 right, 4 down, 8 left */ \
            unsigned char room;       /* 0xB4 */ \
            unsigned char unkB5; \
            unsigned short unkB6; \
            unsigned char active;     /* 0xB8 */ \
            unsigned char tagged;     /* 0xB9 */ \
            unsigned char step;       /* 0xBA, how far it is along path */ \
            unsigned char *path;      /* 0xBC, the way out, 255 is the end */ \
            unsigned char fleeing;    /* 0xC0, it has already turned away from Eliza */ \
            short timer;              /* 0xC2, counts down, but nothing here sets it */ \
        } walker; \
        struct { \
            unsigned char unkA4; \
            char unkA5[9]; \
            unsigned char hand;       /* 0xAE, which climbing move is next */ \
            unsigned char gems;       /* 0xAF, how many she has */ \
            struct Actor *tagging;    /* 0xB0, the monkey she is reaching for */ \
        } eliza; \
    } u;

#include "level.h"

extern Marker *findMarker(int id);
extern Actor *findCharacter(Actor *after, char *name);
extern int findDistance(Vector *a, Vector *b);
extern int RTA_getYawToTargetNight(Vector *from, Vector *to);
extern void nightWalk(Actor *actor);
extern int PSX_sfxIsPlaying(int voice);

extern unsigned char D_8008DCE6;  /* the opening scene is over */
extern unsigned char D_8008DCE7;  /* frames that Kinka has waited in the opening scene */
extern unsigned char D_8008DD00;  /* Eliza took a gem in this frame */
extern unsigned char D_8008DD0A;  /* a gem is in use, so the nightwalkers run away */
extern Actor *D_8008DD0C;         /* Eliza */

int checkInDown(Actor *actor);
int checkInUp(Actor *actor);
