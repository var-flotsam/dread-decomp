// CDredhedDiveAttack's unit (tools/tu_map.py unit 772): whether the dive may start. It may when the AI's distance
// is under 300, or when the target is within 500 along x on the side the owner faces and the room ahead is over
// 300.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkDredhedDive_l4e5448 {
    void* vtable;
    UnkActor* owner;  // 0x8
};

inline f32 Sign_l4e58d4(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

// Whether `a` and `b` are at most `tolerance` apart.
inline bool IsNear_l4e58d4(f32 a, f32 b, f32 tolerance) {
    bool below_high = a + tolerance >= b;
    bool above_low = a - tolerance <= b;
    return above_low && below_high;
}

bool fn_71004e58d4(UnkDredhedDive_l4e5448* self) {
    void* ai = self->owner->field_0x240;
    f32 heading = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2];
    f32 offset = fn_7100d7c990(self->owner)->field_0x44 - self->owner->field_0x44;
    f32 room;
    fn_71010fc778(ai, &room);
    f32 distance;
    fn_71010fc68c(static_cast<UnkGoliathAI_b58a3*>(ai), &distance);
    f32 side = Sign_l4e58d4(offset);
    f32 facing = Sign_l4e58d4(heading);
    if (distance < 300.0f)
        return true;
    bool ahead = IsNear_l4e58d4(side, facing, 0.1f);
    if (fabsf(offset) < 500.0f && ahead)
        return room > 300.0f;
    return false;
}
