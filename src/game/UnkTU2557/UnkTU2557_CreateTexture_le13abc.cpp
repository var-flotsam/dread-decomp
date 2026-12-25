// Unit 2557: the pool's creator for 0x158-byte tagged widget objects loaded from a file path; one that fails to
// load is destroyed and freed, the rest are added to the pool's chained hash set and returned (also through `out`).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkFadeTarget.h"
#include "game/UnkTU136.h"
#include "game/UnkTU2557.h"
#include "types.h"

struct UnkTaggedWidgetObject;
struct UnkWidgetArg;
struct UnkTaggedObject;
void fn_7100147b0c(UnkTaggedWidgetObject* self, UnkWidgetArg* arg);
void fn_71001c3438(void* p);
bool fn_7100e13c10(UnkResHolder2* self, const base::global::CFilePathStrId& path);

// The pool's set of loaded objects, keyed by object address.
using UnkTexSet_le13abc = base::global::CRntDictionary<u64, u64>;

UnkFadeTarget* fn_7100e13abc(UnkRenderPool* pool, const base::global::CFilePathStrId* path, UnkFadeTarget** out,
                             const base::global::CStrId* name) {
    auto* set = reinterpret_cast<UnkTexSet_le13abc*>(pool);
    auto* arg = reinterpret_cast<UnkWidgetArg*>(const_cast<base::global::CStrId*>(name));
    UnkFadeTarget* object = static_cast<UnkFadeTarget*>(AllocateObject(sizeof(UnkFadeTarget), 0x38));
    fn_7100147b0c(reinterpret_cast<UnkTaggedWidgetObject*>(object), arg);
    UnkFadeTarget* result = nullptr;
    if (object) {
        fn_71001c3438(object->field_0x120);
        if (path->data != &g_file_path_pool->empty && !fn_7100e13c10(reinterpret_cast<UnkResHolder2*>(object), *path)) {
            fn_7100147b5c(reinterpret_cast<UnkTaggedObject*>(object));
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
