// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter into the
// frame's vertex buffer, for emitters with a per-particle rotation, size and texture angle, and one colour,
// alpha, texture pivot and scale.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/UnkParticleEmitter.h"
#include "game/UnkTU210.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

void fn_71001877c8(UnkParticleEmitter* self, const base::math::Vector3& view) {
    UnkParticleQuad* quads = static_cast<UnkParticleQuad*>(g_unk_716e34c3d0);
    base::math::Vector3 side(0.0f, 0.0f, 0.0f);
    base::math::Vector3 fwd(0.0f, 0.0f, 0.0f);
    s32 flags = self->sizeFlags;
    f32 scaleX = self->scale.x;
    f32 scaleY = self->scale.y;
    base::math::Vector3 dir = view;
    if (!self->directionIsLocal) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }

    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 addX = scaleX * add;
    f32 addY = scaleY * add;
    f32 mulX = scaleX * mul;
    f32 mulY = scaleY * mul;
    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        UnkParticleQuad& q = quads[i];

        const CVector3D& p = self->position.values[particle];
        const CVector3D& a = self->sizeA.Get(particle);
        const CVector3D& b = self->sizeB.Get(particle);
        f32 sumX = a.x + b.x;
        f32 sumY = a.y + b.y;
        f32 sumPartX = addX * sumX;
        f32 sumPartY = addY * sumY;
        f32 productPartX = mulX * (a.x * b.x);
        f32 productPartY = mulY * (a.y * b.y);
        f32 width = sumPartX + productPartX;
        f32 height = sumPartY + productPartY;
        // The particle's own rotation gives its billboard axes.
        fn_710016fa84(reinterpret_cast<UnkOwner_710016fa84*>(self), reinterpret_cast<const CVector3D*>(&dir),
                      &self->rotation.Get(particle), reinterpret_cast<CVector3D*>(&side),
                      reinterpret_cast<CVector3D*>(&fwd));
        f32 rx = width * fwd.x;
        f32 ry = width * fwd.y;
        f32 rz = width * fwd.z;
        f32 ux = height * side.x;
        f32 uy = height * side.y;
        f32 uz = height * side.z;

        for (u32 k = 0; k < 4; ++k) {
            q.v[k].x = p.x + rx * self->corners[k].x + ux * self->corners[k].y;
            q.v[k].y = p.y + ry * self->corners[k].x + uy * self->corners[k].y;
            q.v[k].z = p.z + rz * self->corners[k].x + uz * self->corners[k].y;
        }

        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = self->color.value.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = self->color.value.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = self->color.value.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = self->alpha.value;

        // The texture's corners (+-0.5, +-0.5), turned by the particle's angle about the pivot.
        f32 angle = self->angle.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sinHalf = s * 0.5f;
        f32 sinNegHalf = s * -0.5f;
        f32 cosHalf = c * 0.5f;
        f32 cosNegHalf = c * -0.5f;
        q.v[0].u = (cosHalf - sinHalf - self->uvPivot.value.x) * self->uvScale.value.x + 0.5f;
        q.v[0].v = (sinNegHalf + cosNegHalf - self->uvPivot.value.y) * self->uvScale.value.y + 0.5f;
        q.v[1].u = (cosNegHalf - sinHalf - self->uvPivot.value.x) * self->uvScale.value.x + 0.5f;
        q.v[1].v = (sinHalf + cosNegHalf - self->uvPivot.value.y) * self->uvScale.value.y + 0.5f;
        q.v[2].u = (cosHalf - sinNegHalf - self->uvPivot.value.x) * self->uvScale.value.x + 0.5f;
        q.v[2].v = (sinNegHalf + cosHalf - self->uvPivot.value.y) * self->uvScale.value.y + 0.5f;
        q.v[3].u = (cosNegHalf - sinNegHalf - self->uvPivot.value.x) * self->uvScale.value.x + 0.5f;
        q.v[3].v = (sinHalf + cosHalf - self->uvPivot.value.y) * self->uvScale.value.y + 0.5f;
    }
}
