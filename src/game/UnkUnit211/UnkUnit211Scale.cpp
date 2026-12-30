// From unit 211 of tools/tu_map.py, beside fn_7100193810 and fn_7100194508 (UnkUnit211Accumulate.cpp):
// the same two passes over a list of indices, multiplying the entry by the value read before the
// source's slot 0x10 is called with the index instead of adding it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObject_7100193810.h"
#include "types.h"

struct UnkUnit211ScalePass;

void fn_7100193974(UnkUnit211ScalePass* self_, const u32* indices, u32 count) {
    auto* self = reinterpret_cast<UnkObject_7100193810*>(self_);
    for (; count != 0; --count) {
        u32 index = *indices++;
        f32 v = self->field_0x8->field_0x18[index];
        self->field_0x10->vf_0x10(index);
        f32* e = &self->field_0x8->field_0x18[index];
        *e = v * *e;
    }
}

void fn_71001946c0(UnkUnit211ScalePass* self_, const u32* indices, u32 count) {
    auto* self = reinterpret_cast<UnkObject_7100193810*>(self_);
    for (; count != 0; --count) {
        u32 index = *indices++;
        const f32* v = self->field_0x8->field_0x20[index];
        f32 x = v[0];
        f32 y = v[1];
        f32 z = v[2];
        self->field_0x10->vf_0x10(index);
        f32* e = self->field_0x8->field_0x20[index];
        e[0] = x * e[0];
        e[1] = y * e[1];
        e[2] = z * e[2];
    }
}
