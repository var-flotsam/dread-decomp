// UnkTU1501 (CSamusMovement's unit): ends a relax shot by inserting the relax-shot-end track's request, or
// by sending the stealth track's, the crouch or the default end action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CGunComponent.h"
#include "game/CHyperBeamGun.h"
#include "game/CInputComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkGunComponent;
struct UnkComponent_710035131c;
struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;
using base::global::CStrId;

struct UnkShotGun_l9ec09c {
    u8 pad_0x0[0x178];
    bool busy;  // 0x178
};

struct UnkShotOwner_l9ec09c {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkShotGun_l9ec09c* gun;  // 0x2a8
};

struct UnkShotMovement_l9ec09c {
    u8 pad_0x0[0x30];
    UnkShotOwner_l9ec09c* owner;  // 0x30
    u8 pad_0x38[0x7e4 - 0x38];
    bool stealth;  // 0x7e4
};

struct UnkShotArgs_l9ec09c {
    u8 pad_0x0[0xc];
    bool aiming;  // 0xc
};

static bool HyperBeamReady(UnkShotGun_l9ec09c* gun) {
    if (!(*fn_71008407fc(reinterpret_cast<UnkGunComponent*>(gun)) == GameManagerIdTable().field_0x1848))
        return false;
    auto* beam = static_cast<base::reflection::ReflectedObject*>(fn_710083cd30(reinterpret_cast<UnkComponent_710035131c*>(gun)));
    if (beam && !fn_710009d50c(beam->refl_GetDynamicClass(), fn_71008424e8()))
        beam = nullptr;
    return fn_7100845fac(beam);
}

void fn_71009ec09c(UnkShotMovement_l9ec09c* self, UnkShotArgs_l9ec09c* args) {
    UnkShotGun_l9ec09c* gun = self->owner->gun;
    if (gun && HyperBeamReady(gun))
        return;
    UnkInputComponent* input = self->owner->input;
    if (input && fn_710087238c(input))
        return;
    if (gun && gun->busy)
        return;
    if (fn_7100df59a8(g_unk_7101d47310))
        return;
    if (args->aiming && !self->stealth)
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return;

    UnkTrackQuery query = {fn_7100d25908(), nullptr, -1.0f};
    fn_710117b08c(animation, &query);
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    if (query.result) {
        reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(&request);
        if (request.action != -1) {
            CAnimationComponent_SendActionRequestRecordToTrack(
                reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
            return;
        }
    }

    if (self->stealth) {
        UnkTrackQuery stealth = {fn_7100d33d28(), nullptr, -1.0f};
        fn_710117b08c(animation, &stealth);
        UnkTrackRecord* record = static_cast<UnkTrackRecord*>(stealth.result);
        if (record && record->sAction.data != &g_string_pool->empty) {
            u64 key = record->sAction.data->Key();
            UnkSendAction(animation, key, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
        } else {
            u64 key = GameManagerIdTable().field_0x1da8.data->Key();
            UnkSendAction(animation, key, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
        }
        return;
    }

    UnkAnimationComponent* current = self->owner->animation;
    if (current && fn_710117b348(current, fn_7100cf3a18())) {
        u64 key = GameManagerIdTable().field_0xcc8.data->Key();
        UnkSendAction(animation, key, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
    } else {
        u64 key = GameManagerIdTable().field_0x1da8.data->Key();
        UnkSendAction(animation, key, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
    }
}
