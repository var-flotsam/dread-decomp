#include "types.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU170.h"
#include "game/UnkTU172.h"
#include "game/UnkTU176.h"
#include "game/UnkTU182.h"
#include "engine/UnkGfxTexture.h"
#include "engine/UnkObject_0x130.h"
#include "game/UnkGfxHeap.h"

struct UnkRenderTargetSlot;

u32 fn_7100161410(u32 desc);
void fn_71001604e0(void* builder, s32 format);

extern void (*g_unk_716e29b108)(void* builder, s32 width, s32 height, s32 depth);
extern void (*g_unk_716e29b110)(void* builder, s32 levels);
extern void (*g_unk_716e29b150)(void* builder, void* data);
extern void (*g_unk_716e29b158)(void* builder, void* info);

struct UnkTexFile_7100160260 {
    u8 pad_0x0[0x4];
    u32 field_0x4;  // 0x4
};

struct UnkTexSection_7100160260 {
    u8 pad_0x0[0x4];
    u32 field_0x4;  // 0x4
    u32 field_0x8;  // 0x8
};

struct UnkTexInfo_7100160260 {
    u32 field_0x0;   // 0x0
    u8 pad_0x4[0x4];
    u32 field_0x8;   // 0x8
    s32 field_0xc;   // 0xc
    s32 field_0x10;  // 0x10
    s32 field_0x14;  // 0x14
    s32 field_0x18;  // 0x18
    u8 pad_0x1c[0x50];
    u32 field_0x6c;  // 0x6c
};

// Through a wrapper: the arguments are evaluated before the entry point is loaded.
template <class R, class... A, class... B>
static inline R CallNvn_7100160260(R (*&fn)(A...), B... args) {
    return fn(args...);
}

// The object `offset` bytes after `base`.
template <class T>
static inline T* AtOffset_7100160260(void* base, u32 offset) {
    return reinterpret_cast<T*>(reinterpret_cast<u64>(base) + offset);
}

static inline UnkGfxHeap* TextureHeap_7100160260() {
    return reinterpret_cast<UnkGfxHeap*>(g_unk_716e2a76a0);
}

void fn_7100160260(UnkRenderTargetSlot* out, u32 format, u32 width, u32 a, void* b, void* b2, u32 d) {
    UnkGfxTexture** result = reinterpret_cast<UnkGfxTexture**>(out);
    *result = nullptr;
    u32 n = g_unk_716e2a7568;
    if (n >= 0x800)
        return;
    u32 levels = d;
    if (levels <= 1)
        levels = 1;
    UnkGfxTexture* t = g_unk_716e2a3568[n];
    t->kind = 0;
    UnkTexFile_7100160260* file = static_cast<UnkTexFile_7100160260*>(b);
    UnkTexSection_7100160260* section = AtOffset_7100160260<UnkTexSection_7100160260>(file, file->field_0x4);
    UnkTexInfo_7100160260* info = AtOffset_7100160260<UnkTexInfo_7100160260>(section, section->field_0x4);
    void* data = AtOffset_7100160260<void>(file, info->field_0x8);
    t->width = info->field_0xc;
    t->height = info->field_0x10;
    t->format = fn_7100161410(a);
    t->field_0x10 = info->field_0x18;
    t->storage = file;
    t->size = section->field_0x8 + file->field_0x4 + info->field_0x0;
    t->field_0xf0 = levels;
    CallNvn_7100160260(g_unk_716e29b0c8, fn_7100153df0());
    CallNvn_7100160260(g_unk_716e29b0d8, fn_7100153df0(), t->field_0x10);
    CallNvn_7100160260(g_unk_716e29b118, fn_7100153df0(), t->format);
    CallNvn_7100160260(g_unk_716e29b108, fn_7100153df0(), t->width, t->height, info->field_0x14);
    fn_71001604e0(fn_7100153df0(), t->format);
    CallNvn_7100160260(g_unk_716e29b110, fn_7100153df0(), levels);
    CallNvn_7100160260(g_unk_716e29b150, fn_7100153df0(), data);
    CallNvn_7100160260(g_unk_716e29b158, fn_7100153df0(), &info->field_0x6c);
    u64 align = CallNvn_7100160260(g_unk_716e29b140, fn_7100153df0());
    u64 size = CallNvn_7100160260(g_unk_716e29b138, fn_7100153df0());
    u64 total = size + align;
    t->new_storage = fn_7100153a10(TextureHeap_7100160260(), file, total, align);
    u64 offset = reinterpret_cast<u64>(t->new_storage) - TextureHeap_7100160260()->base + align;
    CallNvn_7100160260(g_unk_716e29b148, fn_7100153df0(), TextureHeap_7100160260(), offset);
    if (!CallNvn_7100160260(g_unk_716e29b288, t->texture, fn_7100153df0()))
        return;
    s32 id;
    if (g_unk_7101a1d814 == 0) {
        id = 0;
    } else {
        --g_unk_7101a1d814;
        id = g_unk_716e2a7708[g_unk_7101a1d814];
    }
    t->id = id;
    CallNvn_7100160260(g_unk_716e29afc8, g_unk_716e2a76e8, id, t->texture, nullptr);
    t->index = g_unk_716e2a7568;
    ++g_unk_716e2a7568;
    *result = t;
}
