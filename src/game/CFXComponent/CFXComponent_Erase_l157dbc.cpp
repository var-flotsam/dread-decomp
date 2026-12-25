// CFXComponent's unit: erases one entry from the component's parallel arrays (entries of 0x20 bytes, their
// string ids, a count) by moving the last entry and id into its place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CFXComponent.h"
#include "types.h"

using base::global::CStrId;

// The effect list as this function moves it: whole entries, and the ids they are kept under.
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

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkFXEffectEntry_l153c6c* fn_7101157dbc(UnkFXEffectList_l153c6c* list, UnkFXEffectEntry_l153c6c* erased) {
    UnkFXEntryList_l157dbc* self = reinterpret_cast<UnkFXEntryList_l157dbc*>(list);
    UnkFXListEntry_l157dbc* entry = reinterpret_cast<UnkFXListEntry_l157dbc*>(erased);
    u32 index = static_cast<u32>(entry - self->values);
    self->names[index].Reset();
    if (self->count - 1 != index) {
        self->values[index] = self->values[self->count - 1];
        CStrId::MoveConstruct(&self->names[index], self->names[self->count - 1]);
        self->names[self->count - 1].Reset();
    }
    --self->count;
    return reinterpret_cast<UnkFXEffectEntry_l153c6c*>(&self->values[index]);
}
