// CMovementComponent (unit 2688). fn_71010d2118 adds this frame's root motion, the drive along the component's
// direction and the decaying push to two accumulated displacements: as made, and as fn_71010d23c4 lays it along the
// floor. The two share a file: the caller keeps the move in registers across the call only when it sees the callee.
// fn_71010d23c4: for an animation track that projects the displacement on the floor, lays the move's x along the
// floor direction and its y along the floor's normal.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassProjectDisplacementOnFloorTrack.h"
#include "types.h"

using base::math::Vector3;

inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

inline Vector3 operator*(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

inline Vector3 UnkCross_l0d23c4(const Vector3& a, const Vector3& b) {
    return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

struct UnkMoveSub_l0d23c4 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkMoveOwner_l0d23c4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkMoveComp_l0d23c4 {
    u8 pad_0x0[0x30];
    UnkMoveOwner_l0d23c4* owner;  // 0x30
    u8 pad_0x38[0xc1];
    u8 flag;  // 0xf9
    u8 pad_0xfa[0x2e];
    UnkMoveSub_l0d23c4* sub;  // 0x128
};

Vector3 fn_71010d23c4(UnkMoveComp_l0d23c4* self, const Vector3* floor, const Vector3* move) {
    Vector3 result = *move;
    if (self->flag || !self->sub || !self->sub->field_0x10 || !self->owner->animation ||
        !fn_7101179808(self->owner->animation))
        return result;

    UnkTrackQuery query = {fn_7100d24d58(), nullptr, -1.0f};
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return result;
    fn_710117b08c(animation, &query);
    auto* track = static_cast<CCharClassProjectDisplacementOnFloorTrack*>(query.result);
    if (!track)
        return result;

    const bool project_x = track->bX;
    const bool project_y = track->bY;
    result = Vector3(0.0f, 0.0f, move->z);
    if (project_x)
        result = move->x * *floor + result;
    else
        result.x = move->x + result.x;
    if (project_y)
        result = UnkCross_l0d23c4(Vector3(0.0f, 0.0f, 1.0f), *floor) * move->y + result;
    else
        result.y = move->y + result.y;
    return result;
}

struct UnkContactShape_ovb0048 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkContact_ovb0048 {
    UnkContactShape_ovb0048* shape;
    u8 pad_0x8[0x18];
    f32 normal_x, normal_y, normal_z;  // 0x20
};

struct UnkRootMotionOwner_l0d2118 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
};

static inline const f32& Min_l0d2118(const f32& a, const f32& b) {
    return a > b ? b : a;
}

// A push that lasts for `time`, damping the other motion meanwhile.
struct UnkPush_l0d2118 {
    Vector3 velocity;
    Vector3 damping;  // 0xc
    f32 time;         // 0x18

    // How far it goes in `dt`.
    Vector3 Step(f32 dt) const { return velocity * Min_l0d2118(time, dt); }
};

struct UnkRootMotion_l0d2118 {
    u8 pad_0x0[0x30];
    UnkRootMotionOwner_l0d2118* owner;  // 0x30
    u8 pad_0x38[0x8];
    Vector3 direction;  // 0x40
    u8 pad_0x4c[0x7c - 0x4c];
    f32 speed;  // 0x7c
    u8 pad_0x80[0xf9 - 0x80];
    bool airborne;  // 0xf9
    u8 pad_0xfa[0x128 - 0xfa];
    UnkContact_ovb0048 contact;  // 0x128
    u8 pad_0x158[0x214 - 0x158];
    UnkPush_l0d2118 push;  // 0x214
};

static inline Vector3 Project_l0d2118(UnkRootMotion_l0d2118* self, const Vector3& floor, const Vector3& move) {
    return fn_71010d23c4(reinterpret_cast<UnkMoveComp_l0d23c4*>(self), &floor, &move);
}

// A transform with a validity flag: bit 1 of `flags` says it holds root motion.
struct UnkRootMotionXform_l0d2118 {
    base::math::Matrix44 matrix;
    u8 pad_0x40[0x1c];
    u8 flags;  // 0x5c
};

static inline Vector3 Cross_l0d2118(f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz) {
    Vector3 r;
    r.x = ay * bz - az * by;
    r.y = az * bx - ax * bz;
    r.z = ax * by - ay * bx;
    return r;
}

// The sideways direction: across the floor's normal when standing on a shape, else across up.
static inline Vector3 Side_l0d2118(bool flag, const UnkContact_ovb0048* contact) {
    f32 x = 0.0f, y = 1.0f, z = 0.0f;
    if (contact && !flag && contact->shape && contact->shape->field_0x10) {
        x = -contact->normal_x;
        y = -contact->normal_y;
        z = -contact->normal_z;
    }
    return Cross_l0d2118(x, y, z, 0.0f, 0.0f, 1.0f);
}

// `v` carried into the frame of `xform`.
static inline Vector3 Carried_l0d2118(const Vector3& v, const base::math::Matrix44* xform) {
    return TransformDirectionByMatrix3x3(fn_710002614c(xform), v);
}

static inline Vector3 Scaled_l0d2118(const Vector3& a, const Vector3& b) {
    return Vector3(a.x * b.x, a.y * b.y, a.z * b.z);
}

void fn_71010d2118(UnkRootMotion_l0d2118* self, const UnkRootMotionXform_l0d2118* root,
                   const base::math::Matrix44* xform, Vector3* out_moved, Vector3* out_turned, f32 dt) {
    const base::math::Matrix44* motion = nullptr;
    if (root->flags & 2)
        motion = &fn_710002614c(&root->matrix);
    if (!self->owner->animation)
        return;

    Vector3 moved(0.0f, 0.0f, 0.0f);
    Vector3 turned(0.0f, 0.0f, 0.0f);
    if (motion) {
        moved = Carried_l0d2118(Vector3(motion->m[3], motion->m[7], motion->m[11]), xform);
        turned = Project_l0d2118(self, Side_l0d2118(self->airborne, &self->contact), moved);
    }

    f32 drive = fn_71010d0c64(reinterpret_cast<UnkMovement_l6fe9d4*>(self));
    if (drive > 0.0f) {
        f32 dx = drive * (self->speed * self->direction.x) * dt;
        f32 dy = drive * (self->speed * self->direction.y) * dt;
        f32 dz = drive * (self->speed * self->direction.z) * dt;
        moved.x = dx + moved.x;
        moved.y = dy + moved.y;
        moved.z = dz + moved.z;
        turned.x = turned.x + dx;
        turned.y = turned.y + dy;
        turned.z = turned.z + dz;
    }

    if (self->push.time > 1.1920929e-07f) {
        const Vector3 step = self->push.Step(dt);
        moved = step + Scaled_l0d2118(moved, self->push.damping);
        turned = step + Scaled_l0d2118(turned, self->push.damping);
        self->push.time = self->push.time - dt;
    }

    out_moved->x = moved.x + out_moved->x;
    out_moved->y = moved.y + out_moved->y;
    out_moved->z = moved.z + out_moved->z;
    out_turned->x = turned.x + out_turned->x;
    out_turned->y = turned.y + out_turned->y;
    out_turned->z = turned.z + out_turned->z;
}
