// CInventoryComponent unit (tools/tu_map.py unit 2710): stores a missile amount, flags it in the game
// blackboard and sets the current and maximum missile items of every inventory component to it, then
// refreshes every missile gun of each one's owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CGunComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CMissileBaseGun.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;

extern CType g_unk_7172a09558 __attribute__((visibility("hidden")));  // CInventoryComponent's type

struct UnkMissileState_l1403b0 {
    u8 pad_0x0[0x24];
    s32 missiles;
};

struct UnkListedActor_l1403b0 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;
};

struct UnkGunRef_l1403b0 {
    ReflectedObject* gun;
};

struct UnkGunSlot_l1403b0 {
    UnkGunRef_l1403b0* ref;
    u8 pad_0x8[0x20];
};

struct UnkGunList_l1403b0 {
    UnkGunSlot_l1403b0* data;
    u32 count;
};

struct UnkOwner_l1403b0 {
    u8 pad_0x0[0x2a8];
    char* guns;
};

struct UnkInventoryComponent_l1403b0 {
    u8 pad_0x0[0x30];
    UnkOwner_l1403b0* owner;
};

static inline const CGameBBPropID& DefId_l1403b0(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), CStrId::Empty());
    return qid;
}

template <class T>
static inline void SetValue_l1403b0(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                                    const CType* (*type)(), const T& value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = type();
            v.value = const_cast<T*>(&value);
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}

void fn_71011403b0(UnkMissileState_l1403b0* self, s32 missiles) {
    self->missiles = missiles;
    if (g_unk_7101d47310 == nullptr ||
        !fn_7100de9460(reinterpret_cast<char*>(g_unk_7101d47310),
                       reinterpret_cast<const base::UnkStrIdMember*>(&g_unk_7172a092b0)))
        return;

    UnkGameManager* manager = g_unk_7101d47310;
    SetValue_l1403b0(&manager->field_0x968, GameManagerIdTable().field_0x1148, DefId_l1403b0(g_unk_7172758df0),
                     base::reflection::ValueType<bool>, true);

    UnkGameManagerIdList* list = fn_7100de94cc(g_unk_7101d47310, &g_unk_7172a092b0);
    f32 amount = missiles;
    for (u64 i = 0; i < list->count; ++i) {
        auto* actor = static_cast<UnkListedActor_l1403b0*>(list->data[i]);
        if (actor == nullptr)
            continue;
        ReflectedObject* component = actor->component;
        if (component == nullptr)
            continue;
        const CType* type = component->refl_GetDynamicClass();
        fn_71011408c4();
        if (!fn_710009d50c(type, &g_unk_7172a09558))
            continue;
        auto* inventory = reinterpret_cast<UnkInventory*>(component);
        fn_7101142a28(inventory, DefId_l1403b0(g_unk_717275a218), true, true, true, amount, 0.0f);
        fn_7101142a28(inventory, DefId_l1403b0(g_unk_717275a1d8), true, true, true, amount, 0.0f);

        char* guns = reinterpret_cast<UnkInventoryComponent_l1403b0*>(component)->owner->guns;
        if (guns == nullptr)
            continue;
        auto* slots = reinterpret_cast<UnkGunList_l1403b0*>(fn_7100840884(guns));
        UnkGunSlot_l1403b0* end = slots->data + slots->count;
        for (UnkGunSlot_l1403b0* slot = slots->data; slot != end; ++slot) {
            ReflectedObject* gun = slot->ref->gun;
            if (gun == nullptr)
                continue;
            if (fn_710009d50c(gun->refl_GetDynamicClass(), fn_710084fd8c()))
                fn_710084f8c4(gun);
        }
    }
}
