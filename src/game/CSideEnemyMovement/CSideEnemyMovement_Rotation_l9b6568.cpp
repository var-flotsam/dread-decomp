// CSideEnemyMovement unit (tools/tu_map.py unit 1471): the rotation angles for this frame, turning from the
// angles at +0x90 toward a basis built on the direction (+0x70, flipped to the owner's facing) by at most
// the angular speed times dt; defers to the CEnemyMovement version when fn_71010d0e38 says so.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkEnemyMovement_b45a2;
f32 CCharClassEnemyMovement_GetAngularSpeed(UnkEnemyMovement_b45a2* self, UnkActor* actor);

struct UnkEnemyMovement_cd7ec;
base::math::Vector3 fn_71010cd7ec(UnkEnemyMovement_cd7ec* self, const base::math::Vector3& current, f32 dt);

extern const f32 g_unk_710164b434[3] __attribute__((visibility("hidden")));

struct UnkSideEnemyMovement_l9b6568 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x38];
    base::math::Vector3 dir;  // 0x70
    u8 pad_0x7c[0x14];
    base::math::Vector3 angle;  // 0x90
    u8 pad_0x9c[0x1c20 - 0x9c];
    UnkEnemyMovement_b45a2* config;  // 0x1c20
};

static inline f32 Sign(f32 v) { return (f32)((v > 0.0f) - (v < 0.0f)); }

// Column `i` of a row-major matrix: one of its axes.
static inline base::math::Vector3 Column(const base::math::Matrix44& m, int i) { return base::math::Vector3(m.m[i], m.m[4 + i], m.m[8 + i]); }

static inline f32 AngleBetween(const base::math::Vector3& a, const base::math::Vector3& b) {
    f32 c = Dot(a, b) / (Length(b) * Length(a));
    if (c >= 1.0f)
        return 0.0f;
    if (c <= -1.0f)
        return 3.14159265f;
    return acosf(c);
}

base::math::Vector3 fn_71009b6568(UnkSideEnemyMovement_l9b6568* self, f32 dt, const base::math::Vector3& current) {
    if (fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(self)))
        return fn_71010cd7ec(reinterpret_cast<UnkEnemyMovement_cd7ec*>(self), current, dt);

    base::math::Matrix44 rot = fn_7100078fc8(self->angle);
    const base::math::Matrix44* ownerMatrix = reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38);
    base::math::Vector3 fwd = self->dir * Sign(Dot(Column(fn_710002614c(ownerMatrix), 2), self->dir));
    base::math::Vector3 up = Column(rot, 1);
    base::math::Vector3 side;
    side.x = up.y * fwd.z - fwd.y * up.z;
    side.y = fwd.x * up.z - up.x * fwd.z;
    side.z = up.x * fwd.y - up.y * fwd.x;

    base::math::Vector3 facing = Column(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)), 2);
    f32 angle = AngleBetween(facing, fwd);
    f32 t = CCharClassEnemyMovement_GetAngularSpeed(self->config, self->owner) * dt / angle;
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
    fn_71000769f0(&basis, &side, &up, &fwd, g_unk_710164b434);
    base::math::Matrix44 blended = fn_7100078834(reinterpret_cast<const UnkKeyedEntry*>(&rot), &basis, t);
    return fn_7100079b18(reinterpret_cast<Transform*>(&blended), current.z);
}
