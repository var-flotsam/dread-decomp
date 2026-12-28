// Move-assignment of a string id, as fn_7100ead030 (src/game/logic/collision/CCollider/fn_7100d3d424.cpp) does for an
// id with two values: unless assigning to itself, the old id is released and the other's taken
// (leaving the pool's empty string): in CFilePathStrId's pool (fn_710000cc44) or the default one
// (fn_710000ba0c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkReleasedStrIdT.h"
#include "types.h"

using namespace base::global;

using UnkReleasedStrId = UnkReleasedStrIdT<&g_string_pool>;
using UnkFilePathReleasedStrId = UnkReleasedStrIdT<&g_file_path_pool>;

template <class T>
static inline T* MoveAssign(T* self, T* other) {
    if (self != other) {
        self->~T();
        new (self) T(static_cast<T&&>(*other));
    }
    return self;
}

UnkFilePathReleasedStrId* fn_710000cc44(UnkFilePathReleasedStrId* self, UnkFilePathReleasedStrId* other) {
    return MoveAssign(self, other);
}

UnkReleasedStrId* fn_710000ba0c(UnkReleasedStrId* self, UnkReleasedStrId* other) { return MoveAssign(self, other); }
