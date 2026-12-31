// base::file::CFileCacheDevice unit (tools/tu_map.py unit 62): loads the size cache from an open
// file. The file holds a count, then that many 12-byte records (a 64-bit key and a 32-bit size),
// each put into the cache's chained hash set; a short or truncated file leaves the cache empty and
// unloaded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include <new>

#include "base/file/UnkFileCacheSet.h"
#include "types.h"

char** fn_7100085afc(char* set, u32 index);
void fn_7100085930(UnkFileCacheSet* self, u32 buckets, u32 nodes);

// The file the sizes are read from.
struct UnkSizeFile_l085688 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual const u8* Data();
    virtual s64 Size();
};

struct UnkSizeNode_l085688 {
    u64 key;
    u32 size;
    UnkSizeNode_l085688* next;

    UnkSizeNode_l085688(u64 k, u32 s) : key(k), size(s), next(nullptr) {}
};

// The cache with its set as a member and not as a base: the original forms the address it hands to
// fn_7100085afc apart from the one the set-up and the zero fill share.
struct UnkSizeCacheView_l085688 {
    bool loaded;
    UnkFileCacheSet set;  // 0x8
};

struct UnkLoadedFlag_l085688 {
    bool loaded;
};

using UnkSizeSet_l085688 = base::global::PooledChainedHashSet<UnkSizeNode_l085688>;

struct UnkSizeCache_l085688 : UnkLoadedFlag_l085688, UnkSizeSet_l085688 {
    UnkSizeNode_l085688** Bucket(u32 index) {
        char* set = reinterpret_cast<char*>(&reinterpret_cast<UnkSizeCacheView_l085688*>(this)->set);
        return reinterpret_cast<UnkSizeNode_l085688**>(fn_7100085afc(set, index));
    }

    // Frees every entry, empties the buckets and marks the cache unloaded.
    void Reset() {
        if (node_count) {
            const u32 n = buckets.count;
            for (u32 i = 0; i < n; ++i) {
                UnkSizeNode_l085688* node = *Bucket(i);
                while (node) {
                    UnkSizeNode_l085688* next = node->next;
                    node_allocator->Free(node);
                    ++version;
                    node = next;
                }
            }
            memset(buckets.data, 0, buckets.capacity * sizeof(UnkSizeNode_l085688*));
            node_count = 0;
            first_node = nullptr;
            first_bucket = -1;
        }
        loaded = false;
    }

    void SetUp(u32 bucket_count, u32 entry_count) {
        fn_7100085930(reinterpret_cast<UnkFileCacheSet*>(static_cast<UnkSizeSet_l085688*>(this)), bucket_count,
                      entry_count);
    }

    void Insert(u64 key, u32 size) {
        ++version;
        void* raw = node_allocator->Allocate(sizeof(UnkSizeNode_l085688), 8, node_flags);
        UnkSizeNode_l085688* node = raw ? new (raw) UnkSizeNode_l085688(key, size) : nullptr;
        u32 bucket = buckets.count ? u32(key) % buckets.capacity : u32(-1);
        u32 first = first_bucket;
        first_bucket = bucket < first ? bucket : first;
        if (bucket <= first)
            first_node = node;
        UnkSizeNode_l085688** slot = Bucket(bucket);
        node->next = *slot;
        *slot = node;
        ++node_count;
    }

    bool Read(const u8* data, s64 size) {
        u32 count = size >= 4 ? *reinterpret_cast<const u32*>(data) : 0;
        SetUp(count, count);
        if (size < 4)
            return false;
        const u8* end = data + size;
        for (const u8* p = data + 4; p < end; p += 12) {
            if (p + 8 > end || p + 12 > end)
                return false;
            Insert(*reinterpret_cast<const u64*>(p), *reinterpret_cast<const u32*>(p + 8));
        }
        return true;
    }
};

struct UnkCacheSizes_ovb0034;
struct UnkCacheHandle_ovb0034;

bool fn_7100085688(UnkCacheSizes_ovb0034* sizes, UnkCacheHandle_ovb0034* handle) {
    UnkSizeCache_l085688* self = reinterpret_cast<UnkSizeCache_l085688*>(sizes);
    UnkSizeFile_l085688* file = reinterpret_cast<UnkSizeFile_l085688*>(handle);
    if (self->loaded)
        self->Reset();
    const u8* data = file->Data();
    bool ok = self->Read(data, file->Size());
    if (!ok)
        self->Reset();
    self->loaded = ok;
    return ok;
}
