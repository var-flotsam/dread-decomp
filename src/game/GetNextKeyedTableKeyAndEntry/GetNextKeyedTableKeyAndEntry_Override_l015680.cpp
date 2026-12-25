// Unit 23: walks a table of matrices with its cursor and copies each one over the matrix another table holds
// under the same key; a source whose last element isn't 1 leaves the target's last column as it was, with 1 at
// its end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkMatrixCursorTable.h"
#include "types.h"

void fn_7100015680(UnkMatrixCursorTable* target, UnkMatrixCursorTable* source) {
    source->cursor = source->values;
    u64 key;
    base::math::Matrix44* value;
    while (source->Next(&key, &value)) {
        base::math::Matrix44* found = target->Get(key);
        if (!found)
            continue;
        f32 x = found->m[3];
        f32 y = found->m[7];
        f32 z = found->m[11];
        base::math::CopyMatrix(found, *value);
        if (value->m[15] != 1.0f) {
            found->m[15] = 1.0f;
            found->m[3] = x;
            found->m[7] = y;
            found->m[11] = z;
        }
    }
    source->cursor = source->End();
}
