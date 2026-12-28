// UnkTU1501 (CSamusMovement's unit): bends a limb of two bones so that its end reaches a target: the angles of its
// root, its middle and its end, with a twist round the line to the target. A target out of reach is pulled in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkMatrix44Words.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkQuat_7100079e70 {
    f32 x, y, z, w;
};
struct UnkQuatMulVal {
    f32 x, y, z, w;
};
struct UnkQuatToMat;

UnkQuat_7100079e70 fn_7100079e70(const Vector3& axis, f32 angle);  // The rotation by `angle` about the axis.
UnkQuatMulVal fn_7100079de0(const UnkQuatMulVal* a, const UnkQuatMulVal* b);
void fn_7100079ed0(Matrix44* mat, const UnkQuatToMat* q);

__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164b470;

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    return v <= lo ? lo : (!(v >= hi) ? v : hi);
}

static inline f32 AngleOf(f32 cosine) {
    return acosf(Clamp(cosine, -1.0f, 1.0f));
}

static inline Vector3 Translation(const Matrix44& m) {
    return Vector3(m.m[3], m.m[7], m.m[11]);
}

static inline UnkMatrix44Words Rotation(const Matrix44& m) {
    return CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&m));
}

static inline Matrix44 Inverse(const UnkMatrix44Words& m) {
    return fn_7100078314(reinterpret_cast<const Matrix44*>(&m));
}

static inline Vector3 Rotate(const Matrix44& m, const Vector3& v) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), &v);
}

static inline UnkQuatMulVal Mul(const UnkQuatMulVal& a, const UnkQuatMulVal& b) {
    return fn_7100079de0(&a, &b);
}

static inline UnkQuatMulVal AxisAngle(const Vector3& axis, f32 angle) {
    UnkQuat_7100079e70 q = fn_7100079e70(axis, angle);
    return UnkQuatMulVal{q.x, q.y, q.z, q.w};
}

static inline void SetIdentity(Matrix44& mat) {
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

static inline Matrix44 ToMatrix(const UnkQuatMulVal& q) {
    Matrix44 m;
    SetIdentity(m);
    fn_7100079ed0(&m, reinterpret_cast<const UnkQuatToMat*>(&q));
    return m;
}

// The three angles of a rotation.
static inline Vector3 Angles(const Matrix44& m) {
    return fn_7100076acc(reinterpret_cast<const Transform*>(&m));
}

void fn_71009ee6c0(void* self, Vector3* target, const Matrix44* root, const Matrix44* middle, const Matrix44* end,
                   f32 twist, Vector3* root_angles, Vector3* middle_angles, Vector3* end_angles) {
    Vector3 root_pos = Translation(*root);
    Vector3 middle_pos = Translation(*middle);
    Vector3 end_pos = Translation(*end);

    Vector3 upper = middle_pos - root_pos;
    Vector3 lower = end_pos - middle_pos;
    Vector3 target_pos = *target;
    f32 upper_length = Length(upper);
    Vector3 reach = end_pos - root_pos;
    f32 lower_length = Length(lower);
    Vector3 to_target = target_pos - root_pos;
    f32 reach_length = Length(reach);
    f32 target_length = Length(to_target);

    Vector3 upper_dir = upper * (1.0f / upper_length);
    Vector3 lower_dir = lower * (1.0f / lower_length);
    Vector3 reach_dir = reach * (1.0f / reach_length);
    Vector3 target_dir = to_target * (1.0f / target_length);

    f32 longest = upper_length + lower_length - 0.005f;
    if (target_length > longest) {
        *target = root_pos + target_dir * longest;
        target_length = longest;
    }

    // The angles the limb has at its root and its middle, the angle between its end and the target, and the angles it
    // needs.
    f32 root_angle = AngleOf(Dot(upper_dir, reach_dir));
    f32 middle_angle = AngleOf(Dot(-upper_dir, lower_dir));
    f32 turn = AngleOf(Dot(reach_dir, target_dir));
    f32 root_wanted = AngleOf((lower_length * lower_length - upper_length * upper_length - target_length * target_length) /
                              (-2.0f * upper_length * target_length));
    f32 middle_wanted =
        AngleOf((target_length * target_length - upper_length * upper_length - lower_length * lower_length) /
                (-2.0f * upper_length * lower_length));

    Vector3 axis = Normalized(Cross(*target - root_pos, reach));
    Matrix44 root_inverse = Inverse(Rotation(*root));
    Matrix44 end_inverse = Inverse(Rotation(*end));

    f32 root_bend = root_wanted - root_angle;
    UnkQuatMulVal root_rotation = AxisAngle(g_unk_710164b470, root_bend);
    UnkQuatMulVal middle_rotation = AxisAngle(g_unk_710164b470, middle_wanted - middle_angle);
    UnkQuatMulVal end_rotation = AxisAngle(Rotate(end_inverse, Vector3(-root->m[1], -root->m[5], -root->m[9])),
                                           -(root_bend + middle_wanted - middle_angle));
    UnkQuatMulVal root_turn = AxisAngle(Rotate(root_inverse, axis), turn);
    UnkQuatMulVal end_turn = AxisAngle(Rotate(end_inverse, axis), -turn);
    UnkQuatMulVal root_twist = AxisAngle(Rotate(root_inverse, target_dir), twist);
    UnkQuatMulVal end_twist = AxisAngle(Rotate(end_inverse, target_dir), -twist);

    UnkQuatMulVal root_total = Mul(Mul(root_rotation, root_turn), root_twist);
    Matrix44 root_matrix = ToMatrix(root_total);
    *root_angles = Angles(root_matrix);
    Matrix44 middle_matrix = ToMatrix(middle_rotation);
    *middle_angles = Angles(middle_matrix);
    UnkQuatMulVal end_total = Mul(Mul(end_rotation, end_turn), end_twist);
    Matrix44 end_matrix = ToMatrix(end_total);
    *end_angles = Angles(end_matrix);
}
