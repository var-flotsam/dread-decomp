// Equality of two reflected values holding an id and a list of 64-bit ids, each member inline or
// (state 2) through a pointer. Used as a type descriptor's compare (fn_71004a84c8, in
// class_descriptors_00.cpp, matched by hand stream 2); these are its two identical copies for
// other types.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::global::CRntVector;

static inline bool Equal(const void* a_, const void* b_) {
    auto* a = static_cast<const base::UnkIterValue<CRntVector<u64>>*>(a_);
    auto* b = static_cast<const base::UnkIterValue<CRntVector<u64>>*>(b_);
    if (a->Index() != b->Index())
        return false;
    const CRntVector<u64>& x = a->Element();
    const CRntVector<u64>& y = b->Element();
    if (x.count != y.count)
        return false;
    for (u64 i = 0; i < x.count; i++)
        if (y.data[i] != x.data[i])
            return false;
    return true;
}

bool fn_71005d9dec(const void* a, const void* b) {
    return Equal(a, b);
}

bool fn_71005ee098(const void* a, const void* b) {
    return Equal(a, b);
}
