// CAbilityComponent's unit: the abilities' definitions, a table of seven built on first use (the class
// id, the class name, three tunables and the item that unlocks it), looked up by class id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/UnkAbilityElement_71002fc970.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;

// The abilities' class ids.
static CStrId g_unk_71726aec58("EnergyWave", true);
static CStrId g_unk_71726aec60("OpticCamouflage", true);
static CStrId g_unk_71726aec68("SpeedBooster", true);
static CStrId g_unk_71726aec70("GhostAura", true);
static CStrId g_unk_71726aec78("Shinespark", true);
static CStrId g_unk_71726aec80("Sonar", true);
static CStrId g_unk_71726aec88("MultiLockon", true);

// Statics of this TU that aren't reconstructed: padding that puts the table at its original offset.
namespace {
alignas(8) char unk_statics_0[0x138];
alignas(8) char unk_statics_1[0x138];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x270 bytes of statics between the table's guard and the table
void refl_UnkStaticsUse_71002fc970(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = &unk_statics_anchor;
}

inline const CGameBBPropID& ItemId_71002fc970(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

// The id of a definition's item: built empty out of line, or copied from the item's.
struct UnkAbilityItem_l2fc970 {
    alignas(CGameBBPropID) u8 storage[sizeof(CGameBBPropID)];

    UnkAbilityItem_l2fc970() { fn_71002ef5bc(storage); }
    UnkAbilityItem_l2fc970(UnkPropertyEx<>& item) { new (storage) CGameBBPropID(ItemId_71002fc970(item)); }
    ~UnkAbilityItem_l2fc970() { reinterpret_cast<CGameBBPropID*>(storage)->~CGameBBPropID(); }
};

// UnkAbilityElement_71002fc970 as the table builds it.
struct UnkAbilityDef_l2fc970 {
    CStrId id;
    const char* name;
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    UnkAbilityItem_l2fc970 field_0x20;
};
static_assert(sizeof(UnkAbilityDef_l2fc970) == sizeof(UnkAbilityElement_71002fc970), "UnkAbilityDef_l2fc970 layout");

__attribute__((visibility("hidden"))) void fn_71002fce70();  // destroys the table

namespace {

// The table, which registers fn_71002fce70 for its destruction itself.
struct UnkAbilityTable_l2fc970 {
    alignas(UnkAbilityDef_l2fc970) u8 storage[7 * sizeof(UnkAbilityDef_l2fc970)];

    UnkAbilityTable_l2fc970() {
        new (storage) UnkAbilityDef_l2fc970[7]{
            {g_unk_71726aec58, "CAbilityEnergyWave", 1.0f, 0.75f, 0.0f, {}},
            {g_unk_71726aec60, "CAbilityOpticCamouflage", 0.2f, 0.2f, 0.2f, g_unk_717275aa58},
            {g_unk_71726aec68, "CAbilitySpeedBooster", 0.2f, 0.2f, 0.2f, g_unk_717275aa98},
            {g_unk_71726aec70, "CAbilityGhostAura", 0.2f, 0.2f, 0.2f, g_unk_717275aad8},
            {g_unk_71726aec78, "CAbilityShinespark", 0.2f, 0.2f, 0.2f, g_unk_717275aa98},
            {g_unk_71726aec80, "CAbilitySonar", 0.2f, 0.2f, 0.2f, g_unk_717275ab58},
            {g_unk_71726aec88, "CAbilityMultiLockon", 0.2f, 0.2f, 0.2f, g_unk_717275ab98},
        };
        fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_71002fce70), nullptr, g_unk_7101a19000);
    }
    const UnkAbilityElement_71002fc970* begin() const { return reinterpret_cast<const UnkAbilityElement_71002fc970*>(storage); }
    const UnkAbilityElement_71002fc970* end() const { return begin() + 7; }
};

}  // namespace

// CLEANUP(steering): padding: the unit's unwritten 0x270 bytes of statics between the table's guard and the table
const UnkAbilityElement_71002fc970* fn_71002fc970(const CStrId& id) {
    static UnkAbilityTable_l2fc970 s_defs asm("g_unk_71726aef08");
    for (const UnkAbilityElement_71002fc970& def : s_defs) {
        if (def.id.data == id.data)
            return &def;
    }
    return nullptr;
}
