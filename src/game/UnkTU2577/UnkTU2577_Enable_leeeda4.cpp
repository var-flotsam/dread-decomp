// Unit 2577 of tools/tu_map.py (CSubAreaManager::CTunableSubAreaManager): finds the sub-area record with a
// setup id and switches its mask slots on or off, then reapplies the environment settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkMask.h"
#include "game/UnkSubArea.h"
#include "game/UnkSubAreaRecord_0x188.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

void fn_7100ef1d24(CRntVector<UnkSubAreaRecord_0x188>* self, u32 n);

// The record as the sub-area the callees take.
static inline UnkSubArea* AreaOf_leeeda4(UnkSubAreaRecord_0x188* record) {
    return reinterpret_cast<UnkSubArea*>(record);
}

struct UnkSubAreaMgr_leeeda4 {
    u8 pad_0x0[0x3f0];
    UnkSubAreaRecord_0x188* current;  // 0x3f0: the current sub-area
    u8 pad_0x3f8[0x860 - 0x3f8];
    CRntVector<UnkSubAreaRecord_0x188> records;  // 0x860

    CRntVector<UnkSubAreaRecord_0x188>& Records() { return records; }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leeeda4, records) == 0x860, "layout");

// The record at `index`, the array grown to hold it (CRntVector::GrowAt with the new
// records made out of line). The search hands over its 64-bit index, the later uses a 32-bit copy.
template <class Index>
static inline UnkSubAreaRecord_0x188& RecordAt_leeeda4(CRntVector<UnkSubAreaRecord_0x188>& records, Index index) {
    if (records.grow_on_access && records.count <= (u32)index) {
        if (records.capacity <= (u32)index && records.step != 0)
            records.Reserve(records.GrownCapacity(index));
        fn_7100ef1d24(&records, index + 1);
    }
    return records.data[(u32)index];
}

void fn_7100eeeda4(void* manager, const CStrId* setup, bool enable, const u32* mask) {
    UnkSubAreaMgr_leeeda4* self = static_cast<UnkSubAreaMgr_leeeda4*>(manager);
    CRntVector<UnkSubAreaRecord_0x188>& records = self->Records();
    for (u64 i = 0; i < records.count; ++i) {
        if (AreaOf_leeeda4(&records.data[i])->field_0x0 == *setup) {
            fn_7100facf04(AreaOf_leeeda4(&RecordAt_leeeda4(records, i)), UnkMask(*mask), false);
            const u32 index = i;
            UnkSubAreaRecord_0x188* current = self->current;
            UnkSubAreaRecord_0x188* other = &RecordAt_leeeda4(records, index) == current ? nullptr : current;
            fn_7100fac120(AreaOf_leeeda4(&RecordAt_leeeda4(records, index)), UnkMask(*mask), enable, true, other,
                          false);
            if (enable)
                SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), AreaOf_leeeda4(&RecordAt_leeeda4(records, index)), true,
                                                 true, *reinterpret_cast<const UnkMask*>(mask));
            else
                SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), AreaOf_leeeda4(self->current), true, true,
                                                 UnkMask(0x1c0));
            return;
        }
    }
}
