// CBreakableHintComponent (tools/tu_map.py unit 1166): stores the component's flag under its owner's name in
// the BREAKABLE_HINTS dictionary of the current scenario's blackboard section (read, set or added, written
// back). Nothing happens while the blackboard is locked. Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBreakableHintComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTypedValue.h"
#include "types.h"

#include <new>

using base::global::CRntSmallDictionary;
using base::global::CStrId;

using UnkLogicShapeFlagMap_ovb0037 = base::global::CRntSmallDictionary<base::global::CStrId, bool>;
void fn_71007531f8(UnkLogicShapeFlagMap_ovb0037* self, u32 capacity);

// The dictionary's reflected type (flags by name).
struct UnkEnumType;
extern UnkEnumType g_unk_7172735f58;

// The hint flags by owner name, freed on destruction.
struct UnkHintFlags_l7523e8 : CRntSmallDictionary<CStrId, bool> {
    UnkHintFlags_l7523e8() : CRntSmallDictionary(0xe) {}
    ~UnkHintFlags_l7523e8() {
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

struct UnkHintFlagsTag;
template <>
struct base::reflection::UnkFieldTraits<UnkHintFlagsTag> {
    static const CType* type() { return reinterpret_cast<const CType*>(&g_unk_7172735f58); }
};

struct UnkHintOwner_l7523e8 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkBreakableHint_l7523e8 {
    u8 pad_0x0[0x18];
    UnkHintOwner_l7523e8* owner;  // 0x18
    u8 pad_0x20[0x21];
    bool field_0x41;
};
static_assert(__builtin_offsetof(UnkBreakableHint_l7523e8, field_0x41) == 0x41, "layout");

// BREAKABLE_HINTS' qualified id, built on first use.
static inline const CGameBBPropID& HintsId() {
    CGameBBPropID& qid = ItemQualifiedId(g_unk_7172711390);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_7172711390), base::global::CStrId::Empty());
    return qid;
}

void fn_71007523e8(UnkBreakableHint_A3_b72* object) {
    UnkBreakableHint_l7523e8* self = reinterpret_cast<UnkBreakableHint_l7523e8*>(object);
    UnkHintFlags_l7523e8 hints;
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x968.field_0xe8)
        return;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId scenario = fn_71011a2fbc(manager->field_0x608);
    {
        const CGameBBPropID& name = HintsId();
        if (CBlackboard::CSection* section = fn_7101047270(blackboard, scenario))
            base::refl_GetKeyedValue<UnkHintFlagsTag>(reinterpret_cast<char*>(section),
                                                      reinterpret_cast<const base::UnkStrIdMember*>(&name.id),
                                                      &hints);
    }
    bool* it = hints.Find(self->owner->name);
    if (it != hints.End())
        *it = self->field_0x41;
    else
        hints.Add(self->owner->name, self->field_0x41);
    {
        const CGameBBPropID& name = HintsId();
        if (CBlackboard::CSection* section = fn_71010472e0(blackboard, scenario)) {
            if (!blackboard->field_0xe8) {
                UnkTypedValue value;
                value.type = base::reflection::UnkFieldTraits<UnkHintFlagsTag>::type();
                value.value = &hints;
                fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)),
                              &value);
            }
        }
    }
}
