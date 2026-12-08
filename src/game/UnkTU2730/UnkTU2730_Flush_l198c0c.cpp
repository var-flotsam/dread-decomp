// UnkTU2730 (tools/tu_map.py unit 2730): flushes the list of seen cutscene ids at +0xae8: when the game
// manager allows it, resets to 0 each id's sub-id value already in the section +0xb18 names, then empties
// the list and refreshes through fn_7101198e88. Names and layouts are placeholders.
#include "base/UnkCloneRecords.h"
#include "base/UnkNoArg.h"
#include "base/UnkParallelFind.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerNamedDef.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTU2730.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

static inline UnkSubId_7100fc4b34 SubId(UnkGameManagerNamedDef& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, g_empty_str_id);
    return fn_71003327a4(&def.name, &name);
}

void fn_7101198e88(UnkNoArg, bool a, bool b, bool c, bool d);

// The game manager's fields this function reads.
struct UnkManager_l198c0c {
    u8 pad_0x0[0x4a0];
    bool field_0x4a0;
    u8 pad_0x4a1[0x578 - 0x4a1];
    bool field_0x578;
    u8 pad_0x579[0x968 - 0x579];
    CBlackboard field_0x968;
};
static_assert(__builtin_offsetof(UnkManager_l198c0c, field_0x968) == 0x968, "layout");

// A blackboard section's values, kept as parallel arrays of 0x18-byte entries and their ids.
struct UnkSectionValue_l198c0c {
    u8 pad_0x0[0x18];
};
struct UnkSectionMap_l198c0c {
    u8 pad_0x0[0x20];
    UnkSectionValue_l198c0c* values;
    CStrId* keys;
    u32 count;
};

struct UnkCutsceneLog_l198c0c {
    u8 pad_0x0[0xae8];
    base::UnkStrIdVec seen;  // 0xae8
    u8 pad_0xb10[8];
    CStrId section;          // 0xb18
};
static_assert(__builtin_offsetof(UnkCutsceneLog_l198c0c, section) == 0xb18, "layout");

void fn_7101198c0c(void* gui) {
    auto* self = static_cast<UnkCutsceneLog_l198c0c*>(gui);
    if (self->seen.count != 0) {
        auto* manager = reinterpret_cast<UnkManager_l198c0c*>(g_unk_7101d47310);
        if (manager->field_0x4a0 && manager->field_0x578) {
            CStrId* end = &self->seen.data[self->seen.count];
            for (CStrId* it = self->seen.data; it != end; ++it) {
                CBlackboard* blackboard = &reinterpret_cast<UnkManager_l198c0c*>(g_unk_7101d47310)->field_0x968;
                CBlackboard::CSection* section = fn_71010472e0(blackboard, self->section);
                if (!section)
                    continue;
                UnkTypedValue v;
                u32 value;
                UnkSubId_7100fc4b34 key = SubId(g_unk_7172a0bb10, *it);
                auto* map = reinterpret_cast<UnkSectionMap_l198c0c*>(section);
                if (UnkParallelFindSlot(map, key.id) != &map->values[map->count]) {
                    value = 0;
                    v.type = base::reflection::ValueType<u32>();
                    v.value = &value;
                    fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&key.id), &v);
                }
            }
        }
        for (u64 i = 0; i < self->seen.count; ++i)
            self->seen.data[i].Reset();
        self->seen.count = 0;
    }
    if (reinterpret_cast<UnkManager_l198c0c*>(g_unk_7101d47310)->field_0x4a0)
        fn_7101198e88(UnkNoArg(), true, true, false, false);
}
