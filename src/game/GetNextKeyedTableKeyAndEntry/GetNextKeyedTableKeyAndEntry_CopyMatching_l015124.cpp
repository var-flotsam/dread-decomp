// Unit 23: for every key of a table of matrices, copies the matrix another table holds under the same key,
// where it has one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkMatrixTable_l015124 {
    u8 pad_0x0[8];
    base::math::Matrix44* values;  // 0x8
    u64* keys;                     // 0x10
    u32 count;                     // 0x18

    base::math::Matrix44* End() const { return values + count; }

    // The matrix held under `key`, or End().
    base::math::Matrix44* Find(u64 key) const {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return End();
    }

    // The matrix held under `key`, or null.
    base::math::Matrix44* Get(u64 key) const {
        base::math::Matrix44* p = Find(key);
        return p == End() ? nullptr : p;
    }
};

void fn_7100015124(void* self, const void* other) {
    UnkMatrixTable_l015124* dst = static_cast<UnkMatrixTable_l015124*>(self);
    const UnkMatrixTable_l015124* src = static_cast<const UnkMatrixTable_l015124*>(other);
    for (u32 i = 0; i < dst->count; ++i) {
        if (base::math::Matrix44* found = src->Get(dst->keys[i]))
            base::math::CopyMatrix(&dst->values[i], *found);
    }
}
