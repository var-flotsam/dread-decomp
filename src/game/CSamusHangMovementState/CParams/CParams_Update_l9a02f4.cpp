// CSamusHangMovementState (unit 1463): the hang's update. Counts the time and, while she hangs from a ledge, holds
// her still and reads the stick for a jump off the ledge (fn_71009a0f30) or a climb (slot 0x98); once she no longer
// hangs it asks for the next state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CMovementComponent.h"
#include "game/CSamusMovementState/Update.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassIgnoreClimbTrack.h"
#include "reflected/CSamusHangMovementState/CTunableSamusHangMovementState.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkSamusHangState3_ovb0041;
struct UnkHangParams_l9a0c80;
struct UnkHangState_l9a0984;
struct UnkSamusMovement_l9eaf78;
struct UnkHangState_l9a02f4;
struct UnkHangUpdate_l9a02f4;
void fn_71009a0104(UnkSamusHangState3_ovb0041* self);
void fn_71009a0c80(UnkHangParams_l9a0c80* self);
void fn_71009a0984(UnkHangState_l9a0984* self);
bool fn_71009a0f30(UnkHangState_l9a02f4* self, UnkHangUpdate_l9a02f4* update);
bool fn_7100342ee4(u32 region, f32 x, f32 y);
char* fn_710034eaa8(char* p0, u32 p1);
bool fn_71009eaf78(UnkSamusMovement_l9eaf78* self, const u64* key, void* arg, u32 value,
                   const base::math::Vector3* from, base::math::Vector3* out);

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest_l9a02f4() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l9a02f4 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkNextStateParams_l9a02f4 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l9a02f4 field_0x3c;
    u32 field_0x44;

    explicit UnkNextStateParams_l9a02f4(void* state_vtable)
        : vtable(g_unk_7101a22cb8 + 2), request(DefaultRequest_l9a02f4()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkNextStateParams_l9a02f4) == 0x48, "layout");

// What the update is given: the frame time and where she is.
struct UnkHangUpdate_l9a02f4 {
    f32 dt;
    Transform placement;  // 0x4
};

extern CSamusHangMovementState::CTunableSamusHangMovementState g_tunable_samus_hang_movement_state;

// The hang's tunable as it is read here: its flag is tested as one bit.
struct UnkHangTunable_l9a02f4 {
    u8 pad_0x0[0x22];
    bool allow_early_climb : 1;  // 0x22, bAllowPreInputResetClimbToMorphBall
    f32 min_climb_time;          // 0x24, fTimeToIgnoreFastClimbAfterMorphBall
};
static_assert(__builtin_offsetof(UnkHangTunable_l9a02f4, min_climb_time) == 0x24, "tunable layout");

static inline const UnkHangTunable_l9a02f4& HangTunable() {
    return reinterpret_cast<const UnkHangTunable_l9a02f4&>(g_tunable_samus_hang_movement_state);
}


struct UnkAimLimits_l9a02f4 {
    u8 pad_0x0[0xbc];
    f32 jump_off_angle;  // 0xbc
};

struct UnkHangIds_l9a02f4 {
    u8 pad_0x0[0x12f0];
    base::global::CStrId field_0x12f0;
};
static_assert(__builtin_offsetof(UnkHangIds_l9a02f4, field_0x12f0) == 0x12f0, "id table layout");

struct UnkHangGrabState_l9a02f4 {
    u8 pad_0x0[0x10];
    s32 id;
};

struct UnkHangGrab_l9a02f4 {
    u8 pad_0x0[0x50];
    UnkHangGrabState_l9a02f4* state;  // 0x50
    u8 pad_0x58[0x360 - 0x58];
    bool grabbing;  // 0x360

    bool InState(s32 id) const { return state && state->id == id; }
};

struct UnkHangGun_l9a02f4 {
    u8 pad_0x0[0x130];
    bool field_0x130;
};

struct UnkHangInput_l9a02f4 {
    u8 pad_0x0[0x9ec];
    f32 x;         // 0x9ec
    f32 y;         // 0x9f0
    f32 strength;  // 0x9f4
};

struct UnkHangOwner_l9a02f4 {
    u8 pad_0x0[0x1d8];
    UnkHangInput_l9a02f4* input;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkHangGun_l9a02f4* gun;    // 0x2a8
    UnkHangGrab_l9a02f4* grab;  // 0x2b0
};

struct UnkHangShape_l9a02f4 {
    u8 pad_0x0[0x158];
    void* field_0x158;
};

struct UnkHangMovement_l9a02f4;
struct UnkHangMovementVtable_l9a02f4 {
    void* slots_0x0[0x3b8 / 8];
    bool (*vf_0x3b8)(UnkHangMovement_l9a02f4* self);
};

struct UnkHangMovement_l9a02f4 {
    UnkHangMovementVtable_l9a02f4* vtable;
    u8 pad_0x8[0x3b8 - 0x8];
    UnkHangShape_l9a02f4* field_0x3b8;
    UnkHangShape_l9a02f4* field_0x3c0;
    u8 pad_0x3c8[0x3d0 - 0x3c8];
    u32 field_0x3d0;
    u8 pad_0x3d4[0x5368 - 0x3d4];
    f32 since_morph_ball;  // 0x5368, negative when there was none

    void* Shape() const {
        UnkHangShape_l9a02f4* shape = field_0x3c0;
        if (!shape)
            shape = field_0x3b8;
        return shape ? shape->field_0x158 : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkHangMovement_l9a02f4, since_morph_ball) == 0x5368, "movement layout");

struct UnkHangMachine_l9a02f4 {
    u8 pad_0x0[0xa4];
    s32 current;  // 0xa4
};

struct UnkHangLedgeRef_l9a02f4 {
    u8 pad_0x0[0x10];
    void* ledge;  // 0x10
};

struct UnkHangStateVtable_l9a02f4 {
    void* slots_0x0[0x98 / 8];
    void (*vf_0x98)(UnkHangState_l9a02f4* self);  // climbs up
};

struct UnkHangState_l9a02f4 {
    UnkHangStateVtable_l9a02f4* vtable;
    UnkHangMachine_l9a02f4* machine;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkHangOwner_l9a02f4* owner;        // 0x30
    UnkHangMovement_l9a02f4* movement;  // 0x38
    u8 pad_0x40[0x1a8 - 0x40];
    f32 ledge_side;  // 0x1a8
    u8 pad_0x1ac[0x1b8 - 0x1ac];
    UnkHangLedgeRef_l9a02f4* ledge;  // 0x1b8
    bool field_0x1c0;
    f32 time;  // 0x1c4
    u8 pad_0x1c8[0x1d0 - 0x1c8];
    bool moved_x;  // 0x1d0
    bool moved_y;  // 0x1d1
    u8 pad_0x1d2[0x1dc - 0x1d2];
    bool grab_moved_x;  // 0x1dc
    bool grab_moved_y;  // 0x1dd
};
static_assert(__builtin_offsetof(UnkHangState_l9a02f4, grab_moved_x) == 0x1dc, "state layout");

static inline f32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

static inline void Stop(UnkHangMovement_l9a02f4* movement) {
    Vector3 still(0.0f, 0.0f, 0.0f);
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&still), true);
}

static inline f32 JumpOffAngle() {
    return reinterpret_cast<const UnkAimLimits_l9a02f4&>(g_tunable_aim).jump_off_angle;
}

// Whether the stick points where she jumps off the ledge: up, or away from the ledge by more than `limit`.
static inline bool PointsAway(UnkHangState_l9a02f4* self, const CVector3D& stick, f32 limit) {
    return fn_7100342ee4(2, stick.x, stick.y) ||
           (atan2f(stick.y, fabsf(stick.x)) > limit && Sign(stick.x) != Sign(self->ledge_side));
}

// Whether the stick points where she climbs up.
static inline bool PointsUp(const CVector3D& stick) {
    return fn_7100342ee4(6, stick.x, stick.y);
}

// Whether her way from `from` is clear for the action `id`.
static inline bool IsClear(UnkHangMovement_l9a02f4* movement, const u64& id, void* shape, u32 value,
                           const Vector3& from) {
    return fn_71009eaf78(reinterpret_cast<UnkSamusMovement_l9eaf78*>(movement), &id, shape, value, &from, nullptr);
}

static inline void LetGo(UnkHangState_l9a02f4* self) {
    Stop(self->movement);
    fn_71009a0984(reinterpret_cast<UnkHangState_l9a0984*>(self));
}

// Whether nothing she does keeps her from leaving the hang.
static inline bool CanLeave(UnkHangState_l9a02f4* self) {
    if (self->movement->vtable->vf_0x3b8(self->movement))
        return false;
    UnkHangOwner_l9a02f4* owner = self->owner;
    if (!owner)
        return false;
    UnkHangGrab_l9a02f4* grab = owner->grab;
    if (!grab || grab->InState(2) || grab->grabbing)
        return false;
    UnkAnimationComponent* animation = owner->animation;
    if (!animation || fn_710117b348(animation, CCharClassIgnoreClimbTrack::refl_GetClass()))
        return false;
    UnkHangGun_l9a02f4* gun = self->owner->gun;
    if (gun && gun->field_0x130 && grab->InState(3))
        return false;
    return true;
}

void fn_71009a02f4(void* object, void* arg) {
    UnkHangState_l9a02f4* self = static_cast<UnkHangState_l9a02f4*>(object);
    UnkHangUpdate_l9a02f4* update = static_cast<UnkHangUpdate_l9a02f4*>(arg);
    fn_71009b0d24(self, update);
    self->time = update->dt + self->time;

    UnkHangOwner_l9a02f4* owner = self->owner;
    if (!owner)
        return;
    UnkHangGrab_l9a02f4* grab = owner->grab;
    UnkAnimationComponent* animation = owner->animation;
    if (!grab || !animation)
        return;
    fn_71009a0104(reinterpret_cast<UnkSamusHangState3_ovb0041*>(self));

    if (!fn_71009e12d0(self->movement)) {
        if (self->machine->current == 15) {
            UnkNextStateParams_l9a02f4 params(g_unk_7101a22d18 + 2);
            fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->machine),
                          reinterpret_cast<UnkAirRequest_B71a6*>(&params));
        }
        return;
    }
    if (self->field_0x1c0 || !self->ledge) {
        LetGo(self);
        return;
    }
    if (!self->ledge->ledge) {
        LetGo(self);
        return;
    }
    Stop(self->movement);
    fn_71009a0c80(reinterpret_cast<UnkHangParams_l9a0c80*>(self));

    // The stick: its direction and how far it is pushed.
    CVector3D stick;
    if (UnkHangInput_l9a02f4* input = self->owner->input) {
        stick.x = input->x;
        stick.y = input->y;
        stick.z = input->strength;
    } else {
        stick.x = 0.0f;
        stick.y = 0.0f;
        stick.z = 0.0f;
    }

    if (self->grab_moved_x && self->grab_moved_y) {
        const bool clear =
            IsClear(self->movement,
                    reinterpret_cast<const UnkHangIds_l9a02f4&>(GameManagerIdTable()).field_0x12f0.data->Key(),
                    self->movement->Shape(), self->movement->field_0x3d0, update->placement.GetTranslation());
        if (clear || HangTunable().allow_early_climb) {
            const f32 since = self->movement->since_morph_ball;
            if ((since < 0.0f || since > HangTunable().min_climb_time) &&
                !fn_710117b348(animation, fn_7100bfb658())) {
                const f32 limit = JumpOffAngle();
                if (stick.z > 0.2f && PointsAway(self, stick, limit) && CanLeave(self))
                    fn_71009a0f30(self, update);
            }
        }
        if (stick.z > 0.2f && PointsUp(stick) && CanLeave(self))
            self->vtable->vf_0x98(self);
    }

    if (self->moved_x && self->moved_y && self->grab_moved_x && self->grab_moved_y && CanLeave(self)) {
        const f32 limit = JumpOffAngle();
        if (!(stick.z > 0.2f))
            return;
        if (PointsAway(self, stick, limit)) {
            fn_71009a0f30(self, update);
        } else if (PointsUp(stick)) {
            fn_710034eaa8(reinterpret_cast<char*>(grab), 5);
            self->vtable->vf_0x98(self);
        }
    }
}
