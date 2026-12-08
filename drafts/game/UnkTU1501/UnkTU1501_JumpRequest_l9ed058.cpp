// Unit 1501 (tools/tu_map.py, CSamusMovement): fills in Samus's jump request: the action from the tweak-jump
// track, the movement state or the id table, then the impulse from the input, the facing and the impulse
// track. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSamusInputMovement.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkSamusMovement_l9e13b4;
bool fn_71009e9bb8(UnkSamusMovement_l9e13b4* self);
struct UnkGroundMovement_ovb0138;
bool fn_71010d15ac(UnkGroundMovement_ovb0138* movement);
const base::reflection::CClass* fn_7100c5c6a8();  // CCharClassTweakJumpImpulseTrack::refl_GetClass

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
    f32 scale_x;  // 0x18
    f32 scale_y;  // 0x1c
    bool override_x;  // 0x20
    bool override_y;  // 0x21
};

struct UnkJumpState_l9ed058;
struct UnkJumpStateVtable_l9ed058 {
    void* pad_0x0[0x1d];
    void (*vf_0xe8)(UnkJumpState_l9ed058* self, UnkJumpParams_l9ed058* params);
};

struct UnkJumpState_l9ed058 {
    UnkJumpStateVtable_l9ed058* vtable;
    u8 pad_0x8[0x8];
    s32 field_0x10;
};

struct UnkJumpLink_l9ed058 {
    u8 pad_0x0[0x134];
    s32 field_0x134;
    u8 pad_0x138[0x194 - 0x138];
    bool field_0x194;
};

struct UnkJumpAim_l9ed058 {
    u8 pad_0x0[0x360];
    bool field_0x360;
};

struct UnkJumpOwner_l9ed058 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x220 - 0x78];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkJumpLink_l9ed058* link;  // 0x2a8
    UnkJumpAim_l9ed058* aim;  // 0x2b0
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

struct UnkJumpIds_l9ed058 {
    u8 pad_0x0[0x21a0];
    base::global::CStrId field_0x21a0;
};

static inline bool IsSpinJumping_l9ed058(UnkAnimationComponent* animation) {
    return animation && fn_710117b348(animation, fn_7100d272e8());
}

static inline UnkWordFloat Sign_l9ed058(f32 value) {
    UnkWordFloat sign;
    sign.value = static_cast<f32>((value > 0.0f) - (value < 0.0f));
    return sign;
}

static inline UnkGroundPlayer_b52* Ground_l9ed058(UnkJumpMovement_l9ed058* self) {
    return reinterpret_cast<UnkGroundPlayer_b52*>(self);
}

static inline UnkGroundMovement_ovb0138* Movement_l9ed058(UnkJumpMovement_l9ed058* self) {
    return reinterpret_cast<UnkGroundMovement_ovb0138*>(self);
}

static void SetImpulse_l9ed058(UnkJumpMovement_l9ed058* self, UnkJumpParams_l9ed058* params, bool facing);

bool fn_71009ed058(UnkJumpMovement_l9ed058* self, UnkJumpParams_l9ed058* params) {
    if (!fn_71009e9bb8(reinterpret_cast<UnkSamusMovement_l9e13b4*>(self)))
        return params->request.action != -1;

    bool facing = fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    UnkTrackQuery jump = {fn_7100d31368(), nullptr, -1.0f};
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && (fn_710117b08c(animation, &jump), jump.result)) {
        reinterpret_cast<UnkJumpTrack_l9ed058*>(jump.result)->vf_0x18(&params->request);
    } else {
        self->state->vtable->vf_0xe8(self->state, params);
        if (params->request.action == -1) {
            bool aiming = false;
            UnkJumpAim_l9ed058* aim = self->owner->aim;
            if (aim && aim->field_0x360 && !fn_710034f8dc(reinterpret_cast<UnkAimComponent_34f8dc*>(aim)))
                aiming = !fn_71010d1598(Ground_l9ed058(self));
            bool chosen = false;
            if (!(self->field_0x7c <= 0.0f && !facing)) {
                UnkJumpLink_l9ed058* link = self->owner->link;
                if (!IsSpinJumping_l9ed058(self->owner->animation) && !self->field_0x7e4 && !aiming &&
                    !(link->field_0x134 == 2 && link->field_0x194)) {
                    const UnkJumpIds_l9ed058& ids =
                        reinterpret_cast<const UnkJumpIds_l9ed058&>(GameManagerIdTable());
                    params->request.action = IdKey_l9ed058(ids.field_0x21a0);
                    params->request.insertFlags.bits |= 8;
                    chosen = true;
                }
            }
            if (!chosen && !IsSpinJumping_l9ed058(self->owner->animation)) {
                if (aiming)
                    params->request.action = 0x3bd70b0741e799c2;
                else
                    params->request.action = IdKey_l9ed058(GameManagerIdTable().field_0x1570);
            }
        }
    }
    if (params->request.action != -1)
        SetImpulse_l9ed058(self, params, facing);
    return params->request.action != -1;
}

// Fills in the jump's impulse from the input, the facing and the impulse track.
static void SetImpulse_l9ed058(UnkJumpMovement_l9ed058* self, UnkJumpParams_l9ed058* params, bool facing) {
    UnkWordFloat direction = self->direction;
    if (fn_71010d1598(Ground_l9ed058(self)) || fn_71010d15ac(Movement_l9ed058(self))) {
        UnkJumpState_l9ed058* state = self->state;
        if (state && state->field_0x10 == 3) {
            direction = Sign_l9ed058(fn_71010d1598(Ground_l9ed058(self)) ? self->field_0x154 : self->field_0x1a4);
        } else if (facing) {
            direction = Sign_l9ed058(fn_710002614c(&self->owner->transform).m[2]);
        }
    } else {
        bool facing_now = fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
        if (direction.value == 0.0f && facing_now)
            direction = Sign_l9ed058(fn_710002614c(&self->owner->transform).m[2]);
    }

    UnkTrackQuery impulse = {fn_7100c5c6a8(), nullptr, -1.0f};
    f32 scale_x = 1.0f;
    f32 scale_y = 1.0f;
    bool override_x = false;
    bool override_y = false;
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && (fn_710117b08c(animation, &impulse), impulse.result)) {
        const UnkImpulseTrack_l9ed058* track = reinterpret_cast<const UnkImpulseTrack_l9ed058*>(impulse.result);
        override_x = track->override_x;
        scale_x = track->scale_x;
        scale_y = track->scale_y;
        override_y = track->override_y;
    }

    UnkWordFloat value = self->field_0x1e0;
    UnkSamusInputSample input = {};
    bool stop = !fn_71010d1598(Ground_l9ed058(self)) && !fn_71010d15ac(Movement_l9ed058(self)) && !facing;
    fn_71009ecf34(reinterpret_cast<UnkSamusInputMovement*>(self), &input, stop);
    f32 x = override_x ? self->field_0x1d8 : scale_x * (input.x * direction.value);
    f32 y = override_y ? self->field_0x1dc : scale_y * input.y.value;
    params->field_0x38 = 1;
    params->impulse_x = x;
    params->impulse_y = y;
    params->field_0x44 = value;
    params->request.insertFlags.bits |= 1;
}
