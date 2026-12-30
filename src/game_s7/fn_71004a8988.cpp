// Copies of fn_71005d9dec (src/game/CAcidBlobsLaunchPattern/fn_71005d9dec.cpp), which the binary
// repeats at other addresses: fn_71004a8988, fn_71004be4e0, fn_71004be9a0, fn_71005da2ac, fn_71004a84c8,
// fn_7100d43390, fn_71005e306c, fn_71005e352c and fn_71005ee558.
// Equality of two reflected values holding an id and a list of 64-bit ids, each member inline or
// (state 2) through a pointer, used as a type descriptor's compare.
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

bool fn_71004a8988(const void* a, const void* b) {
    return Equal(a, b);
}

bool fn_71004be4e0(const void* a, const void* b) {
    return Equal(a, b);
}

bool fn_71004be9a0(const void* a, const void* b) {
    return Equal(a, b);
}

bool fn_71005da2ac(const void* a, const void* b) {
    return Equal(a, b);
}

// An identical copy (fn_71004a84c8).
bool fn_71004a84c8(const void* a, const void* b) {
    return Equal(a, b);
}

// The same code as fn_71004a84c8, at another address.
bool fn_7100d43390(const void* a, const void* b) {
    return Equal(a, b);
}

bool fn_71005e306c(const void* a, const void* b) {
    return Equal(a, b);
}

bool fn_71005e352c(const void* a, const void* b) {
    return Equal(a, b);
}

bool fn_71005ee558(const void* a, const void* b) {
    return Equal(a, b);
}

