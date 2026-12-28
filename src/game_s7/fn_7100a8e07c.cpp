// Two more copies of fn_71002dacc0 (src/game_s2/): the constructor of a pair of string ids, both
// the empty string (creating the pool first when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkIdPair_7100a8e07c.h"
#include "game/UnkTU1600.h"
#include "types.h"

using base::global::StringPoolEntry;

static inline void Construct_7100a8e07c(UnkIdPair_7100a8e07c* self) {
    self->field_0x0 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x0 = &g_string_pool->empty;
    self->field_0x8 = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->field_0x8 = &g_string_pool->empty;
}

void fn_7100a8e07c(UnkIdPair_7100a8e07c* self) {
    Construct_7100a8e07c(self);
}

void fn_7100ef1970(UnkIdPair_7100a8e07c* self) {
    Construct_7100a8e07c(self);
}
