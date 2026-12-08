// Unit 259 (the graphics system's unit): sets up three render passes of a filter, sizing their parameters
// from the screen, the target sizes and the two given factors. Names and layouts are placeholders.
#include "base/tunable/CTunable.h"
#include "game/UnkTU151.h"
#include "game/UnkTU179.h"
#include "types.h"

struct UnkHandle;

extern UnkHandle* g_unk_716e595ed0;
extern UnkHandle* g_unk_716e595ed8;
extern UnkHandle* g_unk_716e595ee0;

f32 fn_71001d08f4(void* obj);

struct UnkFilterPasses_l1d8e18 {
    u8 pad_0x0[0x8];
    void* view;  // 0x8
    UnkSetupSub_b0237 first;  // 0x10
    u8 pad_0x11[0xc0c];
    u8 first_ready;  // 0xc1d
    u8 pad_0xc1e[0x2];
    UnkSetupSub_b0237 second;  // 0xc20
    u8 pad_0xc21[0xc0c];
    u8 second_ready;  // 0x182d
    u8 pad_0x182e[0x2];
    UnkSetupSub_b0237 third;  // 0x1830
    u8 pad_0x1831[0xc0c];
    u8 third_ready;  // 0x243d
};

static_assert(__builtin_offsetof(UnkFilterPasses_l1d8e18, first_ready) == 0xc1d, "layout");
static_assert(__builtin_offsetof(UnkFilterPasses_l1d8e18, second) == 0xc20, "layout");
static_assert(__builtin_offsetof(UnkFilterPasses_l1d8e18, second_ready) == 0x182d, "layout");
static_assert(__builtin_offsetof(UnkFilterPasses_l1d8e18, third) == 0x1830, "layout");
static_assert(__builtin_offsetof(UnkFilterPasses_l1d8e18, third_ready) == 0x243d, "layout");

struct UnkViewport_l1d8e18 {
    u64 origin;
    u32 width;
    u32 height;
    f32 min_depth;
    f32 max_depth;
    UnkViewport_l1d8e18() : origin(0), width(0), height(0), min_depth(0.0f), max_depth(1.0f) {}
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001d8e18(UnkFilterPasses_l1d8e18* self, u64 id, f32 depth, f32 spread) {
    UnkViewport_l1d8e18 viewport;
    fn_710015c420(g_unk_716e595ed0, &viewport.width, &viewport.height);

    UnkSetupSub_b0237* first = &self->first;
    fn_710014d150(first, &viewport, 1);
    fn_710014c864(first, g_unk_716e595ed0, 0);
    fn_710014cb98(first, 0, &id, 1, 1);
    self->first_ready = 1;

    f32 zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    f32 screen_w = static_cast<f32>(fn_7100132f80());
    f32 screen_h = static_cast<f32>(fn_7100132f90());
    f32 view_w = fn_71001d08f4(self->view) * screen_w;
    f32 view_h = fn_71001d08f4(self->view) * screen_h;
    f32 view[4] = {view_w, view_h, 1.0f / view_w, 1.0f / view_h};
    f32 screen[4] = {screen_w, screen_h, 1.0f / screen_w, 1.0f / screen_h};
    f32 target_w = static_cast<f32>(viewport.width);
    f32 target_h = static_cast<f32>(viewport.height);
    f32 target[4] = {target_w, target_h, 1.0f / target_w, 1.0f / target_h};
    fn_710014cfb4(first, 0, zero);
    fn_710014cfb4(first, 1, view);
    fn_710014cfb4(first, 2, screen);
    fn_710014cfb4(first, 3, target);
    id = fn_710014d1a0(first);

    UnkHandle* second_source = g_unk_716e595ed8;
    UnkHandle* third_source = g_unk_716e595ee0;
    fn_710015c420(second_source, &viewport.width, &viewport.height);
    UnkSetupSub_b0237* second = &self->second;
    fn_710014d150(second, &viewport, 1);
    UnkSetupSub_b0237* third = &self->third;
    fn_710014d150(third, &viewport, 1);
    fn_710014c864(second, second_source, 0);
    fn_710014c864(third, third_source, 0);

    UnkSetupArg_b0237 arg;
    arg.a = viewport.origin;
    arg.b = viewport.width;
    arg.c = viewport.height;
    fn_710014d17c(second, &arg);
    fn_710014d17c(third, &arg);
    self->second_ready = 1;
    self->third_ready = 1;

    f32 params[4] = {spread / static_cast<f32>(viewport.width), spread / static_cast<f32>(viewport.height),
                     depth, 0.0f};
    fn_710014cfb4(second, 0, params);
    fn_710014cfb4(third, 0, params);
    f32 none[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    fn_710014cfb4(second, 1, none);
    fn_710014cfb4(third, 1, none);

    fn_710014cb98(second, 0, &id, 1, 1);
    id = fn_710014d1a0(second);
    fn_710014cb98(third, 0, &id, 1, 1);
    fn_710014d1a0(third);
}
