// Unit 1118: moves the followed point along the path until it is the look-ahead distance from the owner, picking
// the next path point on the way, then records the offset from the owner to the current target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <algorithm>

#include "base/math/CVector.h"
#include "game/SetPoint2DFromSourceAndOffsetToOwner.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTU1119_l6ff9c4;
struct UnkTU1118Stepper;

struct UnkParams_l6fdd9c {
    u8 pad_0x0[0x68];
    f32 look_ahead;  // 0x68
};

struct UnkFollow_l6fdd9c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x68 - 0x38];
    UnkParams_l6fdd9c* params;  // 0x68
    u8 pad_0x70[0xb0 - 0x70];
    s32 field_0xb0;
    u8 pad_0xb4[0xc0 - 0xb4];
    CVector2D point;  // 0xc0
    bool has_next;    // 0xc8
    u8 pad_0xc9[0xd4 - 0xc9];
    CVector2D target;  // 0xd4
    u8 pad_0xdc[8];
    CVector2D offset;  // 0xe4
    u8 pad_0xec[0x154 - 0xec];
    f32 look_ahead;       // 0x154
    bool has_look_ahead;  // 0x158

    const f32& LookAhead() const {
        const f32& shared = params->look_ahead;
        return has_look_ahead ? look_ahead : shared;
    }

    bool HasReachedTarget() { return fn_71006fda48(reinterpret_cast<UnkTU1119_l6ff9c4*>(this)); }
    bool Step() { return fn_71006ff330(reinterpret_cast<UnkTU1118Stepper*>(this)); }
};
static_assert(__builtin_offsetof(UnkFollow_l6fdd9c, has_look_ahead) == 0x158, "layout");

static inline bool IsNearZero(f32 v) {
    f32 low = v - 0.1f;
    f32 high = v + 0.1f;
    return high >= 0.0f && low <= 0.0f;
}

static inline CVector2D PositionOf(const UnkActor* owner) {
    CVector2D result;
    f32 px = owner->field_0x44;
    f32 py = owner->field_0x54;
    f32 pz = owner->field_0x64;
    CVector3D position = {px, py, pz};
    fn_710007b430(&result, &position);
    return result;
}

void fn_71006fdd9c(UnkFollow_l6fdd9c* self) {
    f32 look_ahead = self->LookAhead();
    if (look_ahead == 0.0f) {
        if (self->HasReachedTarget() && self->has_next) {
            self->Step();
            if (self->field_0xb0 == -1 && self->HasReachedTarget() && self->has_next)
                self->Step();
        }
        self->point.x = self->target.x;
        self->point.y = self->target.y;
    } else {
        CVector2D position = PositionOf(self->owner);
        f32 x = position.x - self->point.x;
        f32 y = position.y - self->point.y;
        f32 remaining = std::max(look_ahead - sqrtf(x * x + y * y), 0.0f);
        while (!IsNearZero(remaining)) {
            while (!IsNearZero(remaining)) {
                f32 dx = self->target.x - self->point.x;
                f32 dy = self->target.y - self->point.y;
                f32 length = sqrtf(dx * dx + dy * dy);
                f32 step = 0.0f;
                if (!IsNearZero(length)) {
                    f32 inverse = 1.0f / length;
                    dx *= inverse;
                    dy *= inverse;
                    step = std::min(length, remaining);
                    f32 move_x = dx * step;
                    f32 move_y = dy * step;
                    self->point.x += move_x;
                    self->point.y += move_y;
                }
                remaining -= step;
                if (IsNearZero(remaining))
                    continue;
                if (!self->has_next) {
                    remaining = 0.0f;
                    if (!self->HasReachedTarget() || !self->has_next)
                        continue;
                }
                self->Step();
            }
        }
    }
    CVector2D position = PositionOf(self->owner);
    f32 x = self->target.x - position.x;
    f32 y = self->target.y - position.y;
    self->offset.x = x;
    self->offset.y = y;
}
