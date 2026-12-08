// Unit 260 (render passes): runs a repeated two-pass filter over the targets of one slot pair, shrinking
// the pass parameters each round. Names and layouts are placeholders.
#include "game/UnkTU151.h"
#include "types.h"

struct UnkRenderTargetA1;

void fn_710015c420(void* object, u32* w, u32* h);
void fn_710014cfb4(UnkSetupSub_b0237* sub, u32 a, f32* v);
f32 fn_71001d0a70(UnkRenderTargetA1* target);
f32 fn_71001d0a7c(UnkRenderTargetA1* target);
f32 fn_71001d0a34(UnkRenderTargetA1* target);

struct UnkSlotPair_l1dc3bc {
    void* source;  // 0x0
    u8 pad_0x8[0x8];
    void* dest;  // 0x10
    u8 pad_0x18[0x8];
};

struct UnkRenderOwner_l1dc3bc {
    u8 pad_0x0[0xf0];
    UnkRenderTargetA1* target;  // 0xf0
    u8 pad_0xf8[0x2c8];
    UnkSlotPair_l1dc3bc pairs[1];  // 0x3c0
    u8 pad_0x3e0[0xce0];
    UnkSetupSub_b0237 sub_0x10c0;  // 0x10c0
    u8 pad_0x10c1[0xc0f];
    UnkSetupSub_b0237 sub_0x1cd0;  // 0x1cd0
    u8 pad_0x1cd1[0x5487];
    UnkSetupSub_b0237 sub_0x7158;  // 0x7158
};

static_assert(__builtin_offsetof(UnkRenderOwner_l1dc3bc, pairs) == 0x3c0, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1dc3bc, sub_0x1cd0) == 0x1cd0, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1dc3bc, sub_0x7158) == 0x7158, "layout");

struct UnkViewport_l1dc3bc {
    u64 origin;
    u32 width;
    u32 height;
    f32 min_depth;
    f32 max_depth;
    UnkViewport_l1dc3bc() : origin(0), width(0), height(0), min_depth(0.0f), max_depth(1.0f) {}
};

void fn_71001dc3bc(UnkRenderOwner_l1dc3bc* self, u64 id, u32 index) {
    void* source = self->pairs[index].source;
    void* dest = self->pairs[index].dest;
    UnkViewport_l1dc3bc viewport;
    fn_710015c420(source, &viewport.width, &viewport.height);

    UnkSetupSub_b0237* first = &self->sub_0x10c0;
    fn_710014d150(first, &viewport, 1);
    fn_710014c864(first, source, 0);
    UnkSetupSub_b0237* second = &self->sub_0x7158;
    fn_710014d150(second, &viewport, 1);
    fn_710014c864(second, dest, 0);

    UnkSetupArg_b0237 arg;
    arg.a = viewport.origin;
    arg.b = viewport.width;
    arg.c = viewport.height;
    fn_710014d17c(first, &arg);
    UnkSetupSub_b0237* other = &self->sub_0x1cd0;
    fn_710014d17c(other, &arg);

    f32 half = fn_71001d0a70(self->target) * 0.5f;
    f32 zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    fn_710014cfb4(first, 1, zero);
    fn_710014cfb4(other, 1, zero);

    f32 scale = fn_71001d0a7c(self->target) * 6.0f;
    f32 depth = fn_71001d0a34(self->target) * 0.8f;
    f32 params[4] = {half * scale / static_cast<f32>(viewport.width), 0.0f, depth, 0.0f};
    fn_710014cfb4(first, 0, params);

    u32 rounds = index != 0 ? 3 : 1;
    do {
        fn_710014cfb4(first, 0, params);
        fn_710014cb98(first, 0, &id, 1, 1);
        id = fn_710014d1a0(first);
        params[0] *= 0.8f;
        params[1] *= 0.0f;
        params[2] *= 0.6f;
        fn_710014cfb4(second, 0, params);
        fn_710014cb98(second, 0, &id, 1, 1);
        id = fn_710014d1a0(second);
        params[0] *= 0.8f;
        params[1] *= 0.0f;
        params[2] *= 0.6f;
    } while (--rounds != 0);
}
