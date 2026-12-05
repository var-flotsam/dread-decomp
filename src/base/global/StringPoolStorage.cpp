// The string pool's constructor and destructor (base::global::StringPoolStorage, the weak
// function-local static the string-id constructors create when there's no pool yet). The
// constructor builds the pool in place: the empty string, the hash set with its node allocator,
// and the empty string's node in the set; it publishes the pool in its global last. The destructor
// frees the nodes and clears the global. Layout in base/global/StringPool.h.
#include <string.h>

#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/global/StringPoolInternals.h"

using base::IAllocator;
using base::global::CRntVector;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::global::StringPoolNode;
using base::global::StringPoolSet;
using base::global::StringPoolStorage;

static_assert(sizeof(StringPoolStorage) == sizeof(StringPool), "the storage is the pool");

// The constructor and destructor are emitted under their mangled names (base/global/CStrId.h names
// their addresses in comments, for tools/check.py), so these aliases give the definitions the
// addresses' names as well, for code that calls them by address (src/lifted/).
#if defined(__clang__)
void fn_710007fe68(StringPoolStorage*, u32, StringPool**)
    __attribute__((alias("_ZN4base6global17StringPoolStorageC1EjPPNS0_10StringPoolE")));
void fn_7100080004(StringPoolStorage*)
    __attribute__((alias("_ZN4base6global17StringPoolStorageD1Ev")));
#endif

// The constructor (fn_710007fe68). The empty entry's node is a copy of the empty entry.
StringPoolStorage::StringPoolStorage(u32 capacity, StringPool** published_in) {
    StringPool* pool = Pool();
    pool->published_in = published_in;
    pool->unused_flag = false;
    pool->empty.ref_count = 0;
    fn_710007ecb4(reinterpret_cast<char*>(&pool->empty.string), "", 0, -1);
    pool->empty.heap_copy = nullptr;
    pool->empty.copy_text = true;
    pool->empty.reads = 0;
    StringPoolSet& set = pool->set;
    new (&set.buckets) CRntVector<StringPoolNode*>(0x25);
    set.first_node = nullptr;
    set.first_bucket = -1;
    set.node_allocator = GetDefaultAllocator();
    set.node_flags = 0x25;
    set.node_count = 0;
    set.version = 1;
    set.nodes.vtable = g_block_pool_vtable + 0x10;
    set.nodes.parent = nullptr;
    BlockFreeList_Construct(&set.nodes.blocks);
    set.nodes.used_blocks = 0;
    set.nodes.ignore_frees = false;
    StringPoolSet_Reserve(&set, capacity, capacity);
    pool->empty.ref_count = 1;

    // The empty string's node, under the key -1.
    ++set.version;
    StringPoolNode* node = static_cast<StringPoolNode*>(set.node_allocator->Allocate(sizeof(StringPoolNode), 8, set.node_flags));
    if (node) {
        node->key = -1;
        new (&node->entry) StringPoolEntry(pool->empty);
        node->next = nullptr;
    }
    u32 bucket = set.buckets.count ? (u32)-1 % set.buckets.capacity : -1;
    u32& first = set.first_bucket;
    first = bucket < first ? bucket : first;
    if (first == bucket)
        set.first_node = node;
    StringPoolNode** head = reinterpret_cast<StringPoolNode**>(fn_7100080824(reinterpret_cast<char*>(&set), bucket));
    node->next = *head;
    *head = node;
    ++set.node_count;
    *pool->published_in = pool;
}

// The destructor (fn_7100080004): frees every node, empties the set, clears the global the pool
// was published in and destroys the empty string.
StringPoolStorage::~StringPoolStorage() {
    StringPool* pool = Pool();
    StringPoolSet& set = pool->set;
    if (set.node_count) {
        u32 n = set.buckets.count;
        for (u32 i = 0; i != n; ++i) {
            StringPoolNode* node =
                reinterpret_cast<StringPoolNode*>(*fn_7100080824(reinterpret_cast<char*>(&set), i));
            while (node) {
                StringPoolNode* next = node->next;
                CRntString_Destroy(&node->entry.string);
                set.node_allocator->Free(node);
                ++set.version;
                node = next;
            }
        }
        memset(set.buckets.data, 0, (u64)set.buckets.capacity * 8);
        set.node_count = 0;
        set.first_node = nullptr;
        set.first_bucket = -1;
    }
    *pool->published_in = nullptr;
    StringPoolSet_Destroy(&set);
    CRntString_Destroy(&pool->empty.string);
}

// Sets the set up (fn_7100080578; see base/global/StringPool.h).
void StringPoolSet_Reserve(StringPoolSet* set, u32 buckets, u32 nodes) {
    u32 flags = set->node_flags;
    IAllocator* node_allocator = set->node_allocator;
    void* old_memory = set->nodes.blocks.buffer;
    if (old_memory) {
        BlockFreeList_Reset(&set->nodes.blocks);
        set->nodes.parent->Free(old_memory);
        set->nodes.parent = nullptr;
    }
    if (nodes) {
        if (!node_allocator)
            node_allocator = GetDefaultAllocator();
        set->nodes.parent = node_allocator;
        void* memory = node_allocator->Allocate((u64)nodes * sizeof(StringPoolNode), 8, flags);
        // Forms the node pool's address afresh after the allocation, as the original does,
        // rather than keeping it in a register across the call.
        asm("" : "+r"(set));
        BlockFreeList_Init(&set->nodes.blocks, memory, (u64)nodes * sizeof(StringPoolNode), sizeof(StringPoolNode));
    }
    set->node_allocator = reinterpret_cast<IAllocator*>(&set->nodes);
    CRntVector<StringPoolNode*>& v = set->buckets;
    u32 count = v.count;
    if (count < buckets) {
        if (v.capacity < buckets) {
            StringPoolNode** grown =
                static_cast<StringPoolNode**>(v.allocator->Allocate((u64)buckets << 3, 8, v.flags));
            StringPoolNode** old = v.data;
            if (old) {
                // The original reloads the count after each copy.
                StringPoolNode** dst = grown;
                StringPoolNode** src = old;
                for (u32 i = 0; i < v.count; ++i, ++dst, ++src)
                    *dst = *src;
                v.allocator->Free(v.data);
            }
            count = v.count;
            v.data = grown;
            v.capacity = buckets;
        }
        for (u32 i = count; i < buckets; ++i)
            v.data[i] = nullptr;
    } else if (count <= buckets) {
        return;
    }
    v.count = buckets;
}
