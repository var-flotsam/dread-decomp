// CSamusHangMovementState::CParams: outputs a fixed value and picks an angle from whether the
// segment held by the owned object is degenerate and long.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

struct UnkSegmentHolder_l9a2b98 {
    u8 pad_0x0[0x84];
    UnkSegment2D segment;
};
static_assert(__builtin_offsetof(UnkSegmentHolder_l9a2b98, segment) == 0x84, "layout");

struct UnkHangParams_l9a2b98 {
    u8 pad_0x0[0x1e0];
    UnkSegmentHolder_l9a2b98* holder;
};

void fn_71009a2b98(UnkHangParams_l9a2b98* self, f32* out_a, f32* out_angle, bool* out_flag) {
    *out_flag = false;
    *out_a = 2.2863812f;
    UnkSegmentHolder_l9a2b98* holder = self->holder;
    const base::math::CVector2D& a = holder->segment.start;
    const base::math::CVector2D& b = holder->segment.end;
    f32 angle = 3.926991f;
    if (!(a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x &&
          a.y - g_unk_7101647774 <= b.y && a.y + g_unk_7101647774 >= b.y)) {
        if (!(fn_7100125fbc(&holder->segment) <= 100.0f))
            angle = 4.1887903f;
    }
    *out_angle = angle;
}
