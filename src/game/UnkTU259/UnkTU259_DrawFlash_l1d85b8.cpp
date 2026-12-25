// Unit 259: draws the screen effect: sizes its viewport from the screen and the target's scale, names the pass,
// binds the target and draws the effect, through a second target copied to the full screen when the copy is on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/tunable/CTunable.h"
#include "game/UnkGraphicsState.h"
#include "game/UnkTU177.h"
#include "game/UnkTU182.h"
#include "game/UnkTU259.h"
#include "types.h"

using base::math::Vector3;

struct UnkBoundTarget;
struct UnkTargetInfo_b0154t;
struct UnkEffect_l1d85b8;

extern UnkHandle* g_unk_716e595ee8;
extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_716e595fa8;

struct UnkViewport_b0154r {
    s32 x, y, width, height;
    f32 min_depth, max_depth;
};

static inline UnkViewport_b0154r ScreenViewport(s32 width, s32 height) {
    return {0, 0, width, height, 0.0f, 1.0f};
}

void fn_71001d8000(f32 dt);
void fn_71001d8880(UnkEffect_l1d85b8* self, const UnkViewport_b0154r* viewport, bool a, bool b, Vector3 color,
                   f32 strength);
struct UnkFilterLastPass_l1d8944;
u64 fn_71001d8944(UnkFilterLastPass_l1d8944* self);
void fn_710015c3f0(UnkBoundTarget* target);

struct UnkEffect_l1d85b8 {
    u8 pad_0x0[0x8];
    UnkRenderTargetA1* target;  // 0x8
    u8 pad_0x10[0x3058 - 0x10];
    UnkViewport_b0154r viewport;  // 0x3058
    u8 pad_0x3070[0x3078 - 0x3070];
    u32 count;  // 0x3078
    u8 pad_0x307c[0x3081 - 0x307c];
    bool flag;  // 0x3081
};
static_assert(__builtin_offsetof(UnkEffect_l1d85b8, viewport) == 0x3058, "layout");
static_assert(__builtin_offsetof(UnkEffect_l1d85b8, flag) == 0x3081, "layout");

// A screen length at the target's resolution scale.
static inline u32 Scaled(const UnkEffect_l1d85b8* self, f32 length) {
    return static_cast<u32>(fn_71001d08f4(self->target) * length);
}

void fn_71001d85b8(UnkEffect_l1d85b8* self, void* block, u32, u32, bool a, bool b, const Vector3* color, f32 strength) {
    if (!fn_71001cb51c(self->target) || self->count < 2)
        return;

    fn_71001d8000(0.01666f);
    u32 width = Scaled(self, static_cast<f32>(fn_7100132f80()));
    u32 height = Scaled(self, static_cast<f32>(fn_7100132f90()));
    self->viewport = ScreenViewport(width, height);
    fn_71001cdd6c(self->target, g_unk_716e595fa8);
    fn_71001d44bc(self->target, block);

    if (g_unk_7101a1e838 && !fn_71001d206c(self->target) && a) {
        fn_71001cdba4(self->target, &g_unk_716e595ef8);
        fn_71001d8880(self, &self->viewport, a, b, *color, strength);
        fn_71001cdd18(self->target);
        fn_710015c3f0(reinterpret_cast<UnkBoundTarget*>(g_unk_716e595ee8));
        void* image = reinterpret_cast<void*>(fn_71001d8944(reinterpret_cast<UnkFilterLastPass_l1d8944*>(self)));
        fn_710015a3e0(false);
        if (fn_71001d48cc(self->target, nullptr, 1.0f)) {
            fn_710015a3e0(true);
            fn_710015a680(0);
            fn_710015a500(6, 7);
            fn_7100160ab0(0, 0, 1);
            fn_7100160990(0, 0, 1);
            s32 screen_width = fn_7100132f80();
            s32 screen_height = fn_7100132f90();
            UnkViewport_b0154r screen = ScreenViewport(screen_width, screen_height);
            fn_71001d4dbc(reinterpret_cast<UnkGfxR_b0154*>(self->target), image, &screen);
        }
    } else {
        fn_71001d8880(self, &self->viewport, a, b, *color, strength);
    }

    fn_71001cdd70(self->target);
    if (self->flag)
        fn_71001cb588(reinterpret_cast<UnkGlobal_710b372a98*>(self->target));
    fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);
}
