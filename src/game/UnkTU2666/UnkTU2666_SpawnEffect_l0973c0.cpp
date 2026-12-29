// Unit 2666: gets an effect for a path, from the cache's pool for it or else newly created in the
// render pool and added to the render manager on a layer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/global/CStrId.h"
#include "game/CDemolitionBlockSonarTargetComponent.h"
#include "game/UnkModelManager.h"
#include "game/UnkPooledFxCache.h"
#include "game/UnkPtrListNode.h"
#include "game/UnkRenderManager.h"
#include "types.h"

struct UnkFxList_l0973c0 : base::UnkVtableList<UnkPtrListNode> {
    // Unlinks and frees `node`; nothing happens if it is not in the list.
    void Erase(UnkPtrListNode* node) {
        UnkPtrListNode* prev = nullptr;
        UnkPtrListNode* it = head;
        while (it) {
            UnkPtrListNode* cur = it;
            UnkPtrListNode* next = it->next;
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
    UnkFxPoolNode** buckets;      // 0x48
    u32 count;                    // 0x50
    u32 bucket_count;             // 0x54
    u8 pad_0x58[0x68];
    UnkFxList_l0973c0 in_use;  // 0xc0

    UnkFxPoolNode* Find(const base::global::StringPoolEntry* key) {
        if (!count)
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
static_assert(__builtin_offsetof(UnkFxCache_l0973c0, in_use) == 0xc0, "in_use");

void* fn_71010973c0(void* self, const void* path, u32 layer, u32 mode) {
    UnkFxCache_l0973c0* cache = static_cast<UnkFxCache_l0973c0*>(self);
    UnkPooledFx* fx = nullptr;
    if (layer == 0 && mode != 0) {
        if (UnkFxPoolNode* node = cache->Find(*static_cast<const base::global::StringPoolEntry* const*>(path))) {
            if (mode == 1) {
                fx = reinterpret_cast<UnkPooledFx*>(
                    CFXPool_AcquireFreeObject(static_cast<UnkFxObjectPool*>(node->pool)));
            } else {
                fx = reinterpret_cast<UnkPooledFx*>(
                    fn_710104dc8c(static_cast<UnkFxObjectPool_l04dc8c*>(node->pool)));
                // Take it out of the in-use list.
                UnkPtrListNode* entry = cache->in_use.head;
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
