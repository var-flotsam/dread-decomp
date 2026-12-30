// Unit 2612 of tools/tu_map.py (no name hint): the construct slot of a reflected array of nine string ids
// (0x48 bytes): each id starts empty, creating the pool first when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkStrIdArray_7100fa4b64.h"

using base::global::CStrId;

// An empty id, creating the pool first when there is none.
static inline void MakeEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

struct UnkStrIds_lfb1334;

void fn_7100fb1334(UnkStrIds_lfb1334* ids) {
    auto* self = reinterpret_cast<UnkStrIdArray_7100fa4b64*>(ids);
    MakeEmpty(&self->field_0x0);
    MakeEmpty(&self->field_0x8);
    MakeEmpty(&self->field_0x10);
    MakeEmpty(&self->field_0x18);
    MakeEmpty(&self->field_0x20);
    MakeEmpty(&self->field_0x28);
    MakeEmpty(&self->field_0x30);
    MakeEmpty(&self->field_0x38);
    MakeEmpty(&self->field_0x40);
}
