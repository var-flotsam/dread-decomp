#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/FixedVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkModel.h"
#include "game/UnkPlanktonPoint_l808234.h"
#include "types.h"

// A segment with no extent: both ends at the origin, its length not computed yet (field_0x14 is left
// unset, as in the original).
struct UnkEmptySegment_l808234 : UnkSegment2D {
    UnkEmptySegment_l808234() {
        start = {0.0f, 0.0f};
        end = {0.0f, 0.0f};
        field_0x10 = -1.0f;
    }
};

// A plankton emitter.
struct UnkPlanktonEmitter_l808234 {
    UnkEmptySegment_l808234 segment;
    UnkModel* model = nullptr;  // 0x18
    f32 field_0x20 = 0.0f;  // the segment's ends along x (fn_7100808598)
    f32 field_0x24 = 0.0f;
    base::FixedVector<UnkPlanktonPoint_l808234, 17> points;  // 0x28
    u32 field_0x1c4 = 0;
    bool field_0x1c8 = false;
    bool field_0x1c9 = false;  // fading out (fn_710080d4a0)
    bool field_0x1ca = false;  // fading in

    UnkPlanktonEmitter_l808234() {}
};
static_assert(sizeof(UnkPlanktonEmitter_l808234) == 0x1d0, "UnkPlanktonEmitter_l808234 layout");
