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
            unsigned char savedSeq;   /* 0xD1, what to go back to after waiting */ \
            unsigned char savedMove;  /* 0xD2 */ \
            unsigned char unkD3; \
            short last;               /* 0xD4, the marker it came from */ \
            short next;               /* 0xD6, the marker it is going to */ \
            short reverseTimer;       /* 0xD8, frames before it can turn round again */ \
            short waitTimer;          /* 0xDA */ \
        } dog;                        /* also Neil, Kip, the zebra and the running Bongo */ \
        struct { \
            struct Marker *marker;    /* 0xA4, the last marker she was near */ \
            struct Actor *coal;       /* 0xA8, the piece of charcoal she is picking up */ \
            signed char markers;      /* 0xAC, how many markers she has passed */ \
            unsigned char seen;       /* 0xAD, a dog is after her */ \
            unsigned char safe;       /* 0xAE */ \
            int caughtTime;           /* 0xB0 */ \
        } eliza; \
        struct { \
            unsigned char room;       /* 0xA4 */ \
            unsigned char active;     /* 0xA5 */ \
            char unkA6[2]; \
            unsigned char visible;    /* 0xA8 */ \
        } coal; \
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

typedef struct Sprite {
    char unk00[0x3C];
    unsigned char unk3C;
    char unk3D;
    short x;               /* 0x3E */
    short y;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char red;     /* 0x44 */
    unsigned char green;
    unsigned char blue;
} Sprite;

extern int RTA_getVirtualButtons(int pad);
extern void RTA_getVirtualAxis(int pad, int *x, int *y);
extern void RTA_assignDefaultTrans(int a, int b);
extern int RTA_getYawToTarget(Actor *actor, Vector *target);
extern Sprite *findSprite(Sprite *after, char *name);
extern void renderSprite(Sprite *sprite);
extern void func_800178E4(int a, int b, int c);   /* shakes the controller */
extern int canSeeCone(Actor *actor, Vector *from, Vector *to, int a, int b, short heading, int width);
extern int PSX_sfxIsPlaying(int voice);
extern unsigned int getTime(void);
extern void xaStopNow(void);
extern void setRoomCam(int camera);
extern Marker *findChunk(Marker *after, int type);
extern void func_80027C7C(int a, int b);
extern void func_8002B000(int a, int b);
extern void roomSwitch(signed char room, unsigned char a);
extern int RTA_getYawToTarget2(Vector *from, Vector *to);
extern void getDirFromAngle(Vector *out, short yaw);
extern char *strcpy(char *to, char *from);

extern Actor *neilPtr;
extern Actor *bongoPtr;
extern short savDogSpeak;         /* voice of the dogs' last bark */
extern short D_8008D8A4;
extern int D_8008DAB0;
extern unsigned char activeCoalCount[4];  /* pieces of charcoal in each room */
extern unsigned short D_8008DC2C; /* frames since she was caught */
extern unsigned char D_8008DC2F;  /* frames before a charcoal power can be used */
extern int D_8008DBC0;            /* frames left of the charcoal power */
extern Actor *collidedDog;
extern signed char D_8008DC2A;    /* where the next position goes in elizaLastLocations */
extern unsigned char D_8008DC2E;  /* she has run into something, so she goes back */
extern unsigned char D_8008DC54;  /* it was the running Bongo */
extern unsigned short D_8008DC34; /* how many positions are in elizaLastLocations */
extern Sprite *D_8008DC44;        /* the icon of the charcoal powers */
extern Vector elizaLastLocations[80];
extern unsigned char D_8008DC31;  /* a button was pressed too early, and counts later */
extern short D_8008DC32;          /* frames before the buttons work */
extern Actor *dogElizaPtr;
extern Actor *neilDogPtr;         /* the dog that turns Neil or Kip back */
extern unsigned char D_8008DC28;  /* Neil and Kip are to leave */
extern unsigned char D_8008DC2B;  /* the level is ending, so everyone hides */

void dogFaceFirstMarker(Actor *actor, unsigned char *path);
int DogMoveOnPath(Actor *actor, unsigned char *path, unsigned char *step, short *turn);
void bongoBlockVolume(void);
void elizaBlockVolume(void);
void DogReverseDirection(Actor *actor, unsigned char *path, unsigned char *step, short *turn);
int dogCaughtEliza(Actor *actor, Actor *eliza);
Marker *dogFindOffPath(Actor *actor, unsigned char *path, unsigned char *farPath, unsigned char *step, short *turn);
