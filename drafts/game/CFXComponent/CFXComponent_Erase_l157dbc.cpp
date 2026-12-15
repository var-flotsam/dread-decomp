// CFXComponent's unit: erases one entry from the component's parallel arrays (entries of 0x20 bytes, their
// string ids, a count) by moving the last entry and id into its place. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkFXListEntry_l157dbc {
    u64 field_0x0;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
};

struct UnkFXEntryList_l157dbc {
    UnkFXListEntry_l157dbc* values;  // 0x0
    CStrId* names;                   // 0x8
    u32 count;                       // 0x10
};

UnkFXListEntry_l157dbc* fn_7101157dbc(UnkFXEntryList_l157dbc* self, UnkFXListEntry_l157dbc* entry) {
    u32 index = static_cast<u32>(entry - self->values);
    self->names[index].Reset();
    if (self->count - 1 != index) {
        self->values[index] = self->values[self->count - 1];
        CStrId::MoveConstruct(&self->names[index], self->names[self->count - 1]);
        self->names[self->count - 1].Reset();
    }
    --self->count;
    return &self->values[index];
}
