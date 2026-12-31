// From unit 48 of tools/tu_map.py (0x7100070740-0x71000710b0, no class hint): the game's vibration
// player (vtable unk_7101a1a3a8, derived from nn::hid::VibrationPlayer; its destructors are
// src/game_s1/fn_71000707dc.cpp), which fades its strength towards a target and feeds two node
// connections. Holds fn_7100070a28 (the per-frame update).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/input/UnkHidVibration.h"
#include "base/input/UnkRumbleModulations.h"
#include "base/input/UnkRumblePlayer.h"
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
