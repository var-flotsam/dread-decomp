// Unit 260 (render passes): a temporal pass that rotates its three history targets, downsamples and
// blurs two targets in two directions, then resolves into the new history slot with the inverse view and
// projection matrices bound. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/UnkBindList_b0237.h"
#include "game/ResizeStrIdEntryArray.h"
#include "game/UnkTU0.h"
#include "game/UnkTU151.h"
#include "game/UnkTU178.h"
#include "game/UnkTU179.h"
#include "game/UnkTU182.h"
#include "game/UnkTU259.h"
#include "game/UnkTU260.h"
#include "game/UnkTU260Statics.h"
#include "game/UnkTU54.h"
#include "game/UnkU64P_b0237.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;

struct UnkFlipState_b0151;
struct UnkRenderOwner_b0237;

extern CStrId g_unk_716e596110 __attribute__((visibility("hidden")));

void fn_710015c3f0(UnkBoundTarget* target);
void fn_710015bef0(Matrix44* view, f32 value);  // empty

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The camera the pass reads its matrices from.
struct UnkCamera_1dd3a8 {
    u8 pad_0x0[0x20];
    Matrix44 view;  // 0x20
    Matrix44 projection;  // 0x60
    u8 pad_0xa0[0xc];
    f32 field_0xac;  // 0xac
    bool field_0xb0;  // 0xb0
};

struct UnkCameraHolder_1dd3a8 {
    u8 pad_0x0[0x170];
    UnkCamera_1dd3a8* camera;  // 0x170
};

// A viewport: origin, size and depth range.
struct UnkViewport_1dd3a8 {
    u32 x = 0;
    u32 y = 0;
    u32 w = 0;
    u32 h = 0;
    f32 near = 0.0f;
    f32 far = 1.0f;
};

struct UnkPoint_1dd3a8 {
    u32 x, y;
};

// A rectangle: origin and size.
struct UnkRect_1dd3a8 {
    UnkPoint_1dd3a8 origin;
    u32 w, h;
};

// The pass's owner as this function reads it.
struct UnkRenderOwner_1dd3a8 {
    u8 pad_0x0[0xf0];
    UnkRenderTargetA1* target;  // 0xf0
    UnkCameraHolder_1dd3a8* camera_holder;  // 0xf8
    u8 pad_0x100[0x18];
    UnkRect_1dd3a8 rect;  // 0x118
    u8 pad_0x128[0x318];
    UnkBoundTarget* slot_0x440;  // 0x440
    UnkBoundTarget* slot_0x448;  // 0x448
    UnkBoundTarget* slot_0x450;  // 0x450
    u8 pad_0x458[0x18];
    UnkBoundTarget* history[3];  // 0x470
    u32 history_index;  // 0x488
    u8 pad_0x48c[0xc];
    UnkBoundTarget* slot_0x498;  // 0x498
    u8 pad_0x4a0[0x10c0 - 0x4a0];
    UnkSetupSub_b0237 blur_a;  // 0x10c0
    u8 pad_0x10c1[0x1cd0 - 0x10c1];
    UnkSetupSub_b0237 blur_b;  // 0x1cd0
    u8 pad_0x1cd1[0x8980 - 0x1cd1];
    UnkSetupSub_b0237 resolve;  // 0x8980
    u8 pad_0x8981[0x9590 - 0x8981];
    UnkSetupSub_b0237 downsample;  // 0x9590
    u8 pad_0x9591[0xa19d - 0x9591];
    u8 flag_0xa19d;  // 0xa19d
};
static_assert(__builtin_offsetof(UnkRenderOwner_1dd3a8, history_index) == 0x488, "UnkRenderOwner_1dd3a8 layout");
static_assert(__builtin_offsetof(UnkRenderOwner_1dd3a8, downsample) == 0x9590, "UnkRenderOwner_1dd3a8 layout");
static_assert(__builtin_offsetof(UnkRenderOwner_1dd3a8, flag_0xa19d) == 0xa19d, "UnkRenderOwner_1dd3a8 layout");

// A string id made on first use, with its guard.
struct UnkLazyId_1dd3a8 {
    base::global::StrIdBase id;
    u64 guard;
};

// The function's statics: one block, merged by the compiler, so the guards are spelled out here.
struct UnkBlurStatics_1dd3a8 {
    UnkLazyId_1dd3a8 projection_inverse;
    UnkLazyId_1dd3a8 view_inverse;
};

extern UnkBlurStatics_1dd3a8 g_unk_716e5964d0 __attribute__((visibility("hidden")));

// Whether the caller is to make the static `guard` stands for (once in the game's run).
static inline bool Acquire(u64& guard) {
    return __builtin_expect(!(__atomic_load_n(reinterpret_cast<const u8*>(&guard), __ATOMIC_ACQUIRE) & 1), 0) &&
           __cxa_guard_acquire(&guard);
}

static inline void Make(UnkLazyId_1dd3a8& lazy, const char* text) {
    if (__builtin_expect(Acquire(lazy.guard), 0)) {
        CStrId_Construct(&lazy.id, text, true);
        fn_7100000250(CStrId_Destroy, &lazy.id, g_unk_7101a19000);
        __cxa_guard_release(&lazy.guard);
    }
}

void fn_71001dd3a8(UnkRenderOwner_b0237* owner) {
    if (!g_unk_716e596034)
        return;
    auto* self = reinterpret_cast<UnkRenderOwner_1dd3a8*>(owner);
    UnkBlurStatics_1dd3a8& statics = g_unk_716e5964d0;

    UnkBoundTarget* previous = self->history[self->history_index];
    fn_710015c3f0(previous);
    u32 next = self->history_index + 1;
    self->history_index = next == 3 ? 0 : next;
    void* texture = fn_710015c450(previous);
    void* previous_texture = texture;

    fn_71001cdd6c(self->target, g_unk_716e596110);
    u32 width = 0, height = 0;
    fn_71001606c0(texture, &width, &height);

    UnkViewport_1dd3a8 viewport;
    fn_710015c420(self->slot_0x440, &viewport.w, &viewport.h);

    UnkBindList_b0237 list;
    list.tail = nullptr;
    list.items[0].v = reinterpret_cast<u64>(self->slot_0x440);
    list.items[1].v = reinterpret_cast<u64>(self->slot_0x448);
    list.items[2].v = reinterpret_cast<u64>(self->slot_0x450);
    list.count = 3;
    fn_71001cdba4(self->target, &list);
    fn_71001cdd74(self->target, &viewport);
    fn_71001cc550(self->target, 1, 0, 0);
    fn_71001d1e78(self->target, 0.0f, 0.0f, 0.0f, 0.0f);
    fn_71001cc570(self->target);
    fn_71001cde48(self->target);
    fn_71001cdd18(self->target);

    UnkSetupSub_b0237* sub = &self->downsample;
    self->flag_0xa19d = 0;
    fn_710014c864(sub, self->slot_0x440, 0);
    fn_710014c864(sub, self->slot_0x448, 1);
    fn_710014cb98(sub, 0, &previous_texture, 1, 1);
    {
        void* extra = fn_710015c450(self->slot_0x498);
        fn_710014cb98(sub, 1, &extra, 1, 1);
    }
    f32 texel[4];
    texel[0] = 1.0f / static_cast<f32>(viewport.w);
    texel[1] = 1.0f / static_cast<f32>(viewport.h);
    texel[2] = g_unk_7101a1e99c.x;
    texel[3] = g_unk_7101a1e99c.y;
    const u32 half_x = self->rect.origin.x;
    const u32 half_y = self->rect.origin.y;
    const u32 half_w = static_cast<u32>(static_cast<f32>(self->rect.w) * 0.5f);
    const u32 half_h = static_cast<u32>(static_cast<f32>(self->rect.h) * 0.5f);
    UnkRect_1dd3a8 half = {{half_x, half_y}, half_w, half_h};
    fn_710014d150(sub, &viewport, 1);
    fn_710014d17c(sub, reinterpret_cast<UnkSetupArg_b0237*>(&half));

    Make(statics.projection_inverse, "g_mProjInv");
    Make(statics.view_inverse, "g_mViewInv");
    Matrix44 projection;
    Matrix44 view;
    base::math::CopyMatrix(&projection, self->camera_holder->camera->projection);
    base::math::CopyMatrix(&view, self->camera_holder->camera->view);
    fn_710015bef0(&view, self->camera_holder->camera->field_0xac);
    fn_710015bf00(self->camera_holder->camera->field_0xb0, reinterpret_cast<UnkFlipState_b0151*>(&projection));
    Matrix44 projection_inv;
    base::math::CopyMatrix(&projection_inv, projection);
    fn_710007839c(&projection_inv);
    Matrix44 view_inv;
    base::math::CopyMatrix(&view_inv, view);
    fn_710007839c(&view_inv);
    fn_710014cff0(sub, &statics.view_inverse.id, &view_inv, 1);
    fn_710014cff0(sub, &statics.projection_inverse.id, &projection_inv, 1);
    fn_710014cfb4(sub, 0, &g_unk_7101a1e98c.x);
    fn_710014cfb4(sub, 1, texel);
    fn_710014d1a0(sub);

    // Blur the two downsampled targets, one direction after the other.
    void* blurred[2];
    fn_710015c3f0(self->slot_0x440);
    blurred[0] = fn_710015c450(self->slot_0x440);
    fn_710015c3f0(self->slot_0x448);
    blurred[1] = fn_710015c450(self->slot_0x448);
    fn_710014d150(&self->blur_a, &viewport, 1);
    fn_710014d150(&self->blur_b, &viewport, 1);
    fn_710014d17c(&self->blur_a, reinterpret_cast<UnkSetupArg_b0237*>(&half));
    fn_710014d17c(&self->blur_b, reinterpret_cast<UnkSetupArg_b0237*>(&half));
    fn_710014cfb4(&self->blur_a, 0, texel);
    fn_710014cfb4(&self->blur_b, 0, texel);
    base::math::UnkVector4D weights(1.0f, 0.0f, 0.0f, 0.0f);
    fn_710014cfb4(&self->blur_a, 1, &weights.x);
    fn_710014cfb4(&self->blur_b, 1, &weights.x);

    fn_710014c864(&self->blur_a, self->slot_0x450, 0);
    fn_710014cb98(&self->blur_a, 0, &blurred[0], 1, 1);
    texture = reinterpret_cast<void*>(fn_710014d1a0(&self->blur_a));
    fn_710014c864(&self->blur_b, self->slot_0x440, 0);
    fn_710014cb98(&self->blur_b, 0, &texture, 1, 1);
    texture = reinterpret_cast<void*>(fn_710014d1a0(&self->blur_b));
    fn_710014c864(&self->blur_a, self->slot_0x450, 0);
    fn_710014cb98(&self->blur_a, 0, &blurred[1], 1, 1);
    texture = reinterpret_cast<void*>(fn_710014d1a0(&self->blur_a));
    fn_710014c864(&self->blur_b, self->slot_0x448, 0);
    fn_710014cb98(&self->blur_b, 0, &texture, 1, 1);
    texture = reinterpret_cast<void*>(fn_710014d1a0(&self->blur_b));

    // Resolve into the new history slot.
    UnkSetupSub_b0237* resolve = &self->resolve;
    fn_710014c864(resolve, self->history[self->history_index], 0);
    fn_710014cb98(resolve, 0, &previous_texture, 1, 1);
    fn_710014cb98(resolve, 1, &blurred[0], 1, 1);
    fn_710014cb98(resolve, 2, &blurred[1], 1, 1);
    {
        void* extra = fn_710015c450(self->slot_0x498);
        fn_710014cb98(resolve, 3, &extra, 1, 1);
    }
    fn_710015c420(self->history[self->history_index], &viewport.w, &viewport.h);
    const UnkPoint_1dd3a8 full_origin = self->rect.origin;
    const u32 full_w = self->rect.w;
    const u32 full_h = self->rect.h;
    UnkRect_1dd3a8 full = {full_origin, full_w, full_h};
    fn_710014d150(resolve, &viewport, 1);
    fn_710014d17c(resolve, reinterpret_cast<UnkSetupArg_b0237*>(&full));
    fn_710014cff0(resolve, &statics.view_inverse.id, &view_inv, 1);
    fn_710014cff0(resolve, &statics.projection_inverse.id, &projection_inv, 1);
    fn_710014cfb4(resolve, 0, &g_unk_7101a1e98c.x);
    fn_710014d1a0(resolve);
    fn_71001cdd70(self->target);
}
