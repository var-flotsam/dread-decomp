// Unit 2577 of tools/tu_map.py (CSubAreaManager::CTunableSubAreaManager): finds the sub-area record with a
// setup id and switches its mask slots on or off, then reapplies the environment settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkMask.h"
#include "game/UnkSubArea.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkSubAreaRecord_0x188 {
    u8 data[0x188];
    UnkSubAreaRecord_0x188() { fn_7100fa99bc(reinterpret_cast<UnkGeneratorRecord_ovb0120*>(this)); }
    UnkSubAreaRecord_0x188(UnkSubAreaRecord_0x188&& other) {
        fn_7100fab18c(reinterpret_cast<UnkGeneratorRecord_ovb0120*>(this),
                      reinterpret_cast<UnkGeneratorRecord_ovb0120*>(&other));
    }
    ~UnkSubAreaRecord_0x188() { fn_7100faa3d8(this); }

    // The record as the sub-area the callees take.
    UnkSubArea* Area() { return reinterpret_cast<UnkSubArea*>(this); }
};

void fn_7100ef1d24(CRntVector<UnkSubAreaRecord_0x188>* self, u32 n);

struct UnkSubAreaMgr_leeeda4 {
    u8 pad_0x0[0x3f0];
    UnkSubAreaRecord_0x188* current;  // 0x3f0: the current sub-area
    u8 pad_0x3f8[0x860 - 0x3f8];
    CRntVector<UnkSubAreaRecord_0x188> records;  // 0x860

    CRntVector<UnkSubAreaRecord_0x188>& Records() { return records; }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leeeda4, records) == 0x860, "layout");

// The record at `index`, the array grown to hold it (CRntVector::GrowAt with the new records made out of line).
static inline UnkSubAreaRecord_0x188& RecordAt(CRntVector<UnkSubAreaRecord_0x188>& records, u32 index) {
    if (records.grow_on_access && records.count <= index) {
        if (records.capacity <= index && records.step != 0)
            records.Reserve(records.GrownCapacity(index));
        fn_7100ef1d24(&records, index + 1);
    }
    return records.data[index];
}

void fn_7100eeeda4(void* manager, const CStrId* setup, bool enable, const u32* mask) {
    UnkSubAreaMgr_leeeda4* self = static_cast<UnkSubAreaMgr_leeeda4*>(manager);
    CRntVector<UnkSubAreaRecord_0x188>& records = self->Records();
    for (u64 i = 0; i < records.count; ++i) {
        if (records.data[i].Area()->field_0x0 == *setup) {
            fn_7100facf04(RecordAt(records, i).Area(), UnkMask(*mask), false);
            UnkSubAreaRecord_0x188* current = self->current;
            UnkSubAreaRecord_0x188* other = &RecordAt(records, i) == current ? nullptr : current;
            fn_7100fac120(RecordAt(records, i).Area(), UnkMask(*mask), enable, true, other, false);
            if (enable)
                SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), RecordAt(records, i).Area(), true, true,
                                                 *reinterpret_cast<const UnkMask*>(mask));
            else
                SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), self->current->Area(), true, true, UnkMask(0x1c0));
            return;
        }
    }
}
