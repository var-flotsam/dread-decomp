#pragma once

#include "game/UnkFixedVector_l808234.h"
#include "game/UnkModel.h"
#include "game/UnkPlanktonPoint_l808234.h"
#include "types.h"

// A plankton emitter. Its first 0x18 bytes are a segment (UnkSegment2D, base/math/UnkSegment2D.h:
// fn_710080d4a0 resets them with fn_7100125b44); spelled as words here because the constructor the
// matched callers inline stores them in this order (a segment member does not reproduce it).
struct UnkPlanktonEmitter_l808234 {
    u64 field_0x0 = 0;
    u64 field_0x8 = 0;
    f32 field_0x10 = -1.0f;
    u32 field_0x14;  // unset in the original
    UnkModel* model = nullptr;  // 0x18
    u32 field_0x20 = 0;
    u32 field_0x24 = 0;
    UnkFixedVector_l808234<UnkPlanktonPoint_l808234, 17> points;  // 0x28
    u32 field_0x1c4 = 0;
    bool field_0x1c8 = false;
    bool field_0x1c9 = false;  // fading out (fn_710080d4a0)
    bool field_0x1ca = false;  // fading in

    UnkPlanktonEmitter_l808234() {}
};
static_assert(sizeof(UnkPlanktonEmitter_l808234) == 0x1d0, "UnkPlanktonEmitter_l808234 layout");
