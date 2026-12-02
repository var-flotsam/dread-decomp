// Unit 2564 (CMinimapDef hint): appends a string-id keyed 0x18-byte record to a keyed array, growing it when full.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdWords4_e711dc {
    CStrId id;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;

    UnkIdWords4_e711dc(const UnkIdWords4_e711dc& o)
        : id(o.id), field_0x8(o.field_0x8), field_0xc(o.field_0xc), field_0x10(o.field_0x10),
          field_0x14(o.field_0x14) {}
};

struct UnkKeyedRecords_e711dc {
    UnkIdWords4_e711dc* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
};

struct UnkIdWords4;
void fn_7100e71984(base::global::CRntSmallDictionary<CStrId, UnkIdWords4>* self, u32 capacity);

void fn_7100e711dc(UnkKeyedRecords_e711dc* self, const CStrId* key, const UnkIdWords4_e711dc* entry) {
    if (self->count == self->capacity)
        fn_7100e71984(reinterpret_cast<base::global::CRntSmallDictionary<CStrId, UnkIdWords4>*>(self), self->step + self->count);
    new (&self->keys[self->count]) CStrId(*key);
    new (&self->values[self->count]) UnkIdWords4_e711dc(*entry);
    ++self->count;
}
