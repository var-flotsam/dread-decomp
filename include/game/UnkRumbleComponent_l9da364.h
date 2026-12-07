#pragma once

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
};
