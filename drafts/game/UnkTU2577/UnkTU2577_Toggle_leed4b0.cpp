// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eed4b0 looks a sub-area up
// by its id's pooled-string hash in the array at +0x860 and, if one is found, hands it with the mask and both
// flags to fn_7100eed550.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/global/CStrId.h"
#include "game/UnkMask.h"
#include "../../../src/game_s7/UnkIter.h"
#include "types.h"

using base::global::CStrId;

// The pooled string a CStrId points to, as far as its hash at +0x30.
struct UnkStrIdData_leed4b0 {
    u8 pad_0x0[0x30];
    u64 hash;
};
static inline u64 HashOf(const CStrId& id) { return reinterpret_cast<const UnkStrIdData_leed4b0*>(id.data)->hash; }

struct UnkSubAreaEntry_leed4b0 {
    CStrId id;
    u8 pad_0x8[0x180];
};
static_assert(sizeof(UnkSubAreaEntry_leed4b0) == 0x188, "layout");

struct UnkSubAreaMgr_leed4b0 {
    u8 pad_0x0[0x860];
    UnkSubAreaEntry_leed4b0* entries;  // 0x860
    u32 count;                         // 0x868
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_leed4b0, entries) == 0x860, "layout");

void fn_7100eed550(void* manager, UnkSubAreaEntry_leed4b0* entry, UnkMask mask, bool enable, bool instant);

void fn_7100eed4b0(void* manager, const CStrId* id, UnkMask mask, bool enable, bool instant) {
    auto* self = static_cast<UnkSubAreaMgr_leed4b0*>(manager);
    UnkIter<UnkSubAreaEntry_leed4b0> first{self->entries};
    UnkIter<UnkSubAreaEntry_leed4b0> last{self->entries + self->count};
    UnkIter<UnkSubAreaEntry_leed4b0> found =
        std::find_if(first, last, [&](const UnkSubAreaEntry_leed4b0& e) { return HashOf(e.id) == HashOf(*id); });
    if (found != last)
        fn_7100eed550(manager, found.p, mask, enable, instant);
}
