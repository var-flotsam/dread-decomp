// CGameBlackboard unit: equality of a small dictionary of string ids to dictionaries of string ids to floats.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

using UnkFloatMap_laee42c = base::global::CRntSmallDictionary<base::global::CStrId, f32>;
using UnkFloatMaps_laee42c = base::global::CRntSmallDictionary<base::global::CStrId, UnkFloatMap_laee42c>;

bool fn_7100aee42c(const UnkFloatMaps_laee42c* self, const UnkFloatMaps_laee42c* other) {
    return *self == *other;
}
