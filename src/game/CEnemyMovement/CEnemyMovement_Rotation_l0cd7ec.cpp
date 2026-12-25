// CEnemyMovement unit: the rotation angles for this frame, turning from the angles at +0x90 toward a
// basis built on the direction (+0x70) by at most the character class's angular speed times dt.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CForcedMovementAreaComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassIgnoreRotateWhenMovingTrack.h"
#include "types.h"

struct UnkEnemyMovement_b45a2;
f32 CCharClassEnemyMovement_GetAngularSpeed(UnkEnemyMovement_b45a2* self, UnkActor* actor);

struct UnkEnemyClass_l0cd7ec {
    u8 pad_0x0[0x168];
    bool field_0x168;  // lets an animation track freeze the rotation
};

struct UnkEnemyMovement_cd7ec {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x38];
    base::math::Vector3 dir;  // 0x70
    u8 pad_0x7c[0x14];
    base::math::Vector3 angle;  // 0x90
    u8 pad_0x9c[0x1c18 - 0x9c];
    UnkEnemyClass_l0cd7ec* char_class;  // 0x1c18
};

base::math::Vector3 fn_71010d2cf4(UnkEnemyMovement_cd7ec* self, const base::math::Vector3& current, f32 dt);

extern const f32 g_unk_710164ceac[3] __attribute__((visibility("hidden")));

static inline bool MayIgnoreRotation(const UnkEnemyClass_l0cd7ec& char_class, const UnkAnimationComponent* animation) {
    return animation && char_class.field_0x168;
}

// Column `i` of a row-major matrix: one of its axes.
static inline base::math::Vector3 Column(const base::math::Matrix44& m, int i) {
    f32 x = m.m[i];
    f32 y = m.m[4 + i];
    f32 z = m.m[8 + i];
    base::math::Vector3 axis;
    f32* elements = &axis.x;
    elements[0] = x;
    elements[1] = y;
    elements[2] = z;
    return axis;
}

static inline f32 AngleBetween(const base::math::Vector3& a, const base::math::Vector3& b) {
    f32 c = Dot(a, b) / (Length(b) * Length(a));
    if (c >= 1.0f)
        return 0.0f;
    if (c <= -1.0f)
        return 3.14159265f;
    return acosf(c);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
base::math::Vector3 fn_71010cd7ec(UnkEnemyMovement_cd7ec* self, const base::math::Vector3& current, f32 dt) {
    if (fn_71007ea32c(self->owner) && !fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(self)))
        return fn_71010d2cf4(self, current, dt);

    base::math::Matrix44 rot = fn_7100078fc8(self->angle);
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (MayIgnoreRotation(*self->char_class, animation) && !fn_710117b348(animation, CCharClassIgnoreRotateWhenMovingTrack::refl_GetClass()))
        return self->angle;

    base::math::Vector3 fwd = self->dir;
    base::math::Vector3 up = Column(rot, 1);
    base::math::Vector3 side;
    side.x = up.y * fwd.z - up.z * fwd.y;
    side.y = up.z * fwd.x - fwd.z * up.x;
    side.z = fwd.y * up.x - up.y * fwd.x;

    const base::math::Matrix44& ownerMatrix = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    base::math::Vector3 facing = Column(ownerMatrix, 2);
    f32 angle = AngleBetween(facing, self->dir);
    f32 t = CCharClassEnemyMovement_GetAngularSpeed(reinterpret_cast<UnkEnemyMovement_b45a2*>(self->char_class), self->owner) * dt / angle;
    t = t < 1.0f ? t : 1.0f;

    f32 d = fabsf(Dot(Column(rot, 1), self->dir));
    if (!(d + 0.001f >= 1.0f && d - 0.001f <= 1.0f)) {
        up = Cross(fwd, side);
        if (fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(self)) && up.y < -0.01f) {
            up.y = -up.y;
            up.x = -up.x;
            up.z = -up.z;
        }
        up.z = 0.0f;
        f32 inv = InvLengthEps(up);
        up.x *= inv;
        up.y *= inv;
        up.z *= inv;
        side = Cross(up, fwd);
    } else {
        up = Cross(fwd, Column(rot, 0));
        side = Cross(up, fwd);
    }

    base::math::Matrix44 basis;
    fn_71000769f0(&basis, &side, &up, &fwd, g_unk_710164ceac);
    base::math::Matrix44 blended = fn_7100078834(reinterpret_cast<const UnkKeyedEntry*>(&rot), &basis, t);
    return fn_7100079b18(reinterpret_cast<Transform*>(&blended), current.z);
}
