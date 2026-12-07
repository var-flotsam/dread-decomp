// nn::time's unit (tools/tu_map.py): empties the list of string-id nodes of the object of fn_710006c1a4, then
// tells the callbacks when the range of the last node (or a default one) is not within the tolerance of zero.
// Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkIdNodeList.h"
#include "types.h"

struct UnkRange_l06c434 {
    f32 low;
    f32 high;
};

struct UnkRangeNode_l06c434 {
    base::global::CStrId id;  // 0x0
    UnkRange_l06c434 range;   // 0x8
    u8 unk_0x10[8];
    UnkRangeNode_l06c434* next;  // 0x18
};

__attribute__((visibility("hidden"))) extern const UnkRange_l06c434 g_unk_710164768c;

struct UnkRangeList_l06c434 {
    void** vtable;                                  // 0x0
    UnkIdList<UnkRangeNode_l06c434, 0> list;        // 0x8
    u64 field_0x28;
    base::DeferredSet<base::DeferredCallback<const void*>> on_clear;  // 0x30
};

void fn_710006ca34(base::DeferredSet<base::DeferredCallback<const void*>>* set, const void* arg);

void fn_710006c434(UnkRangeList_l06c434* self) {
    const UnkRange_l06c434& r = self->list.count != 0 ? self->list.tail->range : g_unk_710164768c;
    f32 high = r.high;
    f32 low = r.low;
    self->list.~UnkIdList();
    u64 arg = 0;
    if (low - g_unk_7101647774 > 0 || low + g_unk_7101647774 < 0 || high - g_unk_7101647774 > 0 ||
        high + g_unk_7101647774 < 0)
        fn_710006ca34(&self->on_clear, &arg);
}
