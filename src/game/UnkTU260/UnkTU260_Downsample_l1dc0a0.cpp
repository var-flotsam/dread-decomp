// Unit 260 (render passes): sets up the three passes of one slot triple (screen-size constants on the
// first pass, a half-texel offset on the other two) and runs them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/tunable/CTunable.h"
#include "game/UnkTU151.h"
#include "game/UnkTU179.h"
#include "game/UnkTU259.h"
#include "types.h"

struct UnkRenderTargetA1;

f32 fn_71001d0a58(UnkRenderTargetA1* target);
f32 fn_71001d0a1c(UnkRenderTargetA1* target);

struct UnkSlotTriple_l1dc0a0 {
    void* first;   // 0x0
    void* second;  // 0x8
    void* third;   // 0x10
    u8 pad_0x18[0x8];
};

struct UnkRenderOwner_l1dc0a0 {
    u8 pad_0x0[0xf0];
    UnkRenderTargetA1* target;  // 0xf0
    u8 pad_0xf8[0x2c0];
    UnkSlotTriple_l1dc0a0 slots[1];  // 0x3b8
    u8 pad_0x3d8[0xd8];
    UnkSetupSub_b0237 sub_0x4b0;  // 0x4b0
    u8 pad_0x4b1[0xc0c];
    bool ready_0x4b0;  // 0x10bd
    u8 pad_0x10be[0x2];
    UnkSetupSub_b0237 sub_0x10c0;  // 0x10c0
    u8 pad_0x10c1[0xc0c];
    bool ready_0x10c0;  // 0x1ccd
    u8 pad_0x1cce[0x2];
    UnkSetupSub_b0237 sub_0x1cd0;  // 0x1cd0
    u8 pad_0x1cd1[0xc0c];
    bool ready_0x1cd0;  // 0x28dd
};

static_assert(__builtin_offsetof(UnkRenderOwner_l1dc0a0, slots) == 0x3b8, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1dc0a0, sub_0x4b0) == 0x4b0, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1dc0a0, ready_0x4b0) == 0x10bd, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1dc0a0, sub_0x10c0) == 0x10c0, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1dc0a0, sub_0x1cd0) == 0x1cd0, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1dc0a0, ready_0x1cd0) == 0x28dd, "layout");

struct UnkViewport_l1dc0a0 {
    u64 origin;
    u32 width;
    u32 height;
    f32 min_depth;
    f32 max_depth;
    UnkViewport_l1dc0a0() : origin(0), width(0), height(0), min_depth(0.0f), max_depth(1.0f) {}
};

// A size and its reciprocal, as the passes take them.
struct UnkSizeParams_l1dc0a0 {
    f32 width;
    f32 height;
    f32 inv_width;
    f32 inv_height;
    UnkSizeParams_l1dc0a0(f32 w, f32 h) : width(w), height(h), inv_width(1.0f / w), inv_height(1.0f / h) {}
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
u64 fn_71001dc0a0(UnkRenderOwner_l1dc0a0* self, u64 id, u32 index) {
    void* first = self->slots[index].first;
    void* second = self->slots[index].second;
    void* third = self->slots[index].third;

    UnkViewport_l1dc0a0 viewport;
    fn_710015c420(first, &viewport.width, &viewport.height);
    UnkSetupSub_b0237* main = &self->sub_0x4b0;
    fn_710014d150(main, &viewport, 1);
    fn_710014c864(main, first, 0);
    fn_710014cb98(main, 0, &id, 1, 1);
    self->ready_0x4b0 = true;

    f32 strength = fn_71001d0a58(self->target);
    f32 params[4] = {0.0f, 0.0f, index == 0 ? strength : 0.0f, 0.0f};

    f32 display_w = static_cast<f32>(fn_7100132f80());
    f32 display_h = static_cast<f32>(fn_7100132f90());
    f32 scaled_w = fn_71001d08f4(self->target) * display_w;
    f32 scaled_h = fn_71001d08f4(self->target) * display_h;
    UnkSizeParams_l1dc0a0 scaled(scaled_w, scaled_h);
    UnkSizeParams_l1dc0a0 display(display_w, display_h);
    UnkSizeParams_l1dc0a0 view(static_cast<f32>(viewport.width), static_cast<f32>(viewport.height));
    fn_710014cfb4(main, 0, params);
    fn_710014cfb4(main, 1, &scaled.width);
    fn_710014cfb4(main, 2, &display.width);
    fn_710014cfb4(main, 3, &view.width);
    id = RunPass_b0237(main);

    fn_710015c420(second, &viewport.width, &viewport.height);
    UnkSetupSub_b0237* horizontal = &self->sub_0x10c0;
    fn_710014d150(horizontal, &viewport, 1);
    UnkSetupSub_b0237* vertical = &self->sub_0x1cd0;
    fn_710014d150(vertical, &viewport, 1);
    fn_710014c864(horizontal, second, 0);
    fn_710014c864(vertical, third, 0);

    UnkSetupArg_b0237 arg;
    arg.a = viewport.origin;
    arg.b = viewport.width;
    arg.c = viewport.height;
    fn_710014d17c(horizontal, &arg);
    fn_710014d17c(vertical, &arg);
    self->ready_0x10c0 = true;
    self->ready_0x1cd0 = true;

    f32 spread = fn_71001d0a1c(self->target) * 0.2f;
    f32 half = fn_71001d0a70(self->target) * 0.5f;
    f32 offset[4] = {half / static_cast<f32>(viewport.width), half / static_cast<f32>(viewport.height), spread,
                     0.0f};
    fn_710014cfb4(horizontal, 0, offset);
    fn_710014cfb4(vertical, 0, offset);
    f32 zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    fn_710014cfb4(horizontal, 1, zero);
    fn_710014cfb4(vertical, 1, zero);

    fn_710014cb98(horizontal, 0, &id, 1, 1);
    id = RunPass_b0237(horizontal);
    fn_710014cb98(vertical, 0, &id, 1, 1);
    return RunPass_b0237(vertical);
}
