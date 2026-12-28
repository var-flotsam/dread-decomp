// CBillboardComponent's unit (tools/tu_map.py, unit 1152): the resource holder's load from a registered key
// (fn_710072a000), the part of UnkResHolderLoad (base/UnkResKey.h) after the key lookup, with the
// UnkResHolder2 layout: the resource the key names is kept in both holders and the notified object is told.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkResKey.h"
#include "base/global/CRntDictionary.h"
#include "game/UnkTU126.h"
#include "game/UnkTU243.h"
#include "types.h"

// A holder's assignment from a resource known to be there.
static inline void Assign(UnkResRef* dst, base::core::CAsset* p) {
    if (dst->ptr != p) {
        ++p->ref_count;
        base::core::CAsset* old = dst->ptr;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        dst->ptr = p;
    }
}

bool fn_710072a000(UnkResHolder2* self, const UnkResKey* key) {

    UnkResRef resource = fn_71000ead80(g_unk_7101d472f8, key, self->flag, nullptr);
    base::core::CAsset* p = resource.ptr;
    if (!p)
        return false;
    Assign(&self->first, p);
    UnkResHolderNotified* notified = self->Notified();
    Assign(&self->second, p);
    notified->vf_0x90();
    return true;
}

// fn_7100729eac: the pool's creator for billboards (like fn_710021d3d4 in
// src/base/spatial/UnkModelInstanceSet.cpp): a 0x130-byte tagged widget object (fn_71001431ec) whose billboard
// (+0x120) is prepared (fn_71001b4de8) and, for a key with a path, given the key's resource; one that fails to
// load is destroyed (fn_7100143244) and freed. The rest are added to the pool's chained hash set and returned,
// also through `out` when given.
struct UnkTaggedWidgetObject;
struct UnkWidgetArg;
struct UnkTaggedObject;
struct UnkBillboard;

struct UnkBillboardObject_ovb0113 {
    u8 pad_0x0[0x120];
    UnkBillboard* billboard;  // 0x120
    u8 pad_0x128[0x8];
};
static_assert(sizeof(UnkBillboardObject_ovb0113) == 0x130, "UnkBillboardObject_ovb0113 layout");

using UnkBillboardSet_ovb0113 = base::global::CRntDictionary<u64, u64>;

UnkBillboardObject_ovb0113* fn_7100729eac(UnkBillboardSet_ovb0113* set, const UnkResKey* key,
                                          UnkBillboardObject_ovb0113** out, UnkWidgetArg* arg) {
    auto* object = static_cast<UnkBillboardObject_ovb0113*>(AllocateObject(sizeof(UnkBillboardObject_ovb0113), 0x38));
    fn_71001431ec(reinterpret_cast<UnkTaggedWidgetObject*>(object), arg);
    UnkBillboardObject_ovb0113* result = nullptr;
    if (object) {
        fn_71001b4de8(object->billboard);
        if (key->path.data != &g_file_path_pool->empty &&
            !fn_710072a000(reinterpret_cast<UnkResHolder2*>(object), key)) {
            fn_7100143244(reinterpret_cast<UnkTaggedObject*>(object));
            operator delete(object);
            return nullptr;
        }
        set->Insert((u64)object, (u64)object);
        result = object;
    }
    if (out)
        *out = object;
    return result;
}
