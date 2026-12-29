// CActor's unit (tools/tu_map.py unit 341): the move assignment (reflection slot 0x50 of
// class_descriptors_00.cpp) of a cached iterator value (base::UnkIterValue, base/UnkCollectionIter.h)
// over an array of owning pointers (CActor_OwnerArrayIter_b49.cpp's element): the index is copied and
// the owned object taken over; the object replaced is told first (vf_0x90) and then deleted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "game/UnkOwnedObject_l243c24.h"
#include "types.h"

struct UnkActorOwner_b59 {
    UnkOwnedObject_l243c24* ptr;

    UnkActorOwner_b59& operator=(UnkActorOwner_b59&& other) {
        UnkOwnedObject_l243c24* p = other.ptr;
        other.ptr = nullptr;
        UnkOwnedObject_l243c24* old = ptr;
        ptr = p;
        if (old) {
            old->vf_0x90();
            old->vf_0x10();
        }
        return *this;
    }
};

using UnkActorOwnerIterValue_b59 = base::UnkIterValue<UnkActorOwner_b59>;

__attribute__((flatten)) void* fn_7100243450(void* dst, const void* src) {
    return &(*static_cast<UnkActorOwnerIterValue_b59*>(dst) =
                 static_cast<UnkActorOwnerIterValue_b59&&>(*static_cast<UnkActorOwnerIterValue_b59*>(const_cast<void*>(src))));
}
