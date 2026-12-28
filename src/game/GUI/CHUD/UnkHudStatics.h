#pragma once

// GUI::CHUD (unit 2751): the unit's data as its static initialiser and the energy counter reach it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/UnkStaticInitS7.h"
#include "types.h"

// The unit's data: the header, two values, then the classes the getters build in place.
struct UnkStatics_l1e88e0 {
    unk_static_init::HeaderIds2 ids;
    u8 pad_0x20[0x40];
    f32 field_0x60[2];
    bool field_0x68;
    u8 pad_0x69[0x2f];
    u8 chud_class[0x138];                // 0x98
    u8 resource_animation_class[0x138];  // 0x1d0
    u8 missile_animation_class[0x138];   // 0x308
    u8 bomb_animation_class[0x138];      // 0x440
    u8 energy_animation_class[0x138];    // 0x578
};
static_assert(__builtin_offsetof(UnkStatics_l1e88e0, energy_animation_class) == 0x578, "UnkStatics_l1e88e0 layout");
extern UnkStatics_l1e88e0 g_unk_7172a0ffd0 __attribute__((visibility("hidden")));
