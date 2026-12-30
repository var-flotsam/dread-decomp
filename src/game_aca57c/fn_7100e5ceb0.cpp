// A pair's move constructor and its constructor from a moved key and a vector: the string id
// key is taken over (the source is left holding the empty id) and the vector of string ids is
// copied (base::UnkStrIdVec). Also the equality of iterator values over such entries, and over a
// vector of vectors of colliders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneRecords.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkIdVecEntry.h"
#include "types.h"

namespace game::logic::collision {
class CCollider;
}

using base::global::CStrId;
using base::global::StringPoolEntry;
using game::logic::collision::CCollider;

void fn_7100e5ceb0(UnkIdVecEntry* self, UnkIdVecEntry* other) {
    new (self) UnkIdVecEntry(static_cast<UnkIdVecEntry&&>(*other));
}
void fn_7100e5cfd0(UnkIdVecEntry* self, UnkMovedStrId* key, const base::UnkStrIdVec* ids) {
    new (self) UnkIdVecEntry(static_cast<UnkMovedStrId&&>(*key), *ids);
}

// Equality of two iterator values (base::UnkIterValue's layout, the state at 0x30), as a type
// descriptor's compare: the keys and then the elements of the two vectors, by identity.
static inline bool Same(const CStrId& a, const CStrId& b) { return a.data == b.data; }
static inline bool Same(const UnkMovedStrId& a, const UnkMovedStrId& b) { return a.data == b.data; }
static inline bool Same(u32 a, u32 b) { return a == b; }
static inline bool Same(const CCollider* a, const CCollider* b) { return a == b; }

template <class Vector, class Key>
static inline bool Equal(const void* a_, const void* b_) {
    auto* a = static_cast<const base::UnkIterValue<Vector, Key>*>(a_);
    auto* b = static_cast<const base::UnkIterValue<Vector, Key>*>(b_);
    if (!Same(a->Index(), b->Index()))
        return false;
    const Vector& x = a->Element();
    const Vector& y = b->Element();
    if (x.count != y.count)
        return false;
    for (u64 i = 0; i < x.count; ++i)
        if (!Same(y.data[i], x.data[i]))
            return false;
    return true;
}

// A vector of string ids keyed by a string id.
bool fn_7100e5c63c(const void* a, const void* b) { return Equal<base::UnkStrIdVec, UnkMovedStrId>(a, b); }
// An element of a vector of vectors of colliders.
bool fn_7100d42e94(const void* a, const void* b) {
    return Equal<base::global::CRntVector<CCollider*>, u32>(a, b);
}
