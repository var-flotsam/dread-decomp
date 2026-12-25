#pragma once

// A linked object of the lists fn_71007b0e04 indexes: its handle is fetched from `source` on first use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "types.h"

struct UnkAccessLink_la6e354 {
    u8 pad_0x0[0x8];
    u8 source[0x28];          // 0x8
    s32 state;                // 0x30
    u8 pad_0x34[0x4];
    base::CountedRef handle;  // 0x38
};

// The list fn_71007b0e04 indexes.
struct UnkLinkList_71007b0e04 {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
};

UnkAccessLink_la6e354* fn_71007b0e04(UnkLinkList_71007b0e04* list, u32 index);
