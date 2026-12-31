// The string pool's insert: allocates a node for a string not in the pool yet, links it into
// its bucket and fills its StringPoolEntry (reference count 1). With `copy` the pool keeps its
// own heap copy of the string; otherwise it points at the caller's. Layouts in
// base/global/StringPool.h.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"

using base::global::StringPoolEntry;
using base::global::StringPool;
using base::global::StringPoolNode;
using base::global::StringPoolSet;

// The index of a hash's bucket, or -1 when the set has none.
inline u32 BucketIndex_l0801e4(const StringPoolSet* set, u32 hash) {
    return set->buckets.count ? hash % set->buckets.capacity : -1;
}

// A new node for `hash` with an empty entry, or null when the allocation fails.
inline StringPoolNode* NewNode_l0801e4(StringPoolSet* set, u64 hash) {
    StringPoolNode* node =
        static_cast<StringPoolNode*>(set->node_allocator->Allocate(sizeof(StringPoolNode), 8, set->node_flags));
    if (!node)
        return nullptr;
    node->key = hash;
    node->entry.ref_count = 0;
    fn_710007ecb4(reinterpret_cast<char*>(&node->entry.string), "", 0, -1);
    node->entry.copy_text = true;
    node->entry.reads = 0;
    node->entry.heap_block = nullptr;
    node->next = nullptr;
    return node;
}

StringPoolEntry* StringPool_Insert(StringPool* pool, u64 hash, const char* str, u32 length, bool copy) {
    if (!*pool->published_in)
        return nullptr;
    StringPoolSet* set = &pool->set;
    ++set->version;
    StringPoolNode* node = NewNode_l0801e4(set, hash);
    u32 bucket = BucketIndex_l0801e4(set, (u32)hash);
    u32& first = set->first_bucket;
    first = bucket < first ? bucket : first;
    if (first == bucket)
        set->first_node = node;
    StringPoolNode** slot = fn_7100080824(&set->buckets, bucket);
    node->next = *slot;
    *slot = node;
    ++set->node_count;

    if (!node)
        return &pool->empty;
    StringPoolEntry* data = &node->entry;
    char* buffer = reinterpret_cast<char*>(&data->string);
    char* old = reinterpret_cast<char*>(data->heap_block);
    if (StringBuffer_Differs(buffer, "")) {
        StringHeap_Free(g_unk_7101d58d40, old);
        data->heap_block = nullptr;
    }
    const char* s = "";
    if (str && copy) {
        char* block = StringHeap_Alloc(g_unk_7101d58d40, length);
        data->heap_block = reinterpret_cast<base::global::UnkStringBlock*>(block);
        char* mem = *reinterpret_cast<char**>(block);
        strcpy(mem, str);
        s = mem;
    }
    data->ref_count = 1;
    data->reads = 0;
    data->copy_text = copy;
    StringBuffer_Assign(buffer, s, length, hash);
    return data;
}
