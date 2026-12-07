// CInfesterBallAIComponent unit: fn_71005d21c0, whether the ball may pass from segment `from` to segment `to`:
// yes when they join, otherwise only when the flag at +0x1470d agrees with `check` and the target's normal x is
// not about -1 or 1 (a wall). Sets *handled first. Names and layouts are placeholders.
#include "base/math/UnkSegment2D.h"
#include "types.h"

bool fn_71001263bc(char* p0, char* p1, f32 f0);

struct UnkInfesterBallAI_l5d21c0 {
    u8 pad_0x0[0x1470d];
    bool field_0x1470d;
};

static inline bool IsNear(f32 value, f32 target) {
    return value + 0.01f >= target && value - 0.01f <= target;
}

inline bool NormalXIsNear(const UnkSegment2D* seg, f32 target) {
    return IsNear(fn_7100125e78(seg).x, target);
}

bool fn_71005d21c0(void* self, void* a1, void* a2, bool a3, void* a4, void* a5, void* a6, void* a7, void* a8) {
    UnkInfesterBallAI_l5d21c0* ai = static_cast<UnkInfesterBallAI_l5d21c0*>(self);
    const UnkSegment2D* to = static_cast<const UnkSegment2D*>(a2);
    *static_cast<bool*>(a8) = true;
    if (fn_71001263bc(static_cast<char*>(a1), static_cast<char*>(a2), 0.001f))
        return true;
    if (a3) {
        if (!ai->field_0x1470d)
            return false;
        if (NormalXIsNear(to, -1.0f) || NormalXIsNear(to, 1.0f))
            return false;
    } else {
        if (ai->field_0x1470d)
            return false;
        if (NormalXIsNear(to, 1.0f) || NormalXIsNear(to, -1.0f))
            return false;
    }
    return true;
}
