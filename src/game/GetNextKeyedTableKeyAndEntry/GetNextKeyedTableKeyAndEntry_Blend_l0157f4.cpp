// Unit 23: walks a table of matrices with its cursor and sets each one to the blend of the matrices two other
// tables hold under the same key, where both have one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkKeyedEntry.h"
#include "base/math/Matrix44.h"
#include "game/UnkMatrixCursorTable.h"
#include "game/UnkTU54.h"
#include "types.h"

void fn_71000157f4(void* out, const void* a, const void* b, f32 t) {
    UnkMatrixCursorTable* table = static_cast<UnkMatrixCursorTable*>(out);
    const UnkMatrixCursorTable* from = static_cast<const UnkMatrixCursorTable*>(a);
    const UnkMatrixCursorTable* to = static_cast<const UnkMatrixCursorTable*>(b);

    table->cursor = table->values;
    u64 key;
    base::math::Matrix44* value;
    while (table->Next(&key, &value)) {
        const base::math::Matrix44* first = from->Get(key);
        const base::math::Matrix44* second = to->Get(key);
        if (first && second)
            base::math::CopyMatrix(value, fn_7100078834(reinterpret_cast<const UnkKeyedEntry*>(first), second, t));
    }
    table->cursor = table->End();
}
