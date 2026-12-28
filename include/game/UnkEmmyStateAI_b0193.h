#pragma once

// The E.M.M.I.'s AI component (CEmmyAIComponent) as the functions that keep its state's sounds in step read
// it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/snd/SoundHandle.h"
#include "types.h"

struct UnkEmmySettingsSource;
struct UnkShipRechargeEntity_b49a4;

struct UnkEmmyStateAI_b0193 {
    u8 unk_0x0[0x30];
    UnkShipRechargeEntity_b49a4* field_0x30;
    u8 unk_0x38[0x14c54 - 0x38];
    u32 field_0x14c54;
    u8 field_0x14c58;
    u8 unk_0x14c59[0x294e8 - 0x14c59];
    base::snd::SoundHandle field_0x294e8[2];
    u8 unk_0x29508[0x29518 - 0x29508];
    base::snd::SoundHandle sound;  // 0x29518
    u8 unk_0x29528[0x29ee0 - 0x29528];
    UnkEmmySettingsSource* settings;  // 0x29ee0
};
static_assert(__builtin_offsetof(UnkEmmyStateAI_b0193, field_0x294e8) == 0x294e8, "UnkEmmyStateAI_b0193 layout");
static_assert(__builtin_offsetof(UnkEmmyStateAI_b0193, sound) == 0x29518, "UnkEmmyStateAI_b0193 layout");
static_assert(__builtin_offsetof(UnkEmmyStateAI_b0193, settings) == 0x29ee0, "UnkEmmyStateAI_b0193 layout");

void fn_7100559c58(UnkEmmyStateAI_b0193* self);
