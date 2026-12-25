// CBreakableVignetteComponent unit: stores the component's flag under its owner's name in the
// OCCLUDER_VIGNETTES map of the current scenario's blackboard section (read, set or add, write back).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBreakableHintComponent.h"
#include "game/CBreakableVignetteComponent.h"
#include "game/CLogicShapeComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

#include <new>

using base::global::CStrId;

using UnkLogicShapeFlagMap_ovb0037 = base::global::CRntSmallDictionary<CStrId, bool>;

// The flags by owner name, freed on destruction.
struct UnkVignetteFlags_l762f64 : UnkLogicShapeFlagMap_ovb0037 {
    UnkVignetteFlags_l762f64() : CRntSmallDictionary(0xe) {}
    ~UnkVignetteFlags_l762f64() {
        Clear();
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }

    void Add(const CStrId& key, const bool& value) {
        if (count == capacity)
            fn_71007531f8(this, step + count);
        new (&keys[count]) CStrId(key);
        new (&values[count]) bool(value);
        ++count;
    }
};

struct UnkVignetteFlagsTag;
template <>
struct base::reflection::UnkFieldTraits<UnkVignetteFlagsTag> {
    static const CType* type() { return reinterpret_cast<const CType*>(&g_unk_7172735f58); }
};

struct UnkVignetteOwner_l762f64 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkVignette_l762f64 {
    u8 pad_0x0[0x18];
    UnkVignetteOwner_l762f64* owner;  // 0x18
    u8 pad_0x20[0x19];
    bool flag;  // 0x39
};

static inline const CGameBBPropID& VignettesId() {
    CGameBBPropID& qid = reinterpret_cast<CGameBBPropID&>(g_unk_71727133c0.field_0x10);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, reinterpret_cast<GameBBPropDef*>(&g_unk_71727133c0), CStrId::Empty());
    return qid;
}

void fn_7100762f64(UnkBreakableVignette_A5_b66* component) {
    UnkVignette_l762f64* self = reinterpret_cast<UnkVignette_l762f64*>(component);
    UnkVignetteFlags_l762f64 flags;
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId scenario = fn_71011a2fbc(manager->field_0x608);

    {
        const CGameBBPropID& name = VignettesId();
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, scenario))
            base::refl_GetKeyedValue<UnkVignetteFlagsTag>(
                reinterpret_cast<char*>(s), reinterpret_cast<const base::UnkStrIdMember*>(&name.id), &flags);
    }

    bool* it = flags.Find(self->owner->name);
    if (it != flags.End())
        *it = self->flag;
    else
        flags.Add(self->owner->name, self->flag);

    const CGameBBPropID& name = VignettesId();
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, scenario)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::UnkFieldTraits<UnkVignetteFlagsTag>::type();
            v.value = &flags;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}
