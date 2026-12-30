// Unit 2200 (hint CCutSceneDef): the constructor of the 0xa0-byte record: empty string and path ids, an
// empty id array and an empty id map (step 10, flags 0xe) and a number of -1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkElemA0_b42a3.h"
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

void fn_7100c8d58c(UnkElemA0_b42a3* self) {
    MakeEmpty(&self->field_0x0);
    new (&self->field_0x8) CFilePathStrId();
    MakeEmpty(&self->field_0x10);
    MakeEmpty(&self->field_0x18);
    self->field_0x24 = 0;
    self->field_0x28.values = nullptr;
    self->field_0x28.keys = nullptr;
    self->field_0x28.count = 0;
    self->field_0x28.capacity = 0;
    self->field_0x28.step = 10;
    self->field_0x28.flags = 0xe;
    self->field_0x28.allocator = GetDefaultAllocator();
    self->field_0x50 = -1;
    MakeEmpty(&self->field_0x58);
    MakeEmpty(&self->field_0x60);
    self->field_0x70.values = nullptr;
    self->field_0x70.keys = nullptr;
    self->field_0x70.count = 0;
    self->field_0x70.capacity = 0;
    self->field_0x70.step = 10;
    self->field_0x70.flags = 0xe;
    self->field_0x70.allocator = GetDefaultAllocator();
    new (&self->field_0x98) CFilePathStrId();
}
