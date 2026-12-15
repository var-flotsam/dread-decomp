// Unit 46: walks a dictionary of u32 lists and drops, from each list, the entries the owner's check rejects
// (swap-with-last removal, scanning backwards). Names and layouts are placeholders.
#include "UnkClone.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkClone_fn_710006d688;
using UnkListEntry_l06d55c = UnkCloneElem<UnkClone_fn_710006d688, 4>;
using UnkU32List = base::global::CRntVector<UnkListEntry_l06d55c>;
extern template UnkListEntry_l06d55c& base::global::CRntVector<UnkListEntry_l06d55c>::GrowAt(u32);

struct UnkListOwner_l06d55c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual bool ShouldDrop(u32 id, u32 arg);

    u8 pad_0x8[0x10];
    base::global::CRntSmallDictionary<u32, UnkU32List> lists;  // 0x18
};

void fn_710006d55c(UnkListOwner_l06d55c* self) {
    auto& lists = self->lists;
    base::UnkIterValue<UnkU32List, u32> current;
    current.SetRef(lists.keys, lists.values);
    if (lists.count == 0)
        return;
    do {
        UnkU32List& list = current.Element();
        for (u32 i = list.count - 1; (s32)i >= 0; --i) {
            UnkListEntry_l06d55c& entry = list.GrowAt(i);
            if (self->ShouldDrop(*reinterpret_cast<u32*>(entry.data), 0xfd)) {
                if (i < list.count) {
                    u32 last = list.count - 1;
                    if (i < last)
                        list.data[i] = list.data[last];
                    list.count = last;
                }
            }
        }
        ++current.ref.index;
        ++current.ref.element;
    } while (current.ref.index != &lists.keys[lists.count]);
}
