// Unit 1118: moves the followed point along the list's items until it is the look-ahead distance from
// the owner, then records the offset from the owner to the current item. Names and layouts are placeholders.
#include <math.h>
#include <algorithm>

#include "base/math/CVector.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTU1119_l6ff9c4;
struct UnkTU1118Stepper;
bool fn_71006ff330(UnkTU1118Stepper* self);
bool fn_71006fda48(UnkTU1119_l6ff9c4* self);

struct UnkParams_l6fdd9c {
    u8 pad_0x0[0x68];
    f32 look_ahead;  // 0x68
};

struct UnkFollow_l6fdd9c {
    u8 pad_0x0[0x30];
    UnkActor* owner;            // 0x30
    u8 pad_0x38[0x68 - 0x38];
    UnkParams_l6fdd9c* params;  // 0x68
    u8 pad_0x70[0xb0 - 0x70];
    s32 field_0xb0;
    u8 pad_0xb4[0xc0 - 0xb4];
    CVector2D point;            // 0xc0
    u8 field_0xc8;
    u8 pad_0xc9[0xd4 - 0xc9];
    CVector2D target;           // 0xd4
    u8 pad_0xdc[8];
    CVector2D offset;           // 0xe4
    u8 pad_0xec[0x154 - 0xec];
    f32 look_ahead;             // 0x154
    u8 has_look_ahead;          // 0x158

    const f32& LookAhead() const {
        const f32& shared = params->look_ahead;
        return has_look_ahead ? look_ahead : shared;
    }

    bool IsReady() { return fn_71006fda48(reinterpret_cast<UnkTU1119_l6ff9c4*>(this)); }
    bool Step() { return fn_71006ff330(reinterpret_cast<UnkTU1118Stepper*>(this)); }
};
static_assert(__builtin_offsetof(UnkFollow_l6fdd9c, has_look_ahead) == 0x158, "layout");

namespace {
inline bool IsClose(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

inline void Project(const UnkActor* owner, CVector3D& position, CVector2D* out) {
    f32 px = owner->field_0x44;
    f32 py = owner->field_0x54;
    f32 pz = owner->field_0x64;
    position = {px, py, pz};
    fn_710007b430(out, &position);
}
}  // namespace

void fn_71006fdd9c(UnkFollow_l6fdd9c* self) {
    CVector2D position;
    CVector3D owner_position;
    const f32 look_ahead = self->LookAhead();
    if (look_ahead == 0.0f) {
        if (self->IsReady() && self->field_0xc8) {
            self->Step();
            if (self->field_0xb0 == -1 && self->IsReady() && self->field_0xc8)
                self->Step();
        }
        self->point.x = self->target.x;
        self->point.y = self->target.y;
    } else {
        Project(self->owner, owner_position, &position);
        const f32 x = position.x - self->point.x;
        const f32 y = position.y - self->point.y;
        f32 remaining = std::max(look_ahead - sqrtf(x * x + y * y), 0.0f);
        while (!IsClose(remaining, 0.0f)) {
          // Walk on while some of the look-ahead distance is left.
          while (!IsClose(remaining, 0.0f)) {
            const f32 dx = self->target.x - self->point.x;
            const f32 dy = self->target.y - self->point.y;
            const f32 length = sqrtf(dx * dx + dy * dy);
            f32 step = 0.0f;
            if (!IsClose(length, 0.0f)) {
                const f32 inverse = 1.0f / length;
                const f32 dir_x = dx * inverse;
                const f32 dir_y = dy * inverse;
                step = std::min(length, remaining);
                self->point.x = dir_x * step + self->point.x;
                self->point.y = dir_y * step + self->point.y;
            }
            remaining -= step;
            if (!IsClose(remaining, 0.0f)) {
                if (self->field_0xc8) {
                    self->Step();
                } else {
                    remaining = 0.0f;
                    if (self->IsReady() && self->field_0xc8)
                        self->Step();
                }
            }
          }
        }
    }
    Project(self->owner, owner_position, &position);
    const f32 x = self->target.x - position.x;
    const f32 y = self->target.y - position.y;
    self->offset.x = x;
    self->offset.y = y;
}
