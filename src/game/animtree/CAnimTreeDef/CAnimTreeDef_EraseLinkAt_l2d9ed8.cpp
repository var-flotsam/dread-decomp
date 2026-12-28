// animtree::CAnimTreeDef's unit: erases the TAnimTreeLinkDef (a pair of string ids) an index iterator names from a
// base::global::CRntVector: destroys it, then moves each later link down one and destroys the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CRntVector;
using base::global::StringPool;
using base::global::StringPoolEntry;

// A string id released in two steps (the count is decremented, then reread).
struct UnkLinkId_l2d9ed8 {
    StringPoolEntry* data;

    void Release() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

struct UnkLinkDef_l2d9ed8 {
    UnkLinkId_l2d9ed8 first;
    UnkLinkId_l2d9ed8 second;

    ~UnkLinkDef_l2d9ed8() {
        second.Release();
        first.Release();
    }
};

// Moves `src` into `dst`, which holds no ids; `src` is left with empty ones.
static inline void MoveLink(UnkLinkDef_l2d9ed8* dst, UnkLinkDef_l2d9ed8* src) {
    dst->first.data = src->first.data;
    src->first.data = &g_string_pool->empty;
    dst->second.data = src->second.data;
    src->second.data = &g_string_pool->empty;
}

static inline void EraseAt_l2d9ed8(CRntVector<UnkLinkDef_l2d9ed8>* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].~UnkLinkDef_l2d9ed8();
    for (u32 i = index; i < self->count - 1; ++i) {
        UnkLinkDef_l2d9ed8* src = &self->data[i] + 1;
        MoveLink(src - 1, src);
        (&self->data[i] + 1)->~UnkLinkDef_l2d9ed8();
    }
    self->count = self->count - 1;
}

// The index goes through a byte offset from the vector itself.
void fn_71002d9ed8(CRntVector<UnkLinkDef_l2d9ed8>* self, const u32* it) {
    UnkLinkDef_l2d9ed8* base = reinterpret_cast<UnkLinkDef_l2d9ed8*>(self);
    u64 offset = (u64)*it * sizeof(UnkLinkDef_l2d9ed8);
    UnkLinkDef_l2d9ed8* p = reinterpret_cast<UnkLinkDef_l2d9ed8*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_l2d9ed8(self, (u32)(p - base));
}
