// Copies of fn_71002885e8 (src/flag_id/fn_71002885e8.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_7100288904.
// Calls a handler for every 4-byte entry of an array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkArray_0x4.h"
#include "game/UnkEntry_0x4.h"
#include "game/UnkTU364.h"
#include "types.h"

void fn_7100288904(void* self, const UnkArray_0x4* entries) {
    for (const UnkEntry_0x4 *it = entries->data, *end = it + entries->count; it != end; ++it)
        fn_7100288634(self, it->field_0x0, it->field_0x2);
}
