// Unit 267: constructor of a polymorphic render object (three arrays, cleared state, a colour and two
// viewports sized from the screen).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/tunable/CTunable.h"
#include "types.h"

extern void* g_unk_7101a1eda0[];

namespace {

struct UnkViewport_l1e83cc {
    UnkViewport_l1e83cc() {}
    UnkViewport_l1e83cc(u32 width_, u32 height_) : width(width_), height(height_) {}

    u32 x = 0;
    u32 y = 0;
    u32 width = 0;
    u32 height = 0;
    f32 min_depth = 0.0f;
    f32 max_depth = 1.0f;
};

struct UnkSlot_l1e83cc {
    u64 field_0x0 = 0;
    u32 field_0x8 = 0;
};

struct UnkColor_l1e83cc {
    UnkColor_l1e83cc(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}

    f32 r;
    f32 g;
    f32 b;
    f32 a;
};

}  // namespace

struct UnkStruct_0x178 {
    UnkStruct_0x178(u32 id, bool flag) {
        field_0x13c = id;
        field_0x16d = flag;
    }

    void** vtable = &g_unk_7101a1eda0[2];
    base::global::CRntVector<void*> field_0x8{0xf};
    base::global::CRntVector<void*> field_0x30{0xf};
    base::global::CRntVector<void*> field_0x58{0xf};
    UnkSlot_l1e83cc field_0x80;
    UnkSlot_l1e83cc field_0x90;
    u64 field_0xa0 = 0;
    u64 field_0xa8 = 0;
    UnkViewport_l1e83cc field_0xb0;
    UnkViewport_l1e83cc field_0xc8;
    UnkViewport_l1e83cc field_0xe0;
    UnkViewport_l1e83cc field_0xf8;
    u64 field_0x110 = 0;
    u64 field_0x118 = 0;
    u64 field_0x120 = 0;
    u64 field_0x128 = 0;
    u64 field_0x130 = 0;
    f32 field_0x138 = 1.0f;
    u32 field_0x13c;
    UnkColor_l1e83cc field_0x140{0.2f, 0.2f, 0.2f, 1.0f};
    f32 field_0x150 = 1.0f;
    f32 field_0x154 = 1.0f;
    u64 field_0x158 = 0;
    u64 field_0x160 = 0;
    bool field_0x168 = false;
    bool field_0x169 = true;
    bool field_0x16a = false;
    bool field_0x16b = false;
    bool field_0x16c = false;
    bool field_0x16d;
    bool field_0x16e = true;
    bool field_0x16f = false;
    bool field_0x170 = false;
};

void fn_71001e83cc(UnkStruct_0x178* self, u32 id, bool flag) {
    new (self) UnkStruct_0x178(id, flag);

    const f32 width = fn_7100132f80();
    const u32 scaled_width = fn_7100133000() * width;
    const f32 height = fn_7100132f90();
    const u32 scaled_height = fn_7100133000() * height;
    self->field_0xe0 = UnkViewport_l1e83cc(scaled_width, scaled_height);

    const u32 screen_width = fn_7100132fc0();
    const u32 screen_height = fn_7100132f90();
    self->field_0xf8 = UnkViewport_l1e83cc(screen_width, screen_height);
}
