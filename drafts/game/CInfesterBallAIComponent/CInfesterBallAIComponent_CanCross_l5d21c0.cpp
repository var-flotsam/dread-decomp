// CInfesterBallAIComponent unit: fn_71005d21c0, whether the ball may pass from segment `from` to segment `to`:
// yes when they join, otherwise only when the flag at +0x1470d agrees with `check` and the target's normal is
// not a wall's. Names and layouts are placeholders.
#include "base/math/UnkSegment2D.h"
#include "types.h"

bool fn_71001263bc(char* p0, char* p1, f32 f0);

struct UnkInfesterBallAI_l5d21c0 {
    u8 pad_0x0[0x1470d];
    bool field_0x1470d;
};

inline bool IsNearNormal_l5d21c0(f32 a, f32 b) {
    return a - 0.01f <= b && a + 0.01f >= b;
}

inline bool IsWall_l5d21c0(const UnkSegment2D* seg, f32 first, f32 second) {
    return IsNearNormal_l5d21c0(fn_7100125e78(seg).x, first) || IsNearNormal_l5d21c0(fn_7100125e78(seg).x, second);
}

bool fn_71005d21c0(void* self, void* from, void* to, bool check, void* a4, void* a5, void* a6, void* a7,
                   void* handled) {
    *static_cast<bool*>(handled) = true;
    if (fn_71001263bc(static_cast<char*>(from), static_cast<char*>(to), 0.001f))
        return true;
    const UnkSegment2D* seg = static_cast<const UnkSegment2D*>(to);
    const bool flag = static_cast<UnkInfesterBallAI_l5d21c0*>(self)->field_0x1470d;
    if (check) {
        if (flag && !IsWall_l5d21c0(seg, -1.0f, 1.0f))
            return true;
    } else {
        if (!flag && !IsWall_l5d21c0(seg, 1.0f, -1.0f))
            return true;
    }
    return false;
}
