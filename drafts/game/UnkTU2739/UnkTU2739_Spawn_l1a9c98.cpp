// Unit 2739: gets an effect object for a path. On layer 0 it first tries the path's pool (mode 1: a
// free pooled object; otherwise one taken from the pool and dropped from the pending list); failing
// that, unless mode is 2, it creates one through the render pool and puts it on the layer.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkRenderManager.h"
#include "types.h"

struct UnkFxPooledObject;
struct UnkFxObjectPool;
struct UnkFxPoolEntry_l04dc8c;
struct UnkFxObjectPool_l04dc8c;
UnkFxPooledObject* CFXPool_AcquireFreeObject(UnkFxObjectPool* self);
UnkFxPoolEntry_l04dc8c* fn_710104dc8c(UnkFxObjectPool_l04dc8c* self);

struct UnkFxObject_l1a9c98 {
    void** vtable;
    UnkSceneNode node;  // 0x8

    void vf_0x118() { reinterpret_cast<void (*)(UnkFxObject_l1a9c98*)>(vtable[0x118 / 8])(this); }
};

struct UnkFxKey_l1a9c98 {
    u8 pad_0x0[0x30];
    u32 hash_lo;
    u32 hash_hi;
};

struct UnkFxPath_l1a9c98 {
    UnkFxKey_l1a9c98* key;
};

struct UnkFxPoolNode_l1a9c98 {
    UnkFxKey_l1a9c98* key;
    void* pool;
    u8 pad_0x10[0x10];
    UnkFxPoolNode_l1a9c98* next;
};

struct UnkFxPendingNode_l1a9c98 {
    UnkFxObject_l1a9c98* object;
    UnkFxPendingNode_l1a9c98* next;
};

struct UnkFxSpawner_l1a9c98 {
    u8 pad_0x0[0x48];
    UnkFxPoolNode_l1a9c98** buckets;  // 0x48
    u32 count;                        // 0x50
    u32 bucket_count;                 // 0x54
    u8 pad_0x58[0x70];
    u32 pending_count;                // 0xc8
    UnkFxPendingNode_l1a9c98* pending_head;
    UnkFxPendingNode_l1a9c98* pending_tail;
    base::IAllocator* pending_allocator;

    UnkFxPoolNode_l1a9c98* Find(UnkFxKey_l1a9c98* key) {
        if (count == 0)
            return nullptr;
        UnkFxPoolNode_l1a9c98** bucket = &buckets[(key->hash_hi ^ key->hash_lo) % bucket_count];
        if (!bucket)
            return nullptr;
        for (UnkFxPoolNode_l1a9c98* n = *bucket; n; n = n->next) {
            if (n->key == key)
                return n;
        }
        return nullptr;
    }

    void RemovePending(UnkFxObject_l1a9c98* object) {
        UnkFxPendingNode_l1a9c98* node = pending_head;
        for (; node; node = node->next) {
            if (node->object == object)
                break;
        }
        if (!node)
            return;
        UnkFxPendingNode_l1a9c98* prev = nullptr;
        UnkFxPendingNode_l1a9c98* cur = pending_head;
        UnkFxPendingNode_l1a9c98* next;
        UnkFxPendingNode_l1a9c98* last = nullptr;
        for (;;) {
            if (!cur)
                return;
            prev = last;
            next = cur->next;
            if (cur == node)
                break;
            last = cur;
            cur = next;
        }
        if (prev) {
            prev->next = next;
            if (pending_tail == node)
                pending_tail = prev;
        } else {
            pending_head = next;
        }
        if (--pending_count == 0) {
            pending_head = nullptr;
            pending_tail = nullptr;
        }
        pending_allocator->Free(node);
    }
};
static_assert(__builtin_offsetof(UnkFxSpawner_l1a9c98, pending_count) == 0xc8, "layout");

void fn_71011ab2c0(UnkRenderPool* pool, const UnkFxPath_l1a9c98* path, UnkFxObject_l1a9c98** out,
                   const base::global::CStrId& name);

UnkFxObject_l1a9c98* fn_71011a9c98(UnkFxSpawner_l1a9c98* self, const UnkFxPath_l1a9c98* path, u32 layer,
                                   u32 mode) {
    UnkFxObject_l1a9c98* object = nullptr;
    if (layer == 0 && mode != 0) {
        if (UnkFxPoolNode_l1a9c98* entry = self->Find(path->key)) {
            if (mode == 1) {
                object = reinterpret_cast<UnkFxObject_l1a9c98*>(
                    CFXPool_AcquireFreeObject(static_cast<UnkFxObjectPool*>(entry->pool)));
            } else {
                object = reinterpret_cast<UnkFxObject_l1a9c98*>(
                    fn_710104dc8c(static_cast<UnkFxObjectPool_l04dc8c*>(entry->pool)));
                self->RemovePending(object);
            }
        }
    }
    if (!object) {
        if (mode != 2) {
            UnkRenderManager* manager = g_unk_7101d47300;
            UnkFxObject_l1a9c98* created = nullptr;
            fn_71011ab2c0(manager->field_0x218, path, &created, g_empty_str_id);
            fn_7100219ae0(manager, created ? &created->node : nullptr, layer);
            object = created;
        }
    } else {
        object->vf_0x118();
    }
    return object;
}
