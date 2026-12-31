// Unit 23: appends a (key, 4x4 matrix) pair to a keyed array, growing it by its step when full,
// and returns the last matrix.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/math/Matrix44.h"
#include "game/UnkWordRecord_0x40.h"
#include "types.h"

using UnkMatricesByKey = base::global::CRntSmallDictionary<u64, base::math::Matrix44>;
using UnkRecordsByKeyStore = base::global::CRntSmallDictionary<u64, UnkWordRecord_0x40>;

void fn_7100015378(UnkRecordsByKeyStore* self, u32 capacity);

base::math::Matrix44& fn_7100015b6c(UnkMatricesByKey* self, const u64& key, const base::math::Matrix44& value) {
    if (self->count == self->capacity)
        fn_7100015378(reinterpret_cast<UnkRecordsByKeyStore*>(self), self->count + self->step);
    new (&self->keys[self->count]) u64(key);
    base::math::CopyMatrix(&self->values[self->count], value);
    ++self->count;
    return self->count ? self->End()[-1] : *self->values;
}
