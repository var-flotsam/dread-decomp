#pragma once

// The game's vibration player (src/base/input/UnkRumblePlayer.cpp), which fades its strength towards a target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/input/UnkHidVibration.h"
#include "base/input/UnkRumbleModulations.h"
#include "base/math/CVector.h"
#include "types.h"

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
