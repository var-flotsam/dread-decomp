// UnkTU1501 (CSamusMovement's unit): places a leg's bones on the floor: works out the angles that move the foot by
// the leg control's offset and turn it to the floor's slope, and adds them, by the control's weight, to the hip's, the
// knee's and the foot's matrices.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkMatrix44Words.h"
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU23.h"
#include "game/UnkTU39.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkQuat_7100079e70 {
    f32 x, y, z, w;
};
struct UnkQuatToMat;
struct UnkBoneSet_b0261;

UnkQuat_7100079e70 fn_7100079e70(const Vector3& axis, f32 angle);  // The rotation by `angle` about the axis.
void fn_7100079ed0(Matrix44* mat, const UnkQuatToMat* q);
void fn_7100077a60(Matrix44* mat, f32 a, f32 b, f32 c);
Matrix44 fn_710019bb08(UnkBoneSet_b0261* self, const u64* id, void* matrices);
f32 fn_71002d60dc(void* control);  // The control's weight.
void fn_71009ee6c0(void* self, Vector3* target, const Matrix44* root, const Matrix44* middle, const Matrix44* end,
                   f32 twist, Vector3* root_angles, Vector3* middle_angles, Vector3* end_angles);

__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164b4a0;

// The leg's bones and how far they may turn.
struct UnkLegDef_l9f00f4 {
    u8 pad_0x0[0x10];
    u64 hip;     // 0x10
    u64 knee;    // 0x18
    u64 foot;    // 0x20
    f32 highest_slope;  // 0x28
    f32 lowest_slope;   // 0x2c
    f32 longest_offset;  // 0x30
};

// animtree::CSamusLegsBoneControl as read here.
struct UnkLegControl_l9f00f4 {
    u8 pad_0x0[0x10];
    UnkLegDef_l9f00f4* def;  // 0x10
    u8 pad_0x18[0x60 - 0x18];
    Vector3 offset;        // 0x60
    f32 twist;             // 0x6c
    Vector3 hip_angles;    // 0x70
    Vector3 knee_angles;   // 0x7c
    Vector3 foot_angles;   // 0x88
    u8 pad_0x94[4];
    WeakHandle* floor;     // 0x98
    u8 pad_0xa0[0xc4 - 0xa0];
    CVector3D normal;  // 0xc4
};
static_assert(__builtin_offsetof(UnkLegControl_l9f00f4, normal) == 0xc4, "layout");

struct UnkLegModel_l9f00f4 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
};
struct UnkLegModelComponent_l9f00f4 {
    u8 pad_0x0[0x50];
    UnkLegModel_l9f00f4* model;  // 0x50
};
struct UnkLegOwner_l9f00f4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;     // 0x220
    UnkLegModelComponent_l9f00f4* model;  // 0x228
};
struct UnkLegMovement_l9f00f4 {
    u8 pad_0x0[0x30];
    UnkLegOwner_l9f00f4* owner;  // 0x30
    u8 pad_0x38[0x5260 - 0x38];
    u8 timer[0x5324 - 0x5260];  // 0x5260
    f32 height;                 // 0x5324
};

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (!(v >= hi) ? v : hi);
}

static inline bool IsNear(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

static inline Matrix44 Inverse(const UnkMatrix44Words& m) {
    return fn_7100078314(reinterpret_cast<const Matrix44*>(&m));
}

static inline UnkMatrix44Words Rotation(const Matrix44& m) {
    return CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&m));
}

static inline Vector3 Rotate(const Matrix44& m, const Vector3& v) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), &v);
}

static inline Vector3 Translation(const Matrix44& m) {
    return Vector3(m.m[3], m.m[7], m.m[11]);
}

static inline void SetIdentity(Matrix44& mat) {
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

static inline Matrix44 ToMatrix(const UnkQuat_7100079e70& q) {
    Matrix44 m;
    SetIdentity(m);
    fn_7100079ed0(&m, reinterpret_cast<const UnkQuatToMat*>(&q));
    return m;
}

// The angle from straight up to the floor's normal.
inline f32 NormalAngle_l9f00f4(const CVector3D& normal) {
    CVector3D up = {0.0f, 1.0f, 0.0f};
    f32 side = base::math::Cross(normal, up).z >= 0.0f ? 1.0f : -1.0f;
    f32 cosine = base::math::Dot(normal, up);
    return acosf(Clamp(cosine, -1.0f, 1.0f)) * side;
}

static inline Matrix44 BoneMatrix(UnkBoneSet_b0261* bones, u64 id, void* matrices) {
    return fn_710019bb08(bones, &id, matrices);
}

// The angles that bring the end of a limb to `target`; the solver does not read its first argument.
static inline void SolveLimb(Vector3* target, const Matrix44* root, const Matrix44* middle, const Matrix44* end,
                             f32 twist, Vector3* root_angles, Vector3* middle_angles, Vector3* end_angles) {
    reinterpret_cast<void (*)(UnkNoArg, Vector3*, const Matrix44*, const Matrix44*, const Matrix44*, f32, Vector3*,
                              Vector3*, Vector3*)>(fn_71009ee6c0)(UnkNoArg(), target, root, middle, end, twist,
                                                                  root_angles, middle_angles, end_angles);
}

// Turns a matrix by three angles, before what it does already.
static inline void TurnBefore(Matrix44& m, const Vector3& angles) {
    base::math::CopyMatrix(&m, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), m));
}

// Turns a bone by the control's weight of some angles.
static inline void Turn(UnkLegControl_l9f00f4* leg, void* control, Matrix44* bone, const Vector3& angles) {
    Matrix44 turn;
    SetIdentity(turn);
    Vector3 weighted = angles * fn_71002d60dc(control);
    fn_7100077a60(&turn, weighted.x, weighted.y, weighted.z);
    base::math::CopyMatrix(bone, fn_71000127c8(*bone, turn));
}

void fn_71009f00f4(UnkLegMovement_l9f00f4* self, base::reflection::ReflectedObject* control, void* matrices,
                   UnkBoneSet_b0261* bones) {
    UnkLegControl_l9f00f4* leg = reinterpret_cast<UnkLegControl_l9f00f4*>(
        fn_710009d50c(control->refl_GetDynamicClass(), fn_71002e85e4()) ? control : nullptr);
    UnkAnimationComponent* animation = self->owner->animation;
    UnkLegModelComponent_l9f00f4* model = self->owner->model;

    Vector3 hip_angles(0.0f, 0.0f, 0.0f);
    Vector3 knee_angles(0.0f, 0.0f, 0.0f);
    Vector3 foot_angles(0.0f, 0.0f, 0.0f);
    Matrix44* hip = fn_7100015508(matrices, leg->def->hip);
    Matrix44* knee = fn_7100015508(matrices, leg->def->knee);
    Matrix44* foot = fn_7100015508(matrices, leg->def->foot);

    if (fn_710002fb70(self->timer) && !fn_710117b348(animation, fn_7100c48f18()) &&
        !fn_710117b348(animation, fn_7100d25ea8()) && !fn_710117b348(animation, fn_7100cf5d98())) {
        if (leg->floor && leg->floor->target) {
            const Matrix44& world = fn_710002614c(&model->model->transform);
            Matrix44 hip_world = fn_71000127c8(world, BoneMatrix(bones, leg->def->hip, matrices));
            Matrix44 knee_world = fn_71000127c8(hip_world, *knee);
            Matrix44 foot_world = fn_71000127c8(knee_world, *foot);

            Vector3 target;
            f32 longest = leg->def->longest_offset;
            f32 lowest_offset = -longest;
            f32 height = Clamp(leg->offset.y - self->height, lowest_offset, longest);
            Vector3 offset(leg->offset.x, height, leg->offset.z);
            if (!IsNear(height, 0.0f)) {
                target = offset + Translation(foot_world);
                SolveLimb(&target, &hip_world, &knee_world, &foot_world, leg->twist, &hip_angles, &knee_angles,
                          &foot_angles);
            }

            f32 highest = leg->def->highest_slope;
            f32 lowest = -leg->def->lowest_slope;
            f32 slope = Clamp(NormalAngle_l9f00f4(leg->normal), lowest, highest);
            if (!IsNear(slope, 0.0f)) {
                UnkQuat_7100079e70 lean =
                    fn_7100079e70(Rotate(Inverse(Rotation(foot_world)), g_unk_710164b4a0), slope);
                Matrix44 turned = ToMatrix(lean);
                TurnBefore(turned, foot_angles);
                foot_angles = fn_7100076acc(reinterpret_cast<const Transform*>(&turned));
            }
        }
        leg->hip_angles = hip_angles;
        leg->knee_angles = knee_angles;
        leg->foot_angles = foot_angles;
    }

    Turn(leg, control, hip, leg->hip_angles);
    Turn(leg, control, knee, leg->knee_angles);
    Turn(leg, control, foot, leg->foot_angles);
}
