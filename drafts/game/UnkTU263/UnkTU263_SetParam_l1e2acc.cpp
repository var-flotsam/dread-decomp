// Unit 263 (minimap rendering): sets the render parameter named by a hash from `value`: a colour, the screen
// setup, the texel buffer, or a region of it to upload (merged into a pending one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMinimapRenderStatics.h"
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
extern u32 g_unk_7101a1ea68[2] __attribute__((visibility("hidden")));
extern u32 g_unk_7101a1e9bc;
extern u32 g_unk_7101a1e9c0;

// The screen setup: its size in floats, and two more words.
struct UnkScreenSetup {
    f32 width;
    f32 height;
    u32 field_0x8;
    u32 field_0xc;
};

// A texel region, inclusive.
struct UnkRegion {
    u32 x_begin;
    u32 y_begin;
    u32 x_end;
    u32 y_end;
};

// The pending region as the statics block holds it (from 0x8).
struct UnkRect {
    u32 x_begin;
    u32 x_end;
    u32 y_begin;
    u32 y_end;
};

// The start of the statics block (UnkMinimapRenderStatics): whether a region waits, and the region.
struct UnkPendingUpload {
    bool pending;
    u32 field_0x4;
    UnkRect rect;  // 0x8
};

static inline void SetColor(f32* dst, const void* value) {
    const f32* src = static_cast<const f32*>(value);
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void fn_71001e2acc(void* self, s64 hash, void* value) {
    switch (hash) {
    case 0x7bc15ce967f525d2: {
        const UnkRegion* r = static_cast<const UnkRegion*>(value);
        u32 x_begin = r->x_begin;
        u32 x_end = r->x_end;
        if (x_begin > x_end)
            break;
        u32 y_begin = r->y_begin;
        u32 y_end = r->y_end;
        if (y_begin > y_end)
            break;
        UnkPendingUpload& upload = reinterpret_cast<UnkPendingUpload&>(g_unk_716e596638);
        UnkRect& rect = upload.rect;
        if (upload.pending) {
            rect.x_begin = rect.x_begin < x_begin ? rect.x_begin : x_begin;
            rect.y_begin = rect.y_begin < y_begin ? rect.y_begin : y_begin;
            rect.x_end = rect.x_end > x_end ? rect.x_end : x_end;
            rect.y_end = rect.y_end > y_end ? rect.y_end : y_end;
        } else {
            rect.x_begin = x_begin;
            rect.y_begin = y_begin;
            rect.x_end = x_end;
            rect.y_end = y_end;
        }
        upload.pending = true;
        break;
    }
    case static_cast<s64>(0xfad8a189175fde2e): {
        const UnkScreenSetup setup = *static_cast<const UnkScreenSetup*>(value);
        g_unk_7101a1ea68[0] = setup.field_0x8;
        g_unk_7101a1ea68[1] = setup.field_0xc;
        g_unk_7101a1e9c0 = (u32)setup.height;
        g_unk_7101a1e9bc = (u32)setup.width;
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
        g_unk_716e596638.pixels = static_cast<u32*>(value);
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
