#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkFileHashMap.h"
#include "base/global/CRntVector.h"
#include "base/input/CRumbleManager/UnkRumbleEffect_l073f48.h"
#include "types.h"

struct UnkRumbleManager_l073f48 {
    u8 pad_0x0[0x20d0];
    UnkFileHashMap files;  // +0x20d0
    u8 pad_0x2118[0x40];
    base::global::CRntVector<UnkRumbleEffect_l073f48*> effects;  // +0x2158
    u8 pad_0x2180[0x10];
    u8 effect_blocks[0x28];  // +0x2190: the effects' pool
    u8 slots[0x28];          // +0x21b8: a vector of 16-byte slots (UnkHandleTarget)
    u64 field_0x21e0;
};
static_assert(__builtin_offsetof(UnkRumbleManager_l073f48, effects) == 0x2158, "layout");
static_assert(__builtin_offsetof(UnkRumbleManager_l073f48, field_0x21e0) == 0x21e0, "layout");
