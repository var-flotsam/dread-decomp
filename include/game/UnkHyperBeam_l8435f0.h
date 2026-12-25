#pragma once

// CHyperBeamGun as its unit (tools/tu_map.py, unit 1305) reads it, and the gun's owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundHandle.h"
#include "types.h"

struct UnkAnimationComponent;
struct UnkInputComponent;
struct UnkTimelineComponent;
struct UnkWorld;

struct UnkHyperBeamOwner_l8435f0 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x40];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x58];
    UnkWorld* fx;  // 0x280
    u8 pad_0x288[0x60];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkHyperBeamOwner_l8435f0, fx) == 0x280, "UnkHyperBeamOwner_l8435f0 layout");
static_assert(__builtin_offsetof(UnkHyperBeamOwner_l8435f0, timeline) == 0x2e8, "UnkHyperBeamOwner_l8435f0 layout");

struct UnkHyperBeamGun_l8435f0 {
    void* vtable;
    u8 pad_0x8[0x10];
    UnkHyperBeamOwner_l8435f0* owner;  // 0x18
    u8 pad_0x20[0x1880];
    u32 fire_state;  // 0x18a0
    u32 field_0x18a4;
    u8 pad_0x18a8[0x10];
    base::snd::SoundHandle sound_a;  // 0x18b8
    base::snd::SoundHandle sound_b;  // 0x18c8
    u8 pad_0x18d8[0x20];
    bool can_charge;  // 0x18f8
    u8 pad_0x18f9;
    bool active;  // 0x18fa
    u8 pad_0x18fb;
    f32 field_0x18fc;
    bool charged;  // 0x1900
    bool field_0x1901;
    bool field_0x1902;
    u8 pad_0x1903;
    f32 charge;      // 0x1904
    f32 charge_max;  // 0x1908
    f32 field_0x190c;
    f32 delay;  // 0x1910
    f32 glow;   // 0x1914
};
static_assert(__builtin_offsetof(UnkHyperBeamGun_l8435f0, sound_b) == 0x18c8, "UnkHyperBeamGun_l8435f0 layout");
static_assert(__builtin_offsetof(UnkHyperBeamGun_l8435f0, glow) == 0x1914, "UnkHyperBeamGun_l8435f0 layout");

// Stops what the gun is charging.
void fn_7100844408(UnkHyperBeamGun_l8435f0* self);
