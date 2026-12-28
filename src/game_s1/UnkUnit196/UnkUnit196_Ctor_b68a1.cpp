// tools/tu_map.py unit 196 (no class hint): a constructor over the base built by fn_710019e76c
// (fn_71001691ac): sets the vtable unk_7101a1d848, two identity 4x4 matrices (+0x20, +0x60; zeroed, then the diagonal
// set from the last element), clears two words, and takes the default scale from fn_7100132fa0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/tunable/CTunable.h"
#include "game/UnkTU226.h"
#include "types.h"

extern void* g_unk_7101a1d848[];

struct UnkIdentity44_196_b68a1 {
    f32 m[16];

    UnkIdentity44_196_b68a1() : m{} {
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
    }
};

struct UnkObject196_b68a1 {
    void* vtable;
    u8 base_0x8[0x18];
    UnkIdentity44_196_b68a1 m0;  // 0x20
    UnkIdentity44_196_b68a1 m1;  // 0x60
    u64 field_0xa0;
    u32 field_0xa8;
    f32 scale;          // 0xac
    bool field_0xb0;
};
static_assert(__builtin_offsetof(UnkObject196_b68a1, field_0xb0) == 0xb0, "layout");

void fn_71001691ac(UnkObject196_b68a1* self) {
    fn_710019e76c(self);
    self->vtable = reinterpret_cast<char*>(g_unk_7101a1d848) + 0x10;
    new (&self->m0) UnkIdentity44_196_b68a1();
    new (&self->m1) UnkIdentity44_196_b68a1();
    self->field_0xa0 = 0;
    self->field_0xa8 = 0;
    self->scale = fn_7100132fa0();
    self->field_0xb0 = false;
}
