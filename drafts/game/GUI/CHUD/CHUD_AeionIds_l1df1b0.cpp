// GUI::CHUD (unit 2751): the ids the Aeion gauge reacts to (ITEM_OPTIC_CAMOUFLAGE, ITEM_GHOST_AURA,
// ITEM_SONAR), built on first use. Names and layouts are placeholders.
// Needs in include/game/GUI/CHUD.h: `UnkAeionIdList_ovb0017& fn_71011df1b0();` (now declared void).
#include <initializer_list>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/GUI/CHUD.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

// A string id with a value (base::global::CRntVector's element in fn_71011df420).
struct UnkHudIdValue_ovb0017 {
    CStrId id;
    u64 value;

    // The value is copied bitwise: the original reloads the array's count and the string pool
    // after storing it.
    UnkHudIdValue_ovb0017(const UnkHudIdValue_ovb0017& other) : id(other.id) {
        value = other.value;
    }
};

using UnkHudIdValueVector_ovb0017 = base::global::CRntVector<UnkHudIdValue_ovb0017>;

void fn_71011df420(UnkHudIdValueVector_ovb0017* self, std::initializer_list<UnkHudIdValue_ovb0017> items,
                   u32 step, base::IAllocator* allocator, u32 flags);

// The list's storage: an array built by fn_71011df420 and released by fn_71011df574.
struct UnkAeionIdStorage_l1df1b0 {
    alignas(UnkHudIdValueVector_ovb0017) u8 array[sizeof(UnkHudIdValueVector_ovb0017)];

    UnkAeionIdStorage_l1df1b0(std::initializer_list<UnkHudIdValue_ovb0017> items) {
        fn_71011df420(reinterpret_cast<UnkHudIdValueVector_ovb0017*>(array), items, 10, nullptr, 0xf);
    }
    ~UnkAeionIdStorage_l1df1b0() asm("fn_71011df574");
};

// The item's qualified id (built on first use), read as a list element: the id and its source.
static inline const UnkHudIdValue_ovb0017& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return reinterpret_cast<const UnkHudIdValue_ovb0017&>(qid);
}

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x20];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the list's guard and the list
void refl_UnkStaticsUse_71011df1b0(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the list's guard and the list
UnkAeionIdList_ovb0017& fn_71011df1b0() {
    static UnkAeionIdStorage_l1df1b0 s_ids asm("g_unk_7172a10040"){
        {ItemId(g_unk_717275aa58), ItemId(g_unk_717275aad8), ItemId(g_unk_717275ab58)}};
    return reinterpret_cast<UnkAeionIdList_ovb0017&>(s_ids);
}
