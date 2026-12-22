// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100eed4b0 looks a sub-area up by its name's key and
// hands it with the mask and both flags to fn_7100eed550. Names and layouts are placeholders.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CStrId.h"
#include "game/UnkCamMask_b0101.h"
#include "types.h"

using base::global::CStrId;

struct UnkSubArea {
    CStrId id;
    u8 pad_0x8[0x180];
};
static_assert(sizeof(UnkSubArea) == 0x188, "layout");

struct UnkSubAreaMgr_leed4b0 {
    u8 pad_0x0[0x860];
    UnkSubArea* areas;  // 0x860
    u32 count;          // 0x868
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leed4b0, areas) == 0x860, "layout");

// Whether a sub-area is the one with the name's key.
struct UnkSubAreaNamed_leed4b0 {
    const CStrId* name;

    bool operator()(const UnkSubArea& area) const {
        u64 key = name->data->Key();
        return area.id.data->Key() == key;
    }
};

void fn_7100eed550(void* manager, UnkSubArea* area, UnkCamMask_b0101 mask, bool enable, bool instant);

void fn_7100eed4b0(void* manager, const CStrId* id, UnkCamMask_b0101 mask, bool enable, bool instant) {
    UnkSubAreaMgr_leed4b0* self = static_cast<UnkSubAreaMgr_leed4b0*>(manager);
    UnkIter<UnkSubArea> first = {self->areas};
    UnkIter<UnkSubArea> last = {self->areas + self->count};
    UnkIter<UnkSubArea> found = std::find_if(first, last, UnkSubAreaNamed_leed4b0{id});
    if (found != last)
        fn_7100eed550(manager, found.p, mask, enable, instant);
}
