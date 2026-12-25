// Unit 23: copy assignment of a table of matrices by key: empties it, makes room for exactly the other's
// count, then copies the matrices and the keys.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/math/Matrix44.h"
#include "game/UnkWordRecord_0x40.h"
#include "types.h"

typedef u64 UnkAliasU64_b0252;
struct UnkKeyedValue_b0252;
using UnkKeyedVector_b0252 = base::global::CRntSmallDictionary<UnkAliasU64_b0252, UnkKeyedValue_b0252>;

// Shrinks both arrays to the count.
void fn_71000159e4(UnkKeyedVector_b0252* self);
using UnkRecordsByKeyStore = base::global::CRntSmallDictionary<u64, UnkWordRecord_0x40>;
void fn_7100015378(UnkRecordsByKeyStore* self, u32 capacity);

struct UnkMatricesByKey_l014f54 {
    base::math::Matrix44* values;  // 0x0
    u64* keys;                     // 0x8
    u32 count;                     // 0x10
    u32 capacity;                  // 0x14
};

UnkMatricesByKey_l014f54* fn_7100014f54(UnkMatricesByKey_l014f54* self, const UnkMatricesByKey_l014f54* other) {
    if (self != other) {
        self->count = 0;
        if (other->count != self->capacity) {
            fn_71000159e4(reinterpret_cast<UnkKeyedVector_b0252*>(self));
            fn_7100015378(reinterpret_cast<UnkRecordsByKeyStore*>(self), other->count);
        }
        self->count = other->count;
        for (u64 i = 0; i < self->count; ++i)
            base::math::CopyMatrix(&self->values[i], other->values[i]);
        self->count = other->count;
        for (u64 i = 0; i < self->count; ++i)
            self->keys[i] = other->keys[i];
    }
    return self;
}
