// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100eed3a4 sets or clears the mask on the sub-area
// found by its name's key while no change is running; clearing it reapplies the settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CStrId.h"
#include "game/UnkMask.h"
#include "game/UnkSubArea.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "types.h"

// Whether a sub-area is the one with the name's key.
struct UnkSubAreaNamed_leed3a4 {
    const base::global::CStrId* name;

    bool operator()(const UnkSubArea& area) const {
        u64 key = name->data->Key();
        return area.field_0x0.data->Key() == key;
    }
};

void fn_7100eed3a4(void* manager, const base::global::CStrId* id, UnkMask mask, bool flag) {
    UnkSubAreaMgr_b190* self = static_cast<UnkSubAreaMgr_b190*>(manager);
    if (self->field_0x110 != 0)
        return;
    UnkIter<UnkSubArea> first = {self->field_0x860.data};
    UnkIter<UnkSubArea> last = {self->field_0x860.data + self->field_0x860.count};
    UnkIter<UnkSubArea> found = std::find_if(first, last, UnkSubAreaNamed_leed3a4{id});
    if (found == last)
        return;
    UnkMask applied(mask.bits);
    fn_7100facf04(found.p, applied, flag);
    if (flag)
        return;
    UnkSubArea* current = self->field_0x3f0;
    if (current == found.p)
        fn_7100fac120(found.p, applied, true, false, nullptr, false);
    else
        fn_7100fac120(found.p, applied, false, false, current, false);
}
