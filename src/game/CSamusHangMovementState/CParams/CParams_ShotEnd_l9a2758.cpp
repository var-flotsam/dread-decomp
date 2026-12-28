// CSamusHangMovementState::CParams unit: on a CCharClassCheckHangShotEndEvent, unless the owner's gun is busy
// or holds a ready hyper beam, or the game manager says so, sends the owner's animation component the shot-end
// request (the stealth tweak track's, or the id table's default).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/CHyperBeamGun.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkGunComponent;
struct UnkComponent_710035131c;
using base::global::CStrId;

struct UnkHangShotGun_l9a2758 {
    u8 pad_0x0[0x178];
    bool busy;  // 0x178
};

struct UnkHangShotOwner_l9a2758 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkHangShotGun_l9a2758* gun;  // 0x2a8
};

struct UnkHangShotMovement_l9a2758 {
    u8 pad_0x0[0x7e4];
    bool stealth;  // 0x7e4
};

struct UnkHangShotParams_l9a2758 {
    u8 pad_0x0[0x30];
    UnkHangShotOwner_l9a2758* owner;        // 0x30
    UnkHangShotMovement_l9a2758* movement;  // 0x38
};

struct UnkHangShotEvent_l9a2758 : base::reflection::ReflectedObject {
    u8 pad_0x8[4];
    bool stealth_only_check;  // 0xc
};

static bool HyperBeamReady(UnkHangShotGun_l9a2758* gun) {
    if (!(*fn_71008407fc(reinterpret_cast<UnkGunComponent*>(gun)) == GameManagerIdTable().field_0x1848))
        return false;
    auto* beam = static_cast<base::reflection::ReflectedObject*>(fn_710083cd30(reinterpret_cast<UnkComponent_710035131c*>(gun)));
    if (beam && !fn_710009d50c(beam->refl_GetDynamicClass(), fn_71008424e8()))
        beam = nullptr;
    return fn_7100845fac(beam);
}

// Whether the owner's gun keeps the shot going: a ready hyper beam or a busy gun.
static bool GunBusy(UnkHangShotOwner_l9a2758* owner) {
    if (!owner)
        return false;
    UnkHangShotGun_l9a2758* gun = owner->gun;
    if (!gun)
        return false;
    return HyperBeamReady(gun) || gun->busy;
}

void fn_71009a2758(UnkHangShotParams_l9a2758* self, UnkHangShotEvent_l9a2758* event) {
    if (!fn_710009d50c(event->refl_GetDynamicClass(), fn_7100cafed8()))
        return;
    if (GunBusy(self->owner) || fn_7100df59a8(g_unk_7101d47310))
        return;
    if (event->stealth_only_check && !self->movement->stealth)
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return;

    base::reflection::UnkReflTypeIdArg mode;
    const CStrId* id = &GameManagerIdTable().field_0x1320;
    UnkTrackQuery query;
    if (self->movement->stealth) {
        query = {fn_7100d33d28(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);
        if (query.result) {
            const CStrId& action = static_cast<UnkTrackRecord*>(query.result)->sAction;
            if (action.data != &g_string_pool->empty)
                id = &action;
        }
    }
    u64 hash = id->data->Key();
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &mask);
}
