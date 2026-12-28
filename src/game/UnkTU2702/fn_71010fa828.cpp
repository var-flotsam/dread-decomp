// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAIComponent.h"
#include "game/UnkTU2702.h"
#include "types.h"

extern "C" int rand();

struct UnkAIRangeSource {
    void** vtable;
    u8 pad_0x8[0x12c];
    f32 field_0x134;
    void vf_0x90(void* owner, f32* low, f32* high) {
        reinterpret_cast<void (*)(UnkAIRangeSource*, void*, f32*, f32*)>(vtable[0x90 / 8])(this, owner, low, high);
    }
};

void fn_71010fa828(UnkAIComponent* self) {
    f32* value = &self->field_0x1468c;
    f32 low_value = -1.0f;
    f32 high_value = -1.0f;
    f32* low = &low_value;
    f32* high = &high_value;
    self->field_0x1610->vf_0x90(self->field_0x30, low, high);
    f32 min_edge = self->field_0x14690;
    if (min_edge > -1.0f) {
        f32 max_edge = value[2];
        if (max_edge > -1.0f) {
            *low = __builtin_fmaxf(*low, min_edge);
            *high = __builtin_fminf(*high, max_edge);
        }
    }
    f32 current = value[0];
    f32 lo = *low;
    f32 hi = *high;
    if (current >= lo && current <= hi) {
        f32 to_lo = current - lo;
        f32 step = self->field_0x1610->field_0x134;
        to_lo = __builtin_fabsf(to_lo);
        f32 to_hi = current - hi;
        to_hi = __builtin_fabsf(to_hi);
        if (to_lo < to_hi) {
            f32 x = current + step;
            lo = __builtin_fminf(x, hi);
            *low = lo;
        } else {
            f32 x = current - step;
            hi = __builtin_fmaxf(lo, x);
            *high = hi;
        }
    }
    f32 t = static_cast<f32>(static_cast<f64>(rand() & 0x7fff) * 0x1.0002000400080p-15);
    value[0] = lo + (hi - lo) * t;
}
