#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkPathRecord_l0025e8.h"
#include "types.h"

struct UnkRecord78_l0025e8 {
    u64 field_0x0;
    base::global::CRntVector<UnkPathRecord_l0025e8> records;  // 0x8
    u8 unk_0x30[0x20];
    base::global::CRntVector<u64> words;  // 0x50

    void Destroy() {
        words.Free();
        records.Free();
    }
};
static_assert(sizeof(UnkRecord78_l0025e8) == 0x78, "UnkRecord78_l0025e8 layout");
