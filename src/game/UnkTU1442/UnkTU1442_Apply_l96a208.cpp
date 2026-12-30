// Unit 1442 of tools/tu_map.py: takes a movement message (after the base, fn_71009690a0): hands the velocity and
// facing it gives to the movement, sets the direction along the edge again, moves and turns the owner where the
// message asks, and turns the walker round (fn_710096eee8) when the vector at +0x130 runs against its way.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkPolygon108.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1440.h"
#include "game/UnkTU54.h"
#include "game/UnkTurnQuery.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkCapture_aadc;
struct UnkRecord_aadc;
struct UnkEdgeSelf_l96ac48;
struct UnkEffectObject_b0269;
struct UnkUnit1442Step;

void fn_710096aadc(UnkRecord_aadc* out, UnkCapture_aadc* capture);
void fn_710096ac48(UnkEdgeSelf_l96ac48* self, bool* turned, f32* yaw);
void fn_710096eee8(UnkUnit1442Step* self);
void fn_71010cb518(UnkEffectObject_b0269* effect, const base::math::Vector3* dir);

struct UnkMoveMessage_l96a208 {
    u8 pad_0x0[0x38];
    u32 kind;  // 0x38
};

// What a message asks for, as fn_7100370acc reads it out of one.
struct UnkMoveRequest_l96a208 {
    u8 pad_0x0[0x18];
    Vector3 facing;  // 0x18
    bool has_facing;
    u8 pad_0x25[3];
    Vector3 velocity;  // 0x28
    bool has_velocity;
    u8 pad_0x35[9];
    bool field_0x3e;
    bool has_0x3e;
    bool field_0x40;
    bool has_0x40;
};
void fn_7100370acc(UnkMoveRequest_l96a208* request, const UnkMoveMessage_l96a208* message, bool reset);

struct UnkMovement_l96a208 {
    void** vtable;
    u8 pad_0x8[0x38];
    Vector3 velocity;  // 0x40
    u8 pad_0x4c[0x24];
    Vector3 facing;  // 0x70
    u8 pad_0x7c[0x1a08 - 0x7c];
    bool field_0x1a08;
    u8 pad_0x1a09[0x1c11 - 0x1a09];
    bool field_0x1c11;
    bool field_0x1c12;

    void SetFacing(const Vector3& v) {
        if (!IsNear(v.x, 0.0f) || !IsNear(v.y, 0.0f) || !IsNear(v.z, 0.0f))
            facing = v;
    }
    void TakeNormal(Vector3 normal) { fn_71010cb518(reinterpret_cast<UnkEffectObject_b0269*>(this), &normal); }
    Vector3 GetVelocity() {
        return reinterpret_cast<Vector3 (*)(UnkMovement_l96a208*)>(vtable[0x370 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkMovement_l96a208, field_0x1c11) == 0x1c11, "0x1c11");

struct UnkMoveAI_l96a208 {
    u8 pad_0x0[0x68];
    UnkPolygon108 polygon;  // 0x68
};

struct UnkMoveOwner_l96a208 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x38 - sizeof(Transform)];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkMoveAI_l96a208* ai;  // 0x240
    u8 pad_0x248[0x3b0 - 0x248];
    bool moved;  // 0x3b0
    u8 pad_0x3b1[0xf];
    bool turned;  // 0x3c0

    void SetTranslation(const Vector3& v) {
        xform.SetTranslation(v);
        moved = true;
    }
    void SetAngle(const Vector3& v) {
        xform.SetAngle(v);
        turned = true;
    }
};
static_assert(__builtin_offsetof(UnkMoveOwner_l96a208, turned) == 0x3c0, "0x3c0");

static inline bool IsZero(f32 v) { return v < 0.001f && v > -0.001f; }

struct UnkMoveSelf_l96a208 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkMoveOwner_l96a208* owner;    // 0x30
    UnkMovement_l96a208* movement;  // 0x38
    u8 pad_0x40[0x49];
    bool forward;  // 0x89
    u8 pad_0x8a[2];
    CVector2D field_0x8c;
    u8 pad_0x94[8];
    u32 edge;  // 0x9c
    u8 pad_0xa0[8];
    bool turns;  // 0xa8
    u8 pad_0xa9[0x4b];
    CVector2D direction;  // 0xf4
    CVector2D normal;     // 0xfc
    u8 pad_0x104[0x2c];
    Vector3 field_0x130;
    bool field_0x13c;
    u8 pad_0x13d[0xc70 - 0x13d];
    UnkMoveRequest_l96a208 request;  // 0xc70

    void vf_0xa0() { reinterpret_cast<void (*)(UnkMoveSelf_l96a208*)>(vtable[0xa0 / 8])(this); }

    // Takes the direction square to the normal; gives how far it runs the way of `velocity`.
    f32 TakeTangent(const Vector3& velocity) {
        CVector2D along = {normal.y, -normal.x};
        direction.x = along.x;
        direction.y = along.y;
        CVector2D dir;
        fn_710007b430(&dir, reinterpret_cast<const CVector3D*>(&velocity));
        return direction.x * dir.x + direction.y * dir.y;
    }
    Vector3 DirectionVector() const { return Vector3(direction.x, direction.y, 0.0f); }
    void Flip() {
        direction.x = -direction.x;
        direction.y = -direction.y;
    }
    // Takes the direction along the edge that runs the way the movement goes; square to it, `forward` decides.
    UnkVec2Result AlignDirection(const Vector3& velocity) {
        const f32 dot = TakeTangent(velocity);
        if (dot < -0.001f || (IsZero(dot) && !forward))
            Flip();
        return UnkVec2Result(direction.x, direction.y);
    }
    // The same, with a flip for each case, as fn_710096e480 has it.
    UnkVec2Result AlignDirectionByCase(const Vector3& velocity) {
        const f32 dot = TakeTangent(velocity);
        if (dot < -0.001f)
            Flip();
        else if (IsZero(dot) && !forward)
            Flip();
        return UnkVec2Result(direction.x, direction.y);
    }
    void TakeDirection() {
        const UnkVec2Result way = AlignDirection(movement->GetVelocity());
        direction.x = way.x;
        direction.y = way.y;
    }
    void TakeDirectionByCase() {
        const UnkVec2Result way = AlignDirectionByCase(movement->GetVelocity());
        direction.x = way.x;
        direction.y = way.y;
    }
};
static_assert(__builtin_offsetof(UnkMoveSelf_l96a208, request.has_0x40) == 0xcb1, "0xcb1");

// What fn_710096aadc is given.
struct UnkCapture_l96a208 {
    UnkMoveSelf_l96a208* self;
    bool* found;
};

// A counted reference to a weak handle.
struct UnkHitRef_l96a208 {
    WeakHandle* ptr;

    ~UnkHitRef_l96a208() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkGroundHit_l96a208 {
    UnkHitRef_l96a208 object;
    UnkHitRef_l96a208 field_0x8;
    s32 id;
    CVector3D point;  // 0x14
    CVector3D field_0x20;
    CVector3D normal;  // 0x2c
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkGroundHit_l96a208(UnkCapture_l96a208& capture) {
        fn_710096aadc(reinterpret_cast<UnkRecord_aadc*>(this), reinterpret_cast<UnkCapture_aadc*>(&capture));
    }
    bool HasTarget() const { return object.ptr && object.ptr->target; }
};
static_assert(sizeof(UnkGroundHit_l96a208) == 0x48, "layout");

inline bool Differs_l96a208(const Vector3& a, const CVector3D& b) {
    return UNK_CHANGED(a.x, b.x) || UNK_CHANGED(a.y, b.y) || UNK_CHANGED(a.z, b.z);
}

static inline Vector3 Opposite(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

static inline Vector3 WrapAngles(const Vector3& v) {
    return WrapAngles3ToPi(&v);
}

// Turns the walker round when `way` runs against the way it goes.
static inline void Follow(UnkMoveSelf_l96a208* self, const Vector3& way) {
    UnkMoveAI_l96a208* ai = self->owner->ai;
    u32 count = ai->polygon.count;
    if (count == 0 || count <= self->edge)
        return;
    bool ahead;
    if (self->turns) {
        CVector2D edge = self->normal;
        CVector2D flat;
        fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&way));
        ahead = edge.y * flat.x - edge.x * flat.y >= 0.0f;
    } else {
        CVector2D flat;
        flat.x = way.x;
        flat.y = way.y;
        u32 side = fn_71001186d8(&ai->polygon, self->edge, &flat);
        if (side == 2)
            return;
        ahead = side == 0;
    }
    if (ahead == self->forward)
        return;
    fn_710096eee8(reinterpret_cast<UnkUnit1442Step*>(self));
}

void fn_710096a208(UnkMoveSelf_l96a208* self, const UnkMoveMessage_l96a208* message, bool reset) {
    fn_71009690a0(reinterpret_cast<UnkUnit1441Apply_A4_b74*>(self),
                  reinterpret_cast<const UnkUnit1441Msg_A4_b74*>(message), reset);
    if (message->kind > 1)
        return;
    fn_7100370acc(&self->request, message, reset);
    UnkMovement_l96a208* movement = self->movement;
    if (!movement->field_0x1c11) {
        movement->field_0x1c12 = true;
        return;
    }

    bool found = false;
    UnkCapture_l96a208 capture = {self, &found};
    UnkMoveAI_l96a208* ai = self->owner->ai;
    Vector3 velocity = movement->GetVelocity();
    bool given = false;
    if (self->request.has_velocity) {
        velocity = self->request.velocity;
        given = true;
    }
    self->movement->velocity = velocity;
    CVector2D flat;
    fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&velocity));

    Vector3 facing;
    if (self->request.has_facing)
        facing = self->request.facing;
    else
        facing = velocity;
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation &&
        (fn_710117b348(animation, fn_7100d253f8()) || fn_710117b348(animation, fn_7100cf3508()))) {
        facing = self->DirectionVector();
        UnkMoveOwner_l96a208* owner = self->owner;
        UnkMoveAI_l96a208* owner_ai = owner ? owner->ai : nullptr;
        UnkNavigation* navigation =
            owner_ai ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(owner_ai)) : nullptr;
        if (navigation) {
            const Vector3& current = self->movement->facing;
            if (current.x * facing.x + current.y * facing.y + current.z * facing.z < 0.0f)
                facing = Opposite(facing);
            UnkTurnQuery query;
            query.Set(reinterpret_cast<const CVector3D&>(facing));
            fn_71006f4b0c(navigation, &query, 0);
        }
    }
    if (Differs_l96a208(facing, g_unk_710164779c))
        self->movement->SetFacing(facing);

    bool update = false;
    bool follow = false;
    if (given) {
        if (flat.x * self->direction.x + flat.y * self->direction.y < 0.0f) {
            self->TakeDirectionByCase();
            update = ai->polygon.EdgeCount() != 0;
            follow = true;
        }
    } else {
        UnkGroundHit_l96a208 hit(capture);
        if (hit.HasTarget()) {
            CVector2D normal;
            fn_710007b430(&normal, &hit.normal);
            self->normal.x = normal.x;
            self->normal.y = normal.y;
            self->movement->TakeNormal(Vector3(self->normal.x, self->normal.y, 0.0f));
        }
        self->field_0x13c = false;
        self->TakeDirection();
        velocity = Vector3(self->direction.x, self->direction.y, 0.0f);
        update = ai->polygon.EdgeCount() != 0;
        self->movement->field_0x1a08 = false;
        follow = true;
    }

    u32 moves = 0;
    if (self->request.has_0x3e && self->request.field_0x3e) {
        if (ai->polygon.EdgeCount() == 0) {
            moves = 1;
        } else {
            update = true;
            bool turned = false;
            f32 yaw = 0.0f;
            fn_710096ac48(reinterpret_cast<UnkEdgeSelf_l96ac48*>(self), &turned, &yaw);
            if (!turned) {
                UnkGroundHit_l96a208 hit(capture);
                if (hit.HasTarget()) {
                    CVector2D normal;
                    fn_710007b430(&normal, &hit.normal);
                    self->normal.x = normal.x;
                    self->normal.y = normal.y;
                    self->movement->TakeNormal(Vector3(self->normal.x, self->normal.y, 0.0f));
                }
                moves = 1;
            }
        }
    }
    if (update)
        self->vf_0xa0();
    if (moves != 0) {
        f32 x = self->field_0x8c.x;
        f32 y = self->field_0x8c.y;
        UnkMoveOwner_l96a208* owner = self->owner;
        f32 offset = fn_7100977bec(reinterpret_cast<UnkFlagged*>(self->movement));
        owner->SetTranslation(Vector3(x + offset * self->normal.x, y + offset * self->normal.y, 0.0f));
        self->movement->field_0x1a08 = false;
    }

    if (self->request.has_0x40 && self->request.field_0x40) {
        f32 yaw = atan2f(self->normal.y, self->normal.x) - 1.5707964f;
        Vector3 angle = WrapAngles(Vector3(0.0f, self->forward ? 1.5707964f : -1.5707964f, yaw));
        self->owner->SetAngle(angle);
        self->request.field_0x40 = false;
        self->request.has_0x40 = true;
    }

    if (follow && ai->polygon.EdgeCount() != 0) {
        Vector3 way = self->field_0x130;
        Follow(self, way);
    }
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
