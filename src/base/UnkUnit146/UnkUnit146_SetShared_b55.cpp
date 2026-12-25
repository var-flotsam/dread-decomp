// tools/tu_map.py units 146 and 148 (no class hint; next to fn_710014af28 and fn_710014b350): pass a
// copy of a shared pointer to the object at +0x10 through a function of the unit, with 1 and -1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/animation/CAnimationBlendSkeletonTransformer.h"
#include "base/animation/CAnimationSkeletonTransformer.h"
#include "types.h"

struct UnkSharedTarget {
    u8 pad_0x0[0x10];
    u8 field_0x10[1];
};

// `time` (s0) reaches the callee untouched in the original, as in fn_710014b37c: the callee takes a
// time (fn_71000038f8 passes it -1.0) and this function loads none.
void fn_710014af54(UnkSharedTarget* self, const std::shared_ptr<void>& value, f32 time) {
    CAnimationSkeletonTransformer_SetSharedPtr(self->field_0x10, value, true, -1, time);
}

// `time` (s0) reaches fn_71000038f8 untouched in the original (tools/forwarded_args.py).
void fn_710014b37c(UnkSharedTarget* self, const std::shared_ptr<void>& value, f32 time) {
    fn_71000038f8(self->field_0x10, value, 1, -1, time);
}
