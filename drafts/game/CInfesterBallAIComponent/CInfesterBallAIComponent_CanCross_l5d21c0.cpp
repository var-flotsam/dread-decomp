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

bool fn_71005d21c0(UnkInfesterBallAI_l5d21c0* self, char* from, char* to, bool check, void* a4, void* a5, void* a6,
                   void* a7, u8* handled) {
    *handled = 1;
    if (fn_71001263bc(from, to, 0.001f))
        return true;
    const UnkSegment2D* seg = reinterpret_cast<const UnkSegment2D*>(to);
    if (check) {
        return self->field_0x1470d && !(NormalXIsNear(seg, -1.0f) || NormalXIsNear(seg, 1.0f));
    }
    return !self->field_0x1470d && !(NormalXIsNear(seg, 1.0f) || NormalXIsNear(seg, -1.0f));
}
