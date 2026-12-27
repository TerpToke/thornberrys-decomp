/* Shared by the country maps, the Comvee and the title menu. */

#ifndef ACTOR_DATA
#define ACTOR_DATA \
    int unkA4; \
    int *unkA8; \
    int unkAC; \
    struct Actor *unkB0;
#endif

#include "level.h"

extern int readJoystick(int pad);
extern Actor *findCharacter(Actor *after, char *name);
extern void setRoomCam(int camera);
extern int roomCurrent(void);
extern void roomSwitch(signed char room, unsigned char a);
extern void turnLayerOn(int group, int layer);
extern void turnLayerOff(int group, int layer);
extern void RTA_cameraSetFOV(int a);
extern void func_800178E4(int a, int b, int c); /* shakes the controller */
extern void func_8002B000(int a, int b);        /* probably fades the picture out */
extern int passwordToPictCount(void);

extern unsigned char D_8008DA58; /* progress, one bit for each finished chapter */
extern unsigned char D_8008DA59; /* the same for the other seven */
