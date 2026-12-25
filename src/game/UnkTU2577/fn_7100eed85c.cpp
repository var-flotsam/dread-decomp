// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eed85c makes the sub-area
// named by an id the current one (unless it already is and the first flag is clear): it looks the id up in the
// array at +0x860 by the pooled string's hash and hands the one found to fn_7100ee4f84; with none found there
// is no current sub-area.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CStrId.h"
#include "game/UnkSubArea.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CStrId;

struct CSubAreaManager;
void CSubAreaManager_SetCurrentSubArea(CSubAreaManager* self, UnkSubArea* area, bool force, bool flag);

struct UnkSubAreaMgr_leed85c {
    u8 pad_0x0[0x3f0];
    UnkSubArea* current;  // 0x3f0
    u8 pad_0x3f8[0x468];
    UnkSubArea* areas;  // 0x860
    u32 count;          // 0x868
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leed85c, areas) == 0x860, "layout");

// Whether a sub-area is the one with the name's key.
struct UnkSubAreaNamed_leed85c {
    const CStrId* name;

    bool operator()(const UnkSubArea& area) const {
        u64 key = name->data->Key();
        return area.field_0x0.data->Key() == key;
    }
};

void fn_7100eed85c(void* manager, void* key, bool force, bool flag) {
    UnkSubAreaMgr_leed85c* self = static_cast<UnkSubAreaMgr_leed85c*>(manager);
    const CStrId* id = static_cast<const CStrId*>(key);
    const CStrId& current = self->current ? self->current->field_0x0 : g_empty_str_id;
    if (current.data == id->data && !force)
        return;
    UnkIter<UnkSubArea> first = {self->areas};
    UnkIter<UnkSubArea> last = {self->areas + self->count};
    UnkIter<UnkSubArea> found = std::find_if(first, last, UnkSubAreaNamed_leed85c{id});
    if (found != last)
        CSubAreaManager_SetCurrentSubArea(reinterpret_cast<CSubAreaManager*>(self), found.p, force, flag);
    else
        self->current = nullptr;
}
