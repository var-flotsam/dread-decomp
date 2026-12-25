// CMovementComponent (unit 2688): this frame's root rotation, from the animation's two root poses or
// from turning the transform toward the angle the component wants, and the facing it leaves.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

bool fn_7101179d00(UnkAnimationComponent* self);

struct UnkRotationOwner_l0d25a0 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkRotationConfig_l0d25a0 {
    u8 pad_0x0[0x58];
    bool turn_to_target;  // 0x58
};

struct UnkRotationMovement_l0d25a0;

struct UnkRotationMovementVtable_l0d25a0 {
    u8 pad_0x0[0x170];
    bool (*vf_0x170)(UnkRotationMovement_l0d25a0* self);
    u8 pad_0x178[0x210 - 0x178];
    base::math::Vector3 (*vf_0x210)(UnkRotationMovement_l0d25a0* self);
    u8 pad_0x218[0x248 - 0x218];
    base::math::Vector3 (*vf_0x248)(UnkRotationMovement_l0d25a0* self, f32 dt, const base::math::Vector3& angle);
};

struct UnkRotationMovement_l0d25a0 {
    UnkRotationMovementVtable_l0d25a0* vtable;
    u8 pad_0x8[0x28];
    UnkRotationOwner_l0d25a0* owner;  // 0x30
    u8 pad_0x38[0x1f8 - 0x38];
    UnkRotationConfig_l0d25a0* config;  // 0x1f8
};

// A root pose: its transform, and bit 2 of `flags` when it holds a rotation.
struct UnkRootPose_l0d25a0 {
    base::math::Matrix44 matrix;
    u8 pad_0x40[0x1c];
    u8 flags;  // 0x5c
    u8 pad_0x5d[0x13];
};

struct UnkRootPoses_l0d25a0 {
    u8 pad_0x0[0x70];
    UnkRootPose_l0d25a0 first;   // 0x70
    UnkRootPose_l0d25a0 second;  // 0xe0
};

static const u64 kRootRotationKey = 0xf4061ff25a2163d6;

static inline const base::math::Matrix44* PoseRotation(const UnkRootPose_l0d25a0& pose) {
    return (pose.flags & 4) ? &fn_710002614c(&pose.matrix) : nullptr;
}

static inline void SetIdentity(base::math::Matrix44* m) {
    for (u32 i = 0; i < 16; i++)
        m->m[i] = 0.0f;
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

inline void Concat_l0d25a0(base::math::Matrix44* out, const base::math::Matrix44& a, const base::math::Matrix44& b) {
    base::math::CopyMatrix(out, fn_71000127c8(a, b));
}

inline base::math::Matrix44 Inverse_l0d25a0(const base::math::Matrix44& matrix) { return fn_7100078314(&matrix); }

inline base::math::Matrix44 WithoutTranslation_l0d25a0(const base::math::Matrix44& matrix) {
    base::math::Matrix44 rotation;
    base::math::CopyMatrix(&rotation, matrix);
    rotation.m[3] = 0.0f;
    rotation.m[7] = 0.0f;
    rotation.m[11] = 0.0f;
    return rotation;
}

// Makes `xform` the product of two matrices: angles and scale are derived on first use.
inline void SetProduct_l0d25a0(Transform* xform, const base::math::Matrix44& a, const base::math::Matrix44& b) {
    base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(xform->m), fn_71000127c8(a, b));
    xform->angle.x = 0.0f;
    xform->angle.y = 0.0f;
    xform->angle.z = 0.0f;
    xform->scale.x = 0.0f;
    xform->scale.y = 0.0f;
    xform->scale.z = 0.0f;
    xform->flags = 8;
}

// Whether two angles are equal to within a thousandth, component by component.
inline bool SameAngle_l0d25a0(const base::math::Vector3& a, const base::math::Vector3& b) {
    if (UNK_CHANGED(a.x, b.x))
        return false;
    if (UNK_CHANGED(a.y, b.y))
        return false;
    if (a.z - 0.001f > b.z)
        return false;
    return !(a.z + 0.001f < b.z);
}

void fn_71010d25a0(UnkRotationMovement_l0d25a0* self, const UnkRootPoses_l0d25a0* poses, Transform* xform,
                   base::math::Matrix44* rotation, base::math::Vector3* facing, f32 dt) {
    const base::math::Matrix44* second = PoseRotation(poses->second);
    const base::math::Matrix44* first = PoseRotation(poses->first);
    UnkAnimationComponent* animation = self->owner->animation;

    bool compose = false;
    if (second && (self->vtable->vf_0x170(self) ||
                   (first && animation && !fn_7101179c3c(animation, kRootRotationKey)))) {
        Concat_l0d25a0(rotation, *rotation, *second);
        compose = true;
    }

    UnkAnimationComponent* current = self->owner->animation;
    bool held = false;
    bool turned = false;  // the first pose already turned the rotation
    if (current && fn_7101179c3c(current, kRootRotationKey) && fn_7101179d00(current)) {
        held = true;
    } else if (first) {
        Concat_l0d25a0(rotation, *rotation, *first);
        compose = true;
        turned = true;
    }
    if (!turned && !self->vtable->vf_0x170(self) &&
        (!animation || !fn_7101179870(reinterpret_cast<UnkStateSet_1441*>(animation)) || held)) {
        base::math::Vector3 angle = xform->GetAngle();
        base::math::Vector3 target = self->vtable->vf_0x248(self, dt, angle);
        if (!self->config->turn_to_target || SameAngle_l0d25a0(target, angle) || held) {
            SetIdentity(rotation);
        } else {
            Concat_l0d25a0(rotation, Inverse_l0d25a0(WithoutTranslation_l0d25a0(xform->GetMatrix())),
                           fn_7100078fc8(target));
            compose = true;
        }
    }

    if (compose) {
        Transform world;
        SetProduct_l0d25a0(&world, xform->GetMatrix(), *rotation);
        const base::math::Matrix44& m = world.GetMatrix();
        *facing = base::math::Vector3(m.m[2], m.m[6], m.m[10]);
    } else {
        *facing = self->vtable->vf_0x210(self);
    }
    rotation->m[3] = 0.0f;
    rotation->m[7] = 0.0f;
    rotation->m[11] = 0.0f;
}
