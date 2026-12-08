// CAbilityEnergyWave unit (tools/tu_map.py): the ability of a given id, made from its definition's
// reflected class, initialised and added to the owner's list when the owner has none yet.
// Names and layouts are placeholders.
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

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

// An ability (CAbility or a class derived from it).
struct UnkAbility_l3000cc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void Init(UnkEnergyWave_l2fff58* owner, const UnkAbilityDef_l2fc970* def);  // 0x30

    u8 pad_0x8[0xc0];
    const UnkAbilityDef_l2fc970* def;  // 0xc8
};
static_assert(__builtin_offsetof(UnkAbility_l3000cc, def) == 0xc8, "layout");

struct UnkEnergyWave_l2fff58 {
    u8 pad_0x0[0x40];
    CRntVector<UnkAbility_l3000cc*> abilities;  // 0x40
};

// Looks up a reflected class by its name's 64-bit id.
inline const CClass* FindClass_l3000cc(const char* name) {
    UnkVersionRegistry* registry = g_unk_7101d4c8d0;
    u64 id = StringCrc64(name, __builtin_strlen(name));
    return reinterpret_cast<const CClass*>(fn_71000a5118(registry, &id));
}

// The first element `pred` accepts, or `last`.
template <class T, class Pred>
inline T* FindIf_l3000cc(T* first, T* last, Pred pred) {
    for (; first != last; ++first) {
        if (pred(*first))
            return first;
    }
    return last;
}

UnkEnergyWaveEntry_l2fff58* fn_71003000cc(UnkEnergyWave_l2fff58* self, const CStrId* name) {
    CRntVector<UnkAbility_l3000cc*>& list = self->abilities;
    UnkAbility_l3000cc** it = FindIf_l3000cc(list.begin(), list.end(),
                                             [id = *name](UnkAbility_l3000cc* a) { return a->def->id == id; });
    UnkAbility_l3000cc* ability = it != list.end() ? *it : nullptr;
    if (ability)
        return reinterpret_cast<UnkEnergyWaveEntry_l2fff58*>(ability);

    const UnkAbilityDef_l2fc970* def = fn_71002fc970(*name);
    if (!def)
        return nullptr;
    const CClass* cls = FindClass_l3000cc(def->name);
    if (!cls)
        return nullptr;
    if (!fn_710009d50c(reinterpret_cast<const ReflectedObject*>(cls)->refl_GetDynamicClass(), fn_7100096100()))
        return nullptr;

    if (fn_710009d50c(cls, fn_71002f8198()) && cls->m_construct) {
        void* p = GetDefaultAllocator()->Allocate(cls->m_size, 8, 5);
        if (p)
            reinterpret_cast<void (*)(void*)>(cls->m_construct)(p);
        ability = static_cast<UnkAbility_l3000cc*>(p);
    }
    ability->Init(self, def);
    list.PushBack(ability);
    return reinterpret_cast<UnkEnergyWaveEntry_l2fff58*>(ability);
}
