// CExplosionGfx (tools/tu_map.py unit 2552): fn_7100de13ac, the per-frame update of a queued explosion,
// spawning each delayed burst once its time has come.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/math/Matrix44.h"
#include "game/CExplosionGfx.h"
#include "game/CExplosionGfxLayout.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkShotEffect;
struct UnkExplosionTarget;

// A queued explosion: where it is centred, where it was aimed, whether it is done and its pending
// delays (count at +0x30).
struct UnkQueuedExplosion {
    base::math::Vector3 center;
    base::math::Vector3 pos;
    u8 pad_0x18[0x1];
    bool field_0x19;  // done
    u8 pad_0x1a[0xa];
    f32 field_0x24;  // elapsed time
    u8 pad_0x28[0x8];
    u32 field_0x30;  // delay count
};

f32 fn_7100ddecf0(char* p0, u32 p1);
char* fn_7100ddecfc(char* p0, u32 p1);

static inline f32 Rand01() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }
static inline f32 RandRange(f32 lo, f32 hi) {
    f32 r = Rand01();
    return lo + (hi - lo) * r;
}
static inline bool IsNearZero(f32 v) { return v + -0.001f <= 0.0f && v + 0.001f >= 0.0f; }

static const f32 kTwoPi = 6.2831855f;

// Spawns every burst whose delay has passed and drops it from the queue; marks the explosion done
// once no delay is left waiting.
void fn_7100de13ac(void* self_, UnkShotEffect* effect) {
    CExplosionGfx* self = static_cast<CExplosionGfx*>(self_);
    UnkQueuedExplosion* shot = reinterpret_cast<UnkQueuedExplosion*>(effect);
    if (shot->field_0x19)
        return;
    bool waiting = false;
    for (u32 i = 0; i < shot->field_0x30; ++i) {
        f32 delay = fn_7100ddecf0(reinterpret_cast<char*>(shot), i);
        if (delay < 0.0f)
            continue;
        if (!(delay <= shot->field_0x24)) {
            waiting = true;
            continue;
        }
        u32 last = self->uAmount - 1;
        f32 radius = self->fRadius;
        f32 distance = radius + radius * RandRange(-self->fRadiusAmplitude, self->fRadiusAmplitude);
        f32 size = RandRange(self->vRandomScale[0], self->vRandomScale[1]);
        f32 even = last > 1 ? (f32)i / (f32)last * kTwoPi : 0.0f;
        f32 arc = self->fRandomArcAmplitude;
        f32 turn = RandRange(arc * -kTwoPi, arc * kTwoPi);
        base::math::Vector3 offset(distance, 0.0f, 0.0f);
        if (!IsNearZero(distance)) {
            base::math::Matrix44 rotation = MakeRotationMatrixZ(even + turn);
            offset = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rotation), &offset);
        }
        base::math::Vector3 at(shot->center.x + offset.x, shot->center.y + offset.y, shot->center.z + offset.z);
        base::math::Vector3 scale(size, size, size);
        fn_7100de0cb0(self, reinterpret_cast<UnkExplosionTarget*>(&at), &shot->pos, &scale, true);
        fn_7100ddecfc(reinterpret_cast<char*>(shot), i);
    }
    if (!waiting)
        shot->field_0x19 = true;
}
