// Unit 260 (render passes): draws one object at the resolution scale into the owner's viewport, with the target's
// mode word replaced by the caller's while it draws. Names and layouts are placeholders.
#include "base/tunable/CTunable.h"
#include "game/UnkTU177.h"
#include "game/UnkTU259.h"
#include "types.h"

struct UnkRenderTargetA1;
struct UnkRenderOwner_b0237;

extern u32 g_unk_716e595ff4;
extern u32 g_unk_716e595ff8;
extern u32 g_unk_716e596050[16] __attribute__((visibility("hidden")));

void fn_71001da83c(UnkRenderOwner_b0237* self, bool a, bool b, u32* values, f32 scale);

struct UnkViewport_l1ded64 {
    u32 x, y;
    u32 width, height;
    f32 depth_near, depth_far;
};

// What the caller may override: the target's mode word, the viewport and one flag of the owner.
struct UnkRenderParams_l1ded64 {
    u8 pad_0x0[0x8];
    u32 mode;                      // 0x8
    UnkViewport_l1ded64 viewport;  // 0xc
    u8 flag_0x24;                  // 0x24
};

struct UnkTargetData_l1ded64 {
    u8 pad_0x0[0x3183658];
    u32 mode;  // 0x3183658
};

struct UnkColor_l1ded64 {
    u32 r, g, b;
    UnkColor_l1ded64(const UnkColor_l1ded64& o) : r(o.r), g(o.g), b(o.b) {}
};

struct UnkRenderOwner_l1ded64 {
    u8 pad_0x0[0xf0];
    UnkRenderTargetA1* target;           // 0xf0
    void* object;                        // 0xf8
    UnkViewport_l1ded64 rect_0x100;      // 0x100
    UnkViewport_l1ded64 viewport_0x118;  // 0x118
    u8 pad_0x130[0x358];
    u32 slot_index;  // 0x488
    u8 pad_0x48c[0xae50 - 0x48c];
    bool flag_0xae50;  // 0xae50
    u8 flag_0xae51;    // 0xae51
    u8 pad_0xae52[0x2];
    u8 flag_0xae54;  // 0xae54
};
static_assert(__builtin_offsetof(UnkRenderOwner_l1ded64, slot_index) == 0x488, "UnkRenderOwner_l1ded64 layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1ded64, flag_0xae54) == 0xae54, "UnkRenderOwner_l1ded64 layout");

static inline UnkTargetData_l1ded64* TargetData(UnkRenderOwner_l1ded64* self) {
    return reinterpret_cast<UnkTargetData_l1ded64*>(self->target);
}

static inline u32 ScaleSize(UnkRenderOwner_l1ded64* self, f32 size) {
    return static_cast<u32>(fn_71001d0ac0(self->target) * size);
}

void fn_71001ded64(UnkRenderOwner_l1ded64* self, void* object, const UnkRenderParams_l1ded64* params,
                   const UnkViewport_l1ded64* rect, bool a, bool b, const UnkColor_l1ded64* color, f32 scale) {
    self->slot_index = 0;
    if (!self->flag_0xae50 && fn_71001d206c(self->target))
        return;

    self->viewport_0x118 = params ? params->viewport : *rect;
    self->rect_0x100 = *rect;

    g_unk_716e595ff4 = fn_7100132f80();
    g_unk_716e595ff8 = fn_7100132f90();
    g_unk_716e595ff4 = ScaleSize(self, static_cast<f32>(g_unk_716e595ff4));
    g_unk_716e595ff8 = ScaleSize(self, static_cast<f32>(g_unk_716e595ff8));
    f32 scaled_width = static_cast<f32>(g_unk_716e595ff4);
    f32 scaled_height = static_cast<f32>(g_unk_716e595ff8);
    f32* size = reinterpret_cast<f32*>(g_unk_716e596050);
    size[0] = scaled_width;
    size[1] = scaled_height;
    fn_71001d0ac0(self->target);
    fn_71001d0ac0(self->target);

    u32 width = g_unk_716e595ff4;
    u32 height = g_unk_716e595ff8;
    self->viewport_0x118 = UnkViewport_l1ded64{0, 0, width, height, 0.0f, 1.0f};
    fn_710015a090(0, 0, width, height);

    u32 saved = TargetData(self)->mode;
    if (params)
        TargetData(self)->mode = params->mode;
    self->flag_0xae54 = params ? params->flag_0x24 : 0;
    if (fn_71001cb51c(self->target)) {
        self->object = object;
        fn_71001d44bc(self->target, object);
        UnkColor_l1ded64 copy = *color;
        fn_71001da83c(reinterpret_cast<UnkRenderOwner_b0237*>(self), a, b, &copy.r, scale);
    }
    TargetData(self)->mode = saved;
}
