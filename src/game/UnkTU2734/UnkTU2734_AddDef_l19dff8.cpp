// Unit 2734 (tools/tu_map.py; the sub-area GUI cache): adds an actor definition to the cache unless its key is
// there already: a node with as many pooled actor slots as the definition asks for, then (with `recurse`) the
// definitions its children name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkLeftoverReg.h"
#include "base/core/CAsset.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "game/UnkSubAreaGuiCache.h"
#include "game/UnkTU2734.h"
#include "game/UnkTU344.h"
#include "types.h"

#include <new>

using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::reflection::ReflectedObject;

struct UnkUnusedArg_b49 : UnkLeftoverReg {};
struct UnkPowerUpLifeEntry_b52;
struct UnkPoolOwner_b0231;
UnkPowerUpLifeEntry_b52* fn_710119e5b8(UnkUnusedArg_b49, UnkPoolOwner_b0231* owner);
ReflectedObject* fn_7101193ee0(UnkActorDefFactory* self, const CStrId* id);

namespace {

// A string id that is taken, not copied, when moved.
struct UnkGuiKey_l19dff8 {
    StringPoolEntry* data;

    UnkGuiKey_l19dff8(const CStrId& id) : data(id.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkGuiKey_l19dff8(UnkGuiKey_l19dff8&& other) : data(other.data) { other.data = &g_string_pool->empty; }
    ~UnkGuiKey_l19dff8() { reinterpret_cast<CStrId*>(this)->~CStrId(); }
};

// A pooled actor as the slots hold it.
struct UnkGuiActor_l19dff8 {
    u8 pad_0x0[0x30];
    CStrId id;  // 0x30
};

struct UnkGuiSlot_l19dff8 {
    UnkGuiActor_l19dff8* actor;
    u32 field_0x8;
    bool in_use;  // 0xc
    UnkGuiKey_l19dff8 id;  // 0x10

    explicit UnkGuiSlot_l19dff8(UnkGuiActor_l19dff8* a) : actor(a), field_0x8(0), in_use(true), id(a->id) {}
    UnkGuiSlot_l19dff8(UnkGuiSlot_l19dff8&& other) = default;
};
static_assert(sizeof(UnkGuiSlot_l19dff8) == 0x18, "slot");

// A node's entry: the definition's id and its slots.
struct UnkGuiEntry_l19dff8 {
    UnkGuiKey_l19dff8 id;
    CRntVector<UnkGuiSlot_l19dff8> slots;  // 0x8
    u32 size;                              // 0x30

    UnkGuiEntry_l19dff8(const CStrId& key, u32 n) : id(key), slots(0xf), size(n) { slots.Reserve(n); }
    UnkGuiEntry_l19dff8(UnkGuiEntry_l19dff8&& other)
        : id(static_cast<UnkGuiKey_l19dff8&&>(other.id)),
          slots(static_cast<CRntVector<UnkGuiSlot_l19dff8>&&>(other.slots)), size(other.size) {}
    ~UnkGuiEntry_l19dff8() { slots.Free(); }
};

using UnkGuiCache_l19dff8 = base::global::CRntDictionary<CStrId, UnkGuiEntry_l19dff8>;

// Whether the dictionary holds the id.
inline bool Contains(const UnkGuiCache_l19dff8* cache, const CStrId* key) {
    UnkGuiCache_l19dff8::TNode* const* bucket = cache->BucketFor(*key);
    if (bucket) {
        for (UnkGuiCache_l19dff8::TNode* node = *bucket; node; node = node->bucket_next) {
            if (node->key.data == key->data)
                return true;
        }
    }
    return false;
}

// CRntDictionary::Insert, but tells in `added` whether there was memory for the node, which it links either way.
inline UnkGuiCache_l19dff8::TNode* Insert(UnkGuiCache_l19dff8* cache, const CStrId& key,
                                          UnkGuiEntry_l19dff8&& entry, bool& added) {
    using TNode = UnkGuiCache_l19dff8::TNode;
    TNode** bucket = nullptr;
    if (cache->buckets.count != 0) {
        u32 index = key.Hash() % cache->buckets.capacity;
        bucket = cache->buckets.data + index;
    }
    TNode* old = *bucket;
    auto* node = static_cast<TNode*>(cache->allocator->Allocate(sizeof(TNode), 8, cache->flags));
    if (node)
        new (node) TNode{key, static_cast<UnkGuiEntry_l19dff8&&>(entry), nullptr, nullptr, nullptr};
    node->bucket_next = old;
    *bucket = node;
    if (!cache->first)
        cache->first = node;
    else if (cache->last) {
        node->Prev() = cache->last;
        cache->last->Next() = node;
    }
    cache->last = node;
    ++cache->count;
    added = node != nullptr;
    return node;
}

// Moves the slots to `dst`, a new array, destroys the old ones and frees their array.
inline void MoveSlots(UnkGuiSlot_l19dff8* __restrict dst, CRntVector<UnkGuiSlot_l19dff8>& slots) {
    if (slots.data) {
        UnkGuiSlot_l19dff8* src = slots.data;
        for (u32 i = 0; i < slots.count; ++i, ++dst, ++src) {
            new (dst) UnkGuiSlot_l19dff8(static_cast<UnkGuiSlot_l19dff8&&>(*src));
            src->~UnkGuiSlot_l19dff8();
        }
        slots.allocator->Free(slots.data);
    }
}

// Appends a slot, growing the array to the next multiple of its step.
inline void AddSlot(CRntVector<UnkGuiSlot_l19dff8>& slots, UnkGuiSlot_l19dff8&& slot) {
    u32 n = slots.count;
    u32 old_capacity = slots.capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && slots.step != 0)
        new_capacity = (n / slots.step + 1) * slots.step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    if (old_capacity < new_capacity) {
        auto* p = static_cast<UnkGuiSlot_l19dff8*>(
            slots.allocator->Allocate((u64)new_capacity * sizeof(UnkGuiSlot_l19dff8), 8, slots.flags));
        MoveSlots(p, slots);
        n = slots.count;
        slots.data = p;
        slots.capacity = new_capacity;
    }
    new (&slots.data[n]) UnkGuiSlot_l19dff8(static_cast<UnkGuiSlot_l19dff8&&>(slot));
    ++slots.count;
}

struct UnkGuiDef_l19dff8 {
    u8 pad_0x0[0x60];
    bool pooled;      // 0x60
    u32 pool_size;    // 0x64
    u8 pad_0x68[0x8];
    CStrId* children;  // 0x70
    u32 child_count;   // 0x78
    u8 pad_0x7c[0x1c];
    CStrId key;  // 0x98
};

}  // namespace

void fn_710119dff8(UnkSubAreaGuiCache* cache, base::core::CAsset* resource, bool recurse) {
    UnkGuiCache_l19dff8* self = reinterpret_cast<UnkGuiCache_l19dff8*>(cache);
    UnkGuiDef_l19dff8* def = reinterpret_cast<UnkGuiDef_l19dff8*>(resource);
    if (Contains(self, &def->key))
        return;

    if (def->pooled) {
        u32 n = def->pool_size;
        CStrId key = def->key;
        bool added;
        UnkGuiCache_l19dff8::TNode* node = Insert(self, key, UnkGuiEntry_l19dff8(key, n), added);
        if (node && added) {
            UnkGuiEntry_l19dff8& entry = node->value;
            CRntVector<UnkGuiSlot_l19dff8>& slots = entry.slots;
            for (s32 i = 0; i < (s32)n; ++i) {
                UnkGuiActor_l19dff8* actor = reinterpret_cast<UnkGuiActor_l19dff8*>(
                    fn_710119e5b8(UnkUnusedArg_b49(), reinterpret_cast<UnkPoolOwner_b0231*>(&entry)));
                AddSlot(slots, UnkGuiSlot_l19dff8(actor));
            }
        }
    }

    if (recurse) {
        for (CStrId* it = def->children, *end = it + def->child_count; it != end; ++it) {
            if (Contains(self, it))
                continue;
            if (ReflectedObject* child = fn_7101193ee0(g_unk_71726a0220, it))
                fn_710119dff8(cache, reinterpret_cast<base::core::CAsset*>(child), true);
        }
    }
}
