/* The doors, floor pads and other moving parts of "Sphinx Jinx". */

#include "sphx/sphx.h"

extern int RTA_random(int min, int max);

/* Paths for the beetle: markers to walk to, and 256 at the end. */
extern int D_801F99F0[];
extern int D_801F9A08[];
extern int D_801F9A20[];
extern int D_801F9A2C[];

extern short D_8008DEF0;  /* the last sound of a door */
extern short D_8008DEF2;  /* the last sound of a floor pad, or of Donnie */

void doDoorSound(int kind);
void happySounds(void);

/* seq 2 is hidden. It starts that way and nothing changes it, so the ball is never seen. */
void ballInit(Actor *actor)
{
    actor->u.beetle.step = 1;
    actor->seq = 2;
}

void ballResponse(void)
{
}

void ballAI(Actor *actor)
{
    Marker *marker;
    Actor *donnie;

    if (actor->seq == 2) {
        actor->flags |= 0x20;
        return;
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    actor->u.beetle.donnie = findCharacter(0, "sdonnie");
    marker = findMarker(actor->u.beetle.step);
    if (findDistance(&actor->pos, &marker->pos) < 100 && D_8008DA88->level == 19 && actor->u.beetle.step == 4) {
        actor->u.beetle.step = 1;
    }
    donnie = actor->u.beetle.donnie;
    if (donnie && findDistance(&actor->pos, &donnie->pos) < 100) {
        donnie->response(1, donnie);
        actor->flags |= 0x20;
        actor->seq = 2;
    }
    RTA_computeDirTo(actor, &marker->pos, 400, 1);
    goToSeq(actor, 1, -1, 0);
    walk(actor);
}

void ballExit(void)
{
}

/* The game's own name for it is beatle. */
void beatleInit(Actor *actor)
{
    if (D_8008DA88->level == 19) {
        actor->u.beetle.path = D_801F99F0;
    }
    actor->u.beetle.step = 0;
    actor->u.beetle.caught = 0;
    actor->seq = 3;
}

void beatleResponse(void)
{
}

/* seq 1 is walking a path, 3 hiding, 4 walking off to wait, 5 waiting. */
void beatleAI(Actor *actor)
{
    Marker *marker;
    Actor *donnie;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    if (actor->seq == 5) {
        if (RTA_random(1, 100) == 50 && D_8008DA88->level == 19) {
            actor->u.beetle.path = D_801F9A2C;
            actor->seq = 1;
            actor->u.beetle.step = 0;
            actor->u.beetle.caught = 0;
            actor->pos = findMarker(actor->u.beetle.path[actor->u.beetle.step])->pos;
        }
        goToSeq(actor, 0, -1, 0);
    } else if (actor->seq == 3) {
        actor->flags |= 0x20;
        if (actor->u.beetle.caught) {
            if (RTA_random(1, 100) == 50 && D_8008DA88->level == 19 && D_8008DA88->unk03 == 1) {
                actor->u.beetle.path = D_801F9A20;
                actor->seq = 4;
                actor->u.beetle.step = 0;
            }
        } else {
            if (RTA_random(1, 200) == 50 && D_8008DA88->level == 19) {
                switch (RTA_random(0, 1)) {
                case 0:
                    actor->u.beetle.path = D_801F99F0;
                    break;
                case 1:
                    actor->u.beetle.path = D_801F9A08;
                    break;
                }
                actor->seq = 1;
            }
        }
        actor->u.beetle.step = 0;
        actor->pos = findMarker(actor->u.beetle.path[actor->u.beetle.step])->pos;
    } else {
        actor->flags &= ~0x20;
        actor->u.beetle.donnie = findCharacter(0, "sdonnie");
        marker = findMarker(actor->u.beetle.path[actor->u.beetle.step]);
        if (findDistance(&actor->pos, &marker->pos) < 100) {
            actor->u.beetle.step++;
            if (actor->u.beetle.path[actor->u.beetle.step] == 256) {
                if (actor->seq == 4) {
                    actor->seq = 5;
                } else {
                    actor->seq = 3;
                    actor->u.beetle.step = 0;
                }
            }
        }
        donnie = actor->u.beetle.donnie;
        if (donnie && findDistance(&actor->pos, &donnie->pos) < 100) {
            donnie->response(1, donnie);
            actor->flags |= 0x20;
            actor->seq = 3;
            actor->u.beetle.caught = 1;
        }
        RTA_computeDirTo(actor, &marker->pos, 400, 1);
        goToSeq(actor, 1, -1, 0);
        walk(actor);
    }
}

void beatleExit(void)
{
}

/* The two lights, one for each staff, start hidden. 0 shows it, 1 hides it. */
void slight1Init(Actor *actor)
{
    actor->flags |= 0x20;
}

void slight1Response(int message, Actor *actor)
{
    if (message == 0) {
        actor->flags &= ~0x20;
    } else if (message == 1) {
        actor->flags |= 0x20;
    }
}

void slight1AI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void slight1Exit(void)
{
}

/* It uses slight1Response and slight1Exit, says the table of actors in the main program. */
void slight2Init(Actor *actor)
{
    actor->flags |= 0x20;
}

void slight2AI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void sstaffInit(void)
{
}

/* 0 is picked up, 1 put down. */
void sstaffResponse(int message, Actor *actor)
{
    if (message == 0) {
        actor->flags |= 0x20;
    }
    if (message == 1) {
        actor->flags &= ~0x20;
    }
}

void sstaffAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void sstaffExit(void)
{
}

void sthroneInit(void)
{
}

void sthroneResponse(void)
{
}

void sthroneAI(Actor *actor)
{
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void sthroneExit(void)
{
}

void sthronedoorInit(Actor *actor)
{
    Volume *volume;

    actor->seq = 1;
    for (volume = findVolume(0, 4, "door"); volume; volume = findVolume(volume, 4, "door")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.door.id = volume->time;
            actor->u.door.volume = volume;
        }
    }
}

void sthronedoorResponse(int message, Actor *actor)
{
    if (actor->seq != 3) {
        doDoorSound(1);
    }
    actor->seq = 3;
}

/* 1 is the throne's door, 2 any other. */
void doDoorSound(int kind)
{
    if (!PSX_sfxIsPlaying(D_8008DEF0)) {
        if (kind == 1) {
            D_8008DEF0 = PSX_sfxPlayR(1, 1, 60, 0, 80, 80);
        }
        if (kind == 2) {
            D_8008DEF0 = PSX_sfxPlayR(1, 2, 60, 0, 80, 80);
        }
    }
}

void sthronedoorAI(Actor *actor)
{
    Volume *volume;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    volume = actor->u.door.volume;
    switch (actor->seq) {
    case 1:
        volume->unk30 |= 0x10;
        goToSeq(actor, 0, -1, 0);
        break;
    case 3:
        volume->unk30 &= ~0x10;
        if (goToSeq(actor, 1, -1, 0) >= 2) {
            actor->flags |= 0x20;
        }
        break;
    }
}

void sthronedoorExit(void)
{
}

void bigdoorInit(Actor *actor)
{
    Volume *volume;

    actor->heading = 1024;
    actor->seq = 5;
    actor->u.door.step = 0;
    for (volume = findVolume(0, 4, "door"); volume; volume = findVolume(volume, 4, "door")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.door.id = volume->time;
            actor->u.door.volume = volume;
        }
    }
}

/* Each of the three doors opens after its own order of four pads, but only one at a time.
   Door 51 is 1, 4, 2, 4; door 52 is 2, 4, 1, 4; door 53 is 4, 2, 1, 2. */
void bigdoorResponse(int message, Actor *actor)
{
    Actor *door;
    int busy = 0;

    for (door = findCharacter(0, "bdoor"); door; door = findCharacter(door, "bdoor")) {
        if (door != actor) {
            if (message == 0 && door->u.door.step == 255) {
                door->u.door.step = 0;
            }
            if (door->u.door.step != 0) {
                busy = 1;
                break;
            }
        }
    }

    if (actor->u.door.id == 51 && actor->seq != 4 && !busy) {
        if (message == 1) {
            if (actor->u.door.step < 2) {
                actor->u.door.step = 1;
                actor->seq = 1;
            } else {
                actor->u.door.step = 0;
                if (actor->seq == 1) {
                    actor->seq = 6;
                }
            }
        }
        if (message == 2) {
            if (actor->u.door.step == 2 || actor->u.door.step == 3) {
                actor->u.door.step = 3;
                actor->seq = 3;
            } else {
                actor->u.door.step = 0;
                switch (actor->seq) {
                case 1:
                    actor->seq = 6;
                    break;
                case 2:
                    actor->seq = 7;
                    break;
                case 3:
                    actor->seq = 8;
                    break;
                }
            }
        }
        if (message == 4) {
            if (actor->u.door.step == 1 || actor->u.door.step == 2) {
                actor->u.door.step = 2;
                actor->seq = 2;
                return;
            } else if (actor->u.door.step == 3) {
                actor->u.door.step = 255;
                actor->seq = 4;
            } else {
                actor->u.door.step = 0;
                switch (actor->seq) {
                case 1:
                    actor->seq = 6;
                    break;
                case 2:
                    actor->seq = 7;
                    break;
                case 3:
                    actor->seq = 8;
                    break;
                }
            }
        }
    }
    if (actor->u.door.id == 52 && actor->seq != 4 && !busy) {
        if (message == 1) {
            if (actor->u.door.step == 2 || actor->u.door.step == 3) {
                actor->u.door.step = 3;
                actor->seq = 3;
            } else {
                actor->u.door.step = 0;
                switch (actor->seq) {
                case 1:
                    actor->seq = 6;
                    break;
                case 2:
                    actor->seq = 7;
                    break;
                case 3:
                    actor->seq = 8;
                    break;
                }
            }
        }
        if (message == 2) {
            if (actor->u.door.step == 0 || actor->u.door.step == 1) {
                actor->u.door.step = 1;
                actor->seq = 1;
            } else {
                actor->u.door.step = 0;
                switch (actor->seq) {
                case 1:
                    actor->seq = 6;
                    break;
                case 2:
                    actor->seq = 7;
                    break;
                case 3:
                    actor->seq = 8;
                    break;
                }
            }
        }
        if (message == 4) {
            if (actor->u.door.step == 1 || actor->u.door.step == 2) {
                actor->u.door.step = 2;
                actor->seq = 2;
                return;
            } else if (actor->u.door.step == 3) {
                actor->u.door.step = 255;
                actor->seq = 4;
            } else {
                actor->u.door.step = 0;
                switch (actor->seq) {
                case 1:
                    actor->seq = 6;
                    break;
                case 2:
                    actor->seq = 7;
                    break;
                case 3:
                    actor->seq = 8;
                    break;
                }
            }
        }
    }
    if (actor->u.door.id == 53 && actor->seq != 4 && !busy) {
        if (message == 1) {
            if (actor->u.door.step == 2 || actor->u.door.step == 3) {
                actor->u.door.step = 3;
                actor->seq = 3;
            } else {
                actor->u.door.step = 0;
                switch (actor->seq) {
                case 1:
                    actor->seq = 6;
                    break;
                case 2:
                    actor->seq = 7;
                    break;
                case 3:
                    actor->seq = 8;
                    break;
                }
            }
        }
        if (message == 2) {
            if (actor->u.door.step == 1 || actor->u.door.step == 2) {
                actor->u.door.step = 2;
                actor->seq = 2;
            } else if (actor->u.door.step == 3) {
                actor->u.door.step = 255;
                actor->seq = 4;
            } else {
                actor->u.door.step = 0;
                switch (actor->seq) {
                case 1:
                    actor->seq = 6;
                    break;
                case 2:
                    actor->seq = 7;
                    break;
                case 3:
                    actor->seq = 8;
                    break;
                }
            }
        }
        if (message == 4) {
            if (actor->u.door.step == 0 || actor->u.door.step == 1) {
                actor->u.door.step = 1;
                actor->seq = 1;
            } else {
                actor->u.door.step = 0;
                switch (actor->seq) {
                case 1:
                    actor->seq = 6;
                    break;
                case 2:
                    actor->seq = 7;
                    break;
                case 3:
                    actor->seq = 8;
                    break;
                }
            }
        }
    }
}

/* seq 5 is shut, 1 to 4 open it a little further each time, 6 to 8 shut it again. */
void bigdoorAI(Actor *actor)
{
    Volume *volume;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    volume = actor->u.door.volume;
    volume->unk30 |= 0x10;
    switch (actor->seq) {
    case 5:
        goToSeq(actor, 0, -1, 1);
        break;
    case 6:
        goToSeq(actor, 0, 3, 1);
        break;
    case 1:
        goToSeq(actor, 2, 1, 1);
        break;
    case 7:
        goToSeq(actor, 0, 6, 1);
        break;
    case 2:
        goToSeq(actor, 5, 4, 1);
        break;
    case 8:
        goToSeq(actor, 0, 9, 1);
        break;
    case 3:
        goToSeq(actor, 8, 7, 1);
        break;
    case 4:
        goToSeq(actor, 11, 10, 1);
        volume->unk30 &= ~0x10;
        break;
    }
}

void bigdoorExit(void)
{
}

void doorweightInit(void)
{
}

/* 0 is picked up, 1 put down. */
void doorweightResponse(int message, Actor *actor)
{
    if (message == 0) {
        actor->flags |= 0x20;
    }
    if (message == 1) {
        actor->flags &= ~0x20;
    }
}

void doorweightAI(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
}

void doorweightExit(void)
{
}

/* The floor pads. */
void doorswitchInit(Actor *actor)
{
    Volume *volume;

    actor->seq = 1;
    actor->u.pad.donnie = findCharacter(0, "sdonnie");
    volume = findVolume(0, 4, "bug");
    if (volume && pointInVolume(&volume->bounds, &actor->pos)) {
        actor->u.pad.id = 0;
    }
    volume = findVolume(0, 4, "eye");
    if (volume && pointInVolume(&volume->bounds, &actor->pos)) {
        actor->u.pad.id = 1;
    }
    volume = findVolume(0, 4, "man");
    if (volume && pointInVolume(&volume->bounds, &actor->pos)) {
        actor->u.pad.id = 2;
    }
    volume = findVolume(0, 4, "fish");
    if (volume && pointInVolume(&volume->bounds, &actor->pos)) {
        actor->u.pad.id = 5;
    }
    volume = findVolume(0, 4, "bird");
    if (volume && pointInVolume(&volume->bounds, &actor->pos)) {
        actor->u.pad.id = 4;
    }
    volume = findVolume(0, 4, "main");
    if (volume && pointInVolume(&volume->bounds, &actor->pos)) {
        actor->u.pad.id = 3;
    }
    if (D_8008DA88->level == 23) {
        if (actor->u.pad.id == 0 || actor->u.pad.id == 5) {
            actor->heading = 3072;
        }
        if (actor->u.pad.id == 1 || actor->u.pad.id == 2) {
            actor->heading = 1024;
        }
    }
    if (D_8008DA88->level == 20) {
        actor->heading = 2048;
    }
}

void doorswitchResponse(void)
{
}

/* seq 1 is before anything has stood on it, 3 down, 4 up again. */
void doorswitchAI(Actor *actor)
{
    Volume *volume;
    Actor *donnie = actor->u.pad.donnie;

    if (actor->u.pad.id == 3) {
        volume = findVolume(0, 4, "main");
        if (volume && pointInVolume(&volume->bounds, &donnie->pos)) {
            if (actor->seq != 3) {
                if (!PSX_sfxIsPlaying(D_8008DEF2)) {
                    D_8008DEF2 = PSX_sfxPlayR(0, 6, 60, 0, 80, 80);
                    doDoorSound(2);
                }
            }
            actor->seq = 3;
        }
    }
    if (actor->u.pad.id == 0) {
        if (donnie->u.donnie.pads & 1) {
            if (actor->seq != 3) {
                if (!PSX_sfxIsPlaying(D_8008DEF2)) {
                    D_8008DEF2 = PSX_sfxPlayR(0, 6, 60, 0, 80, 80);
                    doDoorSound(2);
                }
            }
            actor->seq = 3;
        } else {
            actor->seq = 4;
        }
    }
    if (actor->u.pad.id == 1) {
        if (donnie->u.donnie.pads & 2) {
            if (actor->seq != 3) {
                if (!PSX_sfxIsPlaying(D_8008DEF2)) {
                    D_8008DEF2 = PSX_sfxPlayR(0, 6, 60, 0, 80, 80);
                    doDoorSound(2);
                }
            }
            actor->seq = 3;
        } else {
            actor->seq = 4;
        }
    }
    if (actor->u.pad.id == 2) {
        if (donnie->u.donnie.pads & 4) {
            if (actor->seq != 3) {
                if (!PSX_sfxIsPlaying(D_8008DEF2)) {
                    D_8008DEF2 = PSX_sfxPlayR(0, 6, 60, 0, 80, 80);
                    doDoorSound(2);
                }
            }
            actor->seq = 3;
        } else {
            actor->seq = 4;
        }
    }
    if (actor->u.pad.id == 4) {
        if (donnie->u.donnie.pads & 8) {
            if (actor->seq != 3) {
                if (!PSX_sfxIsPlaying(D_8008DEF2)) {
                    D_8008DEF2 = PSX_sfxPlayR(0, 6, 60, 0, 80, 80);
                    doDoorSound(2);
                }
            }
            actor->seq = 3;
        } else {
            actor->seq = 4;
        }
    }
    if (actor->u.pad.id == 5) {
        if (donnie->u.donnie.pads & 16) {
            if (actor->seq != 3) {
                if (!PSX_sfxIsPlaying(D_8008DEF2)) {
                    D_8008DEF2 = PSX_sfxPlayR(0, 6, 60, 0, 80, 80);
                    doDoorSound(2);
                }
            }
            actor->seq = 3;
        } else {
            actor->seq = 4;
        }
    }
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 1:
        goToSeq(actor, 0, -1, 0);
        break;
    case 3:
        goToSeq(actor, 3, 1, 0);
        break;
    case 4:
        goToSeq(actor, 0, 2, 0);
        break;
    }
}

void doorswitchExit(void)
{
}

void sdoorInit(Actor *actor)
{
    Volume *volume;

    actor->seq = 1;
    for (volume = findVolume(0, 4, "door"); volume; volume = findVolume(volume, 4, "door")) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.door.id = volume->time;
            actor->u.door.volume = volume;
        }
    }
    switch (actor->u.door.id) {
    case 2:
    case 3:
    case 31:
    case 45:
        actor->seq = 3;
        break;
    case 33:
        actor->seq = 1;
        break;
    case 71:
        actor->heading = 1024;
        actor->seq = 3;
        break;
    default:
        actor->seq = 1;
        break;
    }
}

/* 0 is open, 1 is shut. Doors 2 and 3 do the opposite. */
void sdoorResponse(int message, Actor *actor)
{
    if (actor->seq != 2 && actor->seq != 4 && actor->seq != 5 && actor->seq != 3) {
        func_800178E4(0, 5, 5);
        happySounds();
    }
    if (message == 0) {
        if (actor->u.door.id == 1 || actor->u.door.id == 4) {
            actor->seq = 2;
        }
        if (actor->u.door.id == 2) {
            actor->seq = 4;
        }
        if (actor->u.door.id == 3) {
            actor->seq = 5;
        }
        if (actor->u.door.id == 34 || actor->u.door.id == 61) {
            actor->seq = 3;
        }
        if (actor->u.door.id == 33) {
            actor->seq = 3;
        }
        if (actor->u.door.id == 42) {
            actor->seq = 2;
        }
        if (actor->u.door.id == 41) {
            actor->seq = 2;
        }
        if (actor->u.door.id == 43) {
            actor->seq = 2;
        }
        if (actor->u.door.id == 44) {
            actor->seq = 3;
        }
    }
    if (message == 1) {
        if (actor->u.door.id == 42) {
            actor->seq = 4;
        }
        if (actor->u.door.id == 41) {
            actor->seq = 4;
        }
        if (actor->u.door.id == 43) {
            actor->seq = 4;
        }
        if (actor->u.door.id == 44) {
            actor->seq = 5;
        }
    }
}

/* Donnie is happy when a door opens. */
void happySounds(void)
{
    if (!PSX_sfxIsPlaying(D_8008DEF2)) {
        switch (RTA_random(0, 2)) {
        case 0:
            D_8008DEF2 = PSX_sfxPlayR(0, 1, 60, 0, 100, 100);
            break;
        case 1:
            D_8008DEF2 = PSX_sfxPlayR(0, 2, 60, 0, 100, 100);
            break;
        case 2:
            D_8008DEF2 = PSX_sfxPlayR(0, 3, 60, 0, 100, 100);
            break;
        }
    }
}

/* seq 1 is shut, 2 and 3 open (to one side or the other), 4 and 5 shut again. */
void sdoorAI(Actor *actor)
{
    Volume *volume = actor->u.door.volume;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 1:
        volume->unk30 |= 0x10;
        goToSeq(actor, 0, -1, 0);
        break;
    case 2:
        volume->unk30 &= ~0x10;
        if (actor->move != 6 && actor->move != 4) {
            doDoorSound(2);
        }
        goToSeq(actor, 6, 4, 0);
        break;
    case 3:
        volume->unk30 &= ~0x10;
        if (actor->move != 3 && actor->move != 1) {
            doDoorSound(2);
        }
        goToSeq(actor, 3, 1, 0);
        break;
    case 4:
        volume->unk30 |= 0x10;
        if (actor->move != 0 && actor->move != 5) {
            doDoorSound(2);
        }
        goToSeq(actor, 0, 5, 0);
        break;
    case 5:
        volume->unk30 |= 0x10;
        if (actor->move != 0 && actor->move != 2) {
            doDoorSound(2);
        }
        goToSeq(actor, 0, 2, 0);
        break;
    }
}

void sdoorExit(void)
{
}
