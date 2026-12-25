// base::reflection's unit (tools/tu_map.py, unit 2610): puts the 0xd0-byte object fn_7100fa45a4 constructs
// back to its default state: the ids and the two lists emptied, -1 and two cleared flags.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkObject_lfa64bc {
    void** vtable;
    u8 unk_0x8[0x8];
    CStrId field_0x10;
    CStrId field_0x18;
    CFilePathStrId field_0x20;
    CStrId field_0x28;
    CStrId ids_0x30[9];
    CRntVector<CStrId> field_0x78;
    CRntVector<CFilePathStrId> field_0xa0;
    f32 field_0xc8;
    bool field_0xcc;
    bool field_0xcd;
};
static_assert(__builtin_offsetof(UnkObject_lfa64bc, field_0xa0) == 0xa0, "");
static_assert(__builtin_offsetof(UnkObject_lfa64bc, field_0xcd) == 0xcd, "");

void fn_7100fa64bc(UnkObject_lfa64bc* self) {
    for (CStrId& id : self->ids_0x30)
        id.Reset();
    self->field_0x78.Clear();
    self->field_0x28 = CStrId::Empty();
    self->field_0xa0.Clear();
    self->field_0x20.~CFilePathStrId();
    self->field_0xc8 = -1.0f;
    self->field_0xcc = false;
    self->field_0xcd = false;
}
