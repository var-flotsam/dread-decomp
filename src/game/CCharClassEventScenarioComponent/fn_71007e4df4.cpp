// CCharClassEventScenarioComponent's unit (1251): appends an empty list of string ids to a vector of
// them and returns it; growing moves each list over (its ids copied, the old list emptied with
// fn_71007e572c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkScenarioIdList_ovb0097.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

static_assert(sizeof(UnkScenarioIdList_ovb0097) == 0x24, "UnkScenarioIdList_ovb0097 layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkScenarioIdList_ovb0097* fn_71007e4df4(CRntVector<UnkScenarioIdList_ovb0097>* self) {
    u32 n = self->count + 1;
    if (self->capacity < n) {
        UnkScenarioIdList_ovb0097* lists = static_cast<UnkScenarioIdList_ovb0097*>(
            self->allocator->Allocate((u64)n * sizeof(UnkScenarioIdList_ovb0097), 8, self->flags));
        if (UnkScenarioIdList_ovb0097* old = self->data) {
            UnkScenarioIdList_ovb0097* dst = lists;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++old) {
                for (u64 j = 0; j < old->count; ++j)
                    new (&dst->ids[j]) CStrId(old->ids[j]);
                dst->count = old->count;
                fn_71007e572c(old, 0);
            }
            self->allocator->Free(self->data);
        }
        self->data = lists;
        self->capacity = n;
    }
    for (u32 i = self->count; i < n; ++i)
        self->data[i].count = 0;
    self->count = n;
    UnkScenarioIdList_ovb0097* end = &self->data[n];
    return n ? &end[-1] : end;
}
