// From unit 211 of tools/tu_map.py: two passes over a list of indices that add a value read before
// calling the source's slot 0x10 with the index back onto the same entry once the call returns: one over floats (at +0x18 of the target), one over 3-float vectors
// (at +0x20).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObject_7100193810.h"
#include "types.h"

struct UnkUnit211Pass;

void fn_7100193810(UnkUnit211Pass* self_, const u32* indices, u32 count) {
    auto* self = reinterpret_cast<UnkObject_7100193810*>(self_);
    for (; count != 0; --count) {
        u32 index = *indices++;
        f32 v = self->field_0x8->field_0x18[index];
        self->field_0x10->vf_0x10(index);
        self->field_0x8->field_0x18[index] += v;
    }
}

void fn_7100194508(UnkUnit211Pass* self_, const u32* indices, u32 count) {
    auto* self = reinterpret_cast<UnkObject_7100193810*>(self_);
    for (; count != 0; --count) {
        u32 index = *indices++;
        const f32* v = self->field_0x8->field_0x20[index];
        f32 x = v[0];
        f32 y = v[1];
        f32 z = v[2];
        self->field_0x10->vf_0x10(index);
        f32* e = self->field_0x8->field_0x20[index];
        e[0] += x;
        e[1] += y;
        e[2] += z;
    }
}
