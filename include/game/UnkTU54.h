#pragma once

// UnkTU54: functions of this translation unit that other files call (tools/tu_map.py unit 54,
// 0x71000769f0-0x710007b430). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkXformNode.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkMatrix44_7100078c9c;
struct UnkKeyedEntry;
namespace base::math { struct Matrix44; }
struct Transform;
struct UnkAim;
struct UnkMat4f;
f32 fn_710007a1d0(f32 angle);  // Wraps an angle into (-pi, pi].
void fn_7100077bbc(UnkMat4f* m);
void fn_710007a170(UnkAim* aim, f32 current);
base::math::Matrix44 fn_7100078fc8(const base::math::Vector3& angles);  // The rotation by three angles (x, y, z).
void fn_71000774fc(Transform* x);
base::math::Matrix44 fn_7100078834(const UnkKeyedEntry* entry, const base::math::Matrix44* matrix, f32 weight);
base::math::Matrix44 fn_71000791a8(const base::math::Vector3& translation, const base::math::Vector3& angle, const base::math::Vector3& scale);
base::math::Vector3 fn_7100076acc(const Transform* x);  // The rotation angles of a transform.
base::math::Vector3 fn_710007a7f0(const base::math::Vector3& dir);  // Direction to rotation angles.
UnkMatrix44_7100078c9c BuildTranslationMatrixFromVec3(const base::math::Vector3& t);
base::math::Vector3 WrapAngles3ToPi(const base::math::Vector3* v);
base::math::Vector3 TransformDirectionByMatrix3x3(const base::math::Matrix44& m, const base::math::Vector3& v);
UnkMat4f fn_7100079c60(const base::math::Vector3* from, const base::math::Vector3* to);
// The point `v` transformed by the matrix.
base::math::Vector3 TransformPointByMatrixWithPerspectiveDivide(const UnkMat4f* m, const base::math::Vector3* v);
base::math::Matrix44 fn_7100078314(const base::math::Matrix44* m);
base::math::Matrix44 fn_710007966c(const void* value, f32 angle);
base::math::Vector3 fn_710007a450(void* xform, const base::math::Vector3* v);
base::math::Vector3 RotateVec3ByAngles(const base::math::Vector3& v, const base::math::Vector3& angles);  // `v` rotated by three angles.
void fn_71000769f0(base::math::Matrix44* out, const void* a, const void* b, const void* c, const void* d);
void fn_710007839c(base::math::Matrix44* m);
bool fn_7100076a5c(const base::math::Matrix44* m);
base::math::Matrix44 fn_7100078e54(f32 a, f32 b, f32 c);
base::math::Matrix44 fn_7100076e30(const base::math::Matrix44& src);
base::math::Matrix44 fn_71000793c0(const base::math::Vector3& translation, const base::math::Vector3& angle);
