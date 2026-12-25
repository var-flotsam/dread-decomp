// Unit 2200 (hint CCutSceneDef): the constructor of the 0x40-byte take record: empty string ids and an empty
// path id; the plain values are left unset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkElem40_b42a3.h"
#include "game/UnkTU2200.h"
#include "types.h"

#include <new>

using base::global::CFilePathStrId;
using base::global::CStrId;

// An empty id, creating the pool first when there is none.
static inline void MakeEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

void fn_7100c9115c(UnkElem40_b42a3* self) {
    MakeEmpty(&self->field_0x0);
    new (&self->field_0x10) CFilePathStrId();
    MakeEmpty(&self->field_0x18);
    MakeEmpty(&self->field_0x20);
    MakeEmpty(&self->field_0x28);
}
