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
base::math::Matrix44 fn_7100078fc8(const base::math::CVector3D& angles);  // The rotation by three angles (x, y, z).
void fn_71000774fc(Transform* x);
base::math::Matrix44 fn_7100078834(const UnkKeyedEntry* entry, const base::math::Matrix44* matrix, f32 weight);
base::math::Matrix44 fn_71000791a8(const base::math::CVector3D& translation, const base::math::CVector3D& angle, const base::math::CVector3D& scale);
base::math::CVector3D fn_7100076acc(const Transform* x);  // The rotation angles of a transform.
base::math::CVector3D fn_710007a7f0(base::math::CVector3D dir);  // Direction to rotation angles.
UnkMatrix44_7100078c9c BuildTranslationMatrixFromVec3(const base::math::CVector3D& t);
base::math::CVector3D WrapAngles3ToPi(const base::math::CVector3D* v);
base::math::CVector3D TransformDirectionByMatrix3x3(const base::math::Matrix44& m, const base::math::CVector3D& v);
UnkMat4f fn_7100079c60(const base::math::CVector3D* from, const base::math::CVector3D* to);
// The point `v` transformed by the matrix.
base::math::CVector3D TransformPointByMatrixWithPerspectiveDivide(const UnkMat4f* m, const base::math::CVector3D* v);
base::math::Matrix44 fn_7100078314(const base::math::Matrix44* m);
base::math::Matrix44 fn_710007966c(const void* value, f32 angle);
base::math::CVector3D fn_710007a450(void* xform, const base::math::CVector3D* v);
base::math::CVector3D RotateVec3ByAngles(const base::math::CVector3D& v, const base::math::CVector3D& angles);  // `v` rotated by three angles.
void fn_71000769f0(base::math::Matrix44* out, const void* a, const void* b, const void* c, const void* d);
void fn_710007839c(base::math::Matrix44* m);
