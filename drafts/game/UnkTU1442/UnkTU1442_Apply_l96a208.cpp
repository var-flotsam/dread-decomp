// Unit 1442 of tools/tu_map.py: takes a movement message: hands its velocity and facing to the movement and the
// owner's navigation, puts the owner back on its ground polygon where the message asks, and turns the track round
// when the new way runs against it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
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
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/UnkRefObject.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkUnit1442Step;
void fn_710096eee8(UnkUnit1442Step* self);

struct UnkEdgeSelf_l96ac48;
void fn_710096ac48(UnkEdgeSelf_l96ac48* self, bool* turned, f32* yaw);

// The message: which kind of step it asks for.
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
    bool snap;      // 0x3e
    bool has_snap;  // 0x3f
    bool turn;      // 0x40
    bool has_turn;  // 0x41
};
void fn_7100370acc(UnkMoveRequest_l96a208* request, const UnkMoveMessage_l96a208* message, bool reset);

struct UnkEffectObject_b0269;
void fn_71010cb518(UnkEffectObject_b0269* effect, const base::math::Vector3* dir);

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

    inline void SetFacing(const Vector3& v);
    void SetUp(Vector3 up) { fn_71010cb518(reinterpret_cast<UnkEffectObject_b0269*>(this), &up); }
    Vector3 GetVelocity() {
        return reinterpret_cast<Vector3 (*)(UnkMovement_l96a208*)>(vtable[0x370 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkMovement_l96a208, field_0x1c11) == 0x1c11, "0x1c11");

struct UnkGroundAI_l96a208 {
    u8 pad_0x0[0x68];
    UnkPolygon108 track;  // 0x68
};

struct UnkMoveOwner_l96a208 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x38 - sizeof(Transform)];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkGroundAI_l96a208* ai;  // 0x240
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

// The block a navigation takes a facing in.
struct UnkFacingParams_l96a208 {
    void** vtable;
    Vector3 dir;  // 0x8
    bool has_dir;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34

    UnkFacingParams_l96a208() {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        kind = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
    }
};

struct UnkMoveSelf_l96a208 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkMoveOwner_l96a208* owner;    // 0x30
    UnkMovement_l96a208* movement;  // 0x38
    u8 pad_0x40[0x49];
    bool forward;  // 0x89
    u8 pad_0x8a[2];
    CVector2D corner;  // 0x8c
    u8 pad_0x94[8];
    u32 edge;  // 0x9c
    u8 pad_0xa0[8];
    bool turning;  // 0xa8
    u8 pad_0xa9[0x4b];
    CVector2D direction;  // 0xf4
    CVector2D normal;     // 0xfc
    u8 pad_0x104[0x2c];
    Vector3 turn_direction;  // 0x130
    bool field_0x13c;
    u8 pad_0x13d[0xc70 - 0x13d];
    UnkMoveRequest_l96a208 request;  // 0xc70

    void vf_0xa0() { reinterpret_cast<void (*)(UnkMoveSelf_l96a208*)>(vtable[0xa0 / 8])(this); }

    // Takes the direction along the current edge that runs the way `velocity` does; square to it, `forward`
    // decides.
    UnkVec2Result AlignDirection(const Vector3& velocity) {
        CVector2D along = {normal.y, -normal.x};
        direction.x = along.x;
        direction.y = along.y;
        CVector2D dir;
        fn_710007b430(&dir, reinterpret_cast<const CVector3D*>(&velocity));
        f32 dot = direction.x * dir.x + direction.y * dir.y;
        if (dot < -0.001f || (dot < 0.001f && dot > -0.001f && !forward)) {
            direction.x = -direction.x;
            direction.y = -direction.y;
        }
        return UnkVec2Result(direction.x, direction.y);
    }
    void TakeDirection() {
        UnkVec2Result d = AlignDirection(movement->GetVelocity());
        direction.x = d.x;
        direction.y = d.y;
    }
};
static_assert(__builtin_offsetof(UnkMoveSelf_l96a208, request.has_turn) == 0xcb1, "has_turn");

// Looks for the ground under the owner; the callback's captures.
struct UnkGroundProbe_l96a208 {
    UnkMoveSelf_l96a208* self;
    bool* found;
};

// A counted reference to the weak handle of what was hit.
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

    UnkGroundHit_l96a208(const UnkGroundProbe_l96a208& probe) asm("fn_710096aadc");
};
static_assert(sizeof(UnkGroundHit_l96a208) == 0x48, "layout");

static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

void UnkMovement_l96a208::SetFacing(const Vector3& v) {
    if (!IsNearZero(v.x) || !IsNearZero(v.y) || !IsNearZero(v.z))
        facing = v;
}

inline bool Differs_l96a208(const Vector3& a, const CVector3D& b) {
    return UNK_CHANGED(a.x, b.x) || UNK_CHANGED(a.y, b.y) || UNK_CHANGED(a.z, b.z);
}

static inline Vector3 Opposite(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

static inline Vector3 WrapAngles(const Vector3& v) {
    return WrapAngles3ToPi(&v);
}

// Turns the track round when `velocity` runs against the way it goes.
static inline void Follow(UnkMoveSelf_l96a208* self, const Vector3& velocity) {
    UnkGroundAI_l96a208* ai = self->owner->ai;
    u32 count = ai->track.count;
    if (count == 0 || count <= self->edge)
        return;
    bool ahead;
    if (self->turning) {
        CVector2D edge = self->normal;
        CVector2D flat;
        fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&velocity));
        ahead = edge.y * flat.x - edge.x * flat.y >= 0.0f;
    } else {
        CVector2D flat;
        flat.x = velocity.x;
        flat.y = velocity.y;
        u32 side = fn_71001186d8(&ai->track, self->edge, &flat);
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
    UnkGroundProbe_l96a208 probe = {self, &found};
    UnkGroundAI_l96a208* ai = self->owner->ai;
    Vector3 velocity = movement->GetVelocity();
    bool moved = false;
    if (self->request.has_velocity) {
        velocity = self->request.velocity;
        moved = true;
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
        facing.x = self->direction.x;
        facing.y = self->direction.y;
        facing.z = 0.0f;
        UnkMoveOwner_l96a208* owner = self->owner;
        UnkGroundAI_l96a208* owner_ai = owner ? owner->ai : nullptr;
        UnkNavigation* navigation =
            owner_ai ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(owner_ai)) : nullptr;
        if (navigation) {
            const Vector3& current = self->movement->facing;
            if (current.x * facing.x + current.y * facing.y + current.z * facing.z < 0.0f)
                facing = Opposite(facing);
            UnkFacingParams_l96a208 params;
            params.dir = facing;
            params.has_dir = true;
            fn_71006f4b0c(navigation, &params, 0);
        }
    }
    if (Differs_l96a208(facing, g_unk_710164779c))
        self->movement->SetFacing(facing);

    bool update = false;
    bool follow = false;
    if (moved) {
        if (flat.x * self->direction.x + flat.y * self->direction.y < 0.0f) {
            self->TakeDirection();
            update = ai->track.EdgeCount() != 0;
            follow = true;
        }
    } else {
        UnkGroundHit_l96a208 hit(probe);
        if (hit.object.ptr && hit.object.ptr->target) {
            CVector2D up;
            fn_710007b430(&up, &hit.normal);
            self->normal.x = up.x;
            self->normal.y = up.y;
            self->movement->SetUp(Vector3(self->normal.x, self->normal.y, 0.0f));
        }
        self->field_0x13c = false;
        self->TakeDirection();
        velocity = Vector3(self->direction.x, self->direction.y, 0.0f);
        update = ai->track.EdgeCount() != 0;
        self->movement->field_0x1a08 = false;
        follow = true;
    }

    u32 snaps = 0;  // how often the owner goes back on its corner
    if (self->request.has_snap && self->request.snap) {
        if (ai->track.EdgeCount() == 0) {
            snaps = 1;
        } else {
            update = true;
            bool turned = false;
            f32 yaw = 0.0f;
            fn_710096ac48(reinterpret_cast<UnkEdgeSelf_l96ac48*>(self), &turned, &yaw);
            if (!turned) {
                UnkGroundHit_l96a208 hit(probe);
                if (hit.object.ptr && hit.object.ptr->target) {
                    CVector2D up;
                    fn_710007b430(&up, &hit.normal);
                    self->normal.x = up.x;
                    self->normal.y = up.y;
                    self->movement->SetUp(Vector3(self->normal.x, self->normal.y, 0.0f));
                }
                snaps = 1;
            }
        }
    }
    if (update)
        self->vf_0xa0();
    if (snaps != 0) {
        f32 x = self->corner.x;
        f32 y = self->corner.y;
        UnkMoveOwner_l96a208* owner = self->owner;
        f32 height = fn_7100977bec(reinterpret_cast<UnkFlagged*>(self->movement));
        owner->SetTranslation(Vector3(x + height * self->normal.x, y + height * self->normal.y, 0.0f));
        self->movement->field_0x1a08 = false;
    }

    if (self->request.has_turn && self->request.turn) {
        f32 yaw = atan2f(self->normal.y, self->normal.x) - 1.5707964f;
        Vector3 angle = WrapAngles(Vector3(0.0f, self->forward ? 1.5707964f : -1.5707964f, yaw));
        self->owner->SetAngle(angle);
        self->request.turn = false;
        self->request.has_turn = true;
    }

    if (follow && ai->track.EdgeCount() != 0) {
        Vector3 way = self->turn_direction;
        Follow(self, way);
    }
}
