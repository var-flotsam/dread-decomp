// Unit 2577 of tools/tu_map.py (CSubAreaManager::CTunableSubAreaManager): finds the sub-area record with a
// setup id and switches its mask slots on or off, then reapplies the environment settings.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkMask.h"
#include "game/UnkSubArea.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "types.h"

struct UnkGeneratorRecord_ovb0120;
struct UnkSubAreaRecord_0x188;
struct UnkSubAreaRecord_0x188 {
    u8 data[0x188];
    UnkSubAreaRecord_0x188() { fn_7100fa99bc(reinterpret_cast<UnkGeneratorRecord_ovb0120*>(this)); }
    UnkSubAreaRecord_0x188(UnkSubAreaRecord_0x188&& other) {
        fn_7100fab18c(reinterpret_cast<UnkGeneratorRecord_ovb0120*>(this),
                      reinterpret_cast<UnkGeneratorRecord_ovb0120*>(&other));
    }
    ~UnkSubAreaRecord_0x188() { fn_7100faa3d8(this); }
};

void fn_7100ef1d24(base::global::CRntVector<UnkSubAreaRecord_0x188>* self, u32 n);

struct UnkSubAreaMgr_leeeda4 {
    u8 pad_0x0[0x3f0];
    UnkSubArea* field_0x3f0;  // the current sub-area
    u8 pad_0x3f8[0x468];
    base::global::CRntVector<UnkSubAreaRecord_0x188> records;

    // The record at `index`, growing the array to it first when it grows on access.
    inline UnkSubArea* RecordAt(u32 index) {
        if (records.grow_on_access && records.count <= index) {
            if (records.capacity <= index && records.step != 0)
                records.Reserve(records.GrownCapacity(index));
            fn_7100ef1d24(&records, index + 1);
        }
        return reinterpret_cast<UnkSubArea*>(&records.data[index]);
    }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leeeda4, records) == 0x860, "records");

void fn_7100eeeda4(void* manager, const base::global::CStrId* setup, bool enable, const u32* mask) {
    UnkSubAreaMgr_leeeda4* self = static_cast<UnkSubAreaMgr_leeeda4*>(manager);
    for (u32 i = 0; i < self->records.count; ++i) {
        if (reinterpret_cast<UnkSubArea*>(&self->records.data[i])->field_0x0 == *setup) {
            fn_7100facf04(self->RecordAt(i), UnkMask(*mask), false);
            UnkSubArea* current = self->field_0x3f0;
            UnkSubArea* other = self->RecordAt(i) == current ? nullptr : current;
            fn_7100fac120(self->RecordAt(i), UnkMask(*mask), enable, true, other, false);
            if (enable)
                SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), self->RecordAt(i), true, true,
                                                 *reinterpret_cast<const UnkMask*>(mask));
            else
                SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), self->field_0x3f0, true, true, UnkMask(0x1c0));
            return;
        }
    }
}
