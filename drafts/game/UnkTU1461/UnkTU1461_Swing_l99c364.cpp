// The CSamusGrappleMovementState unit (tools/tu_map.py unit 1461): one step of the swing on the grapple beam.
// Pulls the velocity along the beam towards the wanted length, damps it across the beam and, with `turn` set,
// turns the target's matrix so that its up axis follows the beam.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CMovementComponent.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1461.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassIgnoreGoingToGrapplePointImpulseTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkGrapplePose_l97ba30;
const base::reflection::CClass* fn_7100c2da9c();  // CCharClassIgnoreGoingToGrapplePointImpulseTrack::refl_GetClass
void fn_710097ba30(UnkGrapplePose_l97ba30* self, const UnkGrapplePose_l97ba30* target, f32 dt);

// The grapple movement tunable (g_tunable_samus_grapple_movement_state).
struct UnkGrappleTunable_l99c364 {
    u8 pad_0x0[0x30];
    f32 min_speed;  // 0x30
};

// What the beam holds on to: slot 0x188 gives the point.
struct UnkGrapplePoint_l99c364 {
    void** vtable;

    Vector3 GetPoint() {
        return reinterpret_cast<Vector3 (*)(UnkGrapplePoint_l99c364*)>(vtable[0x188 / 8])(this);
    }
};

struct UnkSwingMovement_l99c364 {
    u8 pad_0x0[0x1d8];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x208 - 0x1e4];
    Vector3 acceleration;  // 0x208
};

struct UnkSwingLink_l99c364 {
    u8 pad_0x0[0x8];
    UnkSwingMovement_l99c364* movement;  // 0x8
};

struct UnkSwingOwner_l99c364 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

static inline Vector3 ScaledN_l99c364(const Vector3& v, f32 s) {
    const Vector3 result(v.x * s, v.y * s, v.z * s);
    return result;
}

static inline f32 ClampR_l99c364(const f32& v, const f32& lo, const f32& hi) { return !(v <= lo) ? (v >= hi ? hi : v) : lo; }
inline f32 ClampI_l99c364(const f32& v, const f32& lo, const f32& hi) { return !(v <= lo) ? (v >= hi ? hi : v) : lo; }
// The beam's parameters, moved towards the state's each step (fn_710097ba30).
struct UnkBeam_l99c364 {
    f32 max_acceleration;  // 0x0
    f32 damping;           // 0x4
    f32 length;            // 0x8
    f32 time;              // 0xc
    f32 max_speed;         // 0x10

    // An acceleration that speeds the player up along the beam is limited; one that slows it down is free.
};

struct UnkSwing_l99c364 {
    u8 pad_0x0[0x8];
    UnkSwingLink_l99c364* link;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkSwingOwner_l99c364* owner;  // 0x30
    u8 pad_0x38[0xb18 - 0x38];
    WeakHandle* target;  // 0xb18
    u8 pad_0xb20[0xb74 - 0xb20];
    UnkBeam_l99c364 beam;  // 0xb74
    u8 pad_0xb88[0xb90 - 0xb88];
    bool keeps_impulse;  // 0xb90
    Vector3 impulse;     // 0xb94
    f32 impulse_scale;   // 0xba0
};
static_assert(__builtin_offsetof(UnkSwing_l99c364, impulse_scale) == 0xba0, "layout");

struct UnkSwingTarget_l99c364 {
    f32 dt;         // 0x0
    Matrix44 world;  // 0x4
    u8 pad_0x44[0x78 - 0x44];
    Matrix44 matrix;     // 0x78
    Matrix44 transform;  // 0xb8
};

inline Vector3 Scaled_l99c364(f32 scale, const Vector3& v) {
    return Vector3(scale * v.x, scale * v.y, scale * v.z);
}

inline void AddTo_l99c364(Vector3& v, const Vector3& amount) {
    v.x += amount.x;
    v.y += amount.y;
    v.z += amount.z;
}

inline Vector3 Divided_l99c364(const Vector3& v, f32 divisor) {
    return Scaled_l99c364(1.0f / divisor, v);
}

// Keeps the new velocity as the track's impulse while the impulse track runs; otherwise gives it to the movement.
static inline void ApplyVelocity(UnkSwing_l99c364* self, UnkSwingMovement_l99c364* movement, Vector3& velocity,
                                 bool in_track) {
    if (in_track) {
        self->impulse = velocity;
    } else {
        if (self->keeps_impulse)
            velocity = Scaled_l99c364(self->impulse_scale, velocity);
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&velocity), true);
    }
}

static inline Vector3 Translation(const Matrix44& m) {
    return Vector3(m.m[3], m.m[7], m.m[11]);
}

static inline f32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

static inline f32 Min(f32 a, f32 b) {
    return a < b ? a : b;
}

// The matrix with its translation column cleared.
static inline Matrix44 WithoutTranslation(const Matrix44& world) {
    Matrix44 rotation;
    rotation.m[0] = world.m[0];
    rotation.m[1] = world.m[1];
    rotation.m[2] = world.m[2];
    rotation.m[4] = world.m[4];
    rotation.m[5] = world.m[5];
    rotation.m[6] = world.m[6];
    rotation.m[8] = world.m[8];
    rotation.m[9] = world.m[9];
    rotation.m[10] = world.m[10];
    rotation.m[12] = world.m[12];
    rotation.m[13] = world.m[13];
    rotation.m[14] = world.m[14];
    rotation.m[15] = world.m[15];
    rotation.m[3] = 0.0f;
    rotation.m[7] = 0.0f;
    rotation.m[11] = 0.0f;
    return rotation;
}

static inline bool IsAboutZero(f32 v) {
    return v - 0.00001f <= 0.0f && v + 0.00001f >= 0.0f;
}

static inline const UnkGrappleTunable_l99c364& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l99c364&>(g_tunable_samus_grapple_movement_state);
}

inline f32 DotI_l99c364(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline void SubFrom_l99c364(Vector3& v, const Vector3& amount) {
    v.x -= amount.x;
    v.y -= amount.y;
    v.z -= amount.z;
}

inline void SubFromI_l99c364(Vector3& v, const Vector3& amount) {
    v.x -= amount.x;
    v.y -= amount.y;
    v.z -= amount.z;
}

static inline Vector3 CrossS_l99c364(const Vector3& a, const Vector3& b) {
    return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

void fn_710099c364(void* object, UnkTurnTarget_l983970* turn_target, const UnkParams_l983e00& params, bool turn) {
    UnkSwing_l99c364* self = static_cast<UnkSwing_l99c364*>(object);
    UnkSwingTarget_l99c364* target = reinterpret_cast<UnkSwingTarget_l99c364*>(turn_target);

    UnkTrackQuery query;
    query.cls = fn_7100c2da9c();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(self->owner->animation, &query);
    const bool in_track = query.result != nullptr;

    UnkGrapplePoint_l99c364* point =
        self->target ? reinterpret_cast<UnkGrapplePoint_l99c364*>(self->target->target) : nullptr;
    if (point) {
        UnkSwingMovement_l99c364* movement = self->link->movement;
        UnkBeam_l99c364& pull = self->beam;
        fn_710097ba30(reinterpret_cast<UnkGrapplePose_l97ba30*>(&pull),
                      reinterpret_cast<const UnkGrapplePose_l97ba30*>(&params), target->dt);
        Vector3 at = point->GetPoint();
        Vector3 to = at - Translation(target->world);
        CVector2D flat;
        fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&to));
        f32 length_sq = flat.x * flat.x + flat.y * flat.y;
        if (length_sq > 0.00001f) {
            f32 length = sqrtf(length_sq);
            f32 inv = 1.0f / length;
            Vector3 along(inv * flat.x, inv * flat.y, 0.0f);

            Vector3 velocity = in_track || self->keeps_impulse ? self->impulse : movement->velocity;
            AddTo_l99c364(velocity, Scaled_l99c364(target->dt, movement->acceleration));
            movement->acceleration = Vector3(0.0f, 0.0f, 0.0f);
            f32 speed = Dot(along, velocity);

            // Along the beam: the speed that brings its length to the wanted one in time.
            f32 left = length - pull.length;
            f32 sign = Sign(left);
            f32 needed = fabsf(left / target->dt);
            f32 max_speed = pull.max_speed < needed ? pull.max_speed : needed;
            f32 min_speed = Min(GrappleTunable().min_speed, max_speed);
            f32 wanted = ClampR_l99c364(fabsf(left) / pull.time, min_speed, max_speed) * sign;
            f32 acceleration = (wanted - speed) / target->dt;
            if (acceleration * sign > 0.0f)
                acceleration = ClampI_l99c364(acceleration, -pull.max_acceleration, pull.max_acceleration);
            AddTo_l99c364(velocity, Scaled_l99c364(target->dt, ScaledN_l99c364(along, acceleration)));

            // Across it: all of the speed, or a share of it each second.
            Vector3 across = CrossS_l99c364(along, Vector3(0.0f, 0.0f, 1.0f));
            f32 across_speed = DotI_l99c364(across, velocity);
            if (!(pull.damping >= 0.0f)) {
                SubFrom_l99c364(velocity, ScaledN_l99c364(across, across_speed));
                ApplyVelocity(self, movement, velocity, in_track);
            } else {
                SubFromI_l99c364(velocity, Scaled_l99c364(target->dt, ScaledN_l99c364(across, pull.damping * across_speed)));
                ApplyVelocity(self, movement, velocity, in_track);
            }

            if (turn) {
                f32 distance_sq = LengthSq(to);
                if (distance_sq > 1.1920929e-07f) {
                    Vector3 beam = Divided_l99c364(to, sqrtf(distance_sq));
                    Matrix44 frame = WithoutTranslation(fn_710002614c(&target->transform));
                    Matrix44 local = fn_71000127c8(frame, target->matrix);
                    Vector3 normal = Cross(Vector3(local.m[1], local.m[5], local.m[9]), beam);
                    f32 sine = Length(normal);
                    if (!IsAboutZero(sine)) {
                        Vector3 axis = Divided_l99c364(normal, sine);
                        base::math::CopyMatrix(
                            &target->matrix,
                            fn_71000127c8(fn_71000127c8(fn_7100078314(&frame), fn_710007966c(&axis, asinf(sine))), local));
                    }
                }
            }
        }
    }

    self->keeps_impulse = in_track;
    if (in_track)
        self->impulse_scale =
            static_cast<const CCharClassIgnoreGoingToGrapplePointImpulseTrack*>(query.result)->fIgnoredImpulseMultiplier;
}
