#pragma once

// The part of the model manager (game/UnkModelManager.h) that keeps effects for reuse: a chained hash map
// at +0x38 from an effect's file path to its pool (CFXPool), and at +0xc0 the list of effects in use.
// The functions that get an effect for a path (one per kind of effect, each in a unit of its own) ask here
// first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

struct UnkFxPooledObject;
struct UnkFxObjectPool;
UnkFxPooledObject* CFXPool_AcquireFreeObject(UnkFxObjectPool* self);
struct UnkFxObjectPool_l04dc8c;
struct UnkFxPoolEntry_l04dc8c;
UnkFxPoolEntry_l04dc8c* fn_710104dc8c(UnkFxObjectPool_l04dc8c* self);

// How to get an effect.
enum UnkFxRequest : u32 {
    UnkFxRequest_New = 0,         // always a new one
    UnkFxRequest_FreeOrNew = 1,   // a free one of the pool, else a new one
    UnkFxRequest_PooledOnly = 2,  // one of the pool, in use or not; never a new one
};

// An effect as the cache hands it out.
struct UnkPooledFx {
    void** vtable;

    void Reset() { reinterpret_cast<void (*)(UnkPooledFx*)>(vtable[0x118 / 8])(this); }
};

// A free effect of a path's pool; null when all are in use.
inline UnkPooledFx* UnkPooledFx_AcquireFree(void* pool) {
    return reinterpret_cast<UnkPooledFx*>(CFXPool_AcquireFreeObject(static_cast<UnkFxObjectPool*>(pool)));
}

// An effect of a path's pool, one in use when none is free.
inline UnkPooledFx* UnkPooledFx_AcquireAny(void* pool) {
    return reinterpret_cast<UnkPooledFx*>(fn_710104dc8c(static_cast<UnkFxObjectPool_l04dc8c*>(pool)));
}

struct UnkFxInUseNode {
    void* value;
    UnkFxInUseNode* next;
};

struct UnkFxInUseList : base::UnkVtableList<UnkFxInUseNode> {
    // Unlinks and frees `node`; nothing happens if it is not in the list.
    void Erase(UnkFxInUseNode* node) {
        UnkFxInUseNode* prev = nullptr;
        UnkFxInUseNode* it = head;
        while (it) {
            UnkFxInUseNode* cur = it;
            UnkFxInUseNode* next = it->next;
            it = next;
            if (cur != node) {
                prev = cur;
                continue;
            }
            if (prev) {
                prev->next = next;
                if (tail == node)
                    tail = prev;
            } else {
                head = next;
            }
            if (--count == 0) {
                head = nullptr;
                tail = nullptr;
            }
            allocator->Free(node);
            return;
        }
    }
};

// A map entry: the pool of effects for one path.
struct UnkFxPoolNode {
    const base::global::StringPoolEntry* key;
    void* pool;  // 0x8
    u8 pad_0x10[0x10];
    UnkFxPoolNode* next;  // 0x20
};

struct UnkPooledFxCache {
    u8 pad_0x0[0x48];
    UnkFxPoolNode** buckets;  // 0x48
    u32 pool_count;           // 0x50
    u32 bucket_count;         // 0x54
    u8 pad_0x58[0x68];
    UnkFxInUseList in_use;  // 0xc0

    UnkFxPoolNode* FindPool(const base::global::StringPoolEntry* key) {
        if (!pool_count)
            return nullptr;
        u32 index = key->Hash() % bucket_count;
        UnkFxPoolNode** bucket = &buckets[index];
        if (!bucket)
            return nullptr;
        for (UnkFxPoolNode* node = *bucket; node; node = node->next) {
            if (node->key == key)
                return node;
        }
        return nullptr;
    }
};
static_assert(__builtin_offsetof(UnkPooledFxCache, buckets) == 0x48, "UnkPooledFxCache placeholder layout");
static_assert(__builtin_offsetof(UnkPooledFxCache, in_use) == 0xc0, "UnkPooledFxCache placeholder layout");
