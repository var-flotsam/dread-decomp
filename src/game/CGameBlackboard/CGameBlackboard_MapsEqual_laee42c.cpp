// CGameBlackboard unit: equality of a small dictionary of string ids to dictionaries of string ids to floats.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

using UnkFloatMap_laee42c = base::global::CRntSmallDictionary<base::global::CStrId, f32>;
using UnkFloatMaps_laee42c = base::global::CRntSmallDictionary<base::global::CStrId, UnkFloatMap_laee42c>;

bool fn_7100aee42c(const UnkFloatMaps_laee42c* self, const UnkFloatMaps_laee42c* other) {
    return *self == *other;
}
