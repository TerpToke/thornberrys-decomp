/* Actors and functions shared by the files of "Sphinx Jinx". */

#define ACTOR_DATA \
    union { \
        struct { \
            int heading;              /* 0xA4, the last one before the camera changed */ \
            unsigned char camera;     /* 0xA8 */ \
            unsigned char step;       /* 0xA9, how far he is in the four pads of level 23 */ \
            unsigned char reversed;   /* 0xAA, this camera looks the other way */ \
            unsigned char pads;       /* 0xAB, the floor pads that are pressed */ \
            struct Actor *weight;     /* 0xAC, the doorweight he carries */ \
            struct Actor *staff;      /* 0xB0, the staff he carries */ \
            int timer;                /* 0xB4 */ \
        } donnie; \
        struct { \
            unsigned short id;        /* 0xA4, which door or floor pad */ \
            struct Volume *volume;           /* 0xA8, blocks the way while the door is shut */ \
            unsigned short step;      /* 0xAC, how far its order of pads is, 255 is open */ \
        } door; \
        struct { \
            unsigned short id;        /* 0xA4 */ \
            struct Actor *donnie;     /* 0xA8 */ \
        } pad; \
        struct { \
            unsigned short step;      /* 0xA4, for the ball a marker, for the beetle a place in path */ \
            struct Actor *donnie;     /* 0xA8 */ \
            int *path;                /* 0xAC, markers to walk to, 256 is the end */ \
            unsigned short caught;    /* 0xB0, it has caught Donnie */ \
        } beetle; \
        struct { \
            int unkA4; \
            struct Volume *zone;             /* 0xA8, where it catches Donnie */ \
        } mummy; \
    } u;

#include "level.h"

extern Actor *findCharacter(Actor *after, char *name);
extern Marker *findMarker(int id);
extern unsigned int findDistance(Vector *a, Vector *b);
extern int RTA_computeDirTo(Actor *actor, Vector *target, int step, int a);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern void walk(Actor *actor);
extern int PSX_sfxIsPlaying(int voice);
extern void func_800178E4(int a, int b, int c); /* shakes the controller */
