/* The golf ball. */

#include "geyser/golf.h"

extern int abs(int a);
extern char *strstr(char *text, char *part);
extern Actor *findCharacter(Actor *after, char *name);
extern int findDistance(Vector *a, Vector *b);
extern int func_800156B0(Vector *a);              /* a vector's length */
extern int func_80015758(int a, int b);           /* multiplies fixed point numbers, 4096 is 1 */
extern void func_8003BE70(Vector *from, Vector *to); /* makes a vector's length 4096 */
extern void findPolySlope(Vector *slope, Vector *pos, unsigned short poly);
extern int findAltitudeAtPoint(Vector *pos, unsigned short poly);
extern int lineCrossesPathEdge(Vector *from, Vector *to, int a);
extern void getPathEdgeNormal(int edge, Vector *normal);
extern void checkVolumes(Actor *actor, Vector *pos);

void golfBallInit(Actor *actor)
{
    goToSeq(actor, 0, -1, 0);
    actor->flags |= 0x1000;
    actor->flags &= ~0x20000;
    actor->u.ball.inHole = 0;
}

void golfBallResponse(void)
{
}

void golfBallAI(Actor *actor)
{
    Volume *volume;
    Actor *rabbit;
    Vector slope;
    Vector next;
    Vector normal;
    Vector direction;
    Vector result;
    int length;
    int edge;
    int dot;
    int friction = 25;

    RTA_max3dPlaySequence(D_800C8AF8[actor->object], &actor->move, &actor->frame, &actor->unk4C);
    for (volume = findVolume(0, 4, 0); volume; volume = findVolume(volume, 4, 0)) {
        if (pointInVolume(&volume->bounds, &actor->pos)) {
            if (strstr(volume->name, "hole")) {
                length = func_800156B0(&actor->u.ball.speed);
                if (length < 6000) {
                    actor->u.ball.inHole = 1;
                    actor->u.ball.speed.x = 0;
                    actor->u.ball.speed.y = 0;
                    actor->u.ball.speed.z = 0;
                    actor->flags |= 0x20;
                }
            } else if (strstr(volume->name, "sand")) {
                friction = 10;
            } else if (strstr(volume->name, "ice")) {
                friction = 70;
            } else if (strstr(volume->name, "water")) {
                friction = 70;
            } else if (strstr(volume->name, "steam")) {
                if (strstr(volume->name, "west")) {
                    actor->u.ball.speed.x -= 600;
                } else if (strstr(volume->name, "east")) {
                    actor->u.ball.speed.x += 600;
                } else if (strstr(volume->name, "north")) {
                    actor->u.ball.speed.z -= 600;
                } else if (strstr(volume->name, "south")) {
                    actor->u.ball.speed.z += 600;
                }
            }
        }
    }

    if (actor->u.ball.speed.x || actor->u.ball.speed.y || actor->u.ball.speed.z) {
        rabbit = findCharacter(0, "golfrabbit");
        if (findDistance(&actor->pos, &rabbit->pos) < 200) {
            rabbit->response(1, rabbit);
        }
        findPolySlope(&slope, &actor->pos, actor->poly);
        actor->u.ball.speed.x += slope.x / 20;
        actor->u.ball.speed.y += slope.y / 20;
        actor->u.ball.speed.z += slope.z / 20;
        actor->u.ball.speed.x -= actor->u.ball.speed.x / friction;
        actor->u.ball.speed.y -= actor->u.ball.speed.y / friction;
        actor->u.ball.speed.z -= actor->u.ball.speed.z / friction;
        if (abs(actor->u.ball.speed.x) < 500 && abs(actor->u.ball.speed.y) < 500 && abs(actor->u.ball.speed.z) < 500) {
            actor->u.ball.speed.x = 0;
            actor->u.ball.speed.y = 0;
            actor->u.ball.speed.z = 0;
        }
        next.x = actor->pos.x + actor->u.ball.speed.x / 100;
        next.z = actor->pos.z + actor->u.ball.speed.z / 100;
        next.y = 0;
        edge = lineCrossesPathEdge(&actor->pos, &next, 0);
        if (edge != -1) {
            /* It hit the side: bounce off. */
            length = func_800156B0(&actor->u.ball.speed);
            getPathEdgeNormal(edge, &result);
            func_8003BE70(&result, &normal);
            func_8003BE70(&actor->u.ball.speed, &direction);
            dot = -(func_80015758(normal.x, direction.x) + func_80015758(normal.z, direction.z));
            result.x = direction.x + func_80015758(dot, normal.x) * 2;
            result.z = direction.z + func_80015758(dot, normal.z) * 2;
            func_8003BE70(&result, &actor->u.ball.speed);
            actor->u.ball.speed.x = func_80015758(actor->u.ball.speed.x, length);
            actor->u.ball.speed.z = func_80015758(actor->u.ball.speed.z, length);
        } else {
            actor->pos.x = next.x;
            actor->pos.z = next.z;
            actor->pos.y = findAltitudeAtPoint(&actor->pos, actor->poly);
            checkVolumes(actor, &actor->pos);
        }
    } else {
        actor->pos.y = findAltitudeAtPoint(&actor->pos, actor->poly);
    }
}

void golfBallExit(void)
{
}
