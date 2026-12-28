// Calls a handler for every 4-byte entry of an array (and fn_71002882d0 tests a flag of the rows).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkArray_0x4.h"
#include "game/UnkEntry_0x4.h"
#include "game/UnkTU364.h"
#include "types.h"

void fn_71002885e8(void* self, const UnkArray_0x4* entries) {
    for (const UnkEntry_0x4 *it = entries->data, *end = it + entries->count; it != end; ++it)
        fn_7100288320(self, it->field_0x0, it->field_0x2);
}

// The flags behind those entries: a row of bytes per first id (an array of arrays). Whether the flag
// at (`row`, `column`) is set; false outside the rows or the row.
struct UnkFlagRows {
    base::global::CRntVector<base::global::CRntVector<u8>> rows;
};

bool fn_71002882d0(UnkFlagRows* self, u16 row, u8 column) {
    if (row < self->rows.count && column < self->rows.data[row].count)
        return self->rows.data[row].data[column] != 0;
    return false;
}
