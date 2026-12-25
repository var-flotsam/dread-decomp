// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100eed3a4 sets or clears the mask on the sub-area
// found by its name's key while no change is running; clearing it reapplies the settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CStrId.h"
#include "game/UnkMask.h"
#include "game/UnkSubArea.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "types.h"

struct UnkSubAreaMgr_leed3a4 {
    u8 pad_0x0[0x110];
    u32 field_0x110;  // 0x110
    u8 pad_0x114[0x2dc];
    UnkSubArea* current;  // 0x3f0
    u8 pad_0x3f8[0x468];
    UnkSubArea* areas;  // 0x860
    u32 count;          // 0x868
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leed3a4, current) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_leed3a4, areas) == 0x860, "layout");

// Whether a sub-area is the one with the name's key.
struct UnkSubAreaNamed_leed3a4 {
    const base::global::CStrId* name;

    bool operator()(const UnkSubArea& area) const {
        u64 key = name->data->Key();
        return area.field_0x0.data->Key() == key;
    }
};

void fn_7100eed3a4(void* manager, const base::global::CStrId* id, UnkMask mask, bool flag) {
    UnkSubAreaMgr_leed3a4* self = static_cast<UnkSubAreaMgr_leed3a4*>(manager);
    if (self->field_0x110 != 0)
        return;
    UnkIter<UnkSubArea> first = {self->areas};
    UnkIter<UnkSubArea> last = {self->areas + self->count};
    UnkIter<UnkSubArea> found = std::find_if(first, last, UnkSubAreaNamed_leed3a4{id});
    if (found == last)
        return;
    UnkMask applied(mask.bits);
    fn_7100facf04(found.p, applied, flag);
    if (flag)
        return;
    UnkSubArea* current = self->current;
    if (current == found.p)
        fn_7100fac120(found.p, applied, true, false, nullptr, false);
    else
        fn_7100fac120(found.p, applied, false, false, current, false);
}
