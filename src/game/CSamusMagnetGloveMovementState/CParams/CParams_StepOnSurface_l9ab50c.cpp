// build-flags: debug-info
// CSamusMagnetGloveMovementState::CParams' unit (tools/tu_map.py unit 1466): one step of Samus on a magnet surface.
// They let go when a moving surface pushes them into something, move along the edge as the stick says, go on to the
// next edge at a corner, and get the animation for it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/CountedRef.h"
#include "base/UnkNoArg.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/MovementStep.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "reflected/CCharClassForceDefaultActionTrack.h"
#include "reflected/CCharClassIgnoreMagnetGloveMovementTrack.h"
#include "reflected/CCharClassRunTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::math::operator+;
using base::math::operator-;
using base::math::operator*;
using base::reflection::ReflectedObject;

struct UnkMagnetFallState_ovb0082;
struct UnkMagnetGloveState_l9ab3e8;
struct UnkMagnetPlatform_l91ae74;
struct UnkMagnetPolygons_l9a755c;
struct UnkMagnetState_l9a64cc;
struct UnkMagnetState_l9aca44;
struct UnkMagnetState_l9ad000;
struct UnkMagnetState_l9ad794;
struct UnkMagnetUpdate_l9ad000;
struct UnkMagnetBody_l9ad794;

struct UnkRefl_fn_71009ad458;
struct UnkRefl_fn_71009ad534;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71009ad458>(void*);
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71009ad534>(void*);

bool fn_710091ae74(UnkMagnetPlatform_l91ae74* self);
void fn_71009a9434(UnkMagnetFallState_ovb0082* self);
struct UnkMagnetState_l9ad610;
struct UnkMagnetHold_l9ad610;
void fn_71009ad610(UnkMagnetState_l9ad610* self, UnkMagnetHold_l9ad610* hold);
UnkSegment2D fn_71009a755c(UnkNoArg, const UnkSegment2D* seg, UnkMagnetPolygons_l9a755c* polygons, const u32* handle,
                           const s32* surface);
UnkVec2Result fn_71009a768c(UnkMagnetState_l9a64cc* self, const CVector2D* point, const UnkSegment2D* edge,
                            const UnkSegment2D* fitted, const s32* surface, bool* past_start, bool* past_end,
                            bool* fits);
void fn_71009acd24(UnkMagnetState_l9aca44* self, f32 angle, const UnkSegment2D* seg, const CVector2D* push,
                   bool allowBack, bool allowForward, const void* frame, ActionInsertRequest* request, bool* fell,
                   bool* turned);
bool fn_71009ad000(UnkMagnetState_l9ad000* self, const CVector2D* direction, const UnkSegment2D* segment,
                   const CVector2D* push, bool can_turn_back, bool can_turn_on, const UnkMagnetUpdate_l9ad000* update,
                   ActionInsertRequest* request, bool* left, bool* turned);
bool fn_71009ad794(UnkMagnetState_l9ad794* self, bool down, bool up, const UnkSegment2D* segment, bool at_start,
                   bool at_end, UnkMagnetBody_l9ad794* body, ActionInsertRequest* request, bool* ran, bool* turned);

enum : s32 {
    kWall = 0,
    kCeiling = 1,
    kSlope = 2,
    kNoSurface = 0x7fffffff,
};

static const u64 kMainTrack = 0xf4061ff25a2163d6;

// TActionInsertFlagset with an assignment of its own, so that a request's assignment copies its two flag
// sets one by one after the block of plain members.
struct UnkInsertFlags_l9aca44 {
    u32 bits;

    explicit UnkInsertFlags_l9aca44(u32 bits_) : bits(bits_) {}
    UnkInsertFlags_l9aca44(const UnkInsertFlags_l9aca44& other) = default;
    UnkInsertFlags_l9aca44& operator=(const UnkInsertFlags_l9aca44& other) {
        bits = other.bits;
        return *this;
    }
};

// ActionInsertRequest with those flag sets.
struct UnkInsertRequest_l9aca44 {
    s64 action;                          // 0x0
    ActionBlendTime time;                // 0x8
    AnimTimeRef start;                   // 0x18
    UnkInsertFlags_l9aca44 insertFlags;  // 0x24
    UnkInsertFlags_l9aca44 layers;       // 0x28

    UnkInsertRequest_l9aca44(ActionBlendTime time_, AnimTimeRef start_, u32 layers_)
        : action(-1), time(time_), start(start_), insertFlags(0), layers(layers_) {}
};
static_assert(sizeof(UnkInsertRequest_l9aca44) == sizeof(ActionInsertRequest), "layout");

static inline const UnkInsertRequest_l9aca44& AsInsertRequest(const ActionInsertRequest& request) {
    return reinterpret_cast<const UnkInsertRequest_l9aca44&>(request);
}

// A movement step with its vectors and its rotation copied word by word.
struct UnkRotation_l9ab50c {
    f32 m[16];

    UnkRotation_l9ab50c(const UnkRotation_l9ab50c& other) {
        base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(m),
                               reinterpret_cast<const base::math::Matrix44&>(other.m));
    }
};
struct UnkStep_l9ab50c {
    f32 time;
    Transform start;                // 0x4
    Vector3 full_displacement;      // 0x60
    Vector3 displacement;           // 0x6c
    UnkRotation_l9ab50c rotation;   // 0x78
    Transform end;                  // 0xb8
    bool field_0x114;
    bool field_0x115;
    bool end_valid;  // 0x116
};
static_assert(sizeof(UnkStep_l9ab50c) == sizeof(MovementStep), "layout");

// A collision shape. Kind 0x10 is the one made of polygons.
struct UnkPolygonShape_l9ab50c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();  // 0x18
    u8 pad_0x8[0xa8 - 0x8];
    u8 polygons[8];  // 0xa8

    UnkSegment2D Edge(u32 handle) {
        return fn_710012436c(reinterpret_cast<UnkPolygonCollection2D*>(polygons), handle);
    }
};

struct UnkCollider_l9ab50c {
    u8 pad_0x0[0x158];
    UnkPolygonShape_l9ab50c* shape;  // 0x158
};

// A weak reference to a T, through its handle.
template <class T>
struct UnkWeakRef_l9ab50c {
    struct Handle {
        u8 pad_0x0[0x10];
        T* target;  // 0x10
    };
    Handle* handle;

    T* Get() const { return handle ? handle->target : nullptr; }
    UnkWeakRef_l9ab50c& operator=(const UnkWeakRef_l9ab50c& other);
};

template <>
inline UnkWeakRef_l9ab50c<void>& UnkWeakRef_l9ab50c<void>::operator=(const UnkWeakRef_l9ab50c& other) {
    fn_710031d208(reinterpret_cast<base::CountedRef*>(this), reinterpret_cast<const base::CountedRef*>(&other));
    return *this;
}
template <>
inline UnkWeakRef_l9ab50c<UnkCollider_l9ab50c>& UnkWeakRef_l9ab50c<UnkCollider_l9ab50c>::operator=(
    const UnkWeakRef_l9ab50c& other) {
    fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
    return *this;
}

// A UnkSegment2D without its last word, which its assignment leaves alone.
struct UnkMagnetEdge_l9ab50c {
    CVector2D start;
    CVector2D end;  // 0x8
    f32 length;     // 0x10

    UnkMagnetEdge_l9ab50c& operator=(const UnkMagnetEdge_l9ab50c& other) {
        fn_7100125b44(reinterpret_cast<UnkSegment2D*>(this), reinterpret_cast<const UnkSegment2D*>(&other));
        return *this;
    }
};

// A magnet surface she is on: the edge, and what it belongs to.
struct UnkMagnetSurface_l9ab50c {
    s32 kind;
    Vector3 normal;                                    // 0x4
    UnkMagnetEdge_l9ab50c edge;                        // 0x10
    u32 handle;                                        // 0x24
    UnkWeakRef_l9ab50c<void> entity;                   // 0x28
    UnkWeakRef_l9ab50c<UnkCollider_l9ab50c> collider;  // 0x30
    Vector3 entity_position;                           // 0x38

    UnkSegment2D* Segment() { return reinterpret_cast<UnkSegment2D*>(&edge); }
};
static_assert(sizeof(UnkMagnetSurface_l9ab50c) == 0x48, "layout");

struct UnkCharClass_l9ab50c : ReflectedObject {
    u8 pad_0x8[0x144 - 0x8];
    f32 field_0x144;
};

struct UnkStick_l9ab50c {
    u8 pad_0x0[0x9ec];
    CVector2D direction;  // 0x9ec
    f32 amount;           // 0x9f4
};

struct UnkCharacterState_l9ab50c {
    void** vtable;

    bool IsBusy() {
        return reinterpret_cast<bool (*)(UnkCharacterState_l9ab50c*)>(vtable[0x3b8 / 8])(this);
    }
};

struct UnkInput_l9ab50c {
    u8 pad_0x0[0x130];
    bool field_0x130;
};

struct UnkAim_l9ab50c {
    u8 pad_0x0[0x360];
    bool field_0x360;
};

struct UnkMagnetOwner_l9ab50c {
    u8 pad_0x0[0x28];
    UnkCharClass_l9ab50c* char_class;  // 0x28
    u8 pad_0x30[0x1d8 - 0x30];
    UnkStick_l9ab50c* stick;  // 0x1d8
    u8 pad_0x1e0[0x208 - 0x1e0];
    UnkCharacterState_l9ab50c* state;  // 0x208
    u8 pad_0x210[0x220 - 0x210];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkInput_l9ab50c* input;  // 0x2a8
    UnkAim_l9ab50c* aim;      // 0x2b0

    UnkCharClass_l9ab50c* CharClass() {
        UnkCharClass_l9ab50c* object = char_class;
        return fn_710009d50c(object->refl_GetDynamicClass(), fn_71011abbd4()) ? object : nullptr;
    }
};

struct UnkMagnetMovement_l9ab50c {
    u8 pad_0x0[0x58];
    CVector3D facing;  // 0x58
    u8 pad_0x64[0x1d8 - 0x64];
    u8 velocity[0x30];     // 0x1d8
    u8 acceleration[0xc];  // 0x208
    u8 pad_0x214[0x3cc - 0x214];
    u32 collision_mask;  // 0x3cc
};

// A turn from one edge to the next.
struct UnkMagnetTurn_l9ab50c {
    bool active;
    CVector2D stick;  // 0x4, where the stick was when the turn began
};

struct UnkMagnetState_l9ab50c {
    u8 pad_0x0[0x30];
    UnkMagnetOwner_l9ab50c* owner;        // 0x30
    UnkMagnetMovement_l9ab50c* movement;  // 0x38
    u8 pad_0x40[0x190 - 0x40];
    f32 landing;     // 0x190
    f32 field_0x194;
    u8 pad_0x198[0x1c0 - 0x198];
    UnkMagnetSurface_l9ab50c surface;  // 0x1c0
    UnkMagnetSurface_l9ab50c next;     // 0x208, the one being turned to
    u32 next_handle;                   // 0x250
    UnkMagnetTurn_l9ab50c turn;        // 0x254
    CVector2D climb;                   // 0x260
    f32 stick_amount;                  // 0x268
    CVector3D field_0x26c;
    u8 shape[1];  // 0x278
};
static_assert(__builtin_offsetof(UnkMagnetState_l9ab50c, shape) == 0x278, "layout");

struct UnkGloveTunable_l9ab50c {
    u8 pad_0x0[0x4c];
    f32 min_stick;  // 0x4c
};

struct UnkAimTunable_l9ab50c {
    u8 pad_0x0[0xa4];
    f32 up_angle;  // 0xa4
    u8 pad_0xa8[0xb0 - 0xa8];
    f32 down_angle;  // 0xb0
    u8 pad_0xb4[0xb8 - 0xb4];
    f32 fall_angle;  // 0xb8
};

// A sliding block, as far as its speed.
struct UnkSlidingBlock_l9ab50c {
    u8 pad_0x0[0x244];
    CVector3D speed;  // 0x244
};

static inline const UnkGloveTunable_l9ab50c& GloveTunable() {
    return reinterpret_cast<const UnkGloveTunable_l9ab50c&>(g_tunable_samus_magnet_glove_movement_state);
}

static inline const UnkAimTunable_l9ab50c& AimTunable() {
    return reinterpret_cast<const UnkAimTunable_l9ab50c&>(g_tunable_aim);
}

inline bool IsNear_l9ab50c(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

static inline s32 SurfaceKind(const CVector2D& normal) {
    if (IsNear_l9ab50c(fabsf(Dot(normal, CVector2D{1.0f, 0.0f})), 1.0f, 0.1f))
        return kWall;
    f32 down = Dot(normal, CVector2D{0.0f, -1.0f});
    if (IsNear_l9ab50c(down, 1.0f, 0.1f))
        return kCeiling;
    if (IsNear_l9ab50c(acosf(down), 0.78539819f, 0.1f))
        return kSlope;
    return kNoSurface;
}

inline Vector3 HangDirection(s32 surface, const UnkSegment2D& edge) {
    switch (surface) {
    case kWall:
    case kCeiling: {
        UnkVec2Result normal = fn_7100125e78(&edge);
        return Vector3(-normal.x, -normal.y, 0.0f);
    }
    case kSlope:
        return Vector3(0.0f, 1.0f, 0.0f);
    }
    return Vector3(0.0f, 0.0f, 0.0f);
}

static inline bool IsNoHang(s32 kind) { return kind != kCeiling && kind != kSlope; }

static inline bool HasTrack(UnkMagnetState_l9ab50c* self, const base::reflection::CClass* (*getter)()) {
    UnkAnimationComponent* animation = self->owner->animation;
    return fn_710117b348(animation, getter());
}

// Whether the surface moves: a platform on its way, or a sliding block with a speed.
static inline bool IsSurfaceMoving(UnkMagnetState_l9ab50c* self) {
    void* entity = self->surface.entity.Get();
    if (!entity)
        return false;
    if (void* platform = base::reflection::refl_FindTyped<UnkRefl_fn_71009ad458>(entity))
        return fn_710091ae74(static_cast<UnkMagnetPlatform_l91ae74*>(platform));
    if (void* object = base::reflection::refl_FindTyped<UnkRefl_fn_71009ad534>(entity)) {
        const CVector3D& speed = static_cast<UnkSlidingBlock_l9ab50c*>(object)->speed;
        return !(IsNear_l9ab50c(speed.x, 0.0f, 0.001f) && IsNear_l9ab50c(speed.y, 0.0f, 0.001f) &&
                 IsNear_l9ab50c(speed.z, 0.0f, 0.001f));
    }
    return false;
}

static inline bool ShapeOverlaps(UnkTree* tree, u32 mask, UnkShape* shape, const Vector3& position) {
    UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(position);
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                                         nullptr, 0);
}

// Whether the state's shape at `position` touches what the movement collides with.
static inline bool IsBlocked(UnkMagnetState_l9ab50c* self, const Vector3& position) {
    UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
    if (!scenario)
        return false;
    const u32 mask = self->movement->collision_mask;
    return ShapeOverlaps(static_cast<UnkTree*>(scenario->field_0x820), mask, reinterpret_cast<UnkShape*>(self->shape),
                         position);
}

static inline void LetGo(UnkMagnetState_l9ab50c* self) {
    fn_71009a9434(reinterpret_cast<UnkMagnetFallState_ovb0082*>(self));
}

static inline void Send(UnkMagnetState_l9ab50c* self, const ActionInsertRequest& request) {
    CAnimationComponent_SendActionRequestRecordToTrack(
        reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
        reinterpret_cast<const UnkRequest_7101176ea8*>(&request), kMainTrack);
}

// Hanging from a ceiling: aims up along the stick, or back down.
static inline void AimFromCeiling(UnkMagnetState_l9ab50c* self, f32 angle, ActionInsertRequest* request) {
    if (self->field_0x194 > 0.0f || self->surface.kind != kCeiling || self->turn.active)
        return;
    UnkAnimationComponent* animation = self->owner ? self->owner->animation : nullptr;
    const f32 up_angle = AimTunable().up_angle;
    const u64 aiming = 0x3d70e85898813aa9;
    const bool is_aiming = fn_710117ae38(animation, aiming, false);
    if (up_angle <= angle) {
        if (is_aiming) {
            request->action = aiming;
        } else {
            request->action = 0x7b50d3f639161756;
            request->insertFlags.bits = 1;
        }
    } else if (is_aiming) {
        request->action = 0x29e75aa0fb8b1fbb;
    }
}

// The action the movement gives the request by default while a track forces it, or while Samus runs on.
static inline void SetDefaultAction(UnkMagnetState_l9ab50c* self, bool moved_on, ActionInsertRequest* request) {
    const bool runs = !moved_on && HasTrack(self, CCharClassRunTrack::refl_GetClass);
    UnkTrackQuery query = {CCharClassForceDefaultActionTrack::refl_GetClass(), nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &query);
    const auto* forcing = static_cast<CCharClassForceDefaultActionTrack*>(query.result);
    if (runs || forcing) {
        const bool forced = runs || forcing->brelax;
        reinterpret_cast<UnkInsertRequest_l9aca44&>(*request) =
            AsInsertRequest(fn_71009767f4(reinterpret_cast<UnkTrackMovement_ovb0021*>(self->movement), forced));
    }
}

static inline CVector2D Scaled_l9ab50c(const CVector2D& v, f32 s) {
    CVector2D result;
    result.x = v.x * s;
    result.y = v.y * s;
    return result;
}

// The direction, turned round when it leads away from `to`.
static inline CVector2D Along(const CVector2D& direction, const CVector2D& from, const CVector2D& to) {
    if (direction.x * (to.x - from.x) + direction.y * (to.y - from.y) >= 0.0f)
        return direction;
    return CVector2D{-direction.x, -direction.y};
}

// Goes on to the next edge, whose handle is known already.
static inline void TurnToNext(UnkMagnetState_l9ab50c* self) {
    self->next = self->surface;

    UnkPolygonShape_l9ab50c* shape = self->next.collider.handle->target->shape;
    if (shape && shape->GetKind() != 0x10)
        shape = nullptr;
    self->next.handle = self->next_handle;
    UnkSegment2D edge = shape->Edge(self->next.handle);
    {
        UnkVec2Result normal = fn_7100125e78(&edge);
        self->next.kind = SurfaceKind(CVector2D{normal.x, normal.y});
    }
    {
        // The definition leaves its first parameter unread; this call passes the state in it.
        UnkSegment2D fitted = reinterpret_cast<UnkSegment2D (*)(UnkMagnetState_l9ab50c*, const UnkSegment2D*,
                                                                UnkPolygonShape_l9ab50c*, const u32*, const s32*)>(
            fn_71009a755c)(self, &edge, shape, &self->next.handle, &self->next.kind);
        fn_7100125b44(self->next.Segment(), &fitted);
    }
    self->next.normal = HangDirection(self->next.kind, edge);

    CVector2D along = edge.end - edge.start;
    f32 length = Length(along);
    if (length != 0.0f)
        along = along * (1.0f / length);
    // The middles of the two edges.
    const CVector2D to = Scaled_l9ab50c(edge.start + edge.end, 0.5f);
    self->climb = Along(along, Scaled_l9ab50c(self->surface.edge.start + self->surface.edge.end, 0.5f), to);
}

void fn_71009ab50c(UnkMagnetGloveState_l9ab3e8* state, void* arg) {
    UnkMagnetState_l9ab50c* self = reinterpret_cast<UnkMagnetState_l9ab50c*>(state);
    UnkStep_l9ab50c* step = static_cast<UnkStep_l9ab50c*>(arg);

    if (IsSurfaceMoving(self) && IsBlocked(self, step->end.GetTranslation())) {
        LetGo(self);
        return;
    }

    fn_71009ad610(reinterpret_cast<UnkMagnetState_l9ad610*>(self), reinterpret_cast<UnkMagnetHold_l9ad610*>(&self->turn));
    if (HasTrack(self, CCharClassIgnoreMagnetGloveMovementTrack::refl_GetClass))
        return;
    if (self->owner->state->IsBusy())
        return;
    if (self->landing > 0.0f)
        return;
    if (self->owner->aim && self->owner->aim->field_0x360)
        return;
    if (self->owner->input && self->owner->input->field_0x130)
        return;

    const UnkSegment2D* segment = self->surface.Segment();
    const f32 angle = atan2f(self->climb.y, fabsf(self->climb.x));
    const f32 up_angle = AimTunable().up_angle;
    const f32 down_angle = AimTunable().down_angle;
    const bool vertical = angle >= up_angle || angle <= down_angle;
    if (IsNear_l9ab50c(fn_7100125fbc(segment), 0.0f, 0.001f)) {
        // Nowhere to move along the edge.
        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        if (self->stick_amount > GloveTunable().min_stick) {
            const f32 fall_angle = AimTunable().fall_angle;
            const bool falls = (angle <= down_angle) & (angle < fall_angle);
            if (falls) {
                LetGo(self);
            } else {
                const bool no_hang = IsNoHang(self->surface.kind);
                const bool aims = vertical || no_hang;
                if (!aims) {
                    CVector2D facing;
                    fn_710007b430(&facing, &self->movement->facing);
                    if (!(self->climb.x * facing.x + self->climb.y * facing.y > 0.0f)) {
                        request.action = 0x97ce96259171ec79;
                        if (fn_710117ae38(self->owner->animation, request.action, false))
                            request.insertFlags.bits |= 2;
                    }
                } else {
                    AimFromCeiling(self, angle, &request);
                }
            }
        } else {
            AimFromCeiling(self, angle, &request);
        }
        Send(self, request);
        return;
    }

    CVector2D from;
    {
        Vector3 position = step->start.GetTranslation();
        fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&position));
    }
    bool at_start = false;
    bool at_end = false;
    bool fits = false;
    fn_71009a768c(reinterpret_cast<UnkMagnetState_l9a64cc*>(self), &from, segment, segment, &self->surface.kind,
                  &at_start, &at_end, &fits);

    UnkStep_l9ab50c next = *step;
    fn_7100978c24(reinterpret_cast<UnkMoveBody_l9698f8*>(&next), self->movement->velocity,
                  self->movement->acceleration, self->owner->CharClass()->field_0x144);
    CVector2D to;
    {
        Vector3 position = next.end.GetTranslation();
        fn_710007b430(&to, reinterpret_cast<const CVector3D*>(&position));
    }
    bool still_fits = false;
    UnkVec2Result place = fn_71009a768c(reinterpret_cast<UnkMagnetState_l9a64cc*>(self), &to, segment, segment,
                                        &self->surface.kind, &at_start, &at_end, &still_fits);
    if (!(fits || still_fits)) {
        LetGo(self);
        return;
    }

    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    bool ran = false;
    bool turned = false;
    bool turns = false;
    if (self->stick_amount > GloveTunable().min_stick) {
        const bool goes_up = angle >= up_angle;
        const bool goes_down = angle <= down_angle;
        switch (self->surface.kind) {
        case kWall:
            if (vertical) {
                // The definition doesn't show the angle, which it leaves unread.
                if (!reinterpret_cast<bool (*)(UnkMagnetState_l9ad794*, f32, bool, bool, const UnkSegment2D*, bool, bool,
                                               UnkMagnetBody_l9ad794*, ActionInsertRequest*, bool*, bool*)>(
                        fn_71009ad794)(reinterpret_cast<UnkMagnetState_l9ad794*>(self), angle, goes_down, goes_up,
                                       segment, at_start, at_end, reinterpret_cast<UnkMagnetBody_l9ad794*>(step),
                                       &request, &ran, &turned))
                    return;
            }
            break;
        case kCeiling:
            if (goes_down && !self->turn.active) {
                LetGo(self);
                return;
            }
            if (!vertical) {
                CVector2D facing;
                fn_710007b430(&facing, &self->movement->facing);
                fn_71009acd24(reinterpret_cast<UnkMagnetState_l9aca44*>(self), angle, segment, &facing, at_start,
                              at_end, step, &request, &ran, &turned);
            } else {
                AimFromCeiling(self, angle, &request);
            }
            break;
        case kSlope: {
            CVector2D facing;
            fn_710007b430(&facing, &self->movement->facing);
            if (!fn_71009ad000(reinterpret_cast<UnkMagnetState_l9ad000*>(self), &self->climb, segment, &facing,
                               at_start, at_end, reinterpret_cast<const UnkMagnetUpdate_l9ad000*>(step), &request,
                               &ran, &turned))
                return;
            break;
        }
        }
        if (turned) {
            if (!self->turn.active) {
                const UnkStick_l9ab50c* stick = self->owner->stick;
                self->turn.stick.x = stick->direction.x;
                self->turn.stick.y = stick->direction.y;
                self->stick_amount = stick->amount;
            }
            self->turn.active = true;
            TurnToNext(self);
            turns = true;
        }
    } else {
        AimFromCeiling(self, angle, &request);
    }

    if (request.action == -1)
        SetDefaultAction(self, ran || turns, &request);

    const Vector3 moved(place.x - from.x, place.y - from.y, 0.0f);
    step->full_displacement = moved;
    step->displacement = moved;
    if (request.action == -1)
        return;
    if (ran && HasTrack(self, CCharClassRunTrack::refl_GetClass)) {
        CVector2D way;
        fn_710007b430(&way, &self->field_0x26c);
        if (way.x * self->climb.x + way.y * self->climb.y >= 0.0f)
            return;
    }
    Send(self, request);
}
