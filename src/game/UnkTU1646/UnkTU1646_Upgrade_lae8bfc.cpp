// Unit 1646: brings a blackboard's data up to the current version, running each version's upgrade step in turn
// from the stored version, then stores the version reached.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

extern UnkPropertyEx<> g_unk_7172758b70;
extern s32 g_unk_710164b8b4;

// One version's upgrade step: called with its object and the blackboard, says whether it succeeded.
struct UnkUpgradeStep_lae8bfc {
    void* object;
    bool (*run)(void* object, CBlackboard* blackboard);

    bool operator()(CBlackboard* blackboard) const { return run(object, blackboard); }
};

// The upgrade steps by the version they start from: parallel arrays of steps and versions.
struct UnkUpgradeSteps_lae8bfc {
    UnkUpgradeStep_lae8bfc* values;
    s32* keys;
    u32 count;

    u64 IndexOf(s32 key) const {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return i;
        return count;
    }
    UnkUpgradeStep_lae8bfc* End() { return &values[count]; }
    UnkUpgradeStep_lae8bfc* Find(s32 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    bool Contains(s32 key) { return Find(key) != End(); }
    UnkUpgradeStep_lae8bfc& operator[](s32 key) { return values[IndexOf(key)]; }
};

struct UnkBlackboardSet_71727bebe8 {
    void* vtable;
    UnkUpgradeSteps_lae8bfc steps;  // 0x8
};

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

bool fn_7100ae8bfc(UnkBlackboardSet_71727bebe8* self, CBlackboard* blackboard) {
    s32 version = 0;
    {
        const CStrId& section_id = GameManagerIdTable().field_0x1148;
        const CGameBBPropID& name = Qid(g_unk_7172758b70);
        if (CBlackboard::CSection* section = fn_7101047270(blackboard, section_id))
            fn_7100395a30(section, &name.id, &version);
    }

    s32 step = version;
    const s32 latest = g_unk_710164b8b4;
    bool ok = true;
    while (ok && step < latest) {
        ok = self->steps.Contains(step) && self->steps[step](blackboard);
        ++step;
    }

    const CStrId& section_id = GameManagerIdTable().field_0x1148;
    const CGameBBPropID& name = Qid(g_unk_7172758b70);
    s32 reached = ok ? latest : step - 1;
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, section_id)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue value;
            value.type = base::reflection::ValueType<s32>();
            value.value = &reached;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &value);
        }
    }
    return ok;
}
