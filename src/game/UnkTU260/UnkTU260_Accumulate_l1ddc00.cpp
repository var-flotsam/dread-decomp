// Unit 260 (render passes): the pass that blends the frame with the ones before it: takes the next of the three
// history targets and hands the pass the inverted camera matrices with those of the last frame, which it then
// replaces. After a reset only the matrices are kept.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "game/ResizeStrIdEntryArray.h"
#include "game/UnkTU0.h"
#include "game/UnkTU151.h"
#include "game/UnkTU178.h"
#include "game/UnkTU179.h"
#include "game/UnkTU182.h"
#include "game/UnkTU259.h"
#include "game/UnkTU260Statics.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;

struct UnkRenderOwner_b0237;
struct UnkFlipState_b0151;

void fn_710015bef0(Matrix44* view, f32 value);  // empty
void fn_710015c3f0(UnkBoundTarget* target);
void fn_71001cde10(UnkRenderTargetA1* target, const void* area);

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

struct UnkCamera_l1ddc00 {
    u8 pad_0x0[0x20];
    Matrix44 view;        // 0x20
    Matrix44 projection;  // 0x60
    u8 pad_0xa0[0xc];
    f32 field_0xac;
    bool field_0xb0;
};

struct UnkScene_l1ddc00 {
    u8 pad_0x0[0x170];
    UnkCamera_l1ddc00* camera;  // 0x170
};

// The pass's owner as this function reads it.
struct UnkRenderPass_l1ddc00 {
    u8 pad_0x0[0xf0];
    UnkRenderTargetA1* target;  // 0xf0
    UnkScene_l1ddc00* scene;    // 0xf8
    u8 pad_0x100[0x18];
    UnkSetupArg_b0237 area;  // 0x118
    u8 pad_0x128[0x348];
    UnkBoundTarget* history[3];  // 0x470
    u32 history_index;           // 0x488
    u8 pad_0x48c[0xc];
    UnkBoundTarget* slot_0x498;  // 0x498
    u8 pad_0x4a0[0x9d00];
    UnkSetupSub_b0237 pass;  // 0xa1a0
    u8 pad_0xa1a1[0xc0f];
    bool reset;  // 0xadb0
};
static_assert(__builtin_offsetof(UnkRenderPass_l1ddc00, slot_0x498) == 0x498, "UnkRenderPass_l1ddc00 layout");
static_assert(__builtin_offsetof(UnkRenderPass_l1ddc00, pass) == 0xa1a0, "UnkRenderPass_l1ddc00 layout");
static_assert(__builtin_offsetof(UnkRenderPass_l1ddc00, reset) == 0xadb0, "UnkRenderPass_l1ddc00 layout");

// A string id made on first use, with its guard.
struct UnkLazyId_l1ddc00 {
    base::global::StrIdBase id;
    u64 guard;
};

// The function's statics: one block with the unit's others, merged by the compiler, so the guards are spelled
// out here.
struct UnkHistoryStatics_l1ddc00 {
    u64 last_projection_guard;            // 0x0
    u64 last_view_guard;                  // 0x8
    UnkLazyId_l1ddc00 projection_inverse;  // 0x10
    UnkLazyId_l1ddc00 view_inverse;        // 0x20
    UnkLazyId_l1ddc00 projection_last;     // 0x30
    UnkLazyId_l1ddc00 view_last;           // 0x40
    u8 pad_0x50[0x18];
    Matrix44 last_projection;  // 0x68
    Matrix44 last_view;        // 0xa8
};
static_assert(__builtin_offsetof(UnkHistoryStatics_l1ddc00, last_view) == 0xa8, "UnkHistoryStatics_l1ddc00 layout");

extern CStrId g_unk_716e596118 __attribute__((visibility("hidden")));
extern UnkHistoryStatics_l1ddc00 g_unk_716e5964f0 __attribute__((visibility("hidden")));
extern base::math::CVector4D g_unk_7101a1e9ac __attribute__((visibility("hidden")));

struct UnkViewport_l1ddc00 {
    u64 origin = 0;
    u32 width = 0;
    u32 height = 0;
    f32 min_depth = 0.0f;
    f32 max_depth = 1.0f;
};

// Whether the caller is to make the static `guard` stands for (once in the game's run).
static inline bool Acquire(u64& guard) {
    return __builtin_expect(!(__atomic_load_n(reinterpret_cast<const u8*>(&guard), __ATOMIC_ACQUIRE) & 1), 0) &&
           __cxa_guard_acquire(&guard);
}

// The identity, the starting value of a last matrix.
static inline void SetIdentity(Matrix44* matrix) {
    for (f32& value : matrix->m)
        value = 0.0f;
    matrix->m[15] = 1.0f;
    matrix->m[10] = 1.0f;
    matrix->m[5] = 1.0f;
    matrix->m[0] = 1.0f;
}

static inline void Make(UnkLazyId_l1ddc00& lazy, const char* text) {
    if (__builtin_expect(Acquire(lazy.guard), 0)) {
        CStrId_Construct(&lazy.id, text, true);
        fn_7100000250(CStrId_Destroy, &lazy.id, g_unk_7101a19000);
        __cxa_guard_release(&lazy.guard);
    }
}

void fn_71001ddc00(UnkRenderOwner_b0237* owner) {
    if (!g_unk_716e596038.field_0x0)
        return;
    auto* self = reinterpret_cast<UnkRenderPass_l1ddc00*>(owner);
    UnkHistoryStatics_l1ddc00& statics = g_unk_716e5964f0;
    fn_71001cdd6c(self->target, g_unk_716e596118);

    Matrix44 projection;
    CopyMatrix(&projection, self->scene->camera->projection);
    Matrix44 view;
    CopyMatrix(&view, self->scene->camera->view);
    if (__builtin_expect(Acquire(statics.last_projection_guard), 0)) {
        SetIdentity(&statics.last_projection);
        __cxa_guard_release(&statics.last_projection_guard);
    }
    if (__builtin_expect(Acquire(statics.last_view_guard), 0)) {
        SetIdentity(&statics.last_view);
        __cxa_guard_release(&statics.last_view_guard);
    }
    fn_710015bef0(&view, self->scene->camera->field_0xac);
    fn_710015bf00(self->scene->camera->field_0xb0, reinterpret_cast<UnkFlipState_b0151*>(&projection));

    Matrix44 projection_inverse;
    CopyMatrix(&projection_inverse, projection);
    fn_710007839c(&projection_inverse);
    Matrix44 view_inverse;
    CopyMatrix(&view_inverse, view);
    fn_710007839c(&view_inverse);

    if (self->reset) {
        self->reset = false;
        CopyMatrix(&statics.last_projection, projection);
        CopyMatrix(&statics.last_view, view);
        return;
    }

    UnkBoundTarget* previous = self->history[self->history_index];
    fn_710015c3f0(previous);
    u32 next = self->history_index + 1;
    self->history_index = next == 3 ? 0 : next;
    void* texture = fn_710015c450(previous);
    UnkSetupSub_b0237* pass = &self->pass;
    fn_710014c864(pass, self->history[self->history_index], 0);
    fn_710014cb98(pass, 0, &texture, 1, 1);
    {
        void* source = fn_710015c450(self->slot_0x498);
        fn_710014cb98(pass, 1, &source, 1, 1);
    }
    u32 width = 0;
    u32 height = 0;
    fn_71001606c0(texture, &width, &height);
    UnkViewport_l1ddc00 viewport;
    fn_710015c420(self->history[self->history_index], &viewport.width, &viewport.height);
    u64 area_origin = self->area.a;
    u32 area_width = self->area.b;
    u32 area_height = self->area.c;
    UnkSetupArg_b0237 area = {area_origin, area_width, area_height};
    fn_71001cde10(self->target, &self->area);
    fn_710014d150(pass, &viewport, 1);
    fn_710014d17c(pass, &area);

    Make(statics.projection_inverse, "g_mProjInv");
    Make(statics.view_inverse, "g_mViewInv");
    Make(statics.projection_last, "g_mProjPrev");
    Make(statics.view_last, "g_mViewPrev");
    fn_710014cff0(pass, &statics.view_inverse.id, &view_inverse, 1);
    fn_710014cff0(pass, &statics.projection_inverse.id, &projection_inverse, 1);
    fn_710014cff0(pass, &statics.view_last.id, &statics.last_view, 1);
    fn_710014cff0(pass, &statics.projection_last.id, &statics.last_projection, 1);
    f32 params[4] = {g_unk_7101a1e9ac.x / 10.0f, g_unk_7101a1e9ac.y, g_unk_7101a1e9ac.z, g_unk_7101a1e9ac.w};
    fn_710014cfb4(pass, 0, params);
    RunPass_b0237(pass);

    CopyMatrix(&statics.last_projection, projection);
    CopyMatrix(&statics.last_view, view);
    fn_71001cdd70(self->target);
}
