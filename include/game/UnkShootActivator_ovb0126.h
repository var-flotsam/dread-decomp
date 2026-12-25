#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkSoundHandle_ovb0126.h"
#include "game/UnkTU2523.h"

struct UnkShootActivator_ovb0126;

struct UnkShootActivatorVtable_ovb0126 {
    void* unk_0x0[0x1f0 / 8];
    void (*vf_0x1f0)(UnkShootActivator_ovb0126* self);
    void* unk_0x1f8[4];
    void (*vf_0x218)(UnkShootActivator_ovb0126* self);
};

struct UnkShootActivator_ovb0126 {
    UnkShootActivatorVtable_ovb0126* vtable;
    u8 pad_0x8[0x28];
    UnkEntityWithSound* owner;
    u8 pad_0x38[0x450 - 0x38];
    u8 sound_name[0x18];
    UnkSoundHandle_ovb0126 sound;  // 0x468
    u8 pad_0x478[0x4b0 - 0x478];
    f32 duration;  // 0x4b0
    u8 pad_0x4b4[8];
    f32 timer;  // 0x4bc
    u8 pad_0x4c0[8];
    f32 pitch_max;   // 0x4c8
    f32 volume_max;  // 0x4cc
    u8 pad_0x4d0[0x570 - 0x4d0];
    bool field_0x570;
    f32 fade;  // 0x574
};
