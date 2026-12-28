// CSideEnemyMovement unit (tools/tu_map.py unit 1471): the rotation step. Unless the character class
// allows interpolated turns, it turns the angle y towards its limit by the class's speed
// (fn_7100964f8c) and the facing sign (+0x70), and eases the angle z towards its rest value, which
// is snapped when close to zero; without the turn flag (or with rotation ignored while moving) only
// angle y is set, to a quarter turn.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassAllowInterpolationTurnTrack.h"
#include "reflected/CCharClassIgnoreRotateWhenMovingTrack.h"
#include "types.h"

struct UnkEnemyMovement_b45a2;
f32 CCharClassEnemyMovement_GetAngularSpeed(UnkEnemyMovement_b45a2* self, UnkActor* actor);

struct UnkSideMovementTuning_l9b62bc {
    u8 pad_0x0[0x168];
    bool turns;  // 0x168
    u8 pad_0x169[0xb];
    f32 max_angle_y;  // 0x174
    u8 pad_0x178[4];
    f32 rest_angle_z;  // 0x17c
};

struct UnkSideEnemyMovement_l9b62bc {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x38];
    f32 facing;  // 0x70
    u8 pad_0x74[0x1c20 - 0x74];
    UnkSideMovementTuning_l9b62bc* tuning;  // 0x1c20
};

// The caller's rotation: read as three angles, written as a Vector3.
struct UnkRotation_l9b62bc;

static inline f32 Sign(f32 v) { return (f32)((v > 0.0f) - (v < 0.0f)); }

static inline bool NearZero(f32 v) { return v - 0.1f <= 0.0f && v + 0.1f >= 0.0f; }

// From `from` to `to` by `t`, held at the ends.
static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 rest = 1.0f - t;
    return t * to + rest * from;
}

void fn_71009b62bc(UnkSideEnemyMovement_l9b62bc* self, UnkRotation_l9b62bc* rotation, f32 dt) {
    base::math::Vector3* angles = reinterpret_cast<base::math::Vector3*>(rotation);
    if (!self->tuning)
        return;
    UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (anim) {
        if (fn_710117b348(anim, CCharClassAllowInterpolationTurnTrack::refl_GetClass()))
            return;
        if (self->tuning->turns && !fn_710117b348(anim, CCharClassIgnoreRotateWhenMovingTrack::refl_GetClass())) {
            f32 speed = CCharClassEnemyMovement_GetAngularSpeed(reinterpret_cast<UnkEnemyMovement_b45a2*>(self->tuning), self->owner);
            const f32 facing = self->facing;
            const UnkSideMovementTuning_l9b62bc* tuning = self->tuning;
            const base::math::CVector3D& from = *reinterpret_cast<const base::math::CVector3D*>(rotation);

            f32 y = from.y;
            const f32 move = speed * dt;
            const f32 max_y = tuning->max_angle_y;
            const f32 step = move * Sign(facing);
            if (fabsf(y) >= max_y) {
                y += move * (y < 0.0f ? 1.0f : -1.0f);
            } else {
                y += step;
                if (fabsf(y) >= max_y)
                    y = max_y * Sign(y);
            }

            const f32 rest = tuning->rest_angle_z;
            const f32 z = from.z;
            const f32 turned = z - step;
            if (NearZero(rest)) {
                const f32 eased = Lerp(z, rest, speed * 0.5f * dt);
                angles->z = NearZero(eased) ? rest : eased;
            } else if (fabsf(turned) > rest) {
                angles->z = rest * Sign(turned);
            } else {
                angles->z = turned;
            }
            angles->y = y;
            angles->x = 0.0f;
            return;
        }
    }
    angles->y = 1.5707964f;
}
