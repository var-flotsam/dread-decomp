#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkCutSceneRecord_lc8bec8.h"
#include "types.h"

// The 0xa0-byte element of UnkElemA0Array_b42a3's array.
struct UnkElemA0_b42a3 {
    base::global::CStrId field_0x0;
    base::global::CFilePathStrId field_0x8;
    base::global::CStrId field_0x10;
    base::global::CStrId field_0x18;
    u16 field_0x20;
    u32 field_0x24;
    base::global::CRntSmallDictionary<base::global::CStrId, u32> field_0x28;
    u64 field_0x50;
    base::global::CStrId field_0x58;
    base::global::CStrId field_0x60;
    u32 field_0x68;
    UnkCutSceneRecordArrays_lc8bec8 field_0x70;
    base::global::CFilePathStrId field_0x98;
};
static_assert(sizeof(UnkElemA0_b42a3) == 0xa0, "UnkElemA0_b42a3 layout");
