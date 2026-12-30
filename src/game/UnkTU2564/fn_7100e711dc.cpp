// Unit 2564 (CMinimapDef hint): appends a string-id keyed 0x18-byte record to a keyed array, growing it when full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkIdWords4_e711dc.h"
#include "game/UnkTU2564.h"
#include "types.h"

using base::global::CStrId;

struct UnkKeyedRecords_e711dc {
    UnkIdWords4_e711dc* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
};

void fn_7100e711dc(UnkKeyedRecords_e711dc* self, const CStrId* key, const UnkIdWords4_e711dc* entry) {
    if (self->count == self->capacity)
        fn_7100e71984(reinterpret_cast<base::global::CRntSmallDictionary<CStrId, UnkIdWords4>*>(self), self->step + self->count);
    new (&self->keys[self->count]) CStrId(*key);
    new (&self->values[self->count]) UnkIdWords4_e711dc(*entry);
    ++self->count;
}
