// Unit 1501 (CSamusMovement): fills in Samus's jump request (the action from the tweak-jump track, the
// movement state or the id table) and the jump impulse.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSamusInputMovement.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "types.h"

using base::global::StringPoolEntry;

// The movement state's request with the jump's impulse after it.
struct UnkJumpParams_l9ed058 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    f32 impulse_x;  // 0x3c
    f32 impulse_y;  // 0x40
    UnkWordFloat field_0x44;
};
static_assert(sizeof(UnkJumpParams_l9ed058) == 0x48, "layout");

// A track a query resolves, as it fills in a request.
struct UnkJumpTrack_l9ed058 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

// The jump impulse track's tunables.
struct UnkImpulseTrack_l9ed058 {
    u8 pad_0x0[0x18];
    f32 scale_x;    // 0x18
    f32 scale_y;    // 0x1c
    u8 override_x;  // 0x20
    u8 override_y;  // 0x21
};

struct UnkJumpState_l9ed058 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8(UnkJumpParams_l9ed058* params);

    u8 pad_0x8[0x8];
    s32 field_0x10;
};

struct UnkJumpLink_l9ed058 {
    u8 pad_0x0[0x134];
    s32 field_0x134;
    u8 pad_0x138[0x194 - 0x138];
    u8 field_0x194;

    bool IsFree() const { return field_0x134 != 2 || field_0x194 == 0; }
};

struct UnkJumpAim_l9ed058 {
    u8 pad_0x0[0x360];
    bool field_0x360;

    bool IsAiming() { return field_0x360 && !fn_710034f8dc(reinterpret_cast<UnkAimComponent_34f8dc*>(this)); }
};

struct UnkJumpOwner_l9ed058 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x220 - 0x78];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkJumpLink_l9ed058* link;  // 0x2a8
    UnkJumpAim_l9ed058* aim;    // 0x2b0
};
static_assert(__builtin_offsetof(UnkJumpOwner_l9ed058, link) == 0x2a8, "layout");

struct UnkJumpMovement_l9ed058 {
    u8 pad_0x0[0x30];
    UnkJumpOwner_l9ed058* owner;  // 0x30
    u8 pad_0x38[0x8];
    UnkWordFloat direction;  // 0x40
    u8 pad_0x44[0x7c - 0x44];
    f32 field_0x7c;
    u8 pad_0x80[0x154 - 0x80];
    f32 field_0x154;
    u8 pad_0x158[0x1a4 - 0x158];
    f32 field_0x1a4;
    u8 pad_0x1a8[0x1d8 - 0x1a8];
    f32 field_0x1d8;
    f32 field_0x1dc;
    UnkWordFloat field_0x1e0;
    u8 pad_0x1e4[0x7e4 - 0x1e4];
    bool field_0x7e4;
    u8 pad_0x7e5[0x2d08 - 0x7e5];
    UnkJumpState_l9ed058* state;  // 0x2d08
};
static_assert(__builtin_offsetof(UnkJumpMovement_l9ed058, field_0x1e0) == 0x1e0, "layout");
static_assert(__builtin_offsetof(UnkJumpMovement_l9ed058, state) == 0x2d08, "layout");

static inline u64 IdKey_l9ed058(const base::global::CStrId& id) {
    return static_cast<const StringPoolEntry*>(id.data)->Key();
}

static inline base::global::timeline::CTrack* FindTrack_l9ed058(UnkAnimationComponent* animation,
                                                                UnkTrackQuery& query) {
    if (animation)
        fn_710117b08c(animation, &query);
    return query.result;
}

static inline bool IsSpinJumping_l9ed058(UnkAnimationComponent* animation) {
    return animation && fn_710117b348(animation, fn_7100d272e8());
}

static inline f32 Pick_l9ed058(bool first, f32 a, f32 b) {
    return first ? a : b;
}

static inline UnkWordFloat Sign_l9ed058(f32 value) {
    UnkWordFloat sign;
    sign.value = static_cast<f32>((value > 0.0f) - (value < 0.0f));
    return sign;
}

static inline UnkGroundPlayer_b52* Ground_l9ed058(UnkJumpMovement_l9ed058* self) {
    return reinterpret_cast<UnkGroundPlayer_b52*>(self);
}

// Whether Samus aims without the ground check that keeps her from jumping in place.
static inline bool IsAimingFree_l9ed058(UnkJumpMovement_l9ed058* self) {
    UnkJumpAim_l9ed058* aim = self->owner->aim;
    return aim && aim->IsAiming() && !fn_71010d1598(Ground_l9ed058(self));
}

bool fn_71009ed058(UnkGroundMovement_ovb0138* movement, UnkGroundRequest_ovb0138* req) {
    UnkJumpMovement_l9ed058* self = reinterpret_cast<UnkJumpMovement_l9ed058*>(movement);
    UnkJumpParams_l9ed058* params = reinterpret_cast<UnkJumpParams_l9ed058*>(req);
    if (fn_71009e9bb8(reinterpret_cast<UnkSamusMovement_l9e13b4*>(self))) {
        bool facing = fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
        UnkTrackQuery jump = {fn_7100d31368(), nullptr, -1.0f};
        if (base::global::timeline::CTrack* track = FindTrack_l9ed058(self->owner->animation, jump)) {
            reinterpret_cast<UnkJumpTrack_l9ed058*>(track)->vf_0x18(&params->request);
        } else {
            self->state->vf_0xe8(params);
            if (params->request.action == -1) {
                bool aiming = IsAimingFree_l9ed058(self);
                const UnkJumpLink_l9ed058* link = self->owner->link;
                if ((self->field_0x7c > 0.0f || facing) && !IsSpinJumping_l9ed058(self->owner->animation) &&
                    !self->field_0x7e4 && link->IsFree() && !aiming) {
                    params->request.action = IdKey_l9ed058(GameManagerIdTable().field_0x21a0);
                    params->request.insertFlags.bits |= 8;
                } else if (!IsSpinJumping_l9ed058(self->owner->animation)) {
                    if (aiming)
                        params->request.action = 0x3bd70b0741e799c2;
                    else
                        params->request.action = IdKey_l9ed058(GameManagerIdTable().field_0x1570);
                }
            }
        }
        if (params->request.action != -1) {
            UnkWordFloat direction = self->direction;
            if (fn_71010d1598(Ground_l9ed058(self)) || fn_71010d15ac(movement)) {
                UnkJumpState_l9ed058* state = self->state;
                if (state && state->field_0x10 == 3) {
                    direction = Sign_l9ed058(Pick_l9ed058(fn_71010d1598(Ground_l9ed058(self)),
                                                          self->field_0x154, self->field_0x1a4));
                } else if (facing) {
                    direction = Sign_l9ed058(fn_710002614c(&self->owner->transform).m[2]);
                }
            } else {
                bool facing_now = fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
                if (direction.value == 0.0f && facing_now)
                    direction = Sign_l9ed058(fn_710002614c(&self->owner->transform).m[2]);
            }

            UnkTrackQuery impulse = {fn_7100c5c6a8(), nullptr, -1.0f};
            f32 scale_y = 1.0f;
            f32 scale_x = 1.0f;
            bool override_y = false;
            bool override_x = false;
            if (base::global::timeline::CTrack* track = FindTrack_l9ed058(self->owner->animation, impulse)) {
                const UnkImpulseTrack_l9ed058* tunables = reinterpret_cast<const UnkImpulseTrack_l9ed058*>(track);
                override_x = tunables->override_x != 0;
                scale_x = tunables->scale_x;
                scale_y = tunables->scale_y;
                override_y = tunables->override_y != 0;
            }

            UnkWordFloat value = self->field_0x1e0;
            UnkSamusInputSample input = {};
            bool stop = !fn_71010d1598(Ground_l9ed058(self)) && !(facing | fn_71010d15ac(movement));
            fn_71009ecf34(reinterpret_cast<UnkSamusInputMovement*>(self), &input, stop);
            f32 x = override_x ? self->field_0x1d8 : scale_x * (input.x * direction.value);
            f32 y = override_y ? self->field_0x1dc : scale_y * input.y.value;
            params->field_0x38 = 1;
            params->impulse_x = x;
            params->impulse_y = y;
            params->field_0x44 = value;
            params->request.insertFlags.bits |= 1;
        }
    }
    return params->request.action != -1;
}
