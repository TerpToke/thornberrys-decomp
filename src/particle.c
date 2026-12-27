/* Particles: small points or sprites that an emitter throws out. */

#include "particle.h"

enum {
    EMIT_BOX = 2,          /* start anywhere in a box */
    EMIT_BALL = 4,         /* start anywhere in a ball */
    EMIT_AHEAD = 8,        /* start some way along their own path */
    EMIT_HIDDEN = 0x10,
    EMIT_HIDDEN2 = 0x20,
    EMIT_ONCE = 0x40,
    EMIT_DONE = 0x80
};

extern void particleCleanup(void);
extern int particleAdd(Emitter *emitter);
extern Particle *particleUpdate(Particle *particle, Emitter *emitter);
extern void particleEmitterRemove(Emitter *emitter);

extern Particle D_8008F324[350];
extern Particle *D_8008D9B4;   /* the first free one */
extern struct Sprite *D_8008D9B0; /* the sprite to draw them with, or 0 for points */

void RTA_particleInitModule(void)
{
    particleCleanup();
    npartInit();
}

void particleCleanup(void)
{
    unsigned short i;

    for (i = 0; i < 349; i++) {
        D_8008F324[i].next = &D_8008F324[i + 1];
        D_8008F324[i].color.code = 0x60;
        D_8008F324[i].lastColor.code = 0x60;
    }
    D_8008F324[349].next = 0;
    D_8008D9B4 = D_8008F324;
}

int particleAdd(Emitter *emitter)
{
    Particle *particle;
    Particle *added;
    short pitch;
    int n;
    unsigned char r, g, b;
    unsigned char endR, endG, endB;

    if (emitter && (particle = D_8008D9B4) && emitter->count < emitter->max) {
        added = particle;
        D_8008D9B4 = particle->next;
        if (emitter->particles) {
            emitter->particles->prev = particle;
        }
        particle->next = emitter->particles;
        particle->prev = 0;
        emitter->particles = particle;
        particle->pos.x = 0;
        particle->pos.y = 0;
        particle->pos.z = 0;
        particle->lastPos.x = 0;
        particle->lastPos.y = 0;
        particle->lastPos.z = 0;
        pitch = RTA_random(emitter->pitchMin, emitter->pitchMax);
        RTA_mathRot2Dir((short)RTA_random(emitter->yawMin, emitter->yawMax), pitch, &added->velocity);
        n = RTA_random(emitter->speedMin, emitter->speedMax);
        particle->velocity.x = func_80015758(added->velocity.x, n);
        particle->velocity.y = func_80015758(added->velocity.y, n);
        particle->velocity.z = func_80015758(added->velocity.z, n);
        n = RTA_random(0, 4096);
        r = emitter->startMin.r + func_80015758(n, emitter->startMax.r - emitter->startMin.r);
        g = emitter->startMin.g + func_80015758(n, emitter->startMax.g - emitter->startMin.g);
        b = emitter->startMin.b + func_80015758(n, emitter->startMax.b - emitter->startMin.b);
        n = RTA_random(0, 4096);
        endR = emitter->endMin.r + func_80015758(n, emitter->endMax.r - emitter->endMin.r);
        endG = emitter->endMin.g + func_80015758(n, emitter->endMax.g - emitter->endMin.g);
        endB = emitter->endMin.b + func_80015758(n, emitter->endMax.b - emitter->endMin.b);
        particle->color.r = r;
        particle->color.g = g;
        particle->color.b = b;
        particle->life = RTA_random(emitter->lifeMin, emitter->lifeMax);
        particle->colorStep.r = (endR - r) / particle->life;
        particle->colorStep.g = (endG - g) / particle->life;
        particle->colorStep.b = (endB - b) / particle->life;
        emitter->count++;
        return 1;
    }
    return 0;
}

/* Moves a particle, and returns the next one. */
Particle *particleUpdate(Particle *particle, Emitter *emitter)
{
    Particle *next;

    if (particle && particle->life) {
        particle->lastPos.x = particle->pos.x;
        particle->lastPos.y = particle->pos.y;
        particle->lastPos.z = particle->pos.z;
        particle->pos.x += particle->velocity.x;
        particle->pos.y += particle->velocity.y;
        particle->pos.z += particle->velocity.z;
        particle->velocity.x += emitter->gravity.x;
        particle->velocity.y += emitter->gravity.y;
        particle->velocity.z += emitter->gravity.z;
        particle->lastColor.r = particle->color.r;
        particle->lastColor.g = particle->color.g;
        particle->lastColor.b = particle->color.b;
        particle->color.r += particle->colorStep.r;
        particle->color.g += particle->colorStep.g;
        particle->color.b += particle->colorStep.b;
        particle->life--;
        return particle->next;
    }
    if (particle && !particle->life) {
        if (particle->prev) {
            particle->prev->next = particle->next;
        } else {
            emitter->particles = particle->next;
        }
        if (particle->next) {
            particle->next->prev = particle->prev;
        }
        next = particle->next;
        particle->next = D_8008D9B4;
        D_8008D9B4 = particle;
        emitter->count--;
        return next;
    }
    return 0;
}

void particleEmitterUpdate(Emitter *emitter)
{
    Vector dir;
    unsigned short i;
    unsigned short count;
    int radius;
    int distance;
    short pitch;
    Particle *particle;

    if (emitter->flags & EMIT_DONE) {
        count = 0;
    } else {
        count = RTA_random(emitter->perStepMin, emitter->perStepMax);
    }
    for (i = 0; i < count; i++) {
        if (!particleAdd(emitter)) {
            i = count;
        } else if (emitter->flags & EMIT_BOX) {
            emitter->particles->pos.x += RTA_random(-emitter->spread.x, emitter->spread.x);
            emitter->particles->pos.y += RTA_random(-emitter->spread.y, emitter->spread.y);
            emitter->particles->pos.z += RTA_random(-emitter->spread.z, emitter->spread.z);
        } else if (emitter->flags & EMIT_BALL) {
            pitch = RTA_random(0, 4095);
            RTA_mathRot2Dir(pitch, (short)RTA_random(0, 4095), &dir);
            radius = emitter->spread.x;
            if (radius >= 0x8000) {
                distance = RTA_random(0, radius / 0x7FFF) * 0x7FFF;
            } else {
                distance = RTA_random(0, radius);
            }
            emitter->particles->pos.x += func_80015758(dir.x, distance);
            emitter->particles->pos.y += func_80015758(dir.y, distance);
            emitter->particles->pos.z += func_80015758(dir.z, distance);
        } else if (emitter->flags & EMIT_AHEAD) {
            emitter->particles->pos.x += func_80015758(emitter->particles->velocity.x, emitter->spread.x);
            emitter->particles->pos.y += func_80015758(emitter->particles->velocity.y, emitter->spread.x);
            emitter->particles->pos.z += func_80015758(emitter->particles->velocity.z, emitter->spread.x);
        }
    }
    particle = emitter->particles;
    while (particle) {
        particle = particleUpdate(particle, emitter);
    }
    if (emitter->count) {
        if (emitter->flags & EMIT_ONCE) {
            if (emitter->flags & EMIT_DONE) {
                if (emitter->count < 3) {
                    particleEmitterRemove(emitter);
                }
            } else {
                emitter->flags |= EMIT_DONE;
            }
        }
        if (emitter->count >= 3 && !(emitter->flags & EMIT_HIDDEN) && !(emitter->flags & EMIT_HIDDEN2)) {
            particle = emitter->particles;
            if (!D_8008D9B0) {
                while (particle) {
                    particle = npartRenderPointSorted(&emitter->pos, particle);
                }
            } else {
                while (particle) {
                    particle = npartRenderSprite(&emitter->pos, particle);
                }
            }
        }
    }
}

void particleEmitterRemove(Emitter *emitter)
{
    Particle *particle;

    for (particle = emitter->particles; particle; particle = particle->next) {
        particle->life = 0;
    }
    emitter->perStepMin = 0;
    emitter->perStepMax = 0;
    particleEmitterUpdate(emitter);
}

/* Moves the emitter, but leaves its particles where they are. */
void particleEmitterMove(Emitter *emitter, Vector *step)
{
    Particle *particle;

    for (particle = emitter->particles; particle; particle = particle->next) {
        particle->pos.x -= step->x;
        particle->pos.y -= step->y;
        particle->pos.z -= step->z;
        particle->lastPos.x -= step->x;
        particle->lastPos.y -= step->y;
        particle->lastPos.z -= step->z;
    }
    emitter->pos.x += step->x;
    emitter->pos.y += step->y;
    emitter->pos.z += step->z;
}
