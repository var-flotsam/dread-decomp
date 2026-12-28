#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSamusAirMovementState/UnkAirConfig_l989278.h"
#include "game/CSamusAirMovementState/UnkAirMachine_l989278.h"
#include "game/CSamusAirMovementState/UnkAirMovement_l989278.h"
#include "game/CSamusAirMovementState/UnkAirOwner_l989278.h"
#include "types.h"

struct UnkAirState_l989278 {
    void** vtable;
    UnkAirMachine_l989278* machine;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkAirOwner_l989278* owner;  // 0x30
    UnkAirMovement_l989278* movement;  // 0x38
    UnkAirConfig_l989278* config;  // 0x40
    u8 pad_0x48[0x190 - 0x48];
    f32 field_0x190;
    f32 field_0x194;
    f32 field_0x198;
    f32 field_0x19c;
    u8 pad_0x1a0[0x20c - 0x1a0];
    f32 field_0x20c;
};
static_assert(__builtin_offsetof(UnkAirState_l989278, field_0x20c) == 0x20c, "layout");
