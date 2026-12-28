// Unit 2744 (gui manager): loads the object for a file path unless the path is already in the cache: the
// render manager's pool creates it, it goes on layer 0 and is kept in the cache under the path. Null when the
// path was already there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkWidgetArg;
struct UnkGuiObject_l1bd3b8;
UnkGuiObject_l1bd3b8* fn_71011bd3b8(void* pool, const base::global::CFilePathStrId* path, UnkGuiObject_l1bd3b8** out,
                                    UnkWidgetArg* arg);

using UnkGuiObjectMap_l1b8470 = base::global::CRntDictionary<CFilePathStrId, UnkGuiObject_l1bd3b8*>;

struct UnkGuiPathCache;

struct UnkGuiPathCache_l1b8470 {
    u8 pad_0x0[0xf8];
    UnkGuiObjectMap_l1b8470 map;  // 0xf8
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void* fn_71011b8470(UnkGuiPathCache* cache, const CFilePathStrId* key) {
    auto* self = reinterpret_cast<UnkGuiPathCache_l1b8470*>(cache);
    if (self->map.FindNode(*key))
        return nullptr;
    UnkRenderManager* render = g_unk_7101d47300;
    UnkGuiObject_l1bd3b8* created = nullptr;
    fn_71011bd3b8(render->field_0x218, key, &created,
                  reinterpret_cast<UnkWidgetArg*>(&base::global::CStrId::Empty()));
    fn_7100219ae0(render, reinterpret_cast<UnkSceneNode*>(created), 0);
    UnkGuiObject_l1bd3b8* object = created;
    if (object)
        self->map.Insert(*key, object);
    return object;
}
