#pragma once

// A small dictionary of string ids to arrays of u64, and its equality: the same keys with equal arrays.
// The equality is compiled into CNavMeshItemComponent's unit (fn_71009c3d44) and unit 2563's
// (fn_7100e5d6c0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using UnkNavElemVector_ovb0100 = base::global::CRntVector<u64>;

using UnkNavElemMap_ovb0100 = base::global::CRntSmallDictionary<base::global::CStrId, UnkNavElemVector_ovb0100>;

// The map's find as the equality inlines it: a 64-bit index truncated to 32 bits, the arrays read
// once (the shared Find, with a 32-bit index, comes out in other registers).
static inline const UnkNavElemVector_ovb0100* FindWide(const UnkNavElemMap_ovb0100* self, const base::global::CStrId& key) {
    const UnkNavElemVector_ovb0100* v = self->values;
    const base::global::CStrId* k = self->keys;
    for (u64 i = 0; i < self->count; ++i) {
        if (k[i] == key)
            return &v[(u32)i];
    }
    return &v[self->count];
}

static inline bool ElemVectorsEqual(const UnkNavElemVector_ovb0100& a, const UnkNavElemVector_ovb0100& b) {
    if (b.count != a.count)
        return false;
    for (u64 i = 0, n = b.count; i < n; ++i) {
        if (a.data[i] != b.data[i])
            return false;
    }
    return true;
}

// Equal when both have the same keys with equal arrays.
static inline bool ElemMapsEqual(const UnkNavElemMap_ovb0100* self, const UnkNavElemMap_ovb0100* other) {
    if (self->count != other->count)
        return false;
    for (u32 i = 0; i < self->count; ++i) {
        const UnkNavElemVector_ovb0100* v = FindWide(other, self->keys[i]);
        if (v == &other->values[other->count])
            return false;
        if (!ElemVectorsEqual(self->values[i], *v))
            return false;
    }
    return true;
}
