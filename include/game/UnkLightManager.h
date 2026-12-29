#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/CLightManager.h"
#include "game/CLightsDef.h"
#include "types.h"

struct UnkDirLightObject;
struct UnkLightObject;
struct UnkSpotLightObject;
struct UnkSegmentLightObject;

struct UnkLightArray_ovb0060 {
    void* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    void MoveFrom(UnkLightArray_ovb0060& other) {
        if (this != &other) {
            fn_7100da0870(reinterpret_cast<UnkClearedArray*>(this), 0);
            allocator = other.allocator;
            flags = other.flags;
            step = other.step;
            field_0x14 = other.field_0x14;
            count = other.count;
            capacity = other.capacity;
            data = other.data;
            other.data = nullptr;
            other.count = 0;
            other.capacity = 0;
        }
    }
};

struct UnkLightPathId_ovb0060 {
    base::global::StringPoolEntry* data;

    void Take(UnkLightPathId_ovb0060& other) {
        base::global::StringPool* pool = g_file_path_pool;
        if (pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
        data = other.data;
        other.data = &pool->empty;
    }
};

struct UnkLightValue_ovb0060 {
    void** vtable;
    u8 pad_0x8[0x4c];
    u32 users;  // 0x54
    UnkLightPathId_ovb0060 path;  // 0x58
    UnkLightArray_ovb0060 array;  // 0x60
    bool field_0x88;
    u32 field_0x8c;

    void ConstructFrom(UnkLightValue_ovb0060& other) {
        fn_7100016ad8(this);
        vtable = &g_unk_7101aa9140[2];
        path.data = other.path.data;
        other.path.data = &g_file_path_pool->empty;
        array.data = other.array.data;
        array.count = other.array.count;
        array.capacity = other.array.capacity;
        array.step = other.array.step;
        array.field_0x14 = other.array.field_0x14;
        array.flags = other.array.flags;
        array.allocator = other.array.allocator;
        other.array.data = nullptr;
        other.array.count = 0;
        other.array.capacity = 0;
        field_0x88 = other.field_0x88;
        field_0x8c = other.field_0x8c;
    }

    void MoveFrom(UnkLightValue_ovb0060& other) {
        array.MoveFrom(other.array);
        path.Take(other.path);
        field_0x88 = other.field_0x88;
        field_0x8c = other.field_0x8c;
    }
};

struct UnkLightNode_ovb0060 {
    base::global::StringPoolEntry* key;
    UnkLightValue_ovb0060 value;  // 0x8
    UnkLightNode_ovb0060* next;   // 0x98
    UnkLightNode_ovb0060* prev;   // 0xa0
    UnkLightNode_ovb0060* chain;  // 0xa8
};
static_assert(__builtin_offsetof(UnkLightNode_ovb0060, chain) == 0xa8, "UnkLightNode_ovb0060 layout");

struct UnkLightMap_ovb0060 {
    base::IAllocator* allocator;
    u32 flags;
    u32 size;
    UnkLightNode_ovb0060** buckets;  // 0x10
    u32 count;                       // 0x18
    u32 capacity;                    // 0x1c
    u8 pad_0x20[0x18];
    UnkLightNode_ovb0060* tail;  // 0x38
    UnkLightNode_ovb0060* head;  // 0x40

    UnkLightNode_ovb0060* Find(base::global::StringPoolEntry* const& key) const {
        if (!count)
            return nullptr;
        u32 i = key->Hash() % capacity;
        UnkLightNode_ovb0060** slot = buckets + i;
        if (!slot)
            return nullptr;
        UnkLightNode_ovb0060* n = *slot;
        while (n && n->key != key)
            n = n->chain;
        return n;
    }
    bool Contains(base::global::StringPoolEntry* key) const {
        if (!count)
            return false;
        u32 b = key->Hash() % capacity;
        UnkLightNode_ovb0060** slot = buckets + b;
        if (!slot)
            return false;
        for (UnkLightNode_ovb0060* n = *slot; n; n = n->chain)
            if (n->key == key)
                return true;
        return false;
    }
    UnkLightNode_ovb0060* At(base::global::StringPoolEntry* key) const {
        u32 b = key->Hash() % capacity;
        UnkLightNode_ovb0060* n = buckets[b];
        while (n->key != key)
            n = n->chain;
        return n;
    }
    void Erase(base::global::StringPoolEntry* key) {
        u32 b = key->Hash() % capacity;
        UnkLightNode_ovb0060** link = buckets + b;
        UnkLightNode_ovb0060* n = *link;
        if (!n)
            return;
        if (n->key != key) {
            UnkLightNode_ovb0060* before;
            do {
                before = n;
                n = n->chain;
                if (!n)
                    return;
            } while (n->key != key);
            link = &before->chain;
        }
        *link = n->chain;
        if (head == n)
            head = n->next;
        if (tail == n)
            tail = n->prev;
        if (n->prev)
            n->prev->next = n->next;
        if (n->next)
            n->next->prev = n->prev;
        fn_7100e0da38(n);
        allocator->Free(n);
        --size;
    }
};
static_assert(sizeof(UnkLightMap_ovb0060) == 0x48, "UnkLightMap_ovb0060 layout");

struct UnkLightManager {
    u8 pad_0x0[0x8];
    base::global::CRntVector<UnkDirLightObject*> dir_lights;          // 0x8
    base::global::CRntVector<UnkDirLightObject*> dir_lights_2;        // 0x30
    base::global::CRntVector<UnkLightObject*> omni_lights;            // 0x58
    base::global::CRntVector<UnkLightObject*> omni_lights_2;          // 0x80
    base::global::CRntVector<UnkSpotLightObject*> spot_lights;        // 0xa8
    base::global::CRntVector<UnkSpotLightObject*> spot_lights_2;      // 0xd0
    base::global::CRntVector<UnkSegmentLightObject*> segment_lights;  // 0xf8
    base::global::CRntVector<UnkSegmentLightObject*> segment_lights_2;  // 0x120
    UnkLightMap_ovb0060 entries;                                      // 0x148
    bool initialised;                                                 // 0x190
};
static_assert(__builtin_offsetof(UnkLightManager, entries) == 0x148, "UnkLightManager layout");
static_assert(sizeof(UnkLightManager) == 0x198, "UnkLightManager layout");
