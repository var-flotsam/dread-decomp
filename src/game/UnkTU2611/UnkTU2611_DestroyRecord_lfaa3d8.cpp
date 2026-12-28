// UnkTU2611 (tools/tu_map.py unit 2611): the destructor of a sub-area's 0x188-byte record. It resets the record
// (name, sub-record, the nine ids, the id list, two masks), then destroys its members last to first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "game/UnkMask.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkObject_lfa597c;
// As src/base/reflection/reflection_Dtor_lfa597c.cpp defines it.
void fn_7100fa597c(UnkObject_lfa597c* self);

struct UnkSubAreaData_lfaa3d8 {
    CStrId name;
    u64 field_0x8;
    CRntVector<void*> field_0x10;
    u8 field_0x38[0xd0];  // reset by fn_7100fa64bc, destroyed by fn_7100fa597c
    CStrId ids[9];        // destroyed together (fn_7100ee1548)
    CRntVector<CStrId> field_0x150;
    u32 field_0x178;
    u32 field_0x17c;
    bool field_0x180;
    bool field_0x181;
};
static_assert(__builtin_offsetof(UnkSubAreaData_lfaa3d8, ids) == 0x108, "UnkSubAreaData_lfaa3d8 layout");
static_assert(__builtin_offsetof(UnkSubAreaData_lfaa3d8, field_0x178) == 0x178, "UnkSubAreaData_lfaa3d8 layout");

void fn_7100faa3d8(UnkSubAreaRecord_0x188* self_) {
    UnkSubAreaData_lfaa3d8* self = reinterpret_cast<UnkSubAreaData_lfaa3d8*>(self_);

    self->name = CStrId::Empty();
    self->field_0x8 = 0;
    self->field_0x10.count = 0;
    fn_7100fa64bc(reinterpret_cast<UnkObject_lfa64bc*>(self->field_0x38));
    for (CStrId& id : self->ids)
        id = CStrId::Empty();
    self->field_0x150.Clear();
    self->field_0x178 = UnkMaskOf<UnkSubAreaMaskTag>::None().bits;
    self->field_0x17c = UnkMaskOf<UnkSubAreaMaskTag>::None().bits;

    self->field_0x150.Free();
    fn_7100ee1548(self->ids);
    fn_7100fa597c(reinterpret_cast<UnkObject_lfa597c*>(self->field_0x38));
    self->field_0x10.Free();
    self->name.~CStrId();
}
