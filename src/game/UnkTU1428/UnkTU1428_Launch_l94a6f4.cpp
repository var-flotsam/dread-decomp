// build-flags: debug-info
// CMorphBallMovement's unit: a jump of the ball. Slow motion scales the jump's speed; off the ground it
// is refused while the timer at +0x200 is over its limit. Rolling freely the ball jumps straight up, or
// along the surface it holds on to; on a contact it jumps away from it, weaker to the sides and downwards.
// fn_710094b8b0, here because the compiler needs fn_710094aab8's body, is a bomb's explosion pushing the ball: it is
// thrown away from the surface it holds on to (up when it holds on to none), sideways when the bomb is off its
// centre; in slow motion the pushes in a row are scaled one by one, and the first counts for more the further the
// ground is below.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkSlomoFlags.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMorphBall_aab8;
struct UnkMorphBallDamp;
struct UnkBallMovement_l94ac7c;
struct UnkInputComponent_l872690;
struct UnkInputValueList_l872690;

void fn_710094ac7c(UnkBallMovement_l94ac7c* self);
Vector3 fn_710094aab8(UnkMorphBall_aab8* self, Vector3 dir);
void fn_7100872690(UnkInputComponent_l872690* self, f32 dt, void* arg, const UnkInputValueList_l872690* values,
                   bool a, bool b, bool reset, bool clear);

__attribute__((visibility("hidden"))) extern char g_unk_71727394b8[];

struct UnkBallActor_l94a6f4 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent_l872690* input;  // 0x1d8
};

struct UnkBallContact_l94a6f4 {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

struct UnkBallJump_l94a6f4 {
    u8 pad_0x0[0x30];
    UnkBallActor_l94a6f4* actor;  // 0x30
    u8 pad_0x38[0x128 - 0x38];
    UnkBallContact_l94a6f4* contact;  // 0x128
    u8 pad_0x130[0x148 - 0x130];
    Vector3 contact_dir;  // 0x148
    Vector3 surface_dir;  // 0x154
    u8 pad_0x160[0x1d8 - 0x160];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x200 - 0x1e4];
    f32 air_time;  // 0x200
    u8 pad_0x204[0x3a8 - 0x204];
    bool grounded;  // 0x3a8
    u8 pad_0x3a9[0x2288 - 0x3a9];
    u32 state;  // 0x2288
    u8 pad_0x228c[0x229c - 0x228c];
    f32 jump_speed;  // 0x229c
    u8 pad_0x22a0[0x22ac - 0x22a0];
    f32 max_air_time;  // 0x22ac
    u8 pad_0x22b0[0x23d4 - 0x22b0];
    bool field_0x23d4;
    bool field_0x23d5;
    bool field_0x23d6;
    bool field_0x23d7;
    bool field_0x23d8;
    u8 pad_0x23d9[0x23e0 - 0x23d9];
    u8 input_values[8];  // 0x23e0
    u8 pad_0x23e8[0x2520 - 0x23e8];
    f32 field_0x2520;
    u8 pad_0x2524[0x252c - 0x2524];
    bool field_0x252c;
    u8 pad_0x252d[0x2538 - 0x252d];
    bool rolling;  // 0x2538
};
static_assert(__builtin_offsetof(UnkBallJump_l94a6f4, max_air_time) == 0x22ac, "layout");
static_assert(__builtin_offsetof(UnkBallJump_l94a6f4, rolling) == 0x2538, "layout");

// CPlayerMovement's tunable.
struct UnkJumpTunable_l94a6f4 {
    u8 pad_0x0[0x2c];
    f32 slow_jump_scale;  // 0x2c
};

static inline f32 SlowJumpScale() {
    return reinterpret_cast<const UnkJumpTunable_l94a6f4&>(g_tunable_player_movement).slow_jump_scale;
}

static inline bool IsSlowMotion() {
    UnkGameManager* manager = g_unk_7101d47310;
    UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
    return (manager->field_0xc8 != 0 || manager->field_0x10c) && slomo->enabled && !slomo->paused;
}

static inline bool IsNear(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

static inline bool IsNear(const Vector3& a, const Vector3& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y) && IsNear(a.z, b.z);
}

void fn_710094a6f4(UnkBallJump_l94a6f4* self) {
    f32 speed = self->jump_speed;
    UnkGameManager* manager = g_unk_7101d47310;
    UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
    if ((manager->field_0xc8 != 0 || manager->field_0x10c) && slomo->enabled) {
        bool paused = slomo->paused;
        f32 scaled = speed * SlowJumpScale();
        speed = paused ? speed : scaled;
    }
    if (!self->grounded && !(self->air_time <= self->max_air_time))
        return;
    self->air_time = self->max_air_time + 1.1920929e-7f;

    if (self->state == 1) {
        self->velocity.y = speed;
        if (fn_71009438e8(reinterpret_cast<UnkMorphBallDamp*>(self))) {
            Vector3 dir = fn_710094aab8(reinterpret_cast<UnkMorphBall_aab8*>(self), self->surface_dir);
            self->velocity = dir * speed;
        }
    } else if (self->contact && self->contact->object) {
        Vector3 contact_dir = self->contact_dir;
        Vector3 surface_dir = self->surface_dir;
        Vector3 away = -contact_dir;
        Vector3 dir = fn_710094aab8(reinterpret_cast<UnkMorphBall_aab8*>(self), away);
        if (self->state == 1) {
            if (self->rolling)
                self->rolling = false;
        } else {
            fn_710093efdc(reinterpret_cast<UnkMorphBall_eb64*>(self), 1, 0, 0);
        }
        self->rolling = false;

        f32 rise = 1.0f;
        if (dir.y > 0.7f) {
            if (IsNear(away, surface_dir) || contact_dir.y < -0.9f) {
                dir.x = 0.0f;
                dir.y = 1.0f;
            }
        } else if (dir.y < 0.0f) {
            rise = 0.5f;
        }
        dir.x *= 0.5f;
        dir.y *= rise;
        self->velocity = dir * speed;

        self->field_0x2520 = IsSlowMotion() ? 0.04f : 0.01f;
        self->field_0x252c = true;
        self->field_0x23d6 = false;
        self->field_0x23d7 = true;
        self->field_0x23d8 = true;
        if (dir.y < 0.95f)
            fn_7100872690(self->actor->input, 0.2f, g_unk_71727394b8,
                          reinterpret_cast<const UnkInputValueList_l872690*>(self->input_values), true, true, false,
                          false);
        self->field_0x23d4 = true;
        self->field_0x23d5 = true;
        self->field_0x23d7 = true;
    }
    fn_710094ac7c(reinterpret_cast<UnkBallMovement_l94ac7c*>(self));
}

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// Dots within this of zero snap to zero.
static inline f32 SnapNearAxis(f32 d) {
    return (d < 0.995f && d > -0.995f) ? 0.0f : d;
}

// The nearest of the four axes to a direction, with the direction's sign along it. fn_710094a6f4 needs the
// definition here: its last call is a tail call only when the compiler sees that this keeps no pointer.
Vector3 fn_710094aab8(UnkMorphBall_aab8* self, Vector3 dir) {
    const f32 kDiagonal = 0x1.6a0358p-1f;  // about 1/sqrt(2)
    const Vector3 up(0.0f, 1.0f, 0.0f);
    const Vector3 right(1.0f, 0.0f, 0.0f);
    const Vector3 diagonal(kDiagonal, kDiagonal, 0.0f);
    const Vector3 antidiagonal(-kDiagonal, kDiagonal, 0.0f);

    f32 dot_up = SnapNearAxis(Dot(dir, up));
    f32 dot_right = SnapNearAxis(Dot(dir, right));
    f32 dot_diagonal = Dot(dir, diagonal);
    f32 dot_antidiagonal = Dot(dir, antidiagonal);

    f32 abs_up = __builtin_fabsf(dot_up);
    f32 abs_right = __builtin_fabsf(dot_right);
    f32 abs_diagonal = __builtin_fabsf(dot_diagonal);
    f32 abs_antidiagonal = __builtin_fabsf(dot_antidiagonal);

    f32 best = abs_up < abs_right ? abs_right : abs_up;
    best = best < abs_diagonal ? abs_diagonal : best;
    best = best < abs_antidiagonal ? abs_antidiagonal : best;

    Vector3 axis;
    f32 z;
    if (abs_up == best) {
        f32 sign = Sign(dot_up);
        axis.x = up.x * sign;
        axis.y = up.y * sign;
        z = up.z * sign;
    } else if (abs_right == best) {
        f32 sign = Sign(dot_right);
        axis.x = right.x * sign;
        axis.y = right.y * sign;
        z = right.z * sign;
    } else if (abs_diagonal == best) {
        f32 sign = Sign(dot_diagonal);
        axis.x = diagonal.x * sign;
        axis.y = diagonal.y * sign;
        z = diagonal.z * sign;
    } else if (!(abs_antidiagonal == best)) {
        // A direction that is not a number.
        axis = up;
        return axis;
    } else {
        f32 sign = Sign(dot_antidiagonal);
        axis.x = antidiagonal.x * sign;
        axis.y = antidiagonal.y * sign;
        axis.z = antidiagonal.z * sign;
        return axis;
    }
    axis.z = z;
    return axis;
}

struct UnkBallTunable_l9459b8;

extern UnkBallTunable_l9459b8 g_tunable_morph_ball_movement;

struct UnkBombPush_l94b8b0;
struct UnkMorphBall_b7c4;
bool fn_710094b7c4(UnkMorphBall_b7c4* self);

// A counted reference to a weak handle, released through the handle's virtual 0x10.
struct UnkHitRef_l94b8b0 {
    WeakHandle* ptr;

    UnkHitRef_l94b8b0() : ptr(nullptr) {}
    ~UnkHitRef_l94b8b0() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    bool IsAlive() const { return ptr && ptr->target; }
};

// The collision hit (0x48 bytes).
struct UnkHit_l94b8b0 {
    UnkHitRef_l94b8b0 object;
    UnkHitRef_l94b8b0 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 direction;  // 0x20
    Vector3 normal;     // 0x2c
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

    UnkHit_l94b8b0()
        : id(-1), point(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          field_0x3c(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l94b8b0) == 0x48, "layout");

// The hit query a sweep fills.
struct UnkSweepQuery_l94b8b0 {
    void** vtable;
    UnkHit_l94b8b0 hit;
    bool field_0x50;

    UnkSweepQuery_l94b8b0() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkSweepQuery_l94b8b0() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkCollider_l94b8b0 {
    u8 pad_0x0[0x158];
    UnkShape* shape;  // 0x158
};

struct UnkBallActor_l94b8b0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1d8 - 0x94];
    UnkInputComponent_l872690* input;  // 0x1d8
    u8 pad_0x1e0[0x37c - 0x1e0];
    f32 width;  // 0x37c
};

// How hard a bomb pushes: sideways and away from the surface.
struct UnkPushForce_l94b8b0 {
    f32 side;
    f32 away;
};

struct UnkBombPush_l94b8b0 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkBallActor_l94b8b0* actor;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool airborne;  // 0xf9
    u8 pad_0xfa[0x128 - 0xfa];
    UnkHit_l94b8b0 contact;  // 0x128
    u8 pad_0x170[0x1d8 - 0x170];
    CVector3D velocity;  // 0x1d8
    u8 pad_0x1e4[0x3b8 - 0x1e4];
    UnkCollider_l94b8b0* collider;           // 0x3b8
    UnkCollider_l94b8b0* override_collider;  // 0x3c0
    u32 mask;                                // 0x3c8
    u8 pad_0x3cc[0x2288 - 0x3cc];
    u32 mode;  // 0x2288
    u8 pad_0x228c[0x229c - 0x228c];
    f32 jump_speed;  // 0x229c
    u8 pad_0x22a0[0x23b1 - 0x22a0];
    bool field_0x23b1;
    u8 pad_0x23b2[0x23d6 - 0x23b2];
    bool field_0x23d6;
    bool field_0x23d7;
    bool field_0x23d8;
    u8 pad_0x23d9[0x23e0 - 0x23d9];
    u8 input_values[8];  // 0x23e0
    u8 pad_0x23e8[0x2538 - 0x23e8];
    bool rolling;  // 0x2538
    u8 pad_0x2539[0x255c - 0x2539];
    bool pushed;  // 0x255c
    u8 pad_0x255d[0x25f0 - 0x255d];
    u32 push_count;  // 0x25f0

    void vf_0x260() { reinterpret_cast<void (*)(UnkBombPush_l94b8b0*)>(vtable[0x260 / 8])(this); }

    bool HoldsSurface() const { return mode == 2 || mode == 4 || mode == 5; }
    void LeaveGround() {
        field_0x23d6 = false;
        field_0x23d7 = true;
        field_0x23d8 = true;
    }
};
static_assert(__builtin_offsetof(UnkBombPush_l94b8b0, rolling) == 0x2538, "layout");
static_assert(__builtin_offsetof(UnkBombPush_l94b8b0, push_count) == 0x25f0, "layout");

// CMorphBallMovement's tunable.
struct UnkBallTunable_l94b8b0 {
    void** vtable;
    u8 pad_0x8[0x24 - 0x8];
    f32 slow_push_1;     // 0x24
    f32 slow_push_2;     // 0x28
    f32 slow_push_3;     // 0x2c
    f32 slow_push_4;     // 0x30
    f32 slow_push_more;  // 0x34
    f32 max_distance;    // 0x38, squared
};

static inline const UnkBallTunable_l94b8b0& BallTunable() {
    return reinterpret_cast<const UnkBallTunable_l94b8b0&>(g_tunable_morph_ball_movement);
}

static inline void PlayTimeline(UnkBallActor_l94b8b0* actor, const u64& key) {
    fn_7100d7c828(reinterpret_cast<UnkActor*>(actor), &key, false);
}

static inline Vector3 PositionOf(const UnkBallActor_l94b8b0* actor) {
    Vector3 position;
    position = actor->xform.GetTranslation();
    return position;
}

// Whether the shape placed by `xform` and swept by `step` hits anything in `tree` on the layers of `mask`.
static inline bool Sweep(UnkTree* tree, u32 mask, UnkShape* shape, const UnkMatrix44_7100078c9c& xform,
                         const CVector2D& step, UnkSweepQuery_l94b8b0* query) {
    return SweepShapeAgainstCollisionTree(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&xform),
                                          reinterpret_cast<const Vec2*>(&step), query, false);
}

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (v >= hi ? hi : v);
}

void fn_710094b8b0(UnkBombPush_l94b8b0* self, const CVector2D* bomb, const UnkPushForce_l94b8b0* force,
                   f32 max_speed) {
    if (!fn_710094b7c4(reinterpret_cast<UnkMorphBall_b7c4*>(self)))
        return;
    self->push_count++;
    PlayTimeline(self->actor, StringCrc64("onbombexplosionpushed", 21));

    Vector3 away = self->contact.object.IsAlive()
                       ? fn_710094aab8(reinterpret_cast<UnkMorphBall_aab8*>(self), -self->contact.direction)
                       : Vector3(0.0f, 1.0f, 0.0f);
    CVector2D position = {self->actor->xform.m[0][3], self->actor->xform.m[1][3]};
    Vector3 offset(position.x - bomb->x, position.y - bomb->y, 0.0f);
    if (self->HoldsSurface()) {
        if (LengthSq(offset) > BallTunable().max_distance)
            return;
        fn_710093efdc(reinterpret_cast<UnkMorphBall_eb64*>(self), 1, 0, 0);
        self->rolling = false;
    }
    if (self->airborne != true) {
        self->push_count = 1;
        self->airborne = true;
        self->vf_0x260();
    }

    f32 along = Dot(self->velocity, reinterpret_cast<const CVector3D&>(away));
    f32 speed = self->jump_speed * force->away;
    f32 scale = 1.0f;
    if (IsSlowMotion()) {
        scale = SlowJumpScale();
        if (!self->contact.object.IsAlive() && self->push_count == 1) {
            // One push more for every 66 units down to the ground.
            UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
            UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;
            UnkCollider_l94b8b0* collider = self->override_collider ? self->override_collider : self->collider;
            UnkShape* shape = collider ? collider->shape : nullptr;
            CVector2D step = {0.0f, -200.0f};
            UnkSweepQuery_l94b8b0 query;
            if (tree && shape &&
                Sweep(tree, self->mask, shape, BuildTranslationMatrixFromVec3(PositionOf(self->actor)), step, &query))
                self->push_count +=
                    static_cast<s32>(Distance(query.hit.point, self->actor->xform.GetTranslation()) / 66.0f);
            else
                self->push_count = 5;
        }
        speed = speed * scale;
        switch (self->push_count) {
        default:
            speed = speed * BallTunable().slow_push_more;
            break;
        case 0:
        case 1:
            speed = speed * BallTunable().slow_push_1;
            break;
        case 2:
            speed = speed * BallTunable().slow_push_2;
            break;
        case 3:
            speed = speed * BallTunable().slow_push_3;
            break;
        case 4:
            speed = speed * BallTunable().slow_push_4;
            break;
        }
    }

    Vector3 velocity(0.0f, 0.0f, 0.0f);
    if (along > speed * speed) {
        velocity = away * along;
    } else {
        velocity = away * speed;
        if (!(away.y > 0.0f))
            velocity = velocity * 0.5f;
    }
    self->LeaveGround();
    if (velocity.y < 0.7f)
        fn_7100872690(self->actor->input, 0.2f, g_unk_71727394b8,
                      reinterpret_cast<const UnkInputValueList_l872690*>(self->input_values), true, true, false, false);

    Vector3 side = Cross(away, Vector3(0.0f, 0.0f, 1.0f));
    velocity = velocity + side * Dot(self->velocity, reinterpret_cast<const CVector3D&>(side));
    f32 half_width = self->actor->width * 0.5f;
    f32 distance = Dot(offset, side);
    if (distance > half_width) {
        Vector3 nudge = side * 600.0f * force->side;
        velocity = velocity + nudge;
        if (side.y > 0.9f)
            velocity = velocity + nudge;
        self->LeaveGround();
    } else if (distance < -half_width) {
        Vector3 nudge = side * 600.0f * force->side;
        velocity = velocity - nudge;
        if (side.y < -0.9f)
            velocity = velocity - nudge;
        self->LeaveGround();
    }

    velocity.x = Clamp(velocity.x, -max_speed, max_speed);
    f32 rise = fabsf(velocity.y);
    velocity.y = self->velocity.y > rise ? self->velocity.y : rise;
    if (velocity.y < -880.0f) {
        velocity.y = -880.0f;
        velocity = Normalized(velocity) * 880.0f;
    }
    reinterpret_cast<Vector3&>(self->velocity) = velocity;
    self->pushed = true;
    self->field_0x23b1 = false;
}
