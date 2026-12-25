// CSluggerSpitAttack unit: the point the spit leaves from, taken from the AI's two lists of samples at the spit's
// angle, carried to the owner's place and moved on by the animation's motion. It is mirrored about the owner when
// `angles` faces the other side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CAttack.h"
#include "game/CAttackComponent.h"
#include "game/UnkActor.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntVector;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

// One sample: the angle and the bone's matrix there.
struct UnkSpitSample_l6c12e8 {
    f32 angle;
    Matrix44 matrix;

    UnkSpitSample_l6c12e8(const UnkSpitSample_l6c12e8& other) : angle(other.angle) {
        base::math::CopyMatrix(&matrix, other.matrix);
    }
};
static_assert(sizeof(UnkSpitSample_l6c12e8) == 0x44, "layout");

struct UnkAimSample_b8fb48;
struct UnkAimSamples_b8fb48;
void fn_710062fe68(UnkAimSamples_b8fb48* self, const UnkAimSample_b8fb48* sample);

struct UnkSpitSamples_l6c12e8 : CRntVector<UnkSpitSample_l6c12e8> {
    UnkSpitSamples_l6c12e8(const UnkSpitSamples_l6c12e8& other) : CRntVector(SettingsOf(), other) {
        Reserve(other.capacity);
        for (const UnkSpitSample_l6c12e8& sample : other)
            fn_710062fe68(reinterpret_cast<UnkAimSamples_b8fb48*>(this),
                          reinterpret_cast<const UnkAimSample_b8fb48*>(&sample));
    }
    ~UnkSpitSamples_l6c12e8() { Free(); }
};

struct UnkSlugger_l6c5dfc;
struct UnkSluggerSpitAttack_l6c2290;
const UnkSpitSamples_l6c12e8* fn_71006c5d14(UnkSlugger_l6c5dfc* ai);
const UnkSpitSamples_l6c12e8* fn_71006c5d20(UnkSlugger_l6c5dfc* ai);
bool fn_71006c6274(UnkSlugger_l6c5dfc* self, const u64* name, UnkStruct_71007142e8* motion);

struct UnkSpitOwner_l6c12e8 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    void* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x258 - 0x248];
    void* attack;  // 0x258
};
static_assert(__builtin_offsetof(UnkSpitOwner_l6c12e8, attack) == 0x258, "layout");

// `object` as a T, null when it is of another class.
template <class T, const CClass* (*Class)()>
static inline T* CastTo(ReflectedObject* object) {
    T* result = reinterpret_cast<T*>(object);
    if (object && !fn_710009d50c(object->refl_GetDynamicClass(), Class()))
        result = nullptr;
    return result;
}

struct UnkSpitAttack_l6c12e8 {
    void** vtable;
    UnkSpitOwner_l6c12e8* owner;  // 0x8
    u8 pad_0x10[0xd4 - 0x10];
    f32 angle;  // 0xd4: in radians
};

// The rotation angles of a matrix.
static inline Vector3 Angles(const Matrix44& matrix) {
    return fn_7100076acc(reinterpret_cast<const Transform*>(&matrix));
}

// Turns `matrix` by the rotation angles.
static inline void Rotate(Matrix44* matrix, const Vector3& angles) {
    base::math::CopyMatrix(matrix, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *matrix));
}

// Moves `matrix` to the place of `parent`.
static inline void Translate(Matrix44* matrix, const Matrix44& parent) {
    matrix->m[3] = parent.m[3] + matrix->m[3];
    matrix->m[7] = parent.m[7] + matrix->m[7];
    matrix->m[11] = parent.m[11] + matrix->m[11];
}

// How far the motion moves something that faces by `angles`.
static inline Vector3 MotionOffset(const UnkStruct_71007142e8& motion, const Vector3& angles) {
    return fn_7100714d78(&motion.xform, reinterpret_cast<const Matrix44*>(&angles));
}

// CLEANUP(steering): barrier: keeps the test of the owner before the test of the AI
Vector3 fn_71006c12e8(UnkSluggerSpitAttack_l6c2290* attack, const Vector3& angles) {
    auto* self = reinterpret_cast<UnkSpitAttack_l6c12e8*>(attack);
    Vector3 position = self->owner->xform.GetTranslation();
    if (!self->owner)
        return position;
    auto* slugger = CastTo<UnkSlugger_l6c5dfc, fn_71006c577c>(self->owner->ai);
    UnkSpitOwner_l6c12e8* owner = self->owner;
#if defined(__aarch64__)
    // Keeps the test of the owner before the test of the AI.
    asm("" : "+r"(slugger));
#endif
    if (!owner || !slugger)
        return position;
    void* animation = owner->animation;
    void* attacks = owner->attack;
    if (animation && attacks) {
        UnkSpitSamples_l6c12e8 spit_samples = *fn_71006c5d14(slugger);
        UnkSpitSamples_l6c12e8 parent_samples = *fn_71006c5d20(slugger);
        s32 index = static_cast<s32>(__builtin_roundf(static_cast<f32>(self->angle * 180.0f / 3.141592653589793)));
        if (index < 0 || index >= static_cast<s32>(spit_samples.count) ||
            index >= static_cast<s32>(parent_samples.count))
            return position;

        Matrix44 world;
        base::math::CopyMatrix(&world, self->owner->xform.GetMatrix());
        UnkSpitSample_l6c12e8 sample = spit_samples[index];
        Matrix44 spit;
        base::math::CopyMatrix(&spit, sample.matrix);
        UnkSpitSample_l6c12e8 parent = parent_samples[index];
        Rotate(&spit, Angles(parent.matrix));
        Translate(&spit, parent.matrix);
        Rotate(&spit, Angles(world));
        Translate(&spit, world);
        position.x = spit.m[3];
        position.y = spit.m[7];
        position.z = 0.0f;

        UnkStruct_71007142e8 motion;
        fn_71007142e8(&motion);
        if (fn_7101136308(attacks)) {
            fn_7101179d08(static_cast<UnkAnimationComponent*>(animation), &motion, &g_unk_717270ec54);
        } else {
            u64 key = ~0ull;
            u64 name = CAttack_MakeIdWithAnimState(reinterpret_cast<UnkGoliathXSlamAttack_b58a3*>(self),
                                                   reinterpret_cast<UnkActor*>(self->owner))
                           .data->Key();
            if (fn_7101176e78(static_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(name), nullptr))
                key = name;
            fn_71006c6274(slugger, &key, &motion);
        }
        if (motion.field_0x6c > 0.0f && motion.mode != 0) {
            Vector3 offset = MotionOffset(motion, self->owner->xform.GetAngle());
            position.x += offset.x;
            position.y += offset.y;
            position.z += offset.z;
        }
        if (angles.y * self->owner->xform.GetAngle().y < 0.0f) {
            f32 center = self->owner->xform.m[0][3];
            position.x = center - (position.x - center);
        }
    }
    return position;
}
