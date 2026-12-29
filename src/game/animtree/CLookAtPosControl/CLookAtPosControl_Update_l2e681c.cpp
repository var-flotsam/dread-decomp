// animtree::CLookAtPosControl: the per-frame update. The current point eases toward the target (+0x94 per
// second, snapping when within a unit), is kept inside the control's yaw limits and turned by its roll
// about the node's facing, and the node's look-at matrix from the bone's position to it is applied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/animtree/CBoneControl.h"
#include "types.h"

#include <math.h>
#include "game/animtree/CAnimTreeElement.h"

struct UnkAnimatedNode_ovb0138;
struct UnkNodeOwner_ovb0138;

struct UnkLookAtPosControl_l2e681c;

// The look-at matrix from `eye` toward `target`, the two axes chosen by `forward` and `up`.
void fn_7100077ce8(base::math::Matrix44* out, const base::math::Vector3* eye, const base::math::Vector3* target, u32 forward, u32 up);

struct UnkLookAtOwner_l2e681c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkEntity* entity;  // 0x228
};

struct UnkLookAtPosControl_l2e681c {
    u8 pad_0x0[0x50];
    u64 bone;  // 0x50
    base::math::Vector3 target;   // 0x58
    base::math::Vector3 current;  // 0x64
    u32 forward;  // 0x70
    u32 up;       // 0x74
    u8 pad_0x78[0x84 - 0x78];
    f32 roll;     // 0x84
    f32 yaw_min;  // 0x88
    f32 yaw_max;  // 0x8c
    u8 pad_0x90[0x94 - 0x90];
    f32 speed;  // 0x94
};
static_assert(__builtin_offsetof(UnkLookAtPosControl_l2e681c, speed) == 0x94, "layout");

static inline UnkLookAtOwner_l2e681c* OwnerOf(UnkLookAtPosControl_l2e681c* self) {
    return reinterpret_cast<UnkLookAtOwner_l2e681c*>(
        fn_71002dbb7c(reinterpret_cast<UnkAnimatedNode_ovb0138*>(self)));
}

static inline base::math::Vector3 PointAlong(const base::math::Vector3& from, const base::math::Vector3& dir, f32 dist) {
    return base::math::Vector3(from.x + dist * dir.x, from.y + dist * dir.y, from.z + dist * dir.z);
}

struct UnkLookAtEntityControl_b2e55e8;
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71002e681c(UnkLookAtEntityControl_b2e55e8* control, f32 dt) {
    auto* self = reinterpret_cast<UnkLookAtPosControl_l2e681c*>(control);
    base::math::Matrix44 bone = {};
    bone.m[15] = 1.0f;
    bone.m[10] = 1.0f;
    bone.m[5] = 1.0f;
    bone.m[0] = 1.0f;
    {
        UnkEntity* entity = OwnerOf(self)->entity;
        u64 key = self->bone;
        fn_71011735e8(entity, &key, &bone, 0);
    }

    if (self->speed <= 0.0f) {
        self->current = self->target;
    } else {
        base::math::Vector3 delta = self->target - self->current;
        if (LengthSq(delta) < 1.0f) {
            self->current = self->target;
        } else {
            f32 t = self->speed * dt;
            self->current = PointAlong(self->current, delta, !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f);
        }
    }
    base::math::Vector3 pos = self->current;

    bool limited = self->yaw_min < self->yaw_max;
    bool turned = self->roll != 0.0f;
    if (limited || turned) {
        f32 facing = OwnerOf(self)->xform.GetAngle().y > 0.0f ? 1.0f : -1.0f;
        base::math::Vector3 eye(bone.m[3], bone.m[7], bone.m[11]);
        base::math::Vector3 dir = pos - eye;
        f32 len = __builtin_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        if (len != 0.0f) {
            dir.x /= len;
            dir.y /= len;
            dir.z /= len;
        }
        f32 dist = !(len < 800.0f) ? len : 800.0f;
        if (limited) {
            f32 ahead = facing * dir.x + dir.y * 0.0f + dir.z * 0.0f;
            f32 side = dir.x * 0.0f + dir.y + dir.z * 0.0f;
            f32 yaw = acosf(ahead);
            yaw = side > 0.0f ? -yaw : yaw;
            if (yaw < self->yaw_min || yaw > self->yaw_max) {
                f32 limit = yaw < self->yaw_min ? self->yaw_min : self->yaw_max;
                dir = RotateVec3AboutZ(base::math::Vector3(facing, 0.0f, 0.0f), facing < 0.0f ? limit : -limit);
                pos = PointAlong(eye, dir, dist);
            }
        }
        if (turned) {
            dir = RotateVec3AboutZ(dir, facing * self->roll);
            pos = PointAlong(eye, dir, dist);
        }
    }

    base::math::Vector3 eye(bone.m[3], bone.m[7], bone.m[11]);
    fn_7100077ce8(&bone, &eye, &pos, self->forward, self->up);
    fn_71002e28d0(reinterpret_cast<char*>(self), reinterpret_cast<char*>(&bone));
}
