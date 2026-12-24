// Copies of fn_710023df08 (src/game/CActor/CActor_WeakVariantSet_b62a1.cpp): points a two-state value at
// the weak handle of `target` (state 2) or clears it (state 0).
// Inferred names, layouts and comments are unchecked unless marked.
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkWeakVariant_A5_b63 {
    u8 field_0x0[0x30];
    u32 state;  // 0x30
    WeakHandle* handle;  // 0x38
};

void fn_71008db2f0(UnkWeakVariant_A5_b63* self, UnkWeakTarget* target) {
    if (target) {
        AssignRef(&self->handle, GetWeakHandle(target));
        self->state = 2;
    } else {
        ResetRef(&self->handle);
        self->state = 0;
    }
}
