/* The charcoal in "Savannah Snarl", laid out along a path of markers in each room. */

#include "savannah/savannah.h"

extern unsigned char coalLastCam;

/* The paths. 250 is the end. */
extern unsigned char D_8008A388[];
extern unsigned char D_8008A398[];
extern unsigned char D_8008A3B0[];
extern unsigned char D_8008A3C0[];

void initCoal(void);

void coalInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->flags |= 0x2C020;
    strcpy(actor->name, "coal");
    coalLastCam = 0;
}

void coalInit0(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->flags |= 0xC020;
    actor->u.coal.room = 1;
    strcpy(actor->name, "coal");
}

void coalInit1(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->flags |= 0xC020;
    actor->u.coal.room = 2;
    strcpy(actor->name, "coal");
}

void coalInit2(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->flags |= 0xC020;
    actor->u.coal.room = 3;
    strcpy(actor->name, "coal");
}

void coalInit3(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0x2000;
    actor->flags |= 0xC020;
    actor->u.coal.room = 4;
    strcpy(actor->name, "coal");
}

void coalVisInit0(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0xE000;
    actor->u.coal.room = 1;
    activeCoalCount[0]++;
    strcpy(actor->name, "coal");
    actor->u.coal.active = 1;
}

void coalVisInit1(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0xE000;
    actor->u.coal.room = 2;
    activeCoalCount[1]++;
    strcpy(actor->name, "coal");
    actor->u.coal.active = 1;
}

void coalVisInit2(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0xE000;
    actor->u.coal.room = 3;
    activeCoalCount[2]++;
    strcpy(actor->name, "coal");
    actor->u.coal.active = 1;
}

void coalVisInit3(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->seq = 1;
    actor->unk62 = 1;
    actor->flags |= 0xE000;
    actor->u.coal.room = 4;
    activeCoalCount[3]++;
    strcpy(actor->name, "coal");
    actor->u.coal.active = 1;
}

void coalResponse(void)
{
}

void coalAI(Actor *actor)
{
    if (D_8008DC2B == 1) {
        actor->flags |= 0x20;
        return;
    }
    if (coalLastCam != D_8008DA88->unk03) {
        initCoal();
        coalLastCam = D_8008DA88->unk03;
    }
    if (actor->u.coal.active == 1 && actor->u.coal.visible == 1) {
        actor->flags &= ~0x20;
    } else {
        actor->flags |= 0x20;
    }
}

/* Lays the charcoal out for the room, and hides what is left over. */
void initCoal(void)
{
    Vector dir;
    Vector pos;
    unsigned char *path;
    Actor *coal;
    Marker *marker;
    Marker *next;
    unsigned char i;

    activeCoalCount[D_8008DA88->unk03 - 1] = 0;
    switch (D_8008DA88->unk03) {
    case 1:
        path = D_8008A388;
        break;
    case 2:
        path = D_8008A398;
        break;
    case 3:
        path = D_8008A3B0;
        break;
    case 4:
        path = D_8008A3C0;
        break;
    }
    i = 0;
    coal = findCharacter(0, "coal");
    while (path[i] != 250) {
        marker = findMarker(path[i]);
        if (path[i + 1] == 250) {
            return;
        }
        next = findMarker(path[i + 1]);
        getDirFromAngle(&dir, RTA_getYawToTarget2(&marker->pos, &next->pos));
        pos = marker->pos;
        pos.x += dir.x * 520 >> 12;
        pos.z += dir.z * 520 >> 12;
        while (findDistance(&pos, &next->pos) > 260) {
            coal->pos = pos;
            coal->u.coal.visible = 1;
            coal->u.coal.active = 1;
            coal->u.coal.room = D_8008DA88->unk03;
            activeCoalCount[D_8008DA88->unk03 - 1]++;
            pos.x += dir.x * 520 >> 12;
            pos.z += dir.z * 520 >> 12;
            coal = findCharacter(coal, "coal");
            if (!coal) {
                return;
            }
        }
        i++;
    }
    while (coal) {
        coal->u.coal.active = 0;
        coal->u.coal.visible = 0;
        coal = findCharacter(coal, "coal");
    }
}

void coalExit(void)
{
}
