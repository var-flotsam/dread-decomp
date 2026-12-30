// Unit 2564 (CMinimapDef hint): copy constructor of a keyed array of 0x18-byte id records.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkIdWords4_e711dc.h"
#include "game/UnkTU2564.h"
#include "types.h"

using base::global::CStrId;

struct UnkKeyedRecords_e71858 {
    UnkIdWords4_e711dc* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    void* allocator;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100e71858(UnkKeyedRecords_e71858* self, const UnkKeyedRecords_e71858* other) {
    self->keys = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->values = nullptr;
    self->step = other->step;
    self->flags = other->flags;
    self->allocator = other->allocator;
    // The keyed array's Reserve (game/UnkTU2564.h's view of the array).
    fn_7100e71984(reinterpret_cast<base::global::CRntSmallDictionary<CStrId, UnkIdWords4>*>(self), other->count);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->values[i]) UnkIdWords4_e711dc(other->values[i]);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->keys[i]) CStrId(other->keys[i]);
}
