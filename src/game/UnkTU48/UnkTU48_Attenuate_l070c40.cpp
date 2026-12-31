// Unit 48 (the vibration player): fades the rumble by the listener's distance from its source and
// spreads it over the two modulations by direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/input/UnkHidVibration.h"
#include "base/input/UnkRumbleModulations.h"
#include "base/math/CVector.h"
#include "types.h"

#ifdef NNSDK
namespace nn::hid {
struct VibrationFileInfo {
    u32 meta_data_size;
    u16 format_id;
    u16 sampling_rate;
    u32 data_size;
    s32 sample_length;
    s32 loop_start_position;
    s32 loop_end_position;
    s32 loop_interval;
};
}  // namespace nn::hid
#else
#include <nn/hid.h>
#endif

using base::math::CVector3D;

struct UnkRumblePlayer : nn::hid::VibrationPlayer {
    nn::hid::VibrationNodeConnection connection_0xf0;
    nn::hid::VibrationNodeConnection connection_0x128;
    f32 strength;        // 0x160, fades from `from` to `to` over `duration`
    f32 from;            // 0x164
    f32 to;              // 0x168
    f32 duration;        // 0x16c
    f32 elapsed;         // 0x170
    base::math::CVector3D source;  // 0x174, where the rumble comes from
    f32 balance;         // 0x180, the share of the second connection
    f32 gain;            // 0x184
    f32 current;         // 0x188, the strength the modulations were last built from
    f32 frequency;       // 0x18c
    u8 pad_0x190[0x4];
    f32 inner_radius;    // 0x194, all of the rumble reaches a listener inside it
    f32 outer_radius;    // 0x198, and none of it one past this one
    s32 position;        // 0x19c
    bool play_pending;   // 0x1a0
    bool stop_on_target; // 0x1a1, finish when the fade reaches its target
    bool finished;       // 0x1a2
    bool dirty;          // 0x1a3, the modulations need rebuilding
    bool field_0x1a4;
    u8 pad_0x1a5;
    bool stopped;        // 0x1a6
    u8 pad_0x1a7;
    bool field_0x1a8;
};
static_assert(__builtin_offsetof(UnkRumblePlayer, field_0x1a8) == 0x1a8, "UnkRumblePlayer placeholder layout");

// The two modulations, kept at +0xd0 and +0xe0 inside the SDK player's storage.
static inline UnkRumbleModulation* Modulations(UnkRumblePlayer* self) {
    return reinterpret_cast<UnkRumbleModulations*>(self)->modulation;
}

inline f32 Clamp01_l070c40(f32 v) {
    if (v <= 0.0f)
        return 0.0f;
    return !(v >= 1.0f) ? v : 1.0f;
}

void fn_7100070c40(UnkRumblePlayer* self, void* arg, f32 scale) {
    if (!self->field_0x1a8 || !self->field_0x1a4)
        return;
    if (self->outer_radius <= self->inner_radius)
        return;
    self->field_0x1a4 = false;

    const CVector3D* listener = static_cast<const CVector3D*>(arg);
    f32 dx = self->source.x - listener->x;
    f32 dy = self->source.y - listener->y;
    f32 dz = self->source.z - listener->z;
    f32 distSq = dx * dx + dy * dy + dz * dz;
    UnkRumbleModulation* m = Modulations(self);
    const f32 inv = 1.0f / (sqrtf(distSq) + 0.0001f);

    const f32 innerSq = self->inner_radius * self->inner_radius;
    const f32 outerSq = self->outer_radius * self->outer_radius;
    // All of the rumble reaches a listener inside the inner radius, none of it one past the outer.
    const f32 part = 1.0f - (distSq - innerSq) / (outerSq - innerSq);
    const f32 falloff = !(innerSq > outerSq) ? (part <= 0.0f ? 0.0f : !(part >= 1.0f) ? part : 1.0f) : 1.0f;

    const f32 strength = self->gain * scale * 2.0f;
    const f32 amount = falloff * (self->current * strength);
    const f32 high = amount * 1.5f;
    const f32 side = Clamp01_l070c40(dx * inv * 0.5f + self->balance);
    const f32 height = Clamp01_l070c40(dy * inv * 0.5f + self->frequency * 0.5f);
    const f32 low = amount * 1.15f;
    const f32 rest = 1.0f - side;
    const f32 depth = 1.0f - height;
    m[0].amplitude_high = high * rest * height;
    m[0].frequency_high = height;
    m[0].amplitude_low = low * rest * depth;
    m[1].amplitude_high = high * side * height;
    m[1].frequency_high = height;
    m[0].frequency_low = depth;
    m[1].amplitude_low = low * side * depth;
    m[1].frequency_low = depth;
}
