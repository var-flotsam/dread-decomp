#pragma once

// UnkTU54: functions of this translation unit that other files call (tools/tu_map.py unit 54,
// 0x71000769f0-0x710007b430). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/UnkXformNode.h"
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
base::math::Matrix44 fn_7100078fc8(const UnkVec3f& angles);  // The rotation by three angles (x, y, z).
void fn_71000774fc(Transform* x);
base::math::Matrix44 fn_7100078834(const UnkKeyedEntry* entry, const base::math::Matrix44* matrix, f32 weight);
base::math::Matrix44 fn_71000791a8(const UnkVec3f& translation, const UnkVec3f& angle, const UnkVec3f& scale);
UnkVec3f fn_7100076acc(const Transform* x);  // The rotation angles of a transform.
UnkVec3f fn_710007a7f0(UnkVec3f dir);  // Direction to rotation angles.
UnkMatrix44_7100078c9c BuildTranslationMatrixFromVec3(const UnkVec3f& t);
UnkVec3f WrapAngles3ToPi(const UnkVec3f* v);
UnkVec3f TransformDirectionByMatrix3x3(const base::math::Matrix44& m, const UnkVec3f& v);
UnkMat4f fn_7100079c60(const UnkVec3f* from, const UnkVec3f* to);
// The point `v` transformed by the matrix.
UnkVec3f TransformPointByMatrixWithPerspectiveDivide(const UnkMat4f* m, const UnkVec3f* v);
base::math::Matrix44 fn_7100078314(const base::math::Matrix44* m);
base::math::Matrix44 fn_710007966c(const void* value, f32 angle);
UnkVec3f fn_710007a450(void* xform, const UnkVec3f* v);
UnkVec3f RotateVec3ByAngles(const UnkVec3f& v, const UnkVec3f& angles);  // `v` rotated by three angles.
void fn_71000769f0(base::math::Matrix44* out, const void* a, const void* b, const void* c, const void* d);
void fn_710007839c(base::math::Matrix44* m);
