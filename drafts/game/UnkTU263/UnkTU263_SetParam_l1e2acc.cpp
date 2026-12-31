// Unit 263 (minimap rendering): sets the render parameter named by a hash from `value`: a colour, the screen
// setup, the texel buffer, or a region of it to upload (merged into a pending one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

extern f32 g_unk_716e596650[3] __attribute__((visibility("hidden")));
extern f32 g_unk_716e596768[3] __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1ea70[3] __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1ea7c[3] __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1ea88[3] __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1ea94[3] __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1eaa0[3] __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1eaac[3] __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1eab8[3] __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1eac4[4] __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1ead4[3] __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1ea68[2] __attribute__((visibility("hidden")));
extern u32 g_unk_7101a1e9bc;
extern u32 g_unk_7101a1e9c0;

// The screen setup: its size in floats, and two more values.
struct UnkScreenSetup {
    f32 width;
    f32 height;
    f32 field_0x8;
    f32 field_0xc;
};

// A texel region, inclusive.
struct UnkRegion {
    u32 x_begin;
    u32 y_begin;
    u32 x_end;
    u32 y_end;
};

// The pending region, its members in another order.
struct UnkRect {
    u32 x_begin;
    u32 x_end;
    u32 y_begin;
    u32 y_end;
};

extern u32* g_unk_716e5966b0 __attribute__((visibility("hidden")));  // the texels to upload, 1024 per row

// The unit's own statics, as the compiler merged them: whether a region waits, and the region.
static bool s_pending asm("g_unk_716e596638") = false;
static UnkRect s_pending_region asm("g_unk_716e596640");

// The unit's u32 at +0x4 of that block, which its static initialiser sets to 6 (fn_71001e50b0).
namespace {
char unk_statics_0[4];
}  // namespace
void refl_UnkStaticsUse_71001e2acc(void** out) {
    out[0] = &s_pending_region;
    if (s_pending)
        out[1] = unk_statics_0;
}

static inline void SetColor(f32* dst, const void* value) {
    const f32* src = static_cast<const f32*>(value);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

// CLEANUP(steering): padding: stands in for the unit's u32 between the pending flag and the region
void fn_71001e2acc(void* self, s64 hash, void* value) {
    switch (hash) {
    case 0x7bc15ce967f525d2: {
        const UnkRegion* r = static_cast<const UnkRegion*>(value);
        const u32 x_begin = r->x_begin;
        const u32 x_end = r->x_end;
        const u32 y_begin = r->y_begin;
        const u32 y_end = r->y_end;
        if (x_begin <= x_end && y_begin <= y_end) {
            UnkRect& rect = s_pending_region;
            if (!s_pending) {
                rect.x_begin = x_begin;
                rect.y_begin = y_begin;
                rect.x_end = x_end;
                rect.y_end = y_end;
            } else {
                rect.x_begin = rect.x_begin < x_begin ? rect.x_begin : x_begin;
                rect.y_begin = rect.y_begin < y_begin ? rect.y_begin : y_begin;
                rect.x_end = rect.x_end > x_end ? rect.x_end : x_end;
                rect.y_end = rect.y_end > y_end ? rect.y_end : y_end;
            }
            s_pending = true;
        }
        break;
    }
    case static_cast<s64>(0xfad8a189175fde2e): {
        const UnkScreenSetup& setup = *static_cast<const UnkScreenSetup*>(value);
        const u32 width = (u32)setup.width;
        const u32 height = (u32)setup.height;
        g_unk_7101a1ea68[0] = setup.field_0x8;
        g_unk_7101a1ea68[1] = setup.field_0xc;
        g_unk_7101a1e9bc = width;
        g_unk_7101a1e9c0 = height;
        break;
    }
    case 0x64a1192276c42eb8:
        SetColor(g_unk_7101a1eaac, value);
        break;
    case static_cast<s64>(0x8326972bd3d03767):
        SetColor(g_unk_716e596650, value);
        break;
    case static_cast<s64>(0xb94590d0d0d7a38e):
        SetColor(g_unk_716e596768, value);
        break;
    case 0x44213fb099a861a3:
        SetColor(g_unk_7101a1ea70, value);
        break;
    case 0x48620bbd87ab24c0:
        SetColor(g_unk_7101a1ea94, value);
        break;
    case 0x2333d73f2bb4f379:
        SetColor(g_unk_7101a1ea88, value);
        break;
    case 0x7f23f21cedda3536:
        SetColor(g_unk_7101a1ea7c, value);
        break;
    case 0x02187b0175c717fb:
        SetColor(g_unk_7101a1ead4, value);
        break;
    case 0x6fc641f145352069:
        g_unk_716e5966b0 = static_cast<u32*>(value);
        break;
    case static_cast<s64>(0xe134bd7d84d91c3b):
        SetColor(g_unk_7101a1eaa0, value);
        break;
    case 0x604391e752cd5cbd: {
        const f32* src = static_cast<const f32*>(value);
        g_unk_7101a1eac4[0] = src[0];
        g_unk_7101a1eac4[1] = src[1];
        g_unk_7101a1eac4[2] = src[2];
        g_unk_7101a1eac4[3] = src[3];
        break;
    }
    case 0x39e8a1b1791ff383:
        SetColor(g_unk_7101a1eab8, value);
        break;
    }
}
