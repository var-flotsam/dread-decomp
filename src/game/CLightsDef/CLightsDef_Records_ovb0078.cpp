// CLightsDef's unit (tools/tu_map.py): the unit's array (base::global::CRntVector's layout) of 0x60-byte records
// with two string ids at +0x8 and +0x10 (src/game/CLightsDef/CLightsDef_b42.cpp has its setters):
// its reallocation (fn_7100da1508), its shrinking resize (fn_7100da0870) and the move-insert
// (fn_7100da18e4), base::global::CRntVector's code with the record moved by fn_7100d9b18c and its ids released
// in two steps.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CLightsDef.h"
#include "game/UnkClearedArray_untyped.h"
#include "game/UnkLightsArray_b42a3.h"
#include "game/UnkLightsElem_7100d9b18c.h"
#include "game/UnkLightsElem_b42a3.h"
#include "types.h"

void fn_7100da1508(UnkLightsArray_b42a3* self, u32 capacity) {
    reinterpret_cast<base::global::CRntVector<UnkLightsElem_7100d9b18c>*>(self)->Reserve(capacity);
}

// Shrinks the array to `count` records (it never grows it).
void fn_7100da0870(UnkClearedArray* self, u32 count) {
    if (self->count > count) {
        for (u64 i = count; i < self->count; ++i)
            static_cast<UnkLightsElem_7100d9b18c*>(self->data)[i].~UnkLightsElem_7100d9b18c();
    }
    self->count = count;
}

static inline UnkLightsElem_7100d9b18c* Records(UnkLightsArray_b42a3* self) {
    return reinterpret_cast<UnkLightsElem_7100d9b18c*>(self->data);
}

struct UnkLightsRecord_ovb0078;

// Moves `value` in at `index`, shifting the later records up (base::global::CRntVector::Insert, with the
// reallocation out of line).
void fn_7100da18e4(UnkLightsArray_b42a3* self, UnkLightsRecord_ovb0078* value, u32 index) {
    u32 cap = self->capacity;
    u32 n = self->count;
    if (n == index) {
        u32 new_capacity = cap;
        if (cap <= n && self->step != 0)
            new_capacity = (index / self->step + 1) * self->step;
        if ((s32)new_capacity <= (s32)index)
            for (;;) {
            }
        fn_7100da1508(self, new_capacity);
        index = self->count;
    } else {
        if (cap <= n && self->step != 0)
            cap = (n / self->step + 1) * self->step;
        fn_7100da1508(self, cap);
        for (u32 i = self->count - 1; i >= index; --i) {
            UnkLightsElem_7100d9b18c* q = &Records(self)[i];
            new (q + 1) UnkLightsElem_7100d9b18c(static_cast<UnkLightsElem_7100d9b18c&&>(*q));
            Records(self)[i].~UnkLightsElem_7100d9b18c();
            if (i == 0)
                break;
        }
    }
    auto* from = reinterpret_cast<UnkLightsElem_7100d9b18c*>(value);
    new (&Records(self)[index]) UnkLightsElem_7100d9b18c(static_cast<UnkLightsElem_7100d9b18c&&>(*from));
    ++self->count;
}
