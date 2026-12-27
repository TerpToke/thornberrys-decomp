/* The list of every kind of actor in the game, and the actor of the title rooms, which waits a
   while and then goes on to the next room. */

#include "level.h"

typedef struct AiEntry {
    char name[12];
    int file;              /* 0x0C, the level code it needs, or 0 */
    void (*init)(Actor *actor);
    void (*ai)(Actor *actor);
    void (*response)(unsigned char message, Actor *actor);
    void (*exit)(Actor *actor);
} AiEntry;

extern AiEntry ThornAI[];
extern int D_8008D8A8;
extern short D_8008DB10;

extern int strcmp();
extern int strlen(char *s);
extern void PSX_midiStopAll(void);
extern void func_8002B000(int a, int b); /* probably fades the picture out */
extern void demoRestartTimer(void);
extern void roomSwitch(signed char room, unsigned char a);
extern int readJoystick(int pad);

void staticExit(Actor *actor)
{
}

void staticResponse(unsigned char message, Actor *actor)
{
}

void staticAI(Actor *actor)
{
    actor->unk68--;
    if (D_8008DA88->unk03 != 2) {
        PSX_midiStopAll();
        if (actor->unk68 == 0) {
            D_8008D8A8 = 10;
            func_8002B000(6, 10);
        }
        if (D_8008D8A8 > 0) {
            D_8008D8A8--;
        }
        if (D_8008D8A8 == 0) {
            D_8008DA88->unk04 = 1;
            demoRestartTimer();
            roomSwitch(45, 1);
        }
    } else {
        if ((readJoystick(0) & 0xFFFF) && D_8008DB10 < 210 && D_8008DB10 > 20) {
            D_8008DB10 = 20;
        }
        if (D_8008DB10 == 20) {
            PSX_sfxPlayR(0, 0, 62, 0, 120, 120);
        }
        if (D_8008DB10 != 0) {
            D_8008DB10--;
        }
        if (D_8008DB10 == 10) {
            func_8002B000(6, 10);
        }
        if (D_8008DB10 == 0) {
            D_8008DA88->unk04 = 0;
            roomSwitch(44, 3);
        }
    }
}

void staticInit(Actor *actor)
{
    actor->flags |= 0x20;
    actor->unk68 = 230;
    D_8008DB10 = 250;
}

/* The first strcmp is given a length, as strncmp would be. It ignores it. */
int GetAiIndex(char *name)
{
    char last[] = "ENDOFLST";
    int i;

    for (i = 0; strcmp(last, ThornAI[i].name, strlen(last)) != 0; i++) {
        if (strcmp(name, ThornAI[i].name) == 0) {
            return i;
        }
    }
    return -1;
}
