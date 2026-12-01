#include "types.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU170.h"
#include "game/UnkTU172.h"
#include "game/UnkTU176.h"
#include "game/UnkTU182.h"
#include "engine/UnkGfxTexture.h"
#include "engine/UnkObject_0x130.h"
#include "game/UnkGfxHeap.h"

extern void (*g_unk_716e29b108)(void* builder, s32 width, s32 height, s32 depth);
extern void (*g_unk_716e29b110)(void* builder, s32 levels);
u32 fn_7100161410(u32 desc);
void fn_71001604e0(void* builder, s32 format);

// The data blob's header: the offset of its first block.
struct UnkBlobHeader_710015fd50 {
    u32 field_0x0;
    u32 field_0x4;  // 0x4
};

// The block the header points at: the offset of the data's description.
struct UnkBlobBlock_710015fd50 {
    u32 field_0x0;
    u32 field_0x4;  // 0x4
};

// The data's description: its size and its offset from the start of the blob.
struct UnkBlobData_710015fd50 {
    u64 field_0x0;  // 0x0
    u32 field_0x8;  // 0x8
};

// Through a wrapper: the arguments are evaluated before the entry point is loaded.
template <class R, class... A, class... B>
static inline R CallNvn_710015fd50(R (*&fn)(A...), B... args) {
    return fn(args...);
}

// The heap this kind of texture is placed in.
static inline UnkGfxHeap* BufferHeap_710015fd50() {
    return reinterpret_cast<UnkGfxHeap*>(g_unk_716e2a76a0);
}

void fn_710015fd50(UnkRenderTargetSlot* out, u32 width, u32 a, void* b, void* c, u32 d) {
    UnkGfxTexture** result = reinterpret_cast<UnkGfxTexture**>(out);
    *result = nullptr;
    u32 n = g_unk_716e2a7568;
    if (n >= 0x800)
        return;
    UnkGfxTexture* t = g_unk_716e2a3568[n];
    u32 levels = d > 1 ? d : 1;
    t->kind = 2;
    t->height = width;
    t->width = width;
    t->format = fn_7100161410(a);
    t->storage = nullptr;
    t->size = 0;
    t->field_0x10 = 8;
    t->field_0xf0 = levels;
    CallNvn_710015fd50(g_unk_716e29b0c8, fn_7100153df0());
    CallNvn_710015fd50(g_unk_716e29b0d8, fn_7100153df0(), 8);
    CallNvn_710015fd50(g_unk_716e29b118, fn_7100153df0(), t->format);
    CallNvn_710015fd50(g_unk_716e29b108, fn_7100153df0(), width, width, 1);
    fn_71001604e0(fn_7100153df0(), t->format);
    CallNvn_710015fd50(g_unk_716e29b110, fn_7100153df0(), levels);
    u64 align = CallNvn_710015fd50(g_unk_716e29b140, fn_7100153df0());
    u64 size = CallNvn_710015fd50(g_unk_716e29b138, fn_7100153df0());
    u64 total = size + align;
    u64 given = *static_cast<u32*>(c);
    if (total < given)
        total = given;
    u8* p = static_cast<u8*>(GetDefaultAllocator()->vf_0x40(total, 0x1000, 0x46));
    t->storage = p;
    u32 pad = -static_cast<u32>(reinterpret_cast<u64>(p)) & 0xfff;
    u8* dst = p + pad + align;
    u8* blob = static_cast<u8*>(b);
    UnkBlobHeader_710015fd50* header = static_cast<UnkBlobHeader_710015fd50*>(b);
    UnkBlobBlock_710015fd50* block = reinterpret_cast<UnkBlobBlock_710015fd50*>(blob + header->field_0x4);
    UnkBlobData_710015fd50* data = reinterpret_cast<UnkBlobData_710015fd50*>(reinterpret_cast<u8*>(block) + block->field_0x4);
    __builtin_memcpy(dst, blob + data->field_0x8, data->field_0x0);
    t->new_storage = fn_7100153a10(BufferHeap_710015fd50(), t->storage, total, align);
    u64 offset = reinterpret_cast<u64>(t->new_storage) - BufferHeap_710015fd50()->base + align;
    CallNvn_710015fd50(g_unk_716e29b148, fn_7100153df0(), BufferHeap_710015fd50(), offset);
    u8 ok = CallNvn_710015fd50(g_unk_716e29b288, t->texture, fn_7100153df0());
    GetDefaultAllocator()->vf_0x48(t->storage);
    t->storage = nullptr;
    if (!ok)
        return;
    s32 id;
    if (g_unk_7101a1d814 == 0) {
        id = 0;
    } else {
        --g_unk_7101a1d814;
        id = g_unk_716e2a7708[g_unk_7101a1d814];
    }
    t->id = id;
    CallNvn_710015fd50(g_unk_716e29afc8, g_unk_716e2a76e8, id, t->texture, nullptr);
    t->index = g_unk_716e2a7568;
    ++g_unk_716e2a7568;
    *result = t;
}
