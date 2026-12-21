// Unit 259: runs one screen effect pass on a target set: sizes its viewport from the screen, picks the
// pass name, draws it (with an extra full-screen copy when the debug flag is on). Names and layouts
// are placeholders.
#include "base/global/CStrId.h"
#include "base/tunable/CTunable.h"
#include "game/UnkGraphicsState.h"
#include "game/UnkTU177.h"
#include "game/UnkTU182.h"
#include "game/UnkTU259.h"
#include "types.h"

struct UnkHandle;
extern UnkHandle* g_unk_716e595ee8;
extern u8 g_unk_716e595ef8[];
extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_716e595fa8;
extern __attribute__((visibility("hidden"))) bool g_unk_7101a1e838;

void fn_71001d8000(f32 dt);
char* fn_71001d8880(char* p0, char* p1, u32 p2, u32 p3, char* p4, f32 f0);
void* fn_71001d8944(void* self);
bool fn_71001d48cc(UnkRenderTargetA1* target, void* program, f32 alpha);
void fn_71001d4dbc(UnkRenderTargetA1* target, void* object, void* viewport);
void fn_710015c3f0(UnkHandle* handle);
void fn_71001cb588(UnkGlobal_710b372a98* self);

struct UnkViewport_l1d85b8 {
    u64 origin;
    u32 width;
    u32 height;
    f32 min_depth;
    f32 max_depth;
    UnkViewport_l1d85b8() : origin(0), width(0), height(0), min_depth(0.0f), max_depth(1.0f) {}
};

struct UnkVec3_l1d85b8 {
    f32 x, y, z;
};

struct UnkEffectSet_l1d85b8 {
    u8 pad_0x0[0x8];
    UnkRenderTargetA1* target;  // 0x8
    u8 pad_0x10[0x3058 - 0x10];
    UnkViewport_l1d85b8 viewport;  // 0x3058
    u8 pad_0x3070[0x3078 - 0x3070];
    u32 count;  // 0x3078
    u8 pad_0x307c[0x3081 - 0x307c];
    u8 flag;  // 0x3081
};

static_assert(__builtin_offsetof(UnkEffectSet_l1d85b8, viewport) == 0x3058, "layout");
static_assert(__builtin_offsetof(UnkEffectSet_l1d85b8, flag) == 0x3081, "layout");

void fn_71001d85b8(UnkEffectSet_l1d85b8* self, void* block, f32 strength, u32 unused_a, u32 unused_b, bool a, bool b,
                   UnkVec3_l1d85b8* color) {
    if (!fn_71001cb51c(self->target) || self->count < 2) {
        return;
    }
    fn_71001d8000(0.01666f);
    u32 width = fn_7100132f80() * fn_71001d08f4(self->target);
    u32 height = fn_7100132f90() * fn_71001d08f4(self->target);
    self->viewport.origin = 0;
    self->viewport.width = width;
    self->viewport.height = height;
    self->viewport.min_depth = 0.0f;
    self->viewport.max_depth = 1.0f;
    fn_71001cdd6c(self->target, g_unk_716e595fa8);
    fn_71001d44bc(self->target, block);
    if (g_unk_7101a1e838 && !fn_71001d206c(self->target) && a) {
        fn_71001cdba4(self->target, g_unk_716e595ef8);
        UnkVec3_l1d85b8 c = *color;
        fn_71001d8880(reinterpret_cast<char*>(self), reinterpret_cast<char*>(&self->viewport), a, b,
                      reinterpret_cast<char*>(&c), strength);
        fn_71001cdd18(self->target);
        fn_710015c3f0(g_unk_716e595ee8);
        void* object = fn_71001d8944(self);
        fn_710015a3e0(0);
        if (fn_71001d48cc(self->target, nullptr, 1.0f)) {
            fn_710015a3e0(1);
            fn_710015a680(0);
            fn_710015a500(6, 7);
            fn_7100160ab0(0, 0, 1);
            fn_7100160990(0, 0, 1);
            UnkViewport_l1d85b8 vp;
            vp.width = fn_7100132f80();
            vp.height = fn_7100132f90();
            fn_71001d4dbc(self->target, object, &vp);
        }
    } else {
        UnkVec3_l1d85b8 c = *color;
        fn_71001d8880(reinterpret_cast<char*>(self), reinterpret_cast<char*>(&self->viewport), a, b,
                      reinterpret_cast<char*>(&c), strength);
    }
    fn_71001cdd70(self->target);
    if (self->flag) {
        fn_71001cb588(reinterpret_cast<UnkGlobal_710b372a98*>(self->target));
    }
    fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);
}
