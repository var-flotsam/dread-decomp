// CYamplotXAIComponent's unit (tools/tu_map.py unit 1109): once a contact with a floor edge is pending, picks where
// on that edge the Yamplot X has to go (150 units from an end it can't pass, or where the contact is), which of its
// three step lengths gets it there and to which side, then sends the step's action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/CCharacterMovement.h"
#include "game/CComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkTU109.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

UnkSegment2D fn_71006f09cc(UnkPool_0x48* pool, u32 handle);
UnkSegment2D fn_71006f0ab4(UnkPool_0x48* pool, u32 handle);

struct UnkYamplotShape_l6eff98 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();  // 0x18
};

// The shape of kind 0x10: a polygon collection.
struct UnkYamplotPolygonShape_l6eff98 : UnkYamplotShape_l6eff98 {
    u8 pad_0x8[0xa0];
    u8 polygons[1];  // 0xa8: an UnkPolygonCollection2D
};

struct UnkYamplotCollider_l6eff98 {
    u8 pad_0x0[0x158];
    UnkYamplotShape_l6eff98* shape;  // 0x158
};

struct UnkYamplotColliderRef_l6eff98 {
    u8 pad_0x0[0x10];
    UnkYamplotCollider_l6eff98* collider;  // 0x10
};

struct UnkYamplotContact_l6eff98 {
    UnkYamplotColliderRef_l6eff98* ref;
    u8 pad_0x8[8];
    u32 edge;  // 0x10
    f32 x;     // 0x14
    f32 y;     // 0x18

    UnkYamplotCollider_l6eff98* Collider() const { return ref ? ref->collider : nullptr; }
};

enum UnkYamplotStepLength_l6eff98 : u32 {
    STEP_SHORT = 0,
    STEP_MEDIUM = 1,
    STEP_LONG = 2,
};

struct UnkYamplotStep_l6eff98 {
    f32 lengths[6];  // 0x0: how far each step goes: short, medium and long, each to side 0 and to side 1
    bool moves;      // 0x18
    f32 scale;       // 0x1c: the way to go over the step's length
    bool field_0x20;
    bool sent;  // 0x21
    u8 pad_0x22[6];
    bool stepping;  // 0x28
    bool pending;   // 0x29
    u8 pad_0x2a[6];
    UnkYamplotContact_l6eff98 contact;  // 0x30
    u8 pad_0x50[0x7c - 0x50];
    u32 length;  // 0x7c: an UnkYamplotStepLength_l6eff98
    u32 side;    // 0x80
};
static_assert(__builtin_offsetof(UnkYamplotStep_l6eff98, side) == 0x80, "layout");

struct UnkYamplotOwner_l6eff98 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f8 - 0x78];
    UnkFlagged* collisions;  // 0x1f8
    u8 pad_0x200[0x20];
    void* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkYamplotOwner_l6eff98, animation) == 0x220, "layout");

struct UnkYamplotXAI_l6eff98 {
    u8 pad_0x0[0x30];
    UnkYamplotOwner_l6eff98* owner;  // 0x30
    u8 pad_0x38[0x14740 - 0x38];
    UnkYamplotStep_l6eff98 step;  // 0x14740
};
static_assert(__builtin_offsetof(UnkYamplotXAI_l6eff98, step) == 0x14740, "layout");

static inline bool IsNear_l6eff98(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

static inline bool IsAtMost_l6eff98(f32 a, f32 b) {
    return a < b || IsNear_l6eff98(a, b, 0.001f);
}

// Whether an edge's normal is a floor's: it points up.
static inline bool IsFloor_l6eff98(const UnkVec2Result& normal) {
    return IsNear_l6eff98(normal.y, 1.0f, 0.01f);
}

static inline s32 Sign_l6eff98(f32 value) {
    return (value > 0.0f) - (value < 0.0f);
}

static inline UnkYamplotPolygonShape_l6eff98* AsPolygons_l6eff98(UnkYamplotShape_l6eff98* shape) {
    return shape->GetKind() == 0x10 ? static_cast<UnkYamplotPolygonShape_l6eff98*>(shape) : nullptr;
}

void fn_71006eff98(UnkYamplotXAI_l6eff98* self) {
    fn_71010c424c(reinterpret_cast<UnkParent*>(self));
    UnkYamplotStep_l6eff98& step = self->step;
    if (!step.pending)
        return;
    UnkShape* body = fn_7100976588(self->owner->collisions);
    if (UnkYamplotPolygonShape_l6eff98* floor = AsPolygons_l6eff98(step.contact.Collider()->shape)) {
        f32 body_x = fn_7100d36a2c(body).m[3];
        CVector2D origin;
        {
            Matrix44 placement = fn_7100d36a2c(reinterpret_cast<UnkShape*>(step.contact.Collider()));
            CVector3D position{placement.m[3], placement.m[7], placement.m[11]};
            fn_710007b430(&origin, &position);
        }
        UnkSegment2D edge =
            fn_710012436c(reinterpret_cast<const UnkPolygonCollection2D*>(floor->polygons), step.contact.edge);
        edge.start.x += origin.x;
        edge.start.y += origin.y;
        edge.end.x += origin.x;
        edge.end.y += origin.y;
        f32 x = step.contact.x;
        f32 y = step.contact.y;
        u32 handle = step.contact.edge;
        s32 facing = Sign_l6eff98(fn_710002614c(&self->owner->transform).m[2]);
        UnkSegment2D next = fn_71006f09cc(reinterpret_cast<UnkPool_0x48*>(floor->polygons), handle);
        UnkSegment2D previous = fn_71006f0ab4(reinterpret_cast<UnkPool_0x48*>(floor->polygons), handle);
        if (IsNear_l6eff98(fn_7100125e78(&edge).y, 0.0f, 0.01f))
            return;
        step.stepping = true;
        step.pending = false;
        f32 goal;
        if ((IsNear_l6eff98(edge.start.x, x, 0.1f) && IsNear_l6eff98(edge.start.y, y, 0.1f) &&
             IsFloor_l6eff98(fn_7100125e78(&previous))) ||
            (IsNear_l6eff98(edge.end.x, x, 0.1f) && IsNear_l6eff98(edge.end.y, y, 0.1f) &&
             IsFloor_l6eff98(fn_7100125e78(&next)))) {
            // At an end past which the floor goes on: no step to make.
            step.side = 0;
            goal = 0.0f;
        } else if (IsFloor_l6eff98(fn_7100125e78(&previous)) && IsFloor_l6eff98(fn_7100125e78(&next))) {
            step.side = 0;
            goal = 0.0f;
        } else if (IsNear_l6eff98(edge.start.x, x, 0.1f) && IsNear_l6eff98(edge.start.y, y, 0.1f)) {
            goal = x + 150.0f;
            if (facing > 0)
                step.side = 0;
            else
                step.side = 1;
        } else if (IsNear_l6eff98(edge.end.x, x, 0.1f) && IsNear_l6eff98(edge.end.y, y, 0.1f)) {
            goal = x - 150.0f;
            if (facing > 0)
                step.side = 1;
            else
                step.side = 0;
        } else {
            f32 from_start = x - edge.start.x;
            f32 to_end = edge.end.x - x;
            if (from_start > 150.0f && to_end > 150.0f) {
                goal = x;
                if (from_start < to_end)
                    step.side = 1;
                else
                    step.side = 0;
            } else if (IsAtMost_l6eff98(from_start, 150.0f) && !IsFloor_l6eff98(fn_7100125e78(&previous))) {
                goal = edge.start.x + 150.0f;
                if (facing > 0)
                    step.side = 0;
                else
                    step.side = 1;
            } else if (IsAtMost_l6eff98(to_end, 150.0f) && !IsFloor_l6eff98(fn_7100125e78(&next))) {
                goal = edge.end.x - 150.0f;
                if (facing > 0)
                    step.side = 1;
                else
                    step.side = 0;
            } else {
                goal = x;
                step.side = 0;
            }
        }
        step.scale = 1.0f;
        f32 way;
        u32 length;
        if ((IsNear_l6eff98(edge.start.x, x, 0.1f) && IsNear_l6eff98(edge.start.y, y, 0.1f) &&
             IsFloor_l6eff98(fn_7100125e78(&previous))) ||
            (IsNear_l6eff98(edge.end.x, x, 0.1f) && IsNear_l6eff98(edge.end.y, y, 0.1f) &&
             IsFloor_l6eff98(fn_7100125e78(&next)))) {
            length = STEP_SHORT;
            way = 0.0f;
        } else if (IsFloor_l6eff98(fn_7100125e78(&previous)) && IsFloor_l6eff98(fn_7100125e78(&next))) {
            length = STEP_SHORT;
            way = 0.0f;
        } else {
            way = body_x - goal;
            f32 distance = __builtin_fabsf(way);
            if (distance > 150.0f) {
                step.scale = distance / (step.side == 0 ? step.lengths[4] : step.lengths[5]);
                length = STEP_LONG;
            } else if (distance > 50.0f) {
                step.scale = distance / (step.side == 0 ? step.lengths[2] : step.lengths[3]);
                length = STEP_MEDIUM;
            } else {
                step.scale = distance / (step.side == 0 ? step.lengths[0] : step.lengths[1]);
                length = STEP_SHORT;
            }
        }
        step.length = length;
        if (!IsNear_l6eff98(way, 0.0f, 0.001f))
            step.moves = true;
    }
    if (!step.stepping)
        return;
    // The six actions are those whose lengths fn_71006ef568 measures.
    u64 action;
    switch (step.side) {
    case 0:
        switch (step.length) {
        case STEP_SHORT:
            action = 0x4238236fad090a8e;
            break;
        case STEP_MEDIUM:
            action = 0xf2363575070aac60;
            break;
        case STEP_LONG:
            action = 0xeacdeb01ece85851;
            break;
        default:
            return;
        }
        break;
    case 1:
        switch (step.length) {
        case STEP_SHORT:
            action = 0xa76c5a129aa91000;
            break;
        case STEP_MEDIUM:
            action = 0xbca413863f42dc58;
            break;
        case STEP_LONG:
            action = 0xad9215f288161046;
            break;
        default:
            return;
        }
        break;
    default:
        return;
    }
    if (void* animation = self->owner->animation) {
        UnkSendAction(animation, action, 0xf4061ff25a2163d6, 2, base::global::timeline::AllLayers().bits);
        step.sent = true;
    }
}
