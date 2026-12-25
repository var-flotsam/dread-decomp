// Unit 260 (render passes): one full-screen pass of the owner whose graphics target is at +0xf0; binds a global
// string id and a cleared block, clears the slots, and scissors a scaled rect.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU177.h"
#include "game/UnkTU182.h"
#include "game/UnkTU259.h"
#include "game/UnkTU260.h"
#include "types.h"

using base::global::CStrId;

struct UnkRenderTargetA1;
struct UnkGfxS_b0154;
struct UnkViewport_b0154s;

extern CStrId g_unk_716e596138 __attribute__((visibility("hidden")));

struct UnkTriple_l1da260 {
    u32 a, b, c;
    UnkTriple_l1da260(const UnkTriple_l1da260& o) : a(o.a), b(o.b), c(o.c) {}
};
struct UnkRect_l1da260 {
    UnkTriple_l1da260 lo;  // x, y, w
    UnkTriple_l1da260 hi;  // h, and two more
};
extern UnkRect_l1da260 g_unk_716e596540 __attribute__((visibility("hidden")));

void fn_71001d4be4(UnkGfxS_b0154* self, UnkViewport_b0154s* viewport, f32 r, f32 g, f32 b);
u32 fn_71001606e0();

struct UnkPassBlock_l1da260 {
    u32 kind;
    u32 zero_0x4[6];
    u8 pad_0x1c[0x6c];
    void* handle_0x88;
    UnkPassBlock_l1da260() {
        for (u32& word : zero_0x4)
            word = 0;
        kind = 3;
        handle_0x88 = fn_710015abd0();
    }
};

struct UnkScaleHost_l1da260 {
    u8 pad_0x0[0x318367b];
    bool flag_0x318367b;
};

struct UnkRenderOwner_l1da260 {
    u8 pad_0x0[0xf0];
    UnkRenderTargetA1* target;  // 0xf0
    u8 pad_0xf8[0x20];
    u8 viewport_0x118[0x18];  // 0x118
};
static_assert(__builtin_offsetof(UnkRenderOwner_l1da260, viewport_0x118) == 0x118, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001da260(UnkRenderOwner_l1da260* self) {
    fn_71001cdd6c(self->target, g_unk_716e596138);
    UnkPassBlock_l1da260 block;
    fn_71001cdba4(self->target, &block);
    fn_71001cdd74(self->target, self->viewport_0x118);
    fn_71001d1ec8(self->target, 1.0f);
    fn_71001d1ed0(self->target, 0);
    fn_71001cc550(self->target, 0, true, true);
    fn_71001cc570(self->target);
    fn_71001cb604(self->target, 2, nullptr, nullptr, nullptr, nullptr);
    for (u32 i = 0; i < fn_71001606e0(); i++)
        SetGraphicsSlotPointer(i, nullptr, 1);
    fn_71001cde84(self->target, 1, true, true);
    fn_71001cde84(self->target, 0x10, true, true);
    if (g_unk_716e596028 && fn_71001d48cc(self->target, nullptr, 1.0f)) {
        fn_710015a860(1);
        fn_710015aa20(1);
        SetDepthCompareFunc(0);
        UnkRect_l1da260 rect = g_unk_716e596540;
        f32 scale;
        if (reinterpret_cast<UnkScaleHost_l1da260*>(self->target)->flag_0x318367b)
            scale = fn_71001d08f4(self->target);
        else
            scale = fn_71001d0ac0(self->target);
        rect.lo.a = static_cast<u32>(scale * static_cast<f32>(rect.lo.a));
        rect.lo.b = static_cast<u32>(scale * static_cast<f32>(rect.lo.b));
        rect.lo.c = static_cast<u32>(scale * static_cast<f32>(rect.lo.c));
        rect.hi.a = static_cast<u32>(scale * static_cast<f32>(rect.hi.a));
        fn_71001d4be4(reinterpret_cast<UnkGfxS_b0154*>(self->target), reinterpret_cast<UnkViewport_b0154s*>(&rect),
                      0.0f, 0.0f, 0.0f);
    }
    fn_71001cde48(self->target);
    fn_71001cdd18(self->target);
    fn_71001cdd70(self->target);
    fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);
}
