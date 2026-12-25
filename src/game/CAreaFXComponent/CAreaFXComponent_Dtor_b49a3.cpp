// CAreaFXComponent unit (tools/tu_map.py unit 1263). Its destructors: the vtable, the render object at +0xe70 taken off the render manager
// (fn_71002199d8, layer 0) and cleared, the word at +0xcd8 cleared, the file-path id at +0xcc8 reset to
// the pool's empty id (released when its count drops to zero), then the component destructor
// fn_71010c4194; fn_7100802d44 also frees the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/UnkComponent.h"
#include "game/UnkFxRenderObject_b49a3.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

extern void* g_unk_7101a746f8[];

struct UnkAreaFXComponent_b49a3 {
    void** vtable;
    u8 pad_0x8[0xcc0];
    StringPoolEntry* path;  // 0xcc8, a CFilePathStrId
    u8 pad_0xcd0[0x8];
    u32 field_0xcd8;
    u8 pad_0xcdc[0x194];
    UnkFxRenderObject_b49a3* item;  // 0xe70
};

static inline void Destroy_b49a3(UnkAreaFXComponent_b49a3* self) {
    self->vtable = g_unk_7101a746f8 + 2;
    if (UnkFxRenderObject_b49a3* item = self->item) {
        fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(item->item), 0);
        self->item = nullptr;
    }
    self->field_0xcd8 = 0;
    if (StringPool* pool = g_file_path_pool) {
        StringPoolEntry** path = &self->path;
        if (*path && *path != &pool->empty) {
            --(*path)->ref_count;
            if ((*path)->ref_count == 0) {
                StringPool_Release(pool, *path);
                pool = g_file_path_pool;
            }
        }
        *path = &pool->empty;
    }
    fn_71010c4194(reinterpret_cast<UnkBaseComponent*>(self));
}

void CAreaFXComponent_Destroy(UnkAreaFXComponent_b49a3* self) {
    Destroy_b49a3(self);
}

void CAreaFXComponent_DestroyAndDelete(UnkAreaFXComponent_b49a3* self) {
    Destroy_b49a3(self);
    operator delete(self);
}
