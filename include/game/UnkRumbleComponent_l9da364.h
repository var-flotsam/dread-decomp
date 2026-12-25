#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkRumbleEntry_ovb0083.h"
#include "types.h"

struct UnkRumbleOwner_l9da364;
using UnkRumbleEntries_ovb0083 = base::global::CRntVector<UnkRumbleEntry_ovb0083>;

struct UnkRumbleComponent_l9da364 {
    u8 pad_0x0[0x30];
    UnkRumbleOwner_l9da364* owner;  // 0x30
    u8 pad_0x38[0x48 - 0x38];
    UnkRumbleEntries_ovb0083 entries;  // 0x48
    u8 pad_after_entries[0x70 - 0x48 - sizeof(UnkRumbleEntries_ovb0083)];
    f32 scales[1];  // 0x70, by a rumble's scale index
};
static_assert(__builtin_offsetof(UnkRumbleComponent_l9da364, scales) == 0x70,
              "UnkRumbleComponent_l9da364 layout");
