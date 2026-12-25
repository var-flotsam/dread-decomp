// Unit 437 (CAimComponent by its hint): starts the aim. Resets the aim record, plays the aim action the request
// builder picks, takes the angle limits of the pose the owner's movement holds, then points the aim the way the
// owner faces and asks the movement for its aiming state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CGunComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "game/UnkTU58.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "reflected/CSamusHangMovementState/CTunableSamusHangMovementState.h"
#include "reflected/CSamusMagnetGloveMovementState/CTunableSamusMagnetGloveMovementState.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

extern CSamusHangMovementState::CTunableSamusHangMovementState g_tunable_samus_hang_movement_state;
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_71016490f8;  // The unit x axis.

struct UnkMovement2_ovb0048;
struct UnkHangParams_l9a2b98;
struct UnkMovedRecord;
struct UnkAimUpdate_l351830;
struct UnkAimCtrl_l3525a4;
struct UnkPoseMode_l34f934;

UnkMovedRecord* fn_71003478c4(UnkMovedRecord* self, UnkMovedRecord* other);
ActionInsertRequest fn_7100346c38(UnkAimUpdate_l351830* self, u32* first, u32 mode, u32* second);
bool fn_71003451c8(UnkAimCtrl_l3525a4* ctrl, base::math::Vector3* point);
bool fn_71010d2b9c(UnkMovement2_ovb0048* self, Vector3* out);
// The angle limits of a movement's pose, and the flag that goes with them.
void fn_71009a2b98(UnkHangParams_l9a2b98* self, f32* from, f32* to, bool* flag);
void fn_71009ac9f4(UnkPoseMode_l34f934* mode, f32* from, f32* to, bool* flag);
void fn_710098f584(UnkPoseMode_l34f934* mode, f32* from, f32* to, bool* flag);

// The aim record at +0x580 of the component (the one fn_71003478c4 moves).
struct UnkAimRecord_l34f934 {
    u32 field_0x0 = 0;
    f32 field_0x4[14] = {};
    CStrId field_0x40;
    base::UnkRefPtrMember field_0x48 = {nullptr};
    f32 field_0x50[21] = {};

    UnkAimRecord_l34f934() : field_0x40(g_empty_text, true) {}
};
static_assert(sizeof(UnkAimRecord_l34f934) == 0xa8, "layout");

struct UnkPoseMode_l34f934 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkAimMovement_l34f934 {
    void** vtable;
    u8 pad_0x8[0x2d00];
    UnkPoseMode_l34f934* mode;  // 0x2d08

    bool vf_0x3b8() { return reinterpret_cast<bool (*)(UnkAimMovement_l34f934*)>(vtable[0x3b8 / 8])(this); }

    // Whether the current mode lets the movement take the aiming state.
    u32 CanAim() {
        if (mode) {
            switch (mode->kind) {
            case 6:
                return vf_0x3b8();
            case 13:
                return 0;
            }
        }
        return 1;
    }
};

struct UnkAimGun_l34f934 {
    u8 pad_0x0[0x130];
    bool field_0x130;
};

struct UnkAimOwner_l34f934 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x208 - 0x94];
    UnkAimMovement_l34f934* movement;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x80];
    UnkAimGun_l34f934* gun;  // 0x2a8
};

struct UnkAimTunable_l34f934 {
    u8 pad_0x0[0x78];
    f32 delay;  // 0x78
};

struct UnkAim_l34f934 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l34f934* owner;  // 0x30
    u8 pad_0x38[0x278];
    UnkAimTunable_l34f934* tunable;  // 0x2b0
    f32 angle;                       // 0x2b8
    f32 field_0x2bc;
    f32 angle_from;  // 0x2c0
    f32 angle_to;    // 0x2c4
    bool field_0x2c8;
    f32 angle_range;  // 0x2cc
    u8 pad_0x2d0[0x8];
    f32 field_0x2d8;
    u8 pad_0x2dc[0x6c];
    f32 direction[2];  // 0x348
    u8 pad_0x350[0x17c];
    f32 timer;  // 0x4cc
    u8 pad_0x4d0[0x58];
    bool field_0x528;
    u8 pad_0x529[0x57];
    UnkAimRecord_l34f934 record;  // 0x580
    u8 pad_0x628[0x48];
    u32 field_0x670;
    f32 field_0x674;
    u8 pad_0x678[0x24];
    s32 state;  // 0x69c
    bool field_0x6a0;
    bool field_0x6a1;
    bool pending;  // 0x6a2
};
static_assert(__builtin_offsetof(UnkAim_l34f934, record) == 0x580, "layout");
static_assert(__builtin_offsetof(UnkAim_l34f934, state) == 0x69c, "layout");

struct UnkAimTrackInfo_l34f934 {
    u8 pad_0x0[0x24];
    s32 steps;    // 0x24
    f32 pad_0x28;
    f32 length;  // 0x2c
};

typedef u64 UnkU64Align4_l34f934 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), and the kind this function sends (mode 3).
struct UnkMovementParams_l34f934 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 mode;                     // 0x38
    UnkU64Align4_l34f934 field_0x3c;
    u32 field_0x44;

    static ActionInsertRequest DefaultRequest() {
        return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                   base::global::timeline::AllLayers().bits);
    }

    UnkMovementParams_l34f934()
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest()) {
        mode = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = g_unk_7101a23ca8 + 0x10;
    }
};
static_assert(sizeof(UnkMovementParams_l34f934) == 0x48, "layout");

static const u64 kTrack_l34f934 = 0xf4061ff25a2163d6;

static inline const CSamusMagnetGloveMovementState::CTunableSamusMagnetGloveMovementState& GloveTunable_l34f934() {
    return reinterpret_cast<const CSamusMagnetGloveMovementState::CTunableSamusMagnetGloveMovementState&>(
        g_tunable_samus_magnet_glove_movement_state);
}

static inline f32 Sign_l34f934(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// Whether the point is on the other side of the owner from the way it faces.
static inline bool IsBehind_l34f934(const UnkAimOwner_l34f934* owner, const Vector3& point) {
    const Vector3 position = owner->xform.GetTranslation();
    const Vector3 target = point;
    f32 delta = target.x - position.x;
    f32 facing = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&owner->xform)).m[2];
    return Sign_l34f934(delta) != Sign_l34f934(facing);
}

// Plays the aim action on the track unless it plays already. Returns whether it plays.
static inline bool Play_l34f934(UnkAim_l34f934* self, UnkAnimationComponent* animation, ActionInsertRequest& request) {
    if (fn_710117ae38(animation, request.action, false))
        return true;
    UnkAimGun_l34f934* gun = self->owner->gun;
    if (gun && gun->field_0x130)
        request.time = g_action_blend_time_zero;
    return CAnimationComponent_SendActionRequestRecordToTrack(
        reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<const UnkRequest_7101176ea8*>(&request),
        kTrack_l34f934);
}

// Reads the angle limits of the pose the aim starts from. Returns whether there are any.
static inline bool PoseLimits_l34f934(UnkAim_l34f934* self, f32& from, f32& to, bool& flag) {
    s32 state = self->state;
    if (state == 3) {
        UnkAimMovement_l34f934* movement = self->owner->movement;
        if (movement && g_tunable_samus_hang_movement_state.bAnalogAimLimitAngles) {
            fn_71009a2b98(reinterpret_cast<UnkHangParams_l9a2b98*>(movement->mode), &from, &to, &flag);
            return true;
        }
    } else if (state == 2) {
        UnkAimMovement_l34f934* movement = self->owner->movement;
        if (movement && GloveTunable_l34f934().bAnalogAimLimitAngles) {
            fn_71009ac9f4(movement->mode, &from, &to, &flag);
            return true;
        }
    } else if (state == 6 || state == 7) {
        if (UnkAimGun_l34f934* gun = self->owner->gun)
            fn_7100839b00(reinterpret_cast<char*>(gun), false);
        if (UnkAimMovement_l34f934* movement = self->owner->movement) {
            fn_710098f584(movement->mode, &from, &to, &flag);
            return from != 0.0f || to != 0.0f;
        }
    }
    return false;
}

// Sets the angle limits, each taken to the track's step units and back.
static inline void SetLimits_l34f934(UnkAim_l34f934* self, UnkAnimationComponent* animation, const f32& pose_from,
                                     const f32& pose_to, const bool& flag) {
    auto* info = static_cast<UnkAimTrackInfo_l34f934*>(fn_7101177d2c(animation, kTrack_l34f934));
    const f32 kTurn = 6.2831855f;
    f32 steps = static_cast<f32>(info->steps);
    f32 step = kTurn / steps;
    f32 from = pose_from / kTurn * steps;
    f32 to = pose_to / kTurn * steps;
    from = step * from;
    to = step * to;
    self->angle_from = from;
    self->angle_to = to;
    self->field_0x2c8 = flag;
    self->angle_range = (to - from) * kTurn / 1.5707964f;
}

void fn_710034f934(UnkAimUpdate_b49* component, bool flag, f32) {
    auto* self = reinterpret_cast<UnkAim_l34f934*>(component);
    {
        UnkAimRecord_l34f934 record;
        fn_71003478c4(reinterpret_cast<UnkMovedRecord*>(&self->record), reinterpret_cast<UnkMovedRecord*>(&record));
    }
    self->angle_from = -1.0f;
    self->angle_to = -1.0f;
    self->field_0x2c8 = false;
    self->angle_range = 1.5707964f;
    self->field_0x6a0 = false;
    self->field_0x6a1 = false;
    self->pending = false;
    self->field_0x670 = 0;
    self->field_0x674 = 0.0f;

    u32 state = 0;
    u32 second = 0;
    ActionInsertRequest request =
        fn_7100346c38(reinterpret_cast<UnkAimUpdate_l351830*>(self), &state, flag, &second);

    UnkAimMovement_l34f934* mover = self->owner->movement;
    bool can_aim = mover && mover->CanAim() != 0;
    UnkAnimationComponent* animation = self->owner->animation;
    if (Play_l34f934(self, animation, request)) {
        self->field_0x670 = second;
        self->state = state;
        f32 from = 0.0f;
        f32 to = 0.0f;
        bool limits_flag = false;
        if (PoseLimits_l34f934(self, from, to, limits_flag))
            SetLimits_l34f934(self, animation, from, to, limits_flag);
        auto* info = static_cast<UnkAimTrackInfo_l34f934*>(fn_7101177d2c(animation, kTrack_l34f934));
        self->field_0x2d8 = info->length + fn_7100080e30(g_unk_7101d47328);
        self->timer = self->tunable->delay;
    }

    UnkAimOwner_l34f934* owner = self->owner;
    UnkAimMovement_l34f934* movement = owner->movement;
    Vector3 facing(owner->xform.GetAngle().y > 0.0f ? 1.0f : -1.0f, 0.0f, 0.0f);
    if (movement)
        fn_71010d2b9c(reinterpret_cast<UnkMovement2_ovb0048*>(movement), &facing);
    self->field_0x2bc = facing.x > 0.0f ? 1.5707964f : -1.5707964f;
    if (self->state == 7) {
        Vector3 point(0.0f, 0.0f, 0.0f);
        if (fn_71003451c8(reinterpret_cast<UnkAimCtrl_l3525a4*>(self), &point) && IsBehind_l34f934(self->owner, point))
            self->field_0x2bc = -self->field_0x2bc;
    }

    f32 angle = self->angle;
    self->record.field_0x0 = 0;
    if (!(angle + 0.001f >= 0.0f && angle - 0.001f <= 0.0f) && self->field_0x528 && !self->field_0x2c8) {
        Vector3 direction = RotateVec3AboutZ(g_unk_71016490f8, angle);
        direction.x = facing.x * direction.x;
        self->direction[0] = direction.x;
        self->direction[1] = direction.y;
    }
    self->angle = fn_71003460ec(component, &self->record, 6, 0.0f);
    if (can_aim) {
        UnkMovementParams_l34f934 params;
        fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(self->owner->movement), &params);
    }
}
