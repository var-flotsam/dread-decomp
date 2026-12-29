// CLightManager unit (tools/tu_map.py), two groups of functions.
//
// A chained hash map keyed by file-path ids (the bucket is the string's 64-bit hash at +0x30, halves
// xored, modulo the bucket capacity) whose values are the objects of
// src/game/CLightManager/fn_7100e0ccf8.cpp (a 0x58-byte base, a file-path id, an array cleared out of
// line by fn_7100da0870, a flag and a word); nodes keep the list links at +0x98 / +0xa0 and the bucket
// chain at +0xa8. The "set by key" move slot (fn_7100e0e9cc): the found value's array takes the
// other's (unless they are the same object), then its id, flag and word. The moving insert
// (fn_7100e0e788): a new node takes a copy of the key and the moved value, and goes at the head of its
// bucket chain and the tail of the list of all nodes.
//
// A fourth copy of the list pair of src/game/CLightManager/fn_7100e0babc.cpp, at +0xf0
// (fn_7100e0bf48, fn_7100e0b9a0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/core/CAsset.h"
#include "base/global/CStrId.h"
#include "game/UnkLightManager.h"
#include "game/UnkSegmentLightObject.h"
#include "game/UnkTU290.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

// As src/game/CLightManager/fn_7100e0ccf8.cpp declares it.
struct UnkClearedArray;

struct UnkLightHashView_ovb0060 {
    u8 pad_0x0[0x30];
    u64 hash;
};

void fn_7100e0e9cc(UnkLightMap_ovb0060* self, const UnkLightPathId_ovb0060* key, UnkLightValue_ovb0060* value) {
    if (!self->count)
        return;
    StringPoolEntry* k = key->data;
    u64 h = reinterpret_cast<const UnkLightHashView_ovb0060*>(k)->hash;
    u32 i = ((u32)(h >> 32) ^ (u32)h) % self->capacity;
    UnkLightNode_ovb0060** bucket = &self->buckets[i];
    if (!bucket)
        return;
    UnkLightNode_ovb0060* n = *bucket;
    if (!n)
        return;
    while (n->key != k) {
        n = n->chain;
        if (!n)
            return;
    }
    n->value.MoveFrom(*value);
}

void fn_7100e0e788(UnkLightMap_ovb0060* self, const UnkLightPathId_ovb0060* key, UnkLightValue_ovb0060* value) {
    UnkLightNode_ovb0060** slot = nullptr;
    if (self->count) {
        u64 h = reinterpret_cast<const UnkLightHashView_ovb0060*>(key->data)->hash;
        u32 i = ((u32)(h >> 32) ^ (u32)h) % self->capacity;
        slot = &self->buckets[i];
    }
    UnkLightNode_ovb0060* chain = *slot;
    auto* n = static_cast<UnkLightNode_ovb0060*>(self->allocator->Allocate(0xb0, 8, self->flags));
    StringPoolEntry* k = key->data;
    n->key = k;
    if (&g_file_path_pool->empty != k)
        ++k->ref_count;
    n->value.ConstructFrom(*value);
    n->next = nullptr;
    n->prev = nullptr;
    n->chain = chain;
    *slot = n;
    if (!self->head) {
        self->head = n;
    } else if (self->tail) {
        n->prev = self->tail;
        self->tail->next = n;
    }
    self->tail = n;
    ++self->size;
}

struct UnkListedObj;

// Erasing moves the later entries down with memcpy.
struct UnkPtrList_ovb0060 : base::global::CRntVector<UnkSegmentLightObject*> {
    void EraseAt(u64 index) {
        if (index < count) {
            __builtin_memcpy(&data[index], &data[index + 1], (u64)(u32)(count - 1 - (u32)index) * 8);
            --count;
        }
    }
};

UnkListedObj** fn_7100e0a88c(UnkPtrList_ovb0060* list, u32 index);

void fn_7100e0bf48(char* self, UnkListedObj* obj) {
    if (!obj)
        return;
    UnkSegmentLightObject* light = reinterpret_cast<UnkSegmentLightObject*>(obj);
    UnkLightManager* manager = reinterpret_cast<UnkLightManager*>(self);
    auto& active = manager->segment_lights;
    auto* pending = static_cast<UnkPtrList_ovb0060*>(&manager->segment_lights_2);
    fn_710020c8ac(&light->node, false);
    for (u64 i = 0; i < pending->count; ++i) {
        if (*fn_7100e0a88c(pending, i) == obj) {
            pending->EraseAt(i);
            active.PushBack(light);
        }
    }
}

UnkListedObj* fn_7100e0b9a0(char* self) {
    UnkLightManager* manager = reinterpret_cast<UnkLightManager*>(self);
    auto& active = manager->segment_lights;
    auto* pending = static_cast<UnkPtrList_ovb0060*>(&manager->segment_lights_2);
    if (active.count == 0)
        return nullptr;
    UnkSegmentLightObject* light = *(active.data + active.count - 1);
    fn_710020c8ac(&light->node, true);
    --active.count;
    pending->PushBack(light);
    return reinterpret_cast<UnkListedObj*>(light);
}
