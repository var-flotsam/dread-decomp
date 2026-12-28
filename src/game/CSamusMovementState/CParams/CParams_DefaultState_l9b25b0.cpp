// CSamusMovementState's unit (tools/tu_map.py unit 1468): when the animation has a CCharClassForceDefaultActionTrack
// (or when `forced`), builds the request for the next action from the movement's state and hands it to
// fn_710098ae04, unless the object at +0x8 refuses it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassCheckFloorHitExtraDistanceTrack.h"
#include "reflected/CCharClassForceDefaultActionTrack.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

// TActionInsertFlagset with an assignment of its own, so that a request's assignment copies its two flag
// sets one by one after the block of plain members.
struct UnkInsertFlags_l9b25b0 {
    u32 bits;

    explicit UnkInsertFlags_l9b25b0(u32 bits_) : bits(bits_) {}
    UnkInsertFlags_l9b25b0(const UnkInsertFlags_l9b25b0& other) = default;
    UnkInsertFlags_l9b25b0& operator=(const UnkInsertFlags_l9b25b0& other) {
        bits = other.bits;
        return *this;
    }
};

// ActionInsertRequest with those flag sets.
struct UnkInsertRequest_l9b25b0 {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l9b25b0 insertFlags;  // 0x24
    UnkInsertFlags_l9b25b0 layers;       // 0x28

    UnkInsertRequest_l9b25b0(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}
};
static_assert(sizeof(UnkInsertRequest_l9b25b0) == sizeof(ActionInsertRequest), "layout");

static inline const UnkInsertRequest_l9b25b0& AsInsertRequest(const ActionInsertRequest& request) {
    return reinterpret_cast<const UnkInsertRequest_l9b25b0&>(request);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l9b25b0 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), finished as one of its derived classes.
struct UnkStateParams_l9b25b0 {
    void* vtable;
    UnkInsertRequest_l9b25b0 request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l9b25b0 field_0x3c;
    u32 field_0x44;

    explicit UnkStateParams_l9b25b0(void* derived_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkStateParams_l9b25b0) == 0x48, "UnkStateParams_l9b25b0 layout");

// The CCharClassTweakFallActionTrack record: fills in a request.
struct UnkTweakFallTrack_l9b25b0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkInsertRequest_l9b25b0* request);
};

struct UnkMoveStateCur_l9b25b0 {
    void** vtable;
    u8 pad_0x8[0x8];
    u32 field_0x10;

    bool vf_0x130(u32 a, u32 b, void* c) {
        return reinterpret_cast<bool (*)(UnkMoveStateCur_l9b25b0*, u32, u32, void*)>(vtable[0x130 / 8])(this, a, b,
                                                                                                        c);
    }
};

struct UnkMoveStateMachine_l9b25b0 {
    u8 pad_0x0[0x10];
    UnkMoveStateCur_l9b25b0* field_0x10;
};

struct UnkSamusBody_l9b25b0 {
    u8 pad_0x0[0x360];
    bool field_0x360;
};

struct UnkSamusOwner_l9b25b0 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
    u8 pad_0x78[0x1a8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x88];
    UnkSamusBody_l9b25b0* field_0x2b0;
};

struct UnkSamusMovement_l9b25b0 {
    void** vtable;
    u8 pad_0x8[0x38];
    CVector3D field_0x40;
    u8 pad_0x4c[0x30];
    f32 field_0x7c;
    u8 pad_0x80[0x350];
    u32 field_0x3d0;
    u8 pad_0x3d4[0x410];
    bool field_0x7e4;

    UnkCharacterMovement* vf_0x2a8() {
        return reinterpret_cast<UnkCharacterMovement* (*)(UnkSamusMovement_l9b25b0*)>(vtable[0x2a8 / 8])(this);
    }
    bool vf_0x3c0() { return reinterpret_cast<bool (*)(UnkSamusMovement_l9b25b0*)>(vtable[0x3c0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkSamusMovement_l9b25b0, field_0x7e4) == 0x7e4, "UnkSamusMovement_l9b25b0 layout");

struct UnkSamusState_l9b25b0 {
    u8 pad_0x0[0x8];
    UnkMoveStateMachine_l9b25b0* field_0x8;
    u8 pad_0x10[0x20];
    UnkSamusOwner_l9b25b0* owner;        // 0x30
    UnkSamusMovement_l9b25b0* movement;  // 0x38
};

// A query for the force-default track as its caller reads it: the class asked for and the record found.
struct UnkForceDefaultQuery_l9b25b0 {
    const base::reflection::CClass* cls;
    base::global::timeline::CTrack* track;  // 0x8

    bool IsFound() const { return track != nullptr; }
    const CCharClassForceDefaultActionTrack* Track() const {
        return static_cast<const CCharClassForceDefaultActionTrack*>(track);
    }
};

static inline UnkTrackMovement_ovb0021* TrackMovement(UnkSamusMovement_l9b25b0* movement) {
    return reinterpret_cast<UnkTrackMovement_ovb0021*>(movement);
}

// Whether `v` is within 0.001 of zero.
static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

void fn_71009b25b0(UnkSamusState_l9b25b0* self, bool forced) {
    UnkTrackQuery query = {CCharClassForceDefaultActionTrack::refl_GetClass(), nullptr, -1.0f};
    if (UnkAnimationComponent* animation = self->owner->animation)
        fn_710117b08c(animation, &query);
    const UnkForceDefaultQuery_l9b25b0& force = reinterpret_cast<const UnkForceDefaultQuery_l9b25b0&>(query);
    if (!forced && !force.IsFound())
        return;

    UnkStateParams_l9b25b0 params(reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);
    UnkStateParams_l9b25b0 fall_params(g_unk_7101a22ce8 + 0x10);

    UnkSamusMovement_l9b25b0* movement = self->movement;
    if (IsNearZero(movement->field_0x7c)) {
        if (!forced && !force.Track()->brelax)
            return;
        ActionInsertRequest land = fn_71009767f4(TrackMovement(movement), true);
        if (land.action == -1) {
            if (self->movement->field_0x7e4) {
                if (self->movement->vf_0x3c0())
                    land.action = 0x6d2e3762678110fb;
                else
                    land.action = 0xf87a0c5667453849;
            } else {
                land.action = GameManagerIdTable().field_0x1d78.data->Key();
                land.insertFlags.bits |= 1;
            }
        }
        params.request = AsInsertRequest(land);
        if (fn_710117b348(self->owner->animation, CCharClassCheckFloorHitExtraDistanceTrack::refl_GetClass())) {
            bool found;
            {
                // Probes 20 down from the owner.
                UnkCharacterMovement* character = self->movement->vf_0x2a8();
                const base::math::Matrix44& xform = self->owner->xform;
                const u32 mask = self->movement->field_0x3d0;
                const Vector3 pos(xform.m[3], xform.m[7], xform.m[11]);
                const Vector3 down(0.0f, -1.0f, 0.0f);
                found = fn_7100977e50(character, -0.3f, 20.0f, 3.4028235e38f, 0.0f, mask,
                                         reinterpret_cast<const CVector3D*>(&pos), nullptr, nullptr,
                                         reinterpret_cast<const CVector3D*>(&down));
            }
            if (!found) {
                UnkTrackQuery tweak = {fn_7100d2fa08(), nullptr, -1.0f};
                fn_710117b08c(self->owner->animation, &tweak);
                if (tweak.result)
                    reinterpret_cast<UnkTweakFallTrack_l9b25b0*>(tweak.result)->vf_0x18(&fall_params.request);
                fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->field_0x8),
                              reinterpret_cast<UnkAirRequest_B71a6*>(&fall_params));
                return;
            }
        }
    } else {
        const bool allowed = forced || force.Track()->brun;
        const bool usable =
            !force.IsFound() || force.Track()->bWhileAimPressed || !self->owner->field_0x2b0->field_0x360;
        if (!(allowed & usable))
            return;
        bool done = false;
        if (fn_71009ea3e4(reinterpret_cast<UnkSamusMovement*>(movement))) {
            ActionInsertRequest air = fn_71009ed9bc(reinterpret_cast<UnkMovement_l9b3df0*>(self->movement), true);
            if (air.action != -1) {
                params.request = AsInsertRequest(air);
                done = true;
            } else {
                done = fn_710117b348(self->owner->animation, fn_7100d1ab58());
            }
        }
        if (!done) {
            const CVector3D v = self->movement->field_0x40;
            const base::math::Matrix44& m = fn_710002614c(&self->owner->xform);
            const CVector3D front = {m.m[2], m.m[6], m.m[10]};
            const f32 along = v.x * front.x + v.y * front.y + v.z * front.z;
            const bool still = IsNearZero(along);
            if (!(along >= 0.0f || still))
                return;
            ActionInsertRequest fall = fn_7100976944(TrackMovement(self->movement), true);
            if (fall.action == -1) {
                fall.action = GameManagerIdTable().field_0x1e50.data->Key();
                fall.insertFlags.bits |= 1;
            }
            params.request = AsInsertRequest(fall);
        }
    }

    if (UnkMoveStateCur_l9b25b0* current = self->field_0x8->field_0x10) {
        if (current->field_0x10 == 2) {
            CAnimationComponent_SendActionRequestRecordToTrack(
                reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                reinterpret_cast<const UnkRequest_7101176ea8*>(&params.request), 0xf4061ff25a2163d6);
            return;
        }
        if (current->field_0x10 == 3 && !current->vf_0x130(0, 0, nullptr))
            return;
    }
    fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->field_0x8),
                  reinterpret_cast<UnkAirRequest_B71a6*>(&params));
}
