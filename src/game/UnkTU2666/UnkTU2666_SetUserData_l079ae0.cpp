// Unit 2666 (Lua bindings): reads the two user-data flags from the table argument and stores them
// in the "USER_DATA" section of the user-data blackboard (unless it is locked). The inverse of
// fn_71010798e0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/PropertyBag.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2666.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU56.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkUserDataOwner;

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l079ae0(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* records = bag.records.data;
    u64 key = id.data->Key();
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

// Reads the bool named `id` from the bag into `out`, when the bag has one.
static inline void ReadBool_l079ae0(PropertyBag& bag, const CStrId& id, bool* out) {
    PropertyRecord* it = FindRecord_l079ae0(bag, id);
    if (it != &bag.records.data[bag.records.count] && it->kind == 'b') {
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, out, 1);
    }
}

// Stores the flag under `name` in the section (unless the blackboard is locked).
static inline void SetSectionBool_l079ae0(CBlackboard* blackboard, CBlackboard::CSection* section, CStrId* name,
                                          bool* value) {
    if (section && !blackboard->field_0xe8) {
        UnkTypedValue v;
        v.type = base::reflection::ValueType<bool>();
        v.value = value;
        fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(name), &v);
    }
}

namespace lua_bind {
s32 SetDifficultyModesUnlocked(lua_State* L) {
    bool first;
    bool second;
    PropertyBag bag;
    if (!fn_71010c0270(L, "t", &bag))
        return 0;
    first = false;
    second = false;
    ReadBool_l079ae0(bag, g_unk_7172a01968[0], &first);
    ReadBool_l079ae0(bag, g_unk_7172a01968[1], &second);
    UnkUserDataOwner* provider = g_unk_7101d47308;
    if (!provider) {
        provider = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(provider);
        g_unk_7101d47308 = provider;
    }
    if (CBlackboard* blackboard = fn_710120384c(provider)) {
        {
            CStrId id("USER_DATA", true);
            SetSectionBool_l079ae0(blackboard, fn_71010472e0(blackboard, id), &g_unk_7172a01968[0], &first);
        }
        {
            CStrId id("USER_DATA", true);
            SetSectionBool_l079ae0(blackboard, fn_71010472e0(blackboard, id), &g_unk_7172a01968[1], &second);
        }
    }
    return 0;
}
}  // namespace lua_bind
