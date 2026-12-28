// Builds a handle from a string id: stores a copy of the id and, unless it is empty, the
// object fn_7100ae09a4 looks up for it in a global registry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CPlaythrough.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU1645.h"

using base::global::CStrId;

void fn_7100ae986c(UnkStrIdHandle* self, const CStrId& id) {
    // The id's default constructor: the empty string of the pool, created if needed.
    self->id.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->id.data = &g_string_pool->empty;
    self->id = id;
    if (id.data == &g_string_pool->empty)
        self->field_0x8 = nullptr;
    else
        self->field_0x8 = fn_7100ae09a4(g_unk_71726ad550, id);
}
