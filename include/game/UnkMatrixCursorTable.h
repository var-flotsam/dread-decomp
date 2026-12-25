#pragma once

// Unit 23's table of matrices by key, with a cursor that steps over its entries.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkMatrixCursorTable {
    u8 pad_0x0[8];
    base::math::Matrix44* values;  // 0x8
    u64* keys;                     // 0x10
    u32 count;                     // 0x18
    u8 pad_0x1c[0x14];
    base::math::Matrix44* cursor;  // 0x30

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

    // Steps the cursor: the key and the matrix it was at, or false at the end.
    bool Next(u64* key, base::math::Matrix44** value) {
        const base::math::Matrix44* end = End();
        if (cursor == end)
            return false;
        u32 index = static_cast<u32>(cursor - values);
        *key = keys[index];
        *value = cursor;
        ++cursor;
        return true;
    }
};
static_assert(__builtin_offsetof(UnkMatrixCursorTable, cursor) == 0x30, "layout");
