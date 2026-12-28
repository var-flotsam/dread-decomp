// CSamusMagnetGloveMovementState::CParams unit: when the owner's gun (+0x2a8) is busy, holds a ready hyper beam
// or the game manager says so, plays the transition to the shooting pose on the owner's animation component
// (+0x220) unless an ignore track plays; the tweak track or the params' pose kind picks the animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CGunComponent.h"
#include "game/CHyperBeamGun.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkGunComponent;
using base::global::CStrId;

struct UnkMagnetGun_l9aadf4 {
    u8 pad_0x0[0x178];
    bool busy;  // 0x178
};

struct UnkMagnetOwner_l9aadf4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkMagnetGun_l9aadf4* gun;  // 0x2a8
};

struct UnkMagnetParams_l9aadf4 {
    u8 pad_0x0[0x30];
    UnkMagnetOwner_l9aadf4* owner;  // 0x30
    u8 pad_0x38[0x1c0 - 0x38];
    s32 pose_kind;  // 0x1c0
};

// The track that fills the request in.
struct UnkMagnetTrack_l9aadf4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

// A small flag value whose constructors are not constexpr, so its static is guarded.
struct UnkFlags_l9aadf4 {
    u32 value;
    UnkFlags_l9aadf4() { value = 0; }
};

inline const UnkFlags_l9aadf4& UnkNone_l9aadf4() {
    static UnkFlags_l9aadf4 s_value;
    return s_value;
}

static bool HyperBeamReady(UnkMagnetGun_l9aadf4* gun) {
    UnkGunComponent* component = reinterpret_cast<UnkGunComponent*>(gun);
    if (!(*fn_71008407fc(component) == GameManagerIdTable().field_0x1848))
        return false;
    base::reflection::ReflectedObject* beam = fn_71008407d8(component);
    if (beam && !fn_710009d50c(beam->refl_GetDynamicClass(), fn_71008424e8()))
        beam = nullptr;
    return fn_7100845fac(beam);
}

void fn_71009aadf4(UnkMagnetParams_l9aadf4* self) {
    UnkMagnetOwner_l9aadf4* owner = self->owner;
    UnkMagnetGun_l9aadf4* gun = owner->gun;
    if (!gun)
        return;
    UnkAnimationComponent* animation = owner->animation;
    if (!gun->busy && !HyperBeamReady(gun) && !fn_7100df59a8(g_unk_7101d47310))
        return;
    if (fn_710117b348(animation, fn_7100c2f4bc()))
        return;

    // A time of 0.12 seconds.
    u32 flags = UnkNone_l9aadf4().value;
    ActionInsertRequest request(ActionBlendTime{kNoBoneMask, {0.12f, kAnimTimeSeconds}}, ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    request.insertFlags.bits = flags;

    UnkTrackQuery query = {fn_7100c5bb9c(), nullptr, -1.0f};
    if (fn_710117b08c(animation, &query)) {
        reinterpret_cast<UnkMagnetTrack_l9aadf4*>(query.result)->vf_0x18(&request);
    } else {
        switch (self->pose_kind) {
        case 0:
            request.action = 0x4b74211df45a05d6;
            break;
        case 1:
        case 2:
            request.action = 0x61a7ccfa79dc6f0c;
            break;
        }
    }
    if (request.action == -1)
        return;
    CAnimationComponent_SendActionRequestRecordToTrack(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                  reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6);
}
