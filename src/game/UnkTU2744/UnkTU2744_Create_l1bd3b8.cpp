// Unit 2744 (gui manager): the pool's creator for 0x160-byte tagged objects: the object is built, its
// sub-object at +0x18 prepared and, for a non-empty path, loaded (one that fails is destroyed and freed);
// the rest are added to the pool's chained hash set and returned, also through `out`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkTU135.h"
#include "types.h"

struct UnkTaggedObject135;
struct UnkWidgetArg;
struct UnkTaggedObject;
struct UnkFrameHolder;
struct UnkGuiSubObject_l1bd3b8;

void fn_71001478bc(UnkTaggedObject135* self, UnkWidgetArg* arg);
void fn_71001bcd94(UnkGuiSubObject_l1bd3b8* sub);
bool fn_71011bd500(UnkFrameHolder* self, const base::global::CFilePathStrId& path);

struct UnkGuiObject_l1bd3b8 {
    u8 pad_0x0[0x18];
    u8 sub[0x148];  // 0x18
};
static_assert(sizeof(UnkGuiObject_l1bd3b8) == 0x160, "UnkGuiObject_l1bd3b8 layout");

using UnkGuiObjectSet_l1bd3b8 = base::global::CRntDictionary<u64, u64>;

UnkGuiObject_l1bd3b8* fn_71011bd3b8(void* pool, const base::global::CFilePathStrId* path, UnkGuiObject_l1bd3b8** out,
                                    UnkWidgetArg* arg) {
    UnkGuiObjectSet_l1bd3b8* set = static_cast<UnkGuiObjectSet_l1bd3b8*>(pool);
    auto* object = static_cast<UnkGuiObject_l1bd3b8*>(AllocateObject(sizeof(UnkGuiObject_l1bd3b8), 0x38));
    fn_71001478bc(reinterpret_cast<UnkTaggedObject135*>(object), arg);
    UnkGuiObject_l1bd3b8* result = nullptr;
    if (object) {
        fn_71001bcd94(reinterpret_cast<UnkGuiSubObject_l1bd3b8*>(object->sub));
        if (path->data != &g_file_path_pool->empty && !fn_71011bd500(reinterpret_cast<UnkFrameHolder*>(object), *path)) {
            fn_7100147900(reinterpret_cast<UnkTaggedObject*>(object));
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
