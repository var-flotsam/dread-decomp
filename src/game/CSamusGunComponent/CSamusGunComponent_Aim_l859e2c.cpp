// CSamusGunComponent unit (unit 1315 of tools/tu_map.py): tells the callback set at +0x198 `true`, then,
// when the owner's animation component is a CSamusAnimationComponent, sends it a 0x80 under the id of
// fn_710085a1e8 or fn_710085961c, picked by `aiming` and the autofocus camera. Names and layouts are
// placeholders.
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/AnimTime.h"
#include "game/CCameraComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CSamusGunComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::DeferredCallback;
using base::DeferredSet;
using base::reflection::ReflectedObject;


struct UnkSamusGunOwner_l859e2c {
    u8 pad_0x0[0x220];
    ReflectedObject* animation;  // 0x220
    u8 pad_0x228[0x48];
    UnkInventory* inventory;  // 0x270
};

struct UnkSamusGun_l859e2c {
    u8 pad_0x0[0x30];
    UnkSamusGunOwner_l859e2c* owner;  // 0x30
    u8 pad_0x38[0x160];
    DeferredSet<DeferredCallback<bool>> field_0x198;
    u8 pad_0x198[0x384 - 0x198 - sizeof(DeferredSet<DeferredCallback<bool>>)];
    f32 field_0x384;
};
static_assert(__builtin_offsetof(UnkSamusGun_l859e2c, field_0x384) == 0x384, "layout");

// The autofocus aim camera controller: its flag at +0x240.
struct UnkAutofocusCtrl_l859e2c : ReflectedObject {
    u8 pad_0x8[0x238];
    bool field_0x240;
};

// Two keys of the gun, under the names their own files give the object.
struct UnkEnergyGun_A4_b76;
struct UnkSamusGun_b58;
u64 fn_710085a1e8(UnkEnergyGun_A4_b76* self);

static inline CGameBBPropID& Qid_l859e2c(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

// Whether the camera is the autofocus aim camera with its flag clear, for an owner holding the central
// unit's energy.
static inline bool AutofocusFree(UnkInventory* inventory) {
    if (!inventory || !fn_71011428bc(inventory, Qid_l859e2c(g_unk_717275ac18)))
        return false;
    void* camera = fn_7100defcec(g_unk_7101d47310);
    if (!camera)
        return false;
    ReflectedObject* ctrl = fn_71010e37f4(camera);
    if (!ctrl || !fn_710009d50c(ctrl->refl_GetDynamicClass(), fn_7100720464()))
        return false;
    return !static_cast<UnkAutofocusCtrl_l859e2c*>(ctrl)->field_0x240;
}

// CLEANUP(steering): goto: keeps the three sends' value arguments in slots of their own
void fn_7100859e2c(UnkSamusGun_l859e2c* self, bool aiming) {
    using base::reflection::UnkReflTypeIdArg;
    bool arg = true;
    fn_71000303c0(&self->field_0x198, &arg);
    ReflectedObject* animation = self->owner->animation;
    if (!animation || !fn_710009d50c(animation->refl_GetDynamicClass(), fn_7100713bb0()))
        return;
    u64 hash;
    // Gotos keep the branches' stack slots apart (see below).
    if (!aiming)
        goto idle;
    self->field_0x384 = 0.0f;
    // As above.
    if (!AutofocusFree(self->owner->inventory))
        goto aim;
    {
        // The value argument is a 4-byte id in an 8-byte-aligned slot.
        alignas(8) u32 focus_value;
        UnkReflTypeIdArg focus_type;
        hash = fn_710085a1e8(reinterpret_cast<UnkEnergyGun_A4_b76*>(self));
        focus_value = 0x80;
        focus_type.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, 0x5d523009b8f43e5f, reinterpret_cast<UnkReflTypeIdArg*>(&focus_value),
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &focus_type);
    }
    return;
    // The gotos skip the declarations below, so they get no lifetime markers and keep slots of their own.
    alignas(8) u32 aim_value;
    UnkReflTypeIdArg aim_type;
    alignas(8) u32 idle_value;
    UnkReflTypeIdArg idle_type;
aim:
    hash = CSamusGunComponent_GetPrimaryWeaponKey(reinterpret_cast<UnkSamusGun_b58*>(self));
    aim_value = 0x80;
    aim_type.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0x5d523009b8f43e5f, reinterpret_cast<UnkReflTypeIdArg*>(&aim_value),
                                          &g_action_blend_time_default, &g_anim_time_ref_end, &aim_type);
    return;
idle:
    self->field_0x384 = 0.25f;
    hash = fn_710085a1e8(reinterpret_cast<UnkEnergyGun_A4_b76*>(self));
    idle_value = 0x80;
    idle_type.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0x5d523009b8f43e5f, reinterpret_cast<UnkReflTypeIdArg*>(&idle_value),
                                          &g_action_blend_time_default, &g_anim_time_ref_start, &idle_type);
}
