// CSamusMagnetGloveMovementState (unit 1466): when an action of hers ends on a magnet surface, picks the next one.
// If the stick is pushed so that she may move on, that is the run (on a wall or a ceiling) or the way up or down a
// slope; otherwise the movement's idle action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAimTunable.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU437.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

bool CCharacterMovement_BuildRequestParamsFromRecordOfClass(UnkTrackMovement_ovb0021* self, const base::reflection::CClass* cls, ActionInsertRequest* params,
                   bool forced);

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest_l9aea30() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// ActionInsertRequest as the game copies one: its two flag sets have an assignment of their own.
struct UnkGloveRequest_l9aea30 {
    s64 action;
    ActionBlendTime time;
    AnimTimeRef start;
    UnkFlags_7101176ea8 insert_flags;
    UnkFlags_7101176ea8 layers;
};
static_assert(sizeof(UnkGloveRequest_l9aea30) == sizeof(ActionInsertRequest), "request layout");

static inline void Assign(ActionInsertRequest& to, const ActionInsertRequest& from) {
    reinterpret_cast<UnkGloveRequest_l9aea30&>(to) = reinterpret_cast<const UnkGloveRequest_l9aea30&>(from);
}

struct UnkGloveTunable_l9aea30 {
    u8 pad_0x0[0x48];
    f32 min_push;  // 0x48
};

// The angle limits in the aim tunables, packed as UnkAimTunable is.
struct __attribute__((packed)) UnkAimLimits_l9aea30 {
    u8 pad_0x0[0xa4];
    f32 high_angle;  // 0xa4
    u8 pad_0xa8[0xb0 - 0xa8];
    f32 low_angle;  // 0xb0
};

struct UnkGloveOwner_l9aea30 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkGloveState_l9aea30 {
    u8 pad_0x0[0x30];
    UnkGloveOwner_l9aea30* owner;        // 0x30
    UnkTrackMovement_ovb0021* movement;  // 0x38
    u8 pad_0x40[0x1c0 - 0x40];
    u32 surface;  // 0x1c0: 0 a wall, 1 a ceiling, 2 a slope
    u8 pad_0x1c4[0x1d0 - 0x1c4];
    UnkSegment2D segment;  // 0x1d0
    u8 pad_0x1e4[0x254 - 0x1e4];
    bool field_0x254;
    u8 pad_0x255[0x260 - 0x255];
    CVector2D stick;       // 0x260
    f32 stick_length;      // 0x268
    CVector3D direction;   // 0x26c
};
static_assert(__builtin_offsetof(UnkGloveState_l9aea30, segment) == 0x1d0, "state layout");
static_assert(__builtin_offsetof(UnkGloveState_l9aea30, direction) == 0x26c, "state layout");

struct UnkGloveAction_l9aea30 {
    u8 pad_0x0[0x14];
    s32 field_0x14;
};

struct UnkGloveEventInfo_l9aea30 {
    u8 pad_0x0[0x10];
    UnkGloveAction_l9aea30* action;  // 0x10
};

struct UnkGloveEvent_l9aea30 {
    s32 kind;
    UnkGloveEventInfo_l9aea30* info;  // 0x8
};

static constexpr u64 kMainTrack = 0xf4061ff25a2163d6;

static inline bool IsNear(f32 v, f32 target, f32 tolerance) {
    return v - tolerance <= target && v + tolerance >= target;
}

// How far a vector points to the right.
static inline f32 Rightward(const UnkVec2Result& v) {
    return v.x + v.y * 0.0f;
}

// The angle between the surface's normal and the stick.
static inline f32 AngleBetween(const UnkVec2Result& normal, const CVector2D& stick) {
    const f32 dot = normal.x * stick.x + normal.y * stick.y;
    const f32 normal_length = sqrtf(normal.x * normal.x + normal.y * normal.y);
    return acosf(dot / (normal_length * base::math::Length(stick)));
}

// Whether the stick is pushed far enough along the direction.
static inline bool PushesAlong(const CVector3D& direction, const CVector2D& stick) {
    const CVector3D unit = base::math::Normalized(direction);
    CVector2D flat;
    fn_710007b430(&flat, &unit);
    return base::math::Dot(flat, stick) >=
           reinterpret_cast<const UnkGloveTunable_l9aea30&>(g_tunable_samus_magnet_glove_movement_state).min_push;
}

static inline const UnkAimLimits_l9aea30& AimLimits() {
    return reinterpret_cast<const UnkAimLimits_l9aea30&>(g_tunable_aim);
}

// Lets go of the force-default track and fills the request in from the track of class `getter`.
static inline void FillRequest(UnkGloveState_l9aea30* self, const base::reflection::CClass* (*getter)(),
                               ActionInsertRequest* request) {
    UnkTrackMovement_ovb0021* movement = self->movement;
    UnkAnimationComponent* animation = self->owner->animation;
    UnkTrackQuery query = {fn_7100cfabc8(), nullptr, -1.0f};
    fn_710117b08c(animation, &query);
    CCharacterMovement_BuildRequestParamsFromRecordOfClass(movement, getter(), request, true);
}

// The request to move on with, without an action when she stays.
static inline ActionInsertRequest MoveOnRequest(UnkGloveState_l9aea30* self) {
    ActionInsertRequest request = DefaultRequest_l9aea30();
    if (IsNear(self->stick_length, 0.0f, 0.001f))
        return request;

    if (self->field_0x254) {
        if (!PushesAlong(self->direction, self->stick))
            return request;
    } else {
        if (IsNear(self->direction.x, 0.0f, 0.001f) && IsNear(self->direction.y, 0.0f, 0.001f) &&
            IsNear(self->direction.z, 0.0f, 0.001f))
            return request;
        const f32 angle = atan2f(self->stick.y, fabsf(self->stick.x));
        switch (self->surface) {
        case 0:
            if (!(angle >= AimLimits().high_angle || angle <= AimLimits().low_angle))
                return request;
            break;
        case 1:
            if (!(angle < AimLimits().high_angle && angle > AimLimits().low_angle))
                return request;
            break;
        case 2:
            if (!(AngleBetween(fn_7100125e78(&self->segment), self->stick) < 2.7488935f))
                return request;
            break;
        default:
            return request;
        }
    }

    switch (self->surface) {
    case 0:
    case 1:
        FillRequest(self, fn_7100d29268, &request);
        break;
    case 2: {
        CVector2D tangent = self->segment.end - self->segment.start;
        const f32 length = base::math::Length(tangent);
        if (length != 0.0f) {
            const f32 inverse = 1.0f / length;
            tangent.x *= inverse;
            tangent.y *= inverse;
        }
        const f32 along = base::math::Dot(tangent, self->stick);
        const f32 side = Rightward(fn_7100125e78(&self->segment));
        if (along < 0.0f && side > 0.0f)
            FillRequest(self, fn_7100c3b9dc, &request);
        else if (along > 0.0f && !(side > 0.0f))
            FillRequest(self, fn_7100c3b9dc, &request);
        else
            FillRequest(self, fn_7100c3b47c, &request);
        break;
    }
    }
    return request;
}

// The request to move on with, or the movement's idle request without the force-default track.
static inline ActionInsertRequest NextRequest(UnkGloveState_l9aea30* self) {
    ActionInsertRequest request = MoveOnRequest(self);
    if (request.action == -1) {
        UnkTrackQuery query = {fn_7100cfabc8(), nullptr, -1.0f};
        fn_710117b08c(self->owner->animation, &query);
        Assign(request, fn_71009767f4(self->movement, true));
    }
    return request;
}

void fn_71009aea30(UnkGloveState_l9aea30* self, const UnkGloveEvent_l9aea30* event) {
    if (event->kind != 1 || event->info->action->field_0x14 != 0)
        return;
    const ActionInsertRequest request = NextRequest(self);
    if (request.action != -1)
        CAnimationComponent_SendActionRequestRecordToTrack(
            reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
            reinterpret_cast<const UnkRequest_7101176ea8*>(&request), kMainTrack);
}
