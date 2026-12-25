// CActorComponent's unit: the object of the first counted handle in the list whose object's name has the
// hash `key` points to, or null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include "game/CActorComponent.h"
#include "game/UnkGameManager.h"
#include "game_s2/UnkRefPtr.h"
#include "../../game_s7/UnkIter.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkName_l24e2e8 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkNamedObject_l24e2e8 : ReflectedObject {
    u8 pad_0x8[0x10];
    UnkName_l24e2e8* name;  // 0x18
};

struct UnkHandle_l24e2e8 : UnkRefObject {
    UnkNamedObject_l24e2e8* object;  // 0x10
};

ReflectedObject* fn_710024e2e8(UnkGameManagerIdList* list, void* key) {
    UnkIter<UnkRefPtr> begin{reinterpret_cast<UnkRefPtr*>(list->data)};
    UnkIter<UnkRefPtr> it = std::find_if(begin, begin + list->count, [key](UnkRefPtr ref) {
        return static_cast<UnkHandle_l24e2e8*>(ref.ptr)->object->name->hash == *static_cast<const u64*>(key);
    });
    if (!(it == UnkIter<UnkRefPtr>{reinterpret_cast<UnkRefPtr*>(list->data) + list->count}) && it.p->ptr)
        return static_cast<UnkHandle_l24e2e8*>(it.p->ptr)->object;
    return nullptr;
}
