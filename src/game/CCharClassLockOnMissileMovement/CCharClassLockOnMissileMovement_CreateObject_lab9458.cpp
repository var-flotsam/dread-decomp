// CCharClassLockOnMissileMovement unit: creates a 0x2a0-byte scene object, hands it the resource (also to
// its node, which is then updated) and enters it in the owner's chained hash map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkTU116.h"
#include "types.h"

using base::global::CStrId;

struct UnkSceneNode_lab9458 {
    void** vtable;
    void Refresh() { reinterpret_cast<void (*)(UnkSceneNode_lab9458*)>(vtable[0x90 / 8])(this); }
};

struct UnkResRef_lab9458 {
    base::core::CAsset* ptr;

    void Set(base::core::CAsset* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
    }
};

struct UnkSceneObject_lab9458 {
    void* vtable;
    u8 field_0x8;  // the map key is its address
    u8 pad_0x9[7];
    UnkResRef_lab9458 resource;  // 0x10
    u8 pad_0x18[0x10];
    UnkSceneNode_lab9458 node;  // 0x28
    u8 pad_0x30[0x70];
    UnkResRef_lab9458 resource2;  // 0xa0
    u8 pad_0xa8[0x1f8];
};
static_assert(sizeof(UnkSceneObject_lab9458) == 0x2a0, "layout");
static_assert(__builtin_offsetof(UnkSceneObject_lab9458, resource2) == 0xa0, "layout");

struct UnkTaggedObject116_ovb0168;

using UnkSceneMap_lab9458 = base::global::CRntDictionary<u8*, UnkSceneObject_lab9458*>;

u8* fn_7100ab9458(UnkSceneMap_lab9458* map, base::core::CAsset* resource, UnkSceneObject_lab9458** out,
                  const CStrId* name) {
    auto* obj = static_cast<UnkSceneObject_lab9458*>(AllocateObject(sizeof(UnkSceneObject_lab9458), 0x38));
    fn_7100140bbc(reinterpret_cast<UnkTaggedObject116_ovb0168*>(obj), name);
    u8* key = nullptr;
    if (obj) {
        obj->resource.Set(resource);
        key = &obj->field_0x8;
        if (resource) {
            UnkSceneNode_lab9458* node = &obj->node;
            obj->resource2.Set(resource);
            node->Refresh();
        }
        map->Insert(key, obj);
    }
    if (out)
        *out = obj;
    return key;
}
