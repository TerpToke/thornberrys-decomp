/* Particle effects. There are 24 kinds, and the finished game only uses two of them: the
   steam and the geyser in the hot springs. */

#include "particle.h"

extern void func_80010640(void *dest, void *source, int size);
extern Emitter D_8009452C[10];
extern Emitter D_80060784[24]; /* each kind of effect */
extern int D_8008D9B8;         /* the next free one of D_8009452C */

enum { FX_FOUNTAIN = 1, FX_TAIL = 4, FX_STEAM = 5, FX_LINE = 12, FX_ANTS = 23 };

Emitter *partfxCreate(int type, Vector *pos, int yaw, int pitch)
{
    Emitter *emitter = &D_8009452C[D_8008D9B8++];

    D_8008D9B8 %= 10;
    func_80010640(emitter, &D_80060784[type], sizeof(Emitter));
    emitter->pos.x = pos->x;
    emitter->pos.y = pos->y;
    emitter->pos.z = pos->z;
    switch (type) {
    case FX_FOUNTAIN:
        emitter->pitchMin = emitter->pitchMin + pitch;
        emitter->pitchMax = emitter->pitchMax + pitch;
        emitter->yawMin = emitter->yawMin + yaw;
        emitter->yawMax = emitter->yawMax + yaw;
        break;
    case FX_TAIL:
        emitter->pitchMin = emitter->pitchMin + pitch;
        emitter->pitchMax = emitter->pitchMax + pitch;
        emitter->yawMin = emitter->yawMin + yaw;
        emitter->yawMax = emitter->yawMax + yaw;
        break;
    case FX_STEAM:
        emitter->pitchMin = emitter->pitchMin + pitch;
        emitter->pitchMax = emitter->pitchMax + pitch;
        emitter->yawMin = emitter->yawMin + yaw;
        emitter->yawMax = emitter->yawMax + yaw;
        break;
    case FX_ANTS:
        emitter->pitchMin = emitter->pitchMin + pitch;
        emitter->pitchMax = emitter->pitchMax + pitch;
        break;
    case FX_LINE:
        RTA_mathRot2Dir(yaw, pitch, &emitter->spread);
        emitter->spread.x *= 10;
        emitter->spread.y *= 10;
        emitter->spread.z *= 10;
        break;
    }
    return emitter;
}

/* pos is where it has moved to, or 0. */
void partfxUpdate(Emitter *emitter, Vector *pos)
{
    if (pos) {
        particleEmitterMove(emitter, pos);
        emitter->pos = *pos;
    }
    particleEmitterUpdate(emitter);
}
