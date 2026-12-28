// Grows a list of file-path ids (base/UnkResPathVec.h): a larger array is allocated through the
// list's allocator, each id is moved over bitwise (the source is left holding the empty id, then
// released), and the old array is freed. The string-id list's copy is src/base/UnkStrIdVec.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResPathVec.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::StringPool;

void fn_7100018450(CRntVector<CFilePathStrId>* self, u32 capacity) {
    if (self->capacity < capacity) {
        auto* ids = static_cast<CFilePathStrId*>(
            self->allocator->Allocate((u64)capacity * sizeof(CFilePathStrId), 8, self->flags));
        if (CFilePathStrId* old = self->data) {
            // A 64-bit index for the new array beside the 32-bit counter: the end test compares
            // 32 bits.
            u64 j = 0;
            for (u32 i = 0; i < self->count; ++i, ++j, ++old) {
                __builtin_memcpy(&ids[j], old, sizeof(CFilePathStrId));
                StringPool* pool = g_file_path_pool;
                old->data = &pool->empty;
                if ((pool = g_file_path_pool)) {
                    if (old->data != &pool->empty) {
                        --old->data->ref_count;
                        if (old->data->ref_count == 0) {
                            StringPool_Release(pool, old->data);
                            pool = g_file_path_pool;
                        }
                    }
                    old->data = &pool->empty;
                }
            }
            self->allocator->Free(self->data);
        }
        self->data = ids;
        self->capacity = capacity;
    }
}
