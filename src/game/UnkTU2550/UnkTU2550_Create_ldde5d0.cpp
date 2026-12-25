// Unit 2550: the pool's creator for tagged widget objects: a 0x130-byte object whose node is prepared and, for a
// non-empty path, loaded from it (one that fails is destroyed and freed); the rest are added to the pool's
// chained hash set and returned, also through `out` when given.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU118.h"
#include "game/UnkTU2550.h"
#include "types.h"

struct UnkTaggedWidgetObject;
struct UnkWidgetArg;
struct UnkTaggedObject;
struct UnkOwner118;
void fn_7100141aac(UnkTaggedWidgetObject* self, UnkWidgetArg* arg);
char* fn_71001f4260(char* p0);
bool fn_7100141b64(UnkOwner118* self, const base::global::CFilePathStrId* path);

// The object: the scene node's header, then the widget's node.
struct UnkWidgetObject_ldde5d0 : UnkSceneNode {
    u8 node[0x118];  // 0x18
};
static_assert(sizeof(UnkWidgetObject_ldde5d0) == 0x130, "UnkWidgetObject_ldde5d0 layout");

// The render manager's pool (game/UnkRenderManager.h's UnkRenderPool) as far as this file uses it: a chained
// hash set of the objects, each its own value (as src/base/spatial/UnkModelInstanceSet.cpp reads it).
using UnkWidgetSet_ldde5d0 = base::global::CRntDictionary<u64, u64>;

UnkSceneNode* fn_7100dde5d0(UnkRenderPool* pool, const base::global::CFilePathStrId* path, UnkSceneNode** out,
                            const base::global::CStrId* name) {
    UnkWidgetSet_ldde5d0* set = reinterpret_cast<UnkWidgetSet_ldde5d0*>(pool);
    auto* object = static_cast<UnkWidgetObject_ldde5d0*>(AllocateObject(sizeof(UnkWidgetObject_ldde5d0), 0x38));
    // The widget's constructor takes the object's name.
    fn_7100141aac(reinterpret_cast<UnkTaggedWidgetObject*>(object),
                  reinterpret_cast<UnkWidgetArg*>(const_cast<base::global::CStrId*>(name)));
    UnkWidgetObject_ldde5d0* result = nullptr;
    if (object) {
        fn_71001f4260(reinterpret_cast<char*>(object->node));
        if (path->data != &g_file_path_pool->empty && !fn_7100141b64(reinterpret_cast<UnkOwner118*>(object), path)) {
            fn_7100141b04(reinterpret_cast<UnkTaggedObject*>(object));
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
