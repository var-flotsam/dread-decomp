// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100eed7b0 looks a sub-area up by its name's key,
// stores the enable flag in it and applies the mask to it. Names and layouts are placeholders.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "game/UnkCamMask_b0101.h"
#include "game/UnkMask.h"
#include "game/UnkTU2611.h"
#include "types.h"

struct UnkSubArea {
    base::global::CStrId id;
    u8 pad_0x8[0x179];
    bool field_0x181;
    u8 pad_0x182[6];
};
static_assert(sizeof(UnkSubArea) == 0x188, "layout");
static_assert(__builtin_offsetof(UnkSubArea, field_0x181) == 0x181, "layout");

struct UnkSubAreaMgr_leed7b0 {
    u8 pad_0x0[0x860];
    UnkSubArea* areas;  // 0x860
    u32 count;          // 0x868
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leed7b0, areas) == 0x860, "layout");

// Whether a sub-area is the one with the name's key.
struct UnkSubAreaNamed_leed7b0 {
    const base::UnkStrIdMember* name;

    bool operator()(const UnkSubArea& area) const {
        u64 key = name->data->Key();
        return area.id.data->Key() == key;
    }
};

void fn_7100eed7b0(void* manager, const base::UnkStrIdMember* name, UnkCamMask_b0101 mask, bool enable, bool a,
                   bool b) {
    UnkSubAreaMgr_leed7b0* self = static_cast<UnkSubAreaMgr_leed7b0*>(manager);
    UnkIter<UnkSubArea> first = {self->areas};
    UnkIter<UnkSubArea> last = {self->areas + self->count};
    UnkIter<UnkSubArea> found = std::find_if(first, last, UnkSubAreaNamed_leed7b0{name});
    if (found != last) {
        UnkMask applied(mask.bits);
        found.p->field_0x181 = enable;
        fn_7100fac120(found.p, applied, enable, a, nullptr, b);
    }
}
