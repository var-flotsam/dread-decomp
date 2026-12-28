// Unit 163: sends the parameters of a periodic sweep effect (strength and the range it covers).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cmath>

#include "game/ResizeStrIdEntryArray.h"
#include "game/UnkTU151.h"
#include "types.h"

extern char g_unk_710b372fa8[];

namespace {

struct UnkSweep_l14f9b8 {
    u8 pad_0x0[0xc10];
    f32 field_0xc10;
    f32 field_0xc14;
};
static_assert(__builtin_offsetof(UnkSweep_l14f9b8, field_0xc14) == 0xc14);

struct UnkSweepParams_l14f9b8 {
    f32 strength;
    f32 start;
    f32 end;
    f32 pad_0xc;
};

inline f32 Saturate(f32 value) {
    return value <= 0.0f ? 0.0f : std::min(value, 1.0f);
}

inline f32 Blend(f32 from, f32 to, f32 weight) {
    if (weight >= 1.0f) {
        return to;
    }
    return (1.0f - weight) * from + weight * to;
}

}  // namespace

void fn_710014f9b8(UnkSetupSub_b0237* self) {
    UnkSweep_l14f9b8* sweep = reinterpret_cast<UnkSweep_l14f9b8*>(self);
    const f32 strength = sweep->field_0xc14;
    f32 start = 0.0f;
    f32 end = 0.0f;
    if (strength > 0.0f) {
        f32 whole;
        const f32 phase = std::modf(sweep->field_0xc10 * 0.8f, &whole);
        const f32 late = Saturate((phase - 0.25f) / 0.75f);
        const f32 weight = phase >= 0.25f ? 1.0f : 0.0f;
        const f32 amount = Blend(Saturate(phase * 4.0f), late, weight);
        const f32 center = amount * -2000.0f + -175.0f;
        start = center - 350.0f;
        end = center + 350.0f;
    }
    UnkSweepParams_l14f9b8 params = {sweep->field_0xc14, start, end, 0.0f};
    fn_710014cff0(self, g_unk_710b372fa8, &params, 1);
    RunPass_b0237(self);
}
