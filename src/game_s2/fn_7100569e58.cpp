// Constructor of a record that starts with a 4x4 identity matrix (floats 0, 5, 10 and 15 are one)
// followed by a string id left as the empty string.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkMatrixRecord {
    f32 m00;
    f32 m01, m02, m03;
    f32 m10, m11, m12, m13;
    f32 m20, m21, m22, m23;
    f32 m30, m31, m32, m33;
    StringPoolEntry* field_0x40;

    UnkMatrixRecord() {
        m21 = 0.0f;
        m22 = 1.0f;
        m01 = 0.0f;
        m02 = 0.0f;
        m03 = 0.0f;
        m10 = 0.0f;
        m13 = 0.0f;
        m20 = 0.0f;
        m23 = 0.0f;
        m30 = 0.0f;
        m31 = 0.0f;
        m32 = 0.0f;
        m11 = 1.0f;
        m12 = 0.0f;
        m33 = 1.0f;
        m00 = 1.0f;
        field_0x40 = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        field_0x40 = &g_string_pool->empty;
    }
};

// NON_MATCHING(minor): the zero words are stored in ascending instead of descending offset order
void fn_7100569e58(UnkMatrixRecord* self) {
    new (self) UnkMatrixRecord();
}
