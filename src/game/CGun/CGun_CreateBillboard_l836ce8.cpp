// CGun's unit: the pool's creator for billboard objects loaded from a file path; one that fails to load is
// destroyed and freed, the rest are added to the pool's chained hash set and returned (also through `out`).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkTU126.h"
#include "game/UnkTU243.h"
#include "types.h"

struct UnkTaggedWidgetObject;
struct UnkWidgetArg;
struct UnkTaggedObject;
struct UnkBillboard;
struct UnkResHolder2;
bool fn_7100836e30(UnkResHolder2* self, const base::global::CFilePathStrId& path);

struct UnkBillboardObject_l836ce8 {
    u8 pad_0x0[0x120];
    UnkBillboard* billboard;  // 0x120
    u8 pad_0x128[0x8];
};
static_assert(sizeof(UnkBillboardObject_l836ce8) == 0x130, "UnkBillboardObject_l836ce8 layout");

using UnkBillboardSet_l836ce8 = base::global::CRntDictionary<u64, u64>;

struct UnkGunTextureSet_ovb0049;
struct UnkGunBillboardItem_ovb0049;

UnkGunBillboardItem_ovb0049* fn_7100836ce8(UnkGunTextureSet_ovb0049* self, const void* pathArg,
                                           UnkGunBillboardItem_ovb0049** out, const void* argPtr) {
    auto* set = reinterpret_cast<UnkBillboardSet_l836ce8*>(self);
    auto* path = static_cast<const base::global::CFilePathStrId*>(pathArg);
    auto* arg = const_cast<UnkWidgetArg*>(static_cast<const UnkWidgetArg*>(argPtr));
    auto* object = static_cast<UnkBillboardObject_l836ce8*>(AllocateObject(sizeof(UnkBillboardObject_l836ce8), 0x38));
    fn_71001431ec(reinterpret_cast<UnkTaggedWidgetObject*>(object), arg);
    UnkGunBillboardItem_ovb0049* result = nullptr;
    if (object) {
        fn_71001b4de8(object->billboard);
        if (path->data != &g_file_path_pool->empty && !fn_7100836e30(reinterpret_cast<UnkResHolder2*>(object), *path)) {
            fn_7100143244(reinterpret_cast<UnkTaggedObject*>(object));
            operator delete(object);
            return nullptr;
        }
        set->Insert((u64)object, (u64)object);
        result = reinterpret_cast<UnkGunBillboardItem_ovb0049*>(object);
    }
    if (out)
        *out = reinterpret_cast<UnkGunBillboardItem_ovb0049*>(object);
    return result;
}
