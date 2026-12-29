// Unit 364 of tools/tu_map.py: clears every side of every cell (fn_7100288634 for each cell index
// and side) and then applies the entries of an array of cell/side pairs (fn_7100288320), as the
// neighbouring fn_7100288904 and fn_71002885e8 do for one array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkArray_0x4.h"
#include "game/UnkTU364.h"
#include "types.h"

struct UnkArray_0x4_7100288950;

// The per-cell lists: their count is the cell's side count.
struct UnkGenerator_7100288950 {
    base::global::CRntVector<UnkOwnedList> cells;
};

void fn_7100288950(UnkGenerator_7100288950* self, const UnkArray_0x4_7100288950* array) {
    const UnkArray_0x4* entries = reinterpret_cast<const UnkArray_0x4*>(array);
    for (u16 i = 0; i < self->cells.count; ++i) {
        for (u8 j = 0; j < GetOrGrowOwnedListAt(&self->cells, i)->count; ++j)
            fn_7100288634(self, i, j);
    }
    for (const UnkEntry_0x4 *it = entries->data, *end = it + entries->count; it != end; ++it)
        fn_7100288320(self, it->field_0x0, it->field_0x2);
}
