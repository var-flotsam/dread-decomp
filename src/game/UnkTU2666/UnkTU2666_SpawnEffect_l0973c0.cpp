// Unit 2666: gets an effect for a path, from the cache's pool for it or else newly created in the
// render pool and added to the render manager on a layer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/global/CStrId.h"
#include "game/CDemolitionBlockSonarTargetComponent.h"
#include "game/UnkModelManager.h"
#include "game/UnkRenderManager.h"
#include "types.h"

struct UnkFxObjectPool;
struct UnkFxPooledObject;
UnkFxPooledObject* CFXPool_AcquireFreeObject(UnkFxObjectPool* self);
struct UnkFxObjectPool_l04dc8c;
struct UnkFxPoolEntry_l04dc8c;
UnkFxPoolEntry_l04dc8c* fn_710104dc8c(UnkFxObjectPool_l04dc8c* self);

// A pooled effect.
struct UnkFxObject_l0973c0 {
    void** vtable;

    void Reset() { reinterpret_cast<void (*)(UnkFxObject_l0973c0*)>(vtable[0x118 / 8])(this); }
};

// The string entry of a file path id: its 64-bit hash.
struct UnkPathEntry_l0973c0 {
    u8 pad_0x0[0x30];
    u32 hash_lo;  // 0x30
    u32 hash_hi;  // 0x34

    u32 Hash() const { return hash_lo ^ hash_hi; }
};

// A cache entry: the pool of effects for one path.
struct UnkFxNode_l0973c0 {
    UnkPathEntry_l0973c0* key;  // 0x0
    void* pool;                 // 0x8
    u8 pad_0x10[0x10];
    UnkFxNode_l0973c0* next;  // 0x20
};

struct UnkFxListNode_l0973c0 {
    void* value;
    UnkFxListNode_l0973c0* next;
};

struct UnkFxList_l0973c0 : base::UnkVtableList<UnkFxListNode_l0973c0> {
    // Unlinks and frees `node`; nothing happens if it is not in the list.
    void Erase(UnkFxListNode_l0973c0* node) {
        UnkFxListNode_l0973c0* prev = nullptr;
        UnkFxListNode_l0973c0* it = head;
        while (it) {
            UnkFxListNode_l0973c0* cur = it;
            UnkFxListNode_l0973c0* next = it->next;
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

struct UnkFxCache_l0973c0 {
    u8 pad_0x0[0x48];
    UnkFxNode_l0973c0** buckets;  // 0x48
    u32 count;                    // 0x50
    u32 bucket_count;             // 0x54
    u8 pad_0x58[0x68];
    UnkFxList_l0973c0 in_use;  // 0xc0

    UnkFxNode_l0973c0* Find(UnkPathEntry_l0973c0* key) {
        if (!count)
            return nullptr;
        u32 index = key->Hash() % bucket_count;
        UnkFxNode_l0973c0** bucket = &buckets[index];
        if (!bucket)
            return nullptr;
        for (UnkFxNode_l0973c0* node = *bucket; node; node = node->next) {
            if (node->key == key)
                return node;
        }
        return nullptr;
    }
};
static_assert(__builtin_offsetof(UnkFxCache_l0973c0, in_use) == 0xc0, "in_use");

void* fn_71010973c0(void* self, const void* path, u32 layer, u32 mode) {
    UnkFxCache_l0973c0* cache = static_cast<UnkFxCache_l0973c0*>(self);
    UnkFxObject_l0973c0* fx = nullptr;
    if (layer == 0 && mode != 0) {
        if (UnkFxNode_l0973c0* node = cache->Find(*static_cast<UnkPathEntry_l0973c0* const*>(path))) {
            if (mode == 1) {
                fx = reinterpret_cast<UnkFxObject_l0973c0*>(
                    CFXPool_AcquireFreeObject(static_cast<UnkFxObjectPool*>(node->pool)));
            } else {
                fx = reinterpret_cast<UnkFxObject_l0973c0*>(
                    fn_710104dc8c(static_cast<UnkFxObjectPool_l04dc8c*>(node->pool)));
                // Take it out of the in-use list.
                UnkFxListNode_l0973c0* entry = cache->in_use.head;
                while (entry) {
                    if (entry->value == fx) {
                        cache->in_use.Erase(entry);
                        entry = nullptr;
                    } else {
                        entry = entry->next;
                    }
                }
            }
        }
    }
    void* result = fx;
    if (fx) {
        fx->Reset();
    } else if (mode != 2) {
        UnkRenderManager* manager = g_unk_7101d47300;
        UnkOverlayModel* model = nullptr;
        fn_7100a0feac(manager->field_0x218,
                      static_cast<base::global::CFilePathStrId*>(const_cast<void*>(path)), &model,
                      &g_empty_str_id);
        fn_7100219ae0(manager, model ? &model->node : nullptr, layer);
        result = model;
    }
    return result;
}
