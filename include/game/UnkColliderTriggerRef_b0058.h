#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "types.h"

// The trigger's logic-shape reference (+0x428): the property it is read from (+0x430), whether it
// is resolved (+0x458: 1 to resolve, 2 resolved) and the weak handle it resolved to (+0x460).
struct UnkColliderTriggerRef_b0058 {
    void** vtable;
    u8 source[0x30 - 0x8];  // 0x430
    s32 state;  // 0x458
    u8 pad_0x45c[4];
    base::CountedRef handle;  // 0x460
};
