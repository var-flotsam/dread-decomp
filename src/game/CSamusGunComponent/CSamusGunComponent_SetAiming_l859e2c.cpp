// CSamusGunComponent unit (unit 1315 of tools/tu_map.py): tells the callback set at +0x198 `true`, then,
// when the owner's animation component is a CSamusAnimationComponent, sends it a 0x80 under the id of
// fn_710085a1e8 or fn_710085961c, picked by `primary` (whether the primary gun fires) and the autofocus camera.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
#include "game/UnkActionSend.h"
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
    CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310);
    if (!camera)
        return false;
    ReflectedObject* ctrl = fn_71010e37f4(camera);
    if (!ctrl || !fn_710009d50c(ctrl->refl_GetDynamicClass(), fn_7100720464()))
        return false;
    return !static_cast<UnkAutofocusCtrl_l859e2c*>(ctrl)->field_0x240;
}

// The animation track the gun's actions play on.
static const u64 kGunTrack = 0x5d523009b8f43e5f;

void fn_7100859e2c(UnkSamusGun_l859e2c* self, bool primary) {
    bool arg = true;
    fn_71000303c0(&self->field_0x198, &arg);
    ReflectedObject* animation = self->owner->animation;
    if (!animation || !fn_710009d50c(animation->refl_GetDynamicClass(), fn_7100713bb0()))
        return;
    UnkEnergyGun_A4_b76* gun = reinterpret_cast<UnkEnergyGun_A4_b76*>(self);
    if (primary) {
        self->field_0x384 = 0.0f;
        if (AutofocusFree(self->owner->inventory))
            UnkSendAction(animation, fn_710085a1e8(gun), kGunTrack, 0x80, base::global::timeline::AllLayers().bits);
        else
            UnkSendAction(animation,
                          CSamusGunComponent_GetPrimaryWeaponKey(reinterpret_cast<UnkEnergyGun_ovb0070*>(self)),
                          kGunTrack, 0x80, g_action_blend_time_default, g_anim_time_ref_end,
                          base::global::timeline::AllLayers().bits);
    } else {
        self->field_0x384 = 0.25f;
        UnkSendAction(animation, fn_710085a1e8(gun), kGunTrack, 0x80, base::global::timeline::AllLayers().bits);
    }
}
