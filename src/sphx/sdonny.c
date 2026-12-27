/* Donnie in "Sphinx Jinx", and the floor pads, which he checks every frame. */

#include "sphx/sphx.h"

extern int RTA_getVirtualButtons(int pad);
extern void RTA_getVirtualAxis(int pad, int *x, int *y);
extern void RTA_assignDefaultTrans(int a, int b);
extern void RTA_setAnalogOverideLeft(int a);
extern void turnLayerOn(int group, int layer);
extern void turnLayerOff(int group, int layer);
extern int roomCurrent(void);
extern void roomSwitch(int room, int a);
extern void setRoomCam(int camera);
extern void moveDistanceDir(int heading, Vector *pos, int distance);
extern void func_80027C7C(int a, int b);
extern void func_8002B000(int a, int b);        /* probably fades the picture out */
extern char *strstr(char *text, char *part);

extern int D_8008DEF4;  /* the level has been won */

void joystickAdjust(Actor *actor, int distance);
void automaticDonnie(Actor *actor);

void sdonnieInit(Actor *actor)
{
    actor->seq = 1;
    actor->flags |= 0x10001000;
    actor->u.donnie.reversed = 0;
    actor->u.donnie.pads = 0;
    actor->u.donnie.step = 0;
    actor->u.donnie.weight = 0;
    actor->u.donnie.staff = 0;
    actor->u.donnie.camera = D_8008DA88->unk03;
    actor->u.donnie.timer = 0;
    if (D_8008DA88->level == 18) {
        turnLayerOff(1, 1);
    }
    if (D_8008DA88->level == 19) {
        turnLayerOff(1, 1);
    }
    if (D_8008DA88->level == 21) {
        actor->heading = 2048;
    }
    if (D_8008DA88->level == 22) {
        actor->heading = 0;
    }
    RTA_assignDefaultTrans(0, 3);
    RTA_setAnalogOverideLeft(0);
    D_8008DEF4 = 0;
}

/* 1 is from the ball and the beetle, 2 from a mummy. */
void sdonnieResponse(int message, Actor *actor)
{
    if (message == 1 && actor->seq != 10) {
        actor->seq = 9;
    }
    if (message == 2) {
        actor->seq = 10;
        actor->u.donnie.timer = 13;
        func_8002B000(6, 13);
    }
}

/* seq 1 is standing, 2 walking, 3 and 4 picking up and putting down a doorweight,
   5 and 6 the same for a staff, 7 walking to the throne, 8 sitting on it,
   9 knocked over, 10 caught by a mummy. */
void sdonnieAI(Actor *actor)
{
    int x, y;
    Vector target;
    Vector ahead;
    Vector ahead2;
    int buttons;
    short distance;
    short turn;
    Actor *other;
    Actor *staff;
    unsigned int near;
    unsigned int d;
    int blocked;
    Marker *marker;
    Marker *nearest;
    int i;
    int id;

    x = y = 0;
    RTA_getVirtualAxis(1, &x, &y);
    buttons = RTA_getVirtualButtons(1);
    if (buttons & 1) {
        if (buttons & 2) {
            y = -2896;
            x = 2896;
        } else if (buttons & 8) {
            y = -2896;
            x = -2896;
        } else {
            y = -4096;
            x = 0;
        }
    } else if (buttons & 4) {
        if (buttons & 2) {
            y = 2896;
            x = 2896;
        } else if (buttons & 8) {
            y = 2896;
            x = -2896;
        } else {
            y = 4096;
            x = 0;
        }
    } else if (buttons & 2) {
        y = 0;
        x = 4096;
    } else if (buttons & 8) {
        y = 0;
        x = -4096;
    }
    target = actor->pos;
    target.x += x;
    target.z += y;
    distance = findDistance(&actor->pos, &target);
    if (actor->seq == 10 || actor->seq == 7 || actor->seq == 8) {
        distance = 0;
    }
    if (distance > 0) {
        turn = -RTA_getYawToTarget(actor, &target);
    } else {
        turn = 0;
    }
    if (distance > 0) {
        actor->heading += turn;
        actor->heading &= 0xFFF;
    }
    joystickAdjust(actor, distance);
    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    switch (actor->seq) {
    case 10:
        goToSeq(actor, 14, 13, 0);
        if (--actor->u.donnie.timer == 0) {
            roomSwitch(roomCurrent(), 1);
        }
        break;
    case 1:
        if (!actor->u.donnie.weight) {
            if (!actor->u.donnie.staff) {
                goToSeq(actor, 0, -1, 0);
            } else {
                goToSeq(actor, 24, -1, 0);
            }
        } else {
            goToSeq(actor, 18, -1, 0);
        }
        if (distance > 0) {
            actor->seq = 2;
            for (other = findCharacter(0, 0); other; other = findCharacter(other, 0)) {
                if (other != actor->u.donnie.weight && other != actor->u.donnie.staff
                    && (strstr(other->name, "doorweight") || strstr(other->name, "sstaff"))) {
                    near = findDistance(&actor->pos, &other->pos);
                    if (near < 300 && RTA_computeDirTo(actor, &other->pos, 200, 0)) {
                        actor->seq = 1;
                        break;
                    }
                }
            }
        }
        if (buttons & 0x400) {
            if (!actor->u.donnie.weight) {
                for (other = findCharacter(0, "doorweight"); other; other = findCharacter(other, "doorweight")) {
                    near = findDistance(&actor->pos, &other->pos);
                    if (near < 300) {
                        actor->u.donnie.weight = other;
                        actor->seq = 3;
                        break;
                    }
                }
            } else {
                Volume *volume;

                ahead = actor->pos;
                blocked = 0;
                moveDistanceDir(actor->heading, &ahead, 200);
                for (volume = findVolume(0, 4, "door"); volume; volume = findVolume(volume, 4, "door")) {
                    if (pointInVolume(&volume->bounds, &ahead) && volume->unk30 & 0x10) {
                        blocked = 1;
                    }
                }
                if (!blocked) {
                    actor->seq = 4;
                }
            }
            if (!actor->u.donnie.staff) {
                for (staff = findCharacter(0, "sstaff"); staff; staff = findCharacter(staff, "sstaff")) {
                    near = findDistance(&actor->pos, &staff->pos);
                    if (near < 300) {
                        actor->u.donnie.staff = staff;
                        actor->seq = 5;
                        break;
                    }
                }
            } else {
                Volume *volume;

                ahead2 = actor->pos;
                blocked = 0;
                moveDistanceDir(actor->heading, &ahead2, 200);
                for (volume = findVolume(0, 4, "door"); volume; volume = findVolume(volume, 4, "door")) {
                    if (pointInVolume(&volume->bounds, &ahead2) && volume->unk30 & 0x10) {
                        blocked = 1;
                    }
                }
                if (!blocked) {
                    actor->seq = 6;
                }
            }
        }
        break;
    case 4:
        if (goToSeq(actor, 21, 20, 0)) {
            actor->seq = 1;
        }
        if (actor->move == 21 && actor->u.donnie.weight) {
            other = actor->u.donnie.weight;
            other->response(1, other);
            actor->u.donnie.weight = 0;
            moveDistanceDir(actor->heading, &other->pos, 200);
        }
        break;
    case 3:
        if (goToSeq(actor, 17, 16, 0)) {
            actor->seq = 1;
        }
        if (actor->move == 17) {
            other = actor->u.donnie.weight;
            other->response(0, other);
        }
        break;
    case 5:
        if (goToSeq(actor, 23, 22, 0)) {
            actor->seq = 1;
        }
        if (actor->move == 23) {
            staff = actor->u.donnie.staff;
            staff->response(0, staff);
        }
        break;
    case 6:
        if (goToSeq(actor, 27, 26, 0)) {
            actor->seq = 1;
        }
        if (actor->move == 27 && actor->u.donnie.staff) {
            /* Only matches when the pointer goes through an int. */
            staff = (Actor *)(int)actor->u.donnie.staff;
            staff->response(1, staff);
            actor->u.donnie.staff = 0;
            moveDistanceDir(actor->heading, &staff->pos, 200);
            near = 1000;
            for (i = 1, nearest = 0; i < 10; i++) {
                marker = findMarker(i);
                d = findDistance(&actor->pos, &marker->pos);
                if (d < near) {
                    near = d;
                    nearest = marker;
                    id = i;
                }
            }
            if (nearest) {
                near = findDistance(&actor->pos, &nearest->pos);
                if (near < 400) {
                    staff->pos = nearest->pos;
                    if (id == 3) {
                        Actor *light = findCharacter(0, "slight1");

                        if (light) {
                            light->response(0, light);
                            actor->u.donnie.pads = 1;
                        }
                    }
                    if (id == 5) {
                        Actor *light = findCharacter(0, "slight2");

                        if (light && actor->u.donnie.pads == 1) {
                            light->response(0, light);
                            light = findCharacter(0, "sthronedoor");
                            if (light) {
                                light->response(0, light);
                                actor->seq = 7;
                                if (D_8008DA88->unk03 != 3) {
                                    setRoomCam(3);
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case 7:
        nearest = findMarker(20);
        near = findDistance(&actor->pos, &nearest->pos);
        if (near < 100) {
            actor->heading = 2048;
            actor->seq = 8;
        } else if (nearest) {
            RTA_computeDirTo(actor, &nearest->pos, 400, 1);
            goToSeq(actor, 2, -1, 0);
        }
        break;
    case 8:
        if (goToSeq(actor, 28, -1, 0) >= 2) {
            Actor *light;

            actor->flags |= 0x20;
            light = findCharacter(0, "slight1");
            if (light) {
                light->response(1, light);
            }
            light = findCharacter(0, "slight2");
            if (light) {
                light->response(1, light);
            }
            if (!D_8008DEF4) {
                func_80027C7C(44, 2);
            }
            D_8008DEF4 = 1;
            actor->u.donnie.timer = 0;
        }
        break;
    case 9:
        if (goToSeq(actor, 7, 6, 0)) {
            actor->seq = 1;
        }
        break;
    case 2:
        if (distance == 0) {
            actor->seq = 1;
        }
        if (!actor->u.donnie.weight) {
            if (!actor->u.donnie.staff) {
                goToSeq(actor, 2, -1, 0);
            } else {
                goToSeq(actor, 25, -1, 0);
            }
        } else {
            goToSeq(actor, 19, -1, 0);
        }
        for (other = findCharacter(0, 0); other; other = findCharacter(other, 0)) {
            if (other != actor->u.donnie.weight && other != actor->u.donnie.staff
                && (strstr(other->name, "doorweight") || strstr(other->name, "sstaff"))) {
                near = findDistance(&actor->pos, &other->pos);
                if (near < 300 && RTA_computeDirTo(actor, &other->pos, 200, 0)) {
                    actor->seq = 1;
                    break;
                }
            }
        }
        break;
    }
    automaticDonnie(actor);
    walk(actor);
}

/* Turns the controls around for cameras that look the other way. After the camera changes it
   waits until he stops or turns, so that he keeps walking the same way. */
void joystickAdjust(Actor *actor, int distance)
{
    int changed = 0;

    if (!distance) {
        actor->u.donnie.camera = D_8008DA88->unk03;
        return;
    }
    if (D_8008DA88->unk03 == actor->u.donnie.camera) {
        changed = 1;
        actor->u.donnie.heading = actor->heading;
    } else if (actor->u.donnie.heading != actor->heading) {
        changed = 1;
    }
    if (changed) {
        if (D_8008DA88->level == 19 || D_8008DA88->level == 20 || D_8008DA88->level == 23) {
            if (D_8008DA88->unk03 == 2) {
                actor->u.donnie.reversed = 1;
            }
            if (D_8008DA88->unk03 == 1) {
                actor->u.donnie.reversed = 0;
            }
        }
        if (D_8008DA88->level == 21) {
            if (D_8008DA88->unk03 == 2) {
                actor->u.donnie.reversed = 0;
            }
            if (D_8008DA88->unk03 == 1) {
                actor->u.donnie.reversed = 1;
            }
        }
        if (D_8008DA88->level == 22) {
            if (D_8008DA88->unk03 == 1) {
                actor->u.donnie.reversed = 0;
            }
            if (D_8008DA88->unk03 == 2) {
                actor->u.donnie.reversed = 1;
            }
        }
        if (D_8008DA88->level == 24) {
            actor->u.donnie.reversed = 0;
            if (D_8008DA88->unk03 == 4) {
                actor->u.donnie.reversed = 1;
            }
        }
    }
    if (actor->u.donnie.reversed) {
        actor->heading += 2048;
        actor->heading &= 0xFFF;
    }
}

/* Works out what stands on the floor pads of each room, and tells the doors. */
void automaticDonnie(Actor *actor)
{
    Volume *volume;
    Actor *other;
    int pads;

    if (D_8008DA88->level == 18) {
        for (volume = findVolume(0, 4, "switch"); volume; volume = findVolume(volume, 4, "switch")) {
            if (pointInVolume(&volume->bounds, &actor->pos) && volume->time == 1) {
                for (other = findCharacter(0, "sdoor"); other; other = findCharacter(other, "sdoor")) {
                    other->response(0, other);
                }
                turnLayerOn(1, 1);
            }
        }
    }
    if (D_8008DA88->level == 19) {
        for (volume = findVolume(0, 4, "switch"); volume; volume = findVolume(volume, 4, "switch")) {
            if (pointInVolume(&volume->bounds, &actor->pos)
                && (volume->time == 1 || volume->time == 3 || volume->time == 4)) {
                for (other = findCharacter(0, "sdoor"); other; other = findCharacter(other, "sdoor")) {
                    other->response(0, other);
                }
                turnLayerOn(1, 1);
            }
        }
    }
    if (D_8008DA88->level == 20) {
        volume = findVolume(0, 4, "bug");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.donnie.pads = 1;
        }
        volume = findVolume(0, 4, "eye");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            if (actor->u.donnie.pads == 1 || actor->u.donnie.pads == 3 || actor->u.donnie.pads == 7) {
                actor->u.donnie.pads = 3;
            } else {
                actor->u.donnie.pads = 2;
            }
        }
        volume = findVolume(0, 4, "man");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            if (actor->u.donnie.pads == 3 || actor->u.donnie.pads == 7) {
                actor->u.donnie.pads = 7;
                for (other = findCharacter(0, "sdoor"); other; other = findCharacter(other, "sdoor")) {
                    if (other->u.door.id == 34) {
                        other->response(0, other);
                    }
                }
            } else {
                actor->u.donnie.pads = 4;
            }
        }
        volume = findVolume(0, 4, "main");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            for (other = findCharacter(0, "sdoor"); other; other = findCharacter(other, "sdoor")) {
                if (other->u.door.id == 33) {
                    other->response(0, other);
                }
            }
        }
    }
    if (D_8008DA88->level == 21) {
        if (actor->u.donnie.weight && actor->u.donnie.weight->flags & 0x20) {
            actor->u.donnie.weight->pos = actor->pos;
        }
        volume = findVolume(0, 4, "bug");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.donnie.pads |= 1;
        } else {
            for (other = findCharacter(0, "doorweight"); other; other = findCharacter(other, "doorweight")) {
                if (pointInVolume(&volume->bounds, &other->pos)) {
                    actor->u.donnie.pads |= 1;
                    break;
                }
                actor->u.donnie.pads = actor->u.donnie.pads & 0xFFFE;
            }
        }
        volume = findVolume(0, 4, "man");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.donnie.pads |= 4;
        } else {
            for (other = findCharacter(0, "doorweight"); other; other = findCharacter(other, "doorweight")) {
                if (pointInVolume(&volume->bounds, &other->pos)) {
                    actor->u.donnie.pads |= 4;
                    break;
                }
                actor->u.donnie.pads = actor->u.donnie.pads & 0xFFFB;
            }
        }
        volume = findVolume(0, 4, "eye");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.donnie.pads |= 2;
        } else {
            for (other = findCharacter(0, "doorweight"); other; other = findCharacter(other, "doorweight")) {
                if (pointInVolume(&volume->bounds, &other->pos)) {
                    actor->u.donnie.pads |= 2;
                    break;
                }
                actor->u.donnie.pads = actor->u.donnie.pads & 0xFFFD;
            }
        }
        volume = findVolume(0, 4, "bird");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.donnie.pads |= 8;
        } else {
            for (other = findCharacter(0, "doorweight"); other; other = findCharacter(other, "doorweight")) {
                if (pointInVolume(&volume->bounds, &other->pos)) {
                    actor->u.donnie.pads |= 8;
                    break;
                }
                actor->u.donnie.pads = actor->u.donnie.pads & 0xFFF7;
            }
        }
        volume = findVolume(0, 4, "fish");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.donnie.pads |= 16;
        } else {
            for (other = findCharacter(0, "doorweight"); other; other = findCharacter(other, "doorweight")) {
                if (pointInVolume(&volume->bounds, &other->pos)) {
                    actor->u.donnie.pads |= 16;
                    break;
                }
                actor->u.donnie.pads = actor->u.donnie.pads & 0xFFEF;
            }
        }
        for (other = findCharacter(0, "sdoor"); other; other = findCharacter(other, "sdoor")) {
            if (other->u.door.id == 42) {
                if (actor->u.donnie.pads & 1 || actor->u.donnie.pads & 2) {
                    other->response(0, other);
                } else {
                    other->response(1, other);
                }
            }
            if (other->u.door.id == 41) {
                if (actor->u.donnie.pads & 4) {
                    other->response(0, other);
                } else {
                    other->response(1, other);
                }
            }
            if (other->u.door.id == 43) {
                if (actor->u.donnie.pads & 8) {
                    other->response(0, other);
                } else {
                    other->response(1, other);
                }
            }
            if (other->u.door.id == 44) {
                if (actor->u.donnie.pads & 16) {
                    other->response(0, other);
                } else {
                    other->response(1, other);
                }
            }
        }
    }
    if (D_8008DA88->level == 22) {
        pads = 0;
        volume = findVolume(0, 4, "bug");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            pads = 1;
        }
        volume = findVolume(0, 4, "eye");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            pads = 2;
        }
        volume = findVolume(0, 4, "man");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            pads = 4;
        }
        if (actor->u.donnie.pads != pads) {
            for (other = findCharacter(0, "bdoor"); other; other = findCharacter(other, "bdoor")) {
                other->response(pads, other);
            }
        }
        actor->u.donnie.pads = pads;
    }
    if (D_8008DA88->level == 23) {
        actor->u.donnie.pads = 0;
        volume = findVolume(0, 4, "bug");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.donnie.pads = 1;
            if (actor->u.donnie.step == 1 || actor->u.donnie.step == 2) {
                actor->u.donnie.step = 2;
            } else {
                actor->u.donnie.step = 0;
            }
        }
        volume = findVolume(0, 4, "eye");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.donnie.pads = 2;
            if (actor->u.donnie.step == 3 || actor->u.donnie.step == 4) {
                actor->u.donnie.step = 4;
                for (other = findCharacter(0, "sdoor"); other; other = findCharacter(other, "sdoor")) {
                    if (other->u.door.id == 61) {
                        other->response(0, other);
                        break;
                    }
                }
            } else {
                actor->u.donnie.step = 0;
            }
        }
        volume = findVolume(0, 4, "man");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.donnie.pads = 4;
            if (actor->u.donnie.step == 0 || actor->u.donnie.step == 1) {
                actor->u.donnie.step = 1;
            } else {
                actor->u.donnie.step = 0;
            }
        }
        volume = findVolume(0, 4, "fish");
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            actor->u.donnie.pads = 16;
            if (actor->u.donnie.step == 2 || actor->u.donnie.step == 3) {
                actor->u.donnie.step = 3;
            } else {
                actor->u.donnie.step = 0;
            }
        }
    }
    if (D_8008DA88->level == 24) {
        if (actor->u.donnie.staff && actor->u.donnie.staff->flags & 0x20) {
            actor->u.donnie.staff->pos = actor->pos;
        }
    }
}

void sdonnieExit(void)
{
}
