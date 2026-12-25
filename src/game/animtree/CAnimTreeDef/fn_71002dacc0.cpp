// Constructor of a pair of string ids, both the empty string (creating the pool first when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkIdPair_2dacc0 {
    StringPoolEntry* field_0x0;
    StringPoolEntry* field_0x8;
};

void fn_71002dacc0(UnkIdPair_2dacc0* self) {
    self->field_0x0 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x0 = &g_string_pool->empty;
    self->field_0x8 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x8 = &g_string_pool->empty;
}
