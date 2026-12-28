// Unit 259 (the graphics system's unit): runs the last pass of the filter, after the three fn_71001d8e18 sets
// up: binds its sources, sizes it from the screen and passes it the screen effects' parameters. Returns the
// pass's output.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/tunable/CTunable.h"
#include "game/ResizeStrIdEntryArray.h"
#include "game/UnkTU0.h"
#include "game/UnkTU151.h"
#include "game/UnkTU179.h"
#include "game/UnkTU259.h"
#include "game/UnkTU259Effects.h"
#include "types.h"

using base::global::CStrId;

struct UnkFilterPasses_l1d8e18;
u64 fn_71001d8e18(UnkFilterPasses_l1d8e18* self, u64 id, f32 depth, f32 spread);

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

extern UnkHandle* g_unk_716e595ee8;
extern UnkHandle* g_unk_716e595ef0;

struct UnkFrameTimer_l1d8944 {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;
};

struct UnkFilterView_l1d8944 {
    u8 pad_0x0[0x318367b];
    bool field_0x318367b;
};

struct UnkFilterLastPass_l1d8944 {
    u8 pad_0x0[0x8];
    UnkFilterView_l1d8944* view;  // 0x8
    u8 pad_0x10[0x2430];
    UnkSetupSub_b0237 pass;  // 0x2440
    u8 pad_0x2441[0xc0c];
    bool ready;  // 0x304d
    u8 pad_0x304e[0x2];
    bool sized;  // 0x3050
    u8 pad_0x3051[0x7];
    u64 origin;  // 0x3058
    u32 width;
    u32 height;
};
static_assert(__builtin_offsetof(UnkFilterLastPass_l1d8944, ready) == 0x304d, "layout");
static_assert(__builtin_offsetof(UnkFilterLastPass_l1d8944, origin) == 0x3058, "layout");

struct UnkViewport_l1d8944 {
    u64 origin;
    u32 width;
    u32 height;
    f32 min_depth;
    f32 max_depth;
    UnkViewport_l1d8944(u32 w, u32 h) : origin(0), width(w), height(h), min_depth(0.0f), max_depth(1.0f) {}
};

// Four values of the pass's constants.
struct UnkPassVector_l1d8944 {
    f32 v[4];
    UnkPassVector_l1d8944(f32 x, f32 y, f32 z, f32 w) : v{x, y, z, w} {}
};

// The id, made from `text` on first use.
static inline void* Get(UnkLazyId_716e595f88& lazy, const char* text) {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<const u8*>(&lazy.guard), __ATOMIC_ACQUIRE) & 1), 0) &&
        __cxa_guard_acquire(&lazy.guard)) {
        CStrId_Construct(&lazy.id, text, true);
        fn_7100000250(CStrId_Destroy, &lazy.id, g_unk_7101a19000);
        __cxa_guard_release(&lazy.guard);
    }
    return &lazy.id;
}

u64 fn_71001d8944(UnkFilterLastPass_l1d8944* self) {
    UnkEffectTimers& statics = g_unk_716e595f88;
    const UnkEffectSettings& settings = g_unk_7101a1e83c;

    fn_71001cdd6c(reinterpret_cast<UnkRenderTargetA1*>(self->view), statics.name);
    u64 source = reinterpret_cast<u64>(fn_710015c450(reinterpret_cast<UnkBoundTarget*>(g_unk_716e595ee8)));
    u64 filtered = fn_71001d8e18(reinterpret_cast<UnkFilterPasses_l1d8e18*>(self), source,
                                 settings.field_0x0 ? settings.field_0x14 : 0.0f, settings.field_0x18);
    u32 width = fn_7100132f80();
    u32 height = fn_7100132f90();
    UnkViewport_l1d8944 viewport(width, height);
    UnkSetupSub_b0237* pass = &self->pass;
    fn_710014d150(pass, &viewport, 1);
    const UnkSetupArg_b0237& area = reinterpret_cast<const UnkSetupArg_b0237&>(self->origin);
    u64 area_origin = area.a;
    u32 area_width = area.b;
    u32 area_height = area.c;
    UnkSetupArg_b0237 arg = {area_origin, area_width, area_height};
    fn_710014d17c(pass, &arg);

    void* screen_id = Get(statics.screen_size, "g_vScreenSize");
    f32 scale = fn_71001d08f4(self->view);
    f32 view_w = scale * static_cast<f32>(fn_7100132f80());
    f32 view_h = scale * static_cast<f32>(fn_7100132f90());
    f32 view_size[4] = {view_w, view_h, 1.0f / view_w, 1.0f / view_h};
    fn_710014cff0(pass, screen_id, view_size, 1);

    void* max_id = Get(statics.max_size, "g_vMaxScreenSize");
    f32 screen_w = static_cast<f32>(fn_7100132f80());
    f32 screen_h = static_cast<f32>(fn_7100132f90());
    f32 screen_size[4] = {screen_w, screen_h, 1.0f / screen_w, 1.0f / screen_h};
    fn_710014cff0(pass, max_id, screen_size, 1);

    UnkPassVector_l1d8944 params0(fn_71001d08f4(self->view), scale * settings.field_0x58,
                                  scale * settings.field_0x5c, settings.field_0x68);
    bool first_active = statics.first_active;
    UnkPassVector_l1d8944 params1(scale * settings.field_0x48, first_active ? scale * settings.field_0x4c : 0.0f,
                                  settings.field_0x6c, 0.0f);
    f32 inverse_y = 1.0f;
    f32 inverse_x = 1.0f;
    if (statics.second_active == 1) {
        inverse_x = 1.0f / settings.field_0x50;
        inverse_y = 1.0f / settings.field_0x54;
    }
    UnkPassVector_l1d8944 params2(inverse_x, inverse_y, settings.field_0x4 ? settings.field_0x60 : 0.0f,
                                  settings.field_0x0 ? settings.field_0x64 : 0.0f);
    UnkPassVector_l1d8944 params3(settings.field_0x1c / scale, settings.field_0x20 / scale,
                                  settings.field_0x8 ? settings.field_0x24 : 0.0f, settings.field_0x28);
    UnkPassVector_l1d8944 params4(scale * settings.field_0x30, settings.field_0xc ? settings.field_0x34 : 0.0f,
                                  settings.field_0x2c, 1.0f);
    UnkPassVector_l1d8944 params5(reinterpret_cast<const UnkFrameTimer_l1d8944*>(g_unk_7101d47328)->field_0x2c,
                                  settings.field_0x3c, scale * settings.field_0x40,
                                  first_active ? scale * settings.field_0x44 : 0.0f);
    if (self->view->field_0x318367b) {
        f32 factor = fn_71001d7320(reinterpret_cast<UnkGlobal_710b372a98*>(self->view));
        params4.v[0] *= fn_71001d08f4(self->view) == 1.0f ? factor : 1.0f;
        params5.v[2] *= 1.25f;
        params5.v[3] *= 1.25f;
    }
    fn_710014cfb4(pass, 0, params0.v);
    fn_710014cfb4(pass, 1, params1.v);
    fn_710014cfb4(pass, 2, params2.v);
    fn_710014cfb4(pass, 3, params3.v);
    fn_710014cfb4(pass, 4, params4.v);
    fn_710014cfb4(pass, 5, params5.v);
    self->sized = true;

    fn_710014cb98(pass, 0, &source, 0, 0);
    fn_710014cb98(pass, 1, &filtered, 0, 0);
    fn_710014c864(pass, g_unk_716e595ef0, 0);
    self->ready = true;
    u64 output = RunPass_b0237(pass);
    fn_71001cdd70(reinterpret_cast<UnkRenderTargetA1*>(self->view));
    return output;
}
