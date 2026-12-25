// Unit 122 (data/tu_map.csv, no reliable name): the constructor of a pooled chained map with a pointer list, and
// the factory that builds an object (0x218 bytes) holding a counted resource and files it in the map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/UnkChainedMap.h"
#include "base/UnkCloneHelpers.h"
#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU127.h"
#include "game/UnkTU291.h"
#include "types.h"
#include <new>
struct UnkPooledChainedMap_b0252 {
    UnkChainedMap map;
    base::BlockPool pool;  // 0x48
    base::global::CRntVector<void*> entries;  // 0x88
};
static_assert(__builtin_offsetof(UnkPooledChainedMap_b0252, entries) == 0x88, "layout");

void fn_7100142798(UnkPooledChainedMap_b0252* self, u32 buckets, u32 nodes);

void fn_71001420d8(UnkPooledChainedMap_b0252* self) {
    new (&self->map) UnkChainedMap();
    new (&self->pool) base::BlockPool();
    fn_7100142798(self, 0x400, 0x4000);
    new (&self->entries) base::global::CRntVector<void*>(0xf);
    self->entries.Reserve(0x1000);
}

struct UnkTaggedSubObject127;
struct UnkTaggedSubArg;

// The render pool's objects, by their base.
using UnkPoolMap_b0252 = base::global::CRntDictionary<void*, void*>;

struct UnkDeletable_b0252 {
    void** vtable;
    void Refresh() { reinterpret_cast<void (*)(UnkDeletable_b0252*)>(vtable[0x90 / 8])(this); }
};

struct UnkResourceHolder_b0252 {
    u8 pad_0x0[8];
    u8 field_0x8;  // the map node, passed by address
    u8 pad_0x9[7];
    base::core::CAsset* resource;  // 0x10
    u8 pad_0x18[8];
    UnkDeletable_b0252 sub;  // 0x20
    u8 pad_0x28[0x98 - 0x28];
    base::core::CAsset* second;  // 0x98
};

static inline void Assign(base::core::CAsset** slot, base::core::CAsset* r) {
    if (*slot != r) {
        if (r)
            ++r->ref_count;
        if (base::core::CAsset* old = *slot) {
            if (--old->ref_count == 0)
                fn_710001737c(old);
        }
        *slot = r;
    }
}

void* fn_7100141f1c(UnkPoolMap_b0252* map, base::core::CAsset* resource, UnkResourceHolder_b0252** out, UnkTaggedSubArg* name) {
    UnkResourceHolder_b0252* object = static_cast<UnkResourceHolder_b0252*>(AllocateObject(0x218, 0x32));
    fn_710014333c(reinterpret_cast<UnkTaggedSubObject127*>(object), name);
    void* node = nullptr;
    if (object) {
        fn_710020d32c(reinterpret_cast<char*>(&object->sub));
        Assign(&object->resource, resource);
        node = &object->field_0x8;
        if (resource) {
            Assign(&object->second, resource);
            object->sub.Refresh();
        }
        map->InsertChecked(node, object);
    }
    if (out)
        *out = object;
    return node;
}
