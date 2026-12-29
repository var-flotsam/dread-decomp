// CAbilityEnergyWave unit: the component's ability of a given name; when it has none, one is created
// from its definition's reflected class, initialised and added to the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityLayout.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CStrId;

// An ability's definition (0x30 bytes).
struct UnkAbilityDef_l2fc970 {
    CStrId id;
    const char* name;  // 0x8
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    CGameBBPropID item;  // 0x20: the item that unlocks the ability

};

const UnkAbilityDef_l2fc970* fn_71002fc970(const CStrId& id);

struct UnkEnergyWave_l2fff58;
class UnkEnergyWaveEntry_l2fff58;

// Looks up a reflected type by its name's 64-bit id.
static inline const base::reflection::CType* FindType_l3000cc(const char* const& name) {
    UnkVersionRegistry* registry = g_unk_7101d4c8d0;
    u64 id = StringCrc64(name, __builtin_strlen(name));
    return reinterpret_cast<const base::reflection::CType*>(fn_71000a5118(registry, &id));
}

// Makes an object of the reflected type when it is an ability class that can be constructed.
static inline CAbility* NewAbility_l3000cc(const base::reflection::CType* type) {
    if (fn_710009d50c(type, fn_71002f8198()) && type->m_construct) {
        void* object = GetDefaultAllocator()->Allocate(type->m_size, 8, 5);
        if (object)
            reinterpret_cast<void (*)(void*)>(type->m_construct)(object);
        return static_cast<CAbility*>(object);
    }
    return nullptr;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkEnergyWaveEntry_l2fff58* fn_71003000cc(UnkEnergyWave_l2fff58* self, const CStrId* name) {
    CAbilityComponent* component = reinterpret_cast<CAbilityComponent*>(self);
    CAbility** it = CAbilityComponent::FindByName(component->begin(), component->end(), *name);
    CAbility* ability = it != component->end() ? *it : nullptr;
    if (!ability) {
        const UnkAbilityDef_l2fc970* def = fn_71002fc970(*name);
        if (def) {
            const base::reflection::CType* type = FindType_l3000cc(def->name);
            if (type && fn_710009d50c(reinterpret_cast<const base::reflection::ReflectedObject*>(type)->refl_GetDynamicClass(),
                                      fn_7100096100())) {
                ability = NewAbility_l3000cc(type);
                ability->Virtual(0x30, component, def);
                component->abilities.PushBack(ability);
            }
        }
    }
    return reinterpret_cast<UnkEnergyWaveEntry_l2fff58*>(ability);
}
