// The string pool's release: called when a string id's reference count drops to zero. It
// frees the string's heap copy, then finds the string's node in the pool's chained hash set
// (keyed by the string's CRC-64, fn_7100001570) and erases it (layouts in
// base/global/StringPool.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"

using base::global::UnkPoolIter;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::global::StringPoolNode;
using base::global::StringPoolSet;

namespace base::global {

// Inlined: the node with this key and the node before it in its bucket. Building the iterator
// in place keeps the original's loop registers.
inline void UnkPoolFind(UnkPoolIter* it, StringPoolSet* self, u64 key) {
    char* set = reinterpret_cast<char*>(self);
    u32 n = self->buckets.count;
    if (n) {
        u32 bucket = (u32)key % self->buckets.capacity;
        if (bucket < n) {
            char* prev = nullptr;
            char* node = reinterpret_cast<char*>(*fn_7100080824(&self->buckets, bucket));
            while (node && reinterpret_cast<StringPoolNode*>(node)->key != key) {
                prev = node;
                node = reinterpret_cast<char*&>(reinterpret_cast<StringPoolNode*>(node)->next);
            }
            new (it) UnkPoolIter(node, prev, set, bucket);
            return;
        }
    }
    new (it) UnkPoolIter(nullptr, nullptr, set, -1);
}

}  // namespace base::global

void StringPool_Release(StringPool* pool, StringPoolEntry* data) {
    // Loaded before the empty-string test, as in the original.
    void* owner = *pool->published_in;
    if (&pool->empty == data || !owner)
        return;
    if (char* str = reinterpret_cast<char*>(data->heap_block)) {
        if (StringBuffer_Differs(reinterpret_cast<char*>(&data->string), "")) {
            StringHeap_Free(g_unk_7101d58d40, str);
            data->heap_block = nullptr;
        }
    }
    StringPoolSet* set = &pool->set;
    char* buffer = reinterpret_cast<char*>(&data->string);
    alignas(UnkPoolIter) char raw[sizeof(UnkPoolIter)];
    UnkPoolIter* it = reinterpret_cast<UnkPoolIter*>(raw);
    base::global::UnkPoolFind(it, set, data->Key());
    fn_7100080a00(reinterpret_cast<char*>(set), it);
    StringBuffer_Assign(buffer, "", 0, -1);
}
