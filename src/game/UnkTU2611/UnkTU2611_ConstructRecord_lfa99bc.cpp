// UnkTU2611 (tools/tu_map.py unit 2611): the default constructor of a sub-area's 0x188-byte record: empty ids,
// empty lists, the sub-record built and reset, the nine ids set to the empty id and the id list cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "game/UnkMask.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkObject_lfa45a4;

// The record at +0x38, built by fn_7100fa45a4.
struct UnkSubRecord_lfa99bc {
    u8 field_0x0[0xd0];
    UnkSubRecord_lfa99bc() { fn_7100fa45a4(reinterpret_cast<UnkObject_lfa45a4*>(this)); }
};

// Nine ids, built empty together.
struct UnkSubAreaIds_lfa99bc {
    CStrId ids[9];

    UnkSubAreaIds_lfa99bc() {}
};

struct UnkSubAreaData_lfa99bc {
    CStrId name{CStrId::Empty()};
    u64 field_0x8 = 0;
    CRntVector<void*> field_0x10{0xf};
    UnkSubRecord_lfa99bc field_0x38;
    UnkSubAreaIds_lfa99bc field_0x108;
    CRntVector<CStrId> field_0x150{0xf};
    u32 field_0x178 = UnkMaskOf<UnkSubAreaMaskTag>::None().bits;
    u32 field_0x17c = UnkMaskOf<UnkSubAreaMaskTag>::None().bits;
    bool field_0x180 = false;
    bool field_0x181 = false;

    UnkSubAreaData_lfa99bc();  // fn_7100fa99bc
};
static_assert(__builtin_offsetof(UnkSubAreaData_lfa99bc, field_0x108) == 0x108, "UnkSubAreaData_lfa99bc layout");
static_assert(__builtin_offsetof(UnkSubAreaData_lfa99bc, field_0x178) == 0x178, "UnkSubAreaData_lfa99bc layout");

UnkSubAreaData_lfa99bc::UnkSubAreaData_lfa99bc() {
    field_0x10.count = 0;
    fn_7100fa64bc(reinterpret_cast<UnkObject_lfa64bc*>(&field_0x38));
    // Written out: as a loop here, the later ids would reload the empty id after each store.
    field_0x108.ids[0] = CStrId::Empty();
    field_0x108.ids[1] = CStrId::Empty();
    field_0x108.ids[2] = CStrId::Empty();
    field_0x108.ids[3] = CStrId::Empty();
    field_0x108.ids[4] = CStrId::Empty();
    field_0x108.ids[5] = CStrId::Empty();
    field_0x108.ids[6] = CStrId::Empty();
    field_0x108.ids[7] = CStrId::Empty();
    field_0x108.ids[8] = CStrId::Empty();
    field_0x150.Clear();
}
