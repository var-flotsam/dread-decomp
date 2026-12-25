// CShakernautPiercingLaserAttack: turns the laser's angle towards the one that aims it at a position, faster the
// further it is off, and gives it to the animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkLaserAttack_l6a7ee4;
struct UnkAimMatrix;

void fn_71006afc28(void* self, const UnkAimMatrix* frame, const CVector3D* targetPos, f32* outAngle,
                   UnkAimMatrix* outMatrix, bool* inRange);

// The two ways the laser faces.
extern const Vector3 g_unk_710164a668 __attribute__((visibility("hidden")));
extern const Vector3 g_unk_710164a680 __attribute__((visibility("hidden")));
// The four properties the turn angle is written to.
extern CStrId g_unk_7172705cb0[4] __attribute__((visibility("hidden")));

struct UnkLaserTurn_l6a84dc {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x98];
    f32 angle;  // 0xa8
};
static_assert(__builtin_offsetof(UnkLaserTurn_l6a84dc, angle) == 0xa8, "layout");

inline Matrix44 IdentityMatrix() {
    Matrix44 matrix = {};
    matrix.m[15] = 1.0f;
    matrix.m[10] = 1.0f;
    matrix.m[5] = 1.0f;
    matrix.m[0] = 1.0f;
    return matrix;
}

inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline Vector3 CrossOf(const Vector3& a, const Vector3& b) {
    Vector3 cross;
    cross.x = a.y * b.z - a.z * b.y;
    cross.y = a.z * b.x - a.x * b.z;
    cross.z = a.x * b.y - a.y * b.x;
    return cross;
}

// The transform of three axes and a position.
inline void MakeFrame(Matrix44* out, const Vector3& x, const Vector3& y, const Vector3& z, const Vector3& position) {
    fn_71000769f0(out, &x, &y, &z, &position);
}

// The component as the Shakernaut's AI, or null when it is another.
inline void* AsShakernautAI(void* component) {
    if (!component)
        return nullptr;
    auto* object = static_cast<ReflectedObject*>(component);
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71006ad0a4()) ? component : nullptr;
}

inline bool IsNear(f32 value, f32 target, f32 tolerance) {
    return value - tolerance <= target && value + tolerance >= target;
}

inline void MoveTowards(f32& value, f32 target, f32 speed, f32 dt) {
    if (value > target) {
        value -= speed * dt;
        if (value < target)
            value = target;
    } else if (value < target) {
        value += speed * dt;
        if (value > target)
            value = target;
    }
}

void fn_71006a84dc(UnkLaserAttack_l6a7ee4* attack, Vector3 target, f32 dt) {
    UnkLaserTurn_l6a84dc* self = reinterpret_cast<UnkLaserTurn_l6a84dc*>(attack);
    Vector3 goal = target;
    f32 wanted = 0.0f;
    Matrix44 pose = IdentityMatrix();

    Vector3 forward = goal.x > self->owner->field_0x44 ? g_unk_710164a668 : g_unk_710164a680;
    Vector3 up(0.0f, 1.0f, 0.0f);
    Vector3 side = CrossOf(up, forward);
    Matrix44 frame;
    MakeFrame(&frame, side, up, forward, Position(self->owner));
    bool in_range = true;
    fn_71006afc28(AsShakernautAI(self->owner->field_0x240), reinterpret_cast<const UnkAimMatrix*>(&frame),
                  reinterpret_cast<const CVector3D*>(&goal), &wanted, reinterpret_cast<UnkAimMatrix*>(&pose),
                  &in_range);

    // Degrees a second.
    f32 speed = IsNear(self->angle, wanted, 5.0f) ? 94.24778f : IsNear(self->angle, wanted, 10.0f) ? 188.49556f : 376.99112f;
    MoveTowards(self->angle, wanted, speed, dt);
    for (const CStrId& property : g_unk_7172705cb0) {
        auto* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
        fn_710033187c(reinterpret_cast<PropertyBag*>(animation->field_0x80), property, self->angle);
    }
}
