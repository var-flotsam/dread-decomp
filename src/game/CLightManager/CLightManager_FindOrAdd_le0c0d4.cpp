// CLightManager's unit: the light data kept under a file-path id in the manager's dictionary, added when there
// is none: a new node is built in place and its data named after the id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkLightData_le0c0d4;
void fn_7100da09f8(UnkLightData_le0c0d4* self);

// The 0x90-byte data the dictionary keeps under a path; built out of line.
struct UnkLightData_le0c0d4 {
    u8 pad_0x0[0x58];
    base::global::StringPoolEntry* path;  // 0x58, a file-path id
    u8 pad_0x60[0x30];

    UnkLightData_le0c0d4() { fn_7100da09f8(this); }

    CFilePathStrId& Path() { return reinterpret_cast<CFilePathStrId&>(path); }
};
static_assert(sizeof(UnkLightData_le0c0d4) == 0x90);

struct UnkLightNode_le0c0d4 {
    CFilePathStrId key;
    UnkLightData_le0c0d4 value;         // 0x8
    UnkLightNode_le0c0d4* next;         // 0x98, the list's next node
    UnkLightNode_le0c0d4* prev;         // 0xa0
    UnkLightNode_le0c0d4* bucket_next;  // 0xa8, the next node of the same bucket

    explicit UnkLightNode_le0c0d4(const CFilePathStrId& key)
        : key(key), next(nullptr), prev(nullptr), bucket_next(nullptr) {}
};

// A dictionary laid out as base::global::CRntDictionary, whose nodes build their value in place.
struct UnkLightMap_le0c0d4 {
    base::IAllocator* allocator;
    u32 flags;
    u32 count;
    base::global::CRntVector<UnkLightNode_le0c0d4*> buckets;
    UnkLightNode_le0c0d4* last;
    UnkLightNode_le0c0d4* first;
};

struct UnkLightManager_le0c0d4 {
    u8 pad_0x0[0x148];
    UnkLightMap_le0c0d4 lights;  // 0x148
};

// The key's bucket, or null while there are no buckets.
static inline UnkLightNode_le0c0d4** BucketFor(UnkLightMap_le0c0d4& map, const CFilePathStrId& key) {
    if (map.buckets.count == 0)
        return nullptr;
    u32 index = key.Hash() % map.buckets.capacity;
    return map.buckets.data + index;
}

// The node of `key` in a bucket (none for no bucket).
static inline UnkLightNode_le0c0d4* FindIn(UnkLightNode_le0c0d4** bucket, const CFilePathStrId& key) {
    if (!bucket)
        return nullptr;
    for (UnkLightNode_le0c0d4* node = *bucket; node; node = node->bucket_next) {
        if (node->key == key)
            return node;
    }
    return nullptr;
}

// A new node with a built value, or null without memory.
static inline UnkLightNode_le0c0d4* MakeNode(UnkLightMap_le0c0d4& map, const CFilePathStrId& key) {
    void* memory = map.allocator->Allocate(sizeof(UnkLightNode_le0c0d4), 8, map.flags);
    return memory ? new (memory) UnkLightNode_le0c0d4(key) : nullptr;
}

UnkLightData_le0c0d4& fn_7100e0c0d4(UnkLightManager_le0c0d4* self, const CFilePathStrId& key) {
    UnkLightMap_le0c0d4& map = self->lights;
    UnkLightNode_le0c0d4** bucket = BucketFor(map, key);
    UnkLightNode_le0c0d4* node = FindIn(bucket, key);
    if (!node) {
        UnkLightNode_le0c0d4* old = *bucket;
        node = MakeNode(map, key);
        node->bucket_next = old;
        *bucket = node;
        if (!map.first)
            map.first = node;
        else if (map.last) {
            node->prev = map.last;
            map.last->next = node;
        }
        map.last = node;
        ++map.count;
        node->value.Path() = key;
    }
    return node->value;
}
