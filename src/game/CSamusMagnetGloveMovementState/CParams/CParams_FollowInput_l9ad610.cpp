// The CSamusMagnetGloveMovementState::CParams unit: follows the input's direction. A held direction is let go when
// the input is too weak or has turned too far from it, and the pending turn is dropped once the input points low
// enough.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkTU437.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

struct UnkMagnetInput_l9ad610 {
    u8 pad_0x0[0x9ec];
    Vector3 direction;  // 0x9ec: x, y, and the strength in z
};

struct UnkMagnetOwner_l9ad610 {
    u8 pad_0x0[0x1d8];
    UnkMagnetInput_l9ad610* input;  // 0x1d8
};

struct UnkMagnetState_l9ad610 {
    u8 pad_0x0[0x30];
    UnkMagnetOwner_l9ad610* owner;  // 0x30
    u8 pad_0x38[0x15c];
    f32 turn_time;  // 0x194
};
static_assert(__builtin_offsetof(UnkMagnetState_l9ad610, turn_time) == 0x194, "layout");

struct UnkMagnetHold_l9ad610 {
    bool held;
    CVector2D direction;  // 0x4: the direction it was taken with
    CVector2D last;       // 0xc
    f32 strength;         // 0x14
};

struct UnkMagnetTunables_l9ad610 {
    u8 pad_0x0[0x48];
    f32 max_angle;     // 0x48
    f32 min_strength;  // 0x4c
};

struct UnkAimLimits_l9ad610 {
    u8 pad_0x0[0xa4];
    f32 low_angle;  // 0xa4
};

static inline const UnkMagnetTunables_l9ad610& Tunables() {
    return reinterpret_cast<const UnkMagnetTunables_l9ad610&>(g_tunable_samus_magnet_glove_movement_state);
}

// The direction with length 1 (zero stays zero).
inline UnkVec2Result Unit(const CVector2D& v) {
    f32 length = Length(v);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        return UnkVec2Result(inverse * v.x, inverse * v.y);
    }
    return UnkVec2Result(v.x, v.y);
}

inline f32 Dot(const UnkVec2Result& a, const UnkVec2Result& b) {
    return a.x * b.x + a.y * b.y;
}

inline bool IsBelow(f32 value, f32 minimum) {
    return minimum > value;
}

inline f32 Min(f32 a, f32 b) {
    return b < a ? b : a;
}

inline f32 Max(f32 a, f32 b) {
    return a < b ? b : a;
}

inline f32 AngleBetween(const CVector2D& a, const CVector2D& b) {
    return acosf(Max(Min(Dot(Unit(a), Unit(b)), 1.0f), -1.0f));
}

void fn_71009ad610(UnkMagnetState_l9ad610* self, UnkMagnetHold_l9ad610* hold) {
    Vector3 input = self->owner->input->direction;
    CVector2D direction = {input.x, input.y};
    hold->strength = input.z;
    const UnkMagnetTunables_l9ad610& tunables = Tunables();
    if (IsBelow(hold->strength, tunables.min_strength))
        hold->held = false;

    if (hold->held) {
        f32 angle = AngleBetween(direction, hold->direction);
        if (tunables.max_angle < angle) {
            hold->last = direction;
            hold->held = false;
        }
    } else {
        hold->last = direction;
    }

    if (self->turn_time > 0.0f) {
        f32 low_angle = reinterpret_cast<const UnkAimLimits_l9ad610&>(g_tunable_aim).low_angle;
        if (atan2f(direction.y, fabsf(direction.x)) < low_angle)
            self->turn_time = 0.0f;
    }
}
