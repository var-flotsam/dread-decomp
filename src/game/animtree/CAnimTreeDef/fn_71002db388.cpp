// An array's Truncate (as in fn_7100ec4fd4 over 0x20-byte records,
// src/game/GUI/CPopUpComposition/fn_7100b607f0.cpp): the records past the new count (0x10 bytes, string ids at
// 0 and 8) are destroyed, the later id first, and the count is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkIdPair10 {
    UnkStrIdTwoStep a;
    UnkStrIdTwoStep b;
    };

struct UnkIdPair10Array {
    UnkIdPair10* data;
    u32 count;
};

static inline void Truncate(UnkIdPair10Array* self, u32 n) {
    for (u64 i = n; i < self->count; ++i)
        self->data[i].~UnkIdPair10();
    self->count = n;
}

void fn_71002db388(UnkIdPair10Array* self, u32 n) { Truncate(self, n); }
