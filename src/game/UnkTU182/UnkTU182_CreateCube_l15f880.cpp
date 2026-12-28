// UnkTU182: creates a cube texture from a blob of six faces and registers its descriptor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU170.h"
#include "game/UnkTU172.h"
#include "game/UnkTU176.h"
#include "game/UnkTU182.h"
#include "engine/UnkGfxTexture.h"
#include "engine/UnkObject_0x130.h"
#include "game/UnkGfxHeap.h"

// A face's header: the offset of its first block.
struct UnkFaceHeader_710015f880 {
    u32 field_0x0;
    u32 field_0x4;  // 0x4
};

// The block the header points at: the offset of the data's description.
struct UnkFaceBlock_710015f880 {
    u32 field_0x0;
    u32 field_0x4;  // 0x4
};

// The data's description: its size and its offset from the start of the face.
struct UnkFaceData_710015f880 {
    u64 field_0x0;  // 0x0
    u32 field_0x8;  // 0x8
};

// Through a wrapper: the arguments are evaluated before the entry point is loaded.
template <class R, class... A, class... B>
static inline R CallNvn_710015f880(R (*&fn)(A...), B... args) {
    return fn(args...);
}

// The heap this kind of texture is placed in.
static inline UnkGfxHeap* BufferHeap_710015f880() {
    return reinterpret_cast<UnkGfxHeap*>(g_unk_716e2a76a0);
}

// Copies one face's data to dst; returns the end of the copy.
static inline u8* CopyFace_710015f880(u8* dst, u8* face) {
    UnkFaceHeader_710015f880* header = reinterpret_cast<UnkFaceHeader_710015f880*>(face);
    UnkFaceBlock_710015f880* block = reinterpret_cast<UnkFaceBlock_710015f880*>(face + header->field_0x4);
    UnkFaceData_710015f880* data =
        reinterpret_cast<UnkFaceData_710015f880*>(reinterpret_cast<u8*>(block) + block->field_0x4);
    __builtin_memcpy(dst, face + data->field_0x8, data->field_0x0);
    return dst + data->field_0x0;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710015f880(UnkRenderTargetSlot* out, u32 width, u32 a, void* b, void* c, u32 d) {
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
    t->field_0x10 = 8;
    t->storage = nullptr;
    t->size = 0;
    t->field_0xf0 = levels;
    CallNvn_710015f880(g_unk_716e29b0c8, fn_7100153df0());
    CallNvn_710015f880(g_unk_716e29b0d8, fn_7100153df0(), 8);
    CallNvn_710015f880(g_unk_716e29b118, fn_7100153df0(), t->format);
    CallNvn_710015f880(g_unk_716e29b108, fn_7100153df0(), width, width, 1);
    fn_71001604e0(fn_7100153df0(), t->format);
    CallNvn_710015f880(g_unk_716e29b110, fn_7100153df0(), levels);
    u64 align = CallNvn_710015f880(g_unk_716e29b140, fn_7100153df0());
    u64 size = CallNvn_710015f880(g_unk_716e29b138, fn_7100153df0());
    u32 stride = *static_cast<u32*>(c);
    u64 needed = size + align;
    u32 given = stride * 6;
    u64 total = needed < given ? given : needed;
    u8* p = static_cast<u8*>(GetDefaultAllocator()->Allocate(total, 0x1000, 0x46));
    t->storage = p;
    // Each face goes to the next 4 KiB boundary past the alignment the texture asked for, when the
    // texture's own size leaves room for it; otherwise the faces are packed.
    u64 addr = reinterpret_cast<u64>(p);
    u8* dst = reinterpret_cast<u8*>(addr + (-addr & 0xfff)) + align;
    u8* face = static_cast<u8*>(b);
    dst = CopyFace_710015f880(dst, face);
    for (u32 i = 1; i < 6; ++i) {
        face += stride;
        if (needed >= given) {
            u64 end = reinterpret_cast<u64>(dst);
            dst = reinterpret_cast<u8*>(end + (-end & 0xfff)) + align;
        }
        dst = CopyFace_710015f880(dst, face);
    }
    t->new_storage = fn_7100153a10(BufferHeap_710015f880(), t->storage, total, align);
    u64 offset = reinterpret_cast<u64>(t->new_storage) - BufferHeap_710015f880()->base + align;
    CallNvn_710015f880(g_unk_716e29b148, fn_7100153df0(), BufferHeap_710015f880(), offset);
    u8 ok = CallNvn_710015f880(g_unk_716e29b288, t->texture, fn_7100153df0());
    GetDefaultAllocator()->Free(t->storage);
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
    CallNvn_710015f880(g_unk_716e29afc8, g_unk_716e2a76e8, id, t->texture, nullptr);
    t->index = g_unk_716e2a7568;
    ++g_unk_716e2a7568;
    *result = t;
}
