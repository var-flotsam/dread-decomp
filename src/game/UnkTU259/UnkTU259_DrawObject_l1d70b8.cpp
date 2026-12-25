// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU177.h"
#include "game/UnkTU179.h"
#include "game/UnkTU182.h"
#include "game/UnkTU259.h"
#include "types.h"
#include "base/tunable/CTunable.h"

using base::global::CStrId;

struct UnkPair_b0154v {
    u32 first;
    u32 second;
};

struct UnkEntry_b0154v {
    u32 count;
    UnkPair_b0154v items[16];
    u64 field_0x88;
    ~UnkEntry_b0154v() { count = 0; }
};
static_assert(sizeof(UnkEntry_b0154v) == 0x90, "entry size");

struct UnkViewport_b0154v {
    s32 x, y, width, height;
    f32 min_depth, max_depth;
};

struct UnkGfxV_b0154 {
    u8 pad_0x0[0x317a9e0];
    base::global::CRntVector<UnkEntry_b0154v> entries;  // 0x317a9e0
};

extern CStrId g_unk_716e595b98 __attribute__((visibility("hidden")));


// NON_MATCHING(minor): registers only: two instructions use other registers
void fn_71001d70b8(void* gfx, void* object_slot, u32* value_slot, bool flag, f32 a, f32 scale) {
    UnkGfxV_b0154* self = static_cast<UnkGfxV_b0154*>(gfx);
    void** object_ref = static_cast<void**>(object_slot);
    u64* value_ref = reinterpret_cast<u64*>(value_slot);
    g_unk_7101a1e720[0] = 0.0f;
    g_unk_7101a1e720[1] = 0.0f;
    g_unk_7101a1e720[2] = a;
    g_unk_7101a1e720[3] = a;
    UnkViewport_b0154v viewport;
    u32 width = (u32)((f32)fn_7100132fc0() * scale);
    u32 height = (u32)((f32)fn_7100132fd0() * scale);
    fn_710015a090(0, 0, width, height);
    viewport.x = 0;
    viewport.y = 0;
    viewport.width = width;
    viewport.height = height;
    viewport.min_depth = 0.0f;
    viewport.max_depth = 1.0f;
    {
        CStrId id(g_unk_716e595b98);
    }
    fn_71001d48cc(reinterpret_cast<UnkRenderTargetA1*>(self), nullptr, 1.0f);
    void* object = *object_ref;
    fn_710015a3e0(false);
    u64 value = *value_ref;
    UnkEntry_b0154v entry;
    u64 token = reinterpret_cast<u64>(fn_710015abd0());
    entry.count = 0;
    entry.field_0x88 = token;
    if (value) {
        entry.items[0] = __builtin_bit_cast(UnkPair_b0154v, value);
        entry.count = 1;
    }
    fn_71001cdba4(reinterpret_cast<UnkRenderTargetA1*>(self), &entry);
    s32 mode = flag ? 2 : 0;
    fn_7100160ab0(0, mode, 1);
    fn_7100160990(0, mode, 1);
    fn_71001d4dbc(reinterpret_cast<UnkGfxR_b0154*>(self), object,
                  reinterpret_cast<UnkViewport_b0154r*>(&viewport));
    SetGraphicsSlotPointer(0, nullptr, 1);
    base::global::CRntVector<UnkEntry_b0154v>& v = self->entries;
    u32 n = v.count - 1;
    typedef u32 __attribute__((may_alias)) UnkAliasCount;
    *reinterpret_cast<UnkAliasCount*>(&v.data[(s32)n].count) = 0;
    v.count = n;
    if (n != 0)
        fn_710015c2d0(reinterpret_cast<UnkEntry_71001cdba4*>(v.data + n - 1));
    else
        fn_710015c2d0(fn_7100159aa0());
    fn_710015a3e0(true);
    g_unk_7101a1e720[0] = 0.0f;
    g_unk_7101a1e720[1] = 0.0f;
    g_unk_7101a1e720[2] = 1.0f;
    g_unk_7101a1e720[3] = 1.0f;
    fn_71001cafa0(reinterpret_cast<UnkGraphicsSystem*>(self), true, true, 0);
}
