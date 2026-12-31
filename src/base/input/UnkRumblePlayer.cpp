// From unit 48 of tools/tu_map.py (0x7100070740-0x71000710b0, no class hint): the game's vibration
// player (vtable unk_7101a1a3a8, derived from nn::hid::VibrationPlayer; its destructors are
// src/game_s1/fn_71000707dc.cpp), which fades its strength towards a target and feeds two node
// connections. Holds fn_7100070a28 (the per-frame update).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/input/UnkHidVibration.h"
#include "base/input/UnkRumbleModulations.h"
#include "base/math/CVector.h"
#include "types.h"

#ifdef NNSDK
// The matching build's SDK headers leave the file header incomplete; the port's runtime defines it
// (port/runtime/include/nn/hid.h), with this layout.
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

// Whether two strengths are within 1e-5 of each other.
static inline bool Near_l070a28(f32 a, f32 b) {
    const bool not_above = a - 1e-5f <= b;
    const bool not_below = a + 1e-5f >= b;
    return not_above && not_below;
}

// A value that runs from `from` to `to` over `duration`.
struct UnkFader_l070a28 {
    f32 current;
    f32 from;
    f32 to;
    f32 duration;
    f32 elapsed;

    bool Reached() const { return Near_l070a28(current, to); }

    void Update(f32 dt) {
        elapsed += dt;
        if (elapsed < duration) {
            f32 t = elapsed / duration;
            t = !(t >= 1.0f) ? t : 1.0f;
            current = from + t * (to - from);
        } else {
            current = to;
        }
    }
};

struct UnkRumblePlayer : nn::hid::VibrationPlayer {
    nn::hid::VibrationNodeConnection connection_0xf0;
    nn::hid::VibrationNodeConnection connection_0x128;
    UnkFader_l070a28 strength;  // 0x160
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

// The sampling step before the modulations are handed on (its second argument passed through).
void fn_7100070c40(UnkRumblePlayer* self, void* arg, f32 scale);

static inline const nn::hid::VibrationModulation& AsModulation(const UnkRumbleModulation& m) {
    return reinterpret_cast<const nn::hid::VibrationModulation&>(m);
}

// Advances the fade by `dt`, rebuilds the modulations (scaled by `scale`) when the strength
// changed, and marks the player finished once it stops playing (a loop never does; a one-shot
// stops at its last sample or when it is back at the start).
void fn_7100070a28(UnkRumblePlayer* self, f32 dt, f32 scale, void* arg) {
    if (self->finished)
        return;
    if (!self->strength.Reached()) {
        self->strength.Update(dt);
        self->dirty = true;
        self->current = self->strength.current;
        if (self->strength.Reached()) {
            if (self->stopped)
                self->Stop();
            if (self->stop_on_target) {
                self->finished = true;
                return;
            }
        }
    }
    if (self->dirty) {
        self->dirty = false;
        UnkRumbleModulation* m = Modulations(self);
        f32 g = self->gain * scale * self->current;
        m[0].amplitude_low = m[0].amplitude_high = g * (1.0f - self->balance);
        m[1].amplitude_low = m[1].amplitude_high = g * self->balance;
        f32 f = self->frequency;
        m[0].frequency_high = f;
        m[0].frequency_low = f;
        m[1].frequency_high = f;
        m[1].frequency_low = f;
        if (self->field_0x1a8)
            self->field_0x1a4 = true;
    }
    fn_7100070c40(self, arg, scale);
    self->connection_0xf0.SetModulation(AsModulation(Modulations(self)[0]));
    self->connection_0x128.SetModulation(AsModulation(Modulations(self)[1]));
    if (self->play_pending) {
        self->Play();
        self->play_pending = false;
        return;
    }
    self->position = self->GetCurrentPosition();
    bool loop = self->IsLoop();
    bool playing = self->IsPlaying();
    nn::hid::VibrationFileInfo info = self->GetFileInfo();
    if (self->stopped)
        return;
    if (playing) {
        const s32 length = info.sample_length;
        const bool at_start = self->position == 0;
        const bool at_end = self->position == length;
        const bool ended = at_start || at_end;
        if (!ended || loop)
            return;
    }
    self->finished = true;
}
