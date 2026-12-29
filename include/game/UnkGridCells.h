#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkGridCells {
    u8 pad_0x0[0x20];
    u32 blocks[0x17cf];  // 0x20
    u32 count;           // 0x5f5c

    base::global::CRntVector<u32> GetBlocks() const {
        const u32 n = count;
        base::global::CRntVector<u32> result(0xf);
        result.Reserve(n);
        for (u32 i = 0; i < count; ++i) {
            const u32 block = blocks[i];
            result.PushBackCopy(block);
        }
        return result;
    }
};
static_assert(__builtin_offsetof(UnkGridCells, count) == 0x5f5c, "layout");
