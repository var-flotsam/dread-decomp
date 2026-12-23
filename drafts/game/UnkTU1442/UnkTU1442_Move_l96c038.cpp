// UnkTU1442 (tools/tu_map.py unit 1442): moves the body along its path for one step. It sends the movement's
// action, turns the walk round when the velocity points against the current segment, stops at a zero limit or
// takes a smart link, and places the body's next transform. Names and layouts are placeholders.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkPolygon108.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1442.h"
#include "game/UnkTU55.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassAllowRootMotionInStoppedTrack.h"
#include "reflected/CCharClassCheckSegmentDirToMoveTrack.h"
#include "reflected/CCharClassIgnoreInPathNextSmartLinkTrack.h"
#include "types.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkState_l96b9e4;
struct UnkBody_l96b9e4;
struct UnkUnit1442Step;

u64 fn_71010c956c(char* p0);
void fn_710096eee8(UnkUnit1442Step* self);
u8 fn_710035e53c(char* p0);
struct UnkMover_l96c038;
// The point the walk reaches from here by `move`.
UnkVec2Result fn_710096e884(UnkMover_l96c038* self, const CVector2D* move);
extern u32 g_unk_717273a738 __attribute__((visibility("hidden")));  // transform flags that stay clear

static const u64 kActionTrack = 0xf4061ff25a2163d6;

// The object fn_71010c956c returns: slot +0x60 fills in the request for an action.
struct UnkActionSource_l96c038 {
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
    virtual void vf_0x60(const u32* id, ActionInsertRequest* request, bool flag);
};

struct UnkBody_l96c038 {
    u32 field_0x0;
    Transform xform;         // 0x4
    Vector3 motion;          // 0x60
    Vector3 move;            // 0x6c
    Matrix44 delta;          // 0x78
    Transform next;          // 0xb8

    void ClearMotion() {
        motion = Vector3(0.0f, 0.0f, 0.0f);
        move = Vector3(0.0f, 0.0f, 0.0f);
    }
};
static_assert(__builtin_offsetof(UnkBody_l96c038, next) == 0xb8, "layout");

struct UnkMovement_l96c038 {
    void** vtable;
    u8 pad_0x8[0x6f8 - 0x8];
    u32 action;  // 0x6f8

    void SetAction(u32 id) { action = id; }

    bool IsTurning() { return reinterpret_cast<bool (*)(UnkMovement_l96c038*)>(vtable[0x170 / 8])(this); }
    Vector3 vf_0x360() { return reinterpret_cast<Vector3 (*)(UnkMovement_l96c038*)>(vtable[0x360 / 8])(this); }
    Vector3 vf_0x370() { return reinterpret_cast<Vector3 (*)(UnkMovement_l96c038*)>(vtable[0x370 / 8])(this); }
    Vector3 vf_0x388() { return reinterpret_cast<Vector3 (*)(UnkMovement_l96c038*)>(vtable[0x388 / 8])(this); }
};

struct UnkSideMovement_l96c038 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1c38 - 0x8];
    s32 side;  // 0x1c38: 0 left, 0x7fffffff none
};

struct UnkState_l96c038 {
    u8 pad_0x0[0x70];
    u32 mode;  // 0x70
};

struct UnkMoveAI_l96c038 {
    u8 pad_0x0[0x68];
    UnkPolygon108 path;  // 0x68

    bool IsLooped() { return fn_710035e53c(reinterpret_cast<char*>(&path)) & 1; }
    // The path's segment from point `i`, round to the first point from the last.
    UnkSegment2D Segment(u32 i) const {
        const UnkPolyPoint108* start = &path.points[i];
        const UnkPolyPoint108* end = path.count - 1 == i ? &path.points[0] : &path.points[i + 1];
        return UnkSegment2D(*reinterpret_cast<const CVector2D*>(start), *reinterpret_cast<const CVector2D*>(end));
    }
};

struct UnkOwner_l96c038 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1b8 - 0x94];
    UnkState_l96c038* state;  // 0x1b8
    u8 pad_0x1c0[0x1f0 - 0x1c0];
    base::reflection::ReflectedObject* side_movement;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkMoveAI_l96c038* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkOwner_l96c038, state) == 0x1b8, "layout");

struct UnkConfig_l96c038 {
    u8 pad_0x0[0x1b1];
    bool field_0x1b1;
};

// A step of a smart link (0x100 bytes), read for its position.
struct UnkLinkStep_l96c038 {
    u8 pad_0x0[4];
    CVector2D position;  // 0x4
    u8 pad_0xc[0x100 - 0xc];
};
static_assert(sizeof(UnkLinkStep_l96c038) == 0x100, "layout");

struct UnkLinkSteps_l96c038 {
    u32 count;
    u8 storage[10 * sizeof(UnkLinkStep_l96c038)];

    const UnkLinkStep_l96c038* begin() const { return reinterpret_cast<const UnkLinkStep_l96c038*>(storage); }
    const UnkLinkStep_l96c038* end() const { return begin() + count; }
};

struct UnkMover_l96c038 {
    u8 pad_0x0[0x30];
    UnkOwner_l96c038* owner;        // 0x30
    UnkMovement_l96c038* movement;  // 0x38
    UnkConfig_l96c038* config;      // 0x40
    u8 pad_0x48[0x89 - 0x48];
    bool reversed;  // 0x89
    u8 pad_0x8a[2];
    CVector2D position;  // 0x8c
    u8 pad_0x94[8];
    u32 index;  // 0x9c: the current point of the path
    u8 pad_0xa0[8];
    bool swapping;  // 0xa8
    u8 pad_0xa9[0xf4 - 0xa9];
    CVector2D direction;  // 0xf4
    CVector2D edge;       // 0xfc
    u8 pad_0x104[0x124 - 0x104];
    bool against;  // 0x124: whether the body moves against its velocity
    u8 pad_0x125[0x130 - 0x125];
    Vector3 velocity;      // 0x130
    bool has_velocity;     // 0x13c: whether `velocity` is still to be used
    bool sends_action;     // 0x13d
    u8 pad_0x13e[2];
    UnkLinkSteps_l96c038 steps;  // 0x140
    u8 pad_0xb44[4];
    u8 step[0x100];  // 0xb48
    u8 pad_0xc48[0xc80 - 0xc48];
    f32 limit;       // 0xc80: the longest move
    bool has_limit;  // 0xc84
};
static_assert(__builtin_offsetof(UnkMover_l96c038, velocity) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkMover_l96c038, step) == 0xb48, "layout");
static_assert(__builtin_offsetof(UnkMover_l96c038, limit) == 0xc80, "layout");

// Word-by-word assignment of a whole transform.
static inline void AssignXform(const Transform& src, Transform* dst) {
    if (&src == dst)
        return;
    base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(dst->m), *reinterpret_cast<const base::math::Matrix44*>(src.m));
    dst->angle = src.angle;
    dst->scale = src.scale;
    dst->flags = src.flags;
}

static inline bool IsNear(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

static inline bool IsZero(const Vector3& v) {
    return IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f) && IsNear(v.z, 0.0f);
}

static inline bool IsNear(const CVector2D& a, const CVector2D& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y);
}

static inline bool IsMoving(const Vector3& v) {
    return UNK_CHANGED(v.x, 0.0f) || UNK_CHANGED(v.y, 0.0f) || UNK_CHANGED(v.z, 0.0f);
}

static inline Vector3 Forward(Transform& xform) {
    const Matrix44& m = xform.GetMatrix();
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

static inline Vector3 Negated(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

// Shortens the vector to the limit.
static inline void LimitLength(CVector2D* v, f32 limit) {
    f32 length = sqrtf(v->x * v->x + v->y * v->y);
    if (length > limit) {
        f32 inverse = 1.0f / length;
        CVector2D scaled = {v->x * limit, v->y * limit};
        v->x = scaled.x * inverse;
        v->y = scaled.y * inverse;
    }
}

// The velocity put aside for this step, once, or else the movement's own.
static inline Vector3 TakeVelocity(UnkMover_l96c038* self) {
    if (self->has_velocity) {
        self->has_velocity = false;
        return self->velocity;
    }
    return self->movement->vf_0x388();
}

// Turns the walk round when the velocity points the other way along the current edge.
static inline void TurnToVelocity(UnkMover_l96c038* self, const Vector3& velocity) {
    UnkMoveAI_l96c038* ai = self->owner->ai;
    u32 count = ai->path.count;
    if (count == 0 || count <= self->index)
        return;
    bool ahead;
    if (self->swapping) {
        CVector2D edge = self->edge;
        CVector2D flat;
        fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&velocity));
        ahead = edge.y * flat.x - edge.x * flat.y >= 0.0f;
    } else {
        CVector2D flat;
        flat.x = velocity.x;
        flat.y = velocity.y;
        u32 side = fn_71001186d8(&ai->path, self->index, &flat);
        if (side == 2)
            return;
        ahead = side == 0;
    }
    if (ahead == self->reversed)
        return;
    fn_710096eee8(reinterpret_cast<UnkUnit1442Step*>(self));
}

// The object as a side enemy's movement, or null.
static inline UnkSideMovement_l96c038* AsSideMovement(base::reflection::ReflectedObject* object) {
    return static_cast<UnkSideMovement_l96c038*>(
        fn_710009d50c(object->refl_GetDynamicClass(), fn_71009b57c4()) ? object : nullptr);
}

void fn_710096c038(UnkState_l96b9e4* state, UnkBody_l96b9e4* raw_body) {
    UnkMover_l96c038* self = reinterpret_cast<UnkMover_l96c038*>(state);
    UnkBody_l96c038* body = reinterpret_cast<UnkBody_l96c038*>(raw_body);

    UnkActionSource_l96c038* source =
        reinterpret_cast<UnkActionSource_l96c038*>(fn_71010c956c(reinterpret_cast<char*>(self->movement)));
    AssignXform(body->xform, &body->next);
    if (!source || !self->owner->animation)
        return;

    u32 id = self->movement->action;
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    source->vf_0x60(&id, &request, false);
    if (request.action == -1)
        return;
    if (self->owner->state && self->owner->state->mode == 2)
        return;

    bool done = false;
    bool have_velocity = false;
    Vector3 velocity(0.0f, 0.0f, 0.0f);
    if (id == 1 || id == 2 || id == 3) {
        if ((self->has_limit && IsNear(self->limit, 0.0f)) || self->owner->ai->path.EdgeCount() == 0) {
            done = true;
        } else {
            UnkMoveAI_l96c038* ai = self->owner->ai;
            if (!ai->IsLooped() && !IsZero(body->motion)) {
                UnkSegment2D segment = ai->Segment(self->index);
                if (ai->path.EdgeCount() != 0) {
                    velocity = TakeVelocity(self);
                    have_velocity = true;
                    Vector3 heading = velocity;
                    TurnToVelocity(self, heading);
                    self->against = heading.x * body->move.x + heading.y * body->move.y + heading.z * body->move.z <
                                    -1.1920929e-07f;
                }
            }
        }
    }

    CVector2D move = {0.0f, 0.0f};
    if (!done && self->sends_action) {
        if (CAnimationComponent_SendActionRequestRecordToTrack(
                reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                reinterpret_cast<const UnkRequest_7101176ea8*>(&request), kActionTrack))
            body->ClearMotion();
        if (fn_710117ae38(self->owner->animation, request.action, false))
            self->movement->SetAction(id);
        fn_710007b444(&move, reinterpret_cast<const UnkVec3*>(&body->move));
        if (self->has_limit && self->limit < 3.4028235e38f)
            LimitLength(&move, self->limit);
    } else {
        self->movement->SetAction(6);
        if (!self->owner->animation ||
            !fn_710117b348(self->owner->animation, CCharClassAllowRootMotionInStoppedTrack::refl_GetClass()))
            body->ClearMotion();
    }

    UnkAnimationComponent* animation = self->owner->animation;
    if (animation) {
        bool pushed = fn_710117b348(animation, fn_7100d253f8()) || fn_710117b348(animation, fn_7100cf3508());
        if (!done && pushed) {
            base::reflection::ReflectedObject* object = self->owner->side_movement;
            UnkSideMovement_l96c038* side = object ? AsSideMovement(object) : nullptr;
            if (side && side->side != 0x7fffffff) {
                Vector3 heading = self->movement->vf_0x370();
                Vector3 forward = Forward(self->owner->xform);
                if (side->side == 0)
                    forward = Negated(Forward(self->owner->xform));
                fn_710096cdec(reinterpret_cast<char*>(self),
                              forward.x * heading.x + forward.y * heading.y + forward.z * heading.z < 0.0f);
                // Stop where a smart-link step starts at the body's place.
                for (const UnkLinkStep_l96c038* step = self->steps.begin(); step != self->steps.end(); ++step) {
                    f32 dx = self->position.x - step->position.x;
                    f32 dy = self->position.y - step->position.y;
                    f32 distance = dx * dx + dy * dy;
                    if (distance - 0.1f <= 0.0f && distance + 0.1f >= 0.0f) {
                        done = true;
                        break;
                    }
                }
            }
        }
    }
    if (!done && id == 2 &&
        !fn_710117b348(self->owner->animation, CCharClassIgnoreInPathNextSmartLinkTrack::refl_GetClass()))
        fn_710096d788(reinterpret_cast<char*>(self), reinterpret_cast<u64*>(&move),
                      reinterpret_cast<char*>(self->step), reinterpret_cast<u32*>(&done), true);

    if (!done) {
        if (!have_velocity)
            velocity = TakeVelocity(self);
        self->velocity = velocity;
        self->has_velocity = false;
        if (self->owner->ai->path.EdgeCount() != 0) {
            Vector3 heading = velocity;
            TurnToVelocity(self, heading);
            self->against = IsMoving(body->move) && heading.x * body->move.x + heading.y * body->move.y + heading.z * body->move.z <
                                                             1.1920929e-07f;
        }
        bool moves = true;
        if (animation && fn_710117b348(animation, CCharClassCheckSegmentDirToMoveTrack::refl_GetClass())) {
            CVector2D direction = self->direction;
            Vector3 heading = self->movement->vf_0x370();
            moves = direction.x - 0.001f <= heading.x && direction.x + 0.001f >= heading.x &&
                    direction.y - 0.001f <= heading.y && direction.y + 0.001f >= heading.y && heading.z >= -0.001f &&
                    heading.z <= 0.001f;
        }
        if (!IsNear(move, g_unk_7101647780) && moves) {
            UnkVec2Result point = fn_710096e884(self, &move);
            body->next.SetTranslation(Vector3(point.x, point.y, 0.0f));
        }
    }

    if (self->movement->IsTurning())
        return;
    if (self->config->field_0x1b1 || fn_71010cab0c(self->movement)) {
        Transform* next = &body->next;
        CopyMatrix(reinterpret_cast<Matrix44*>(next->m), fn_71000127c8(next->GetMatrix(), body->delta));
        next->flags = (next->flags | 8) & ~g_unk_717273a738;
    } else {
        body->next.SetAngle(self->movement->vf_0x360());
    }
}
