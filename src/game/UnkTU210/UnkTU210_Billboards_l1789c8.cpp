// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, each particle with its own rotation, size, colour, alpha, texture pivot and
// texture scale, and one texture angle for the emitter.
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

void fn_71001789c8(UnkParticleEmitter* self, const base::math::Vector3& direction) {
    UnkParticleQuad* quads = static_cast<UnkParticleQuad*>(g_unk_716e34c3d0);
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    s32 flags = self->sizeFlags;
    f32 scaleX = self->scale.x;
    f32 scaleY = self->scale.y;
    base::math::Vector3 dir = direction;
    if (!self->directionIsLocal) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }

    f32 angle = self->angle.value;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 addX = scaleX * add;
    f32 addY = scaleY * add;
    f32 mulX = scaleX * mul;
    f32 mulY = scaleY * mul;
    // The four corners of the texture around its centre, turned by the angle.
    f32 cosHalf = c * 0.5f;
    f32 sinHalf = s * 0.5f;
    f32 sinNegHalf = s * -0.5f;
    f32 cosNegHalf = c * -0.5f;
    CVector2D uv0 = {cosHalf - sinHalf, sinNegHalf + cosNegHalf};
    CVector2D uv1 = {cosNegHalf - sinHalf, sinHalf + cosNegHalf};
    CVector2D uv2 = {cosHalf - sinNegHalf, sinNegHalf + cosHalf};
    CVector2D uv3 = {cosNegHalf - sinNegHalf, sinHalf + cosHalf};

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
        fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation.Get(particle), &side,
                      &fwd);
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

        // The index is read again after the vertex stores, which may have changed it.
        u32 colorParticle = indices[i];
        const UnkParticleColor& color = self->color.Get(colorParticle);
        const u32& alpha = self->alpha.Get(colorParticle);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        u32 uvParticle = indices[i];
        const CVector2D& pivot = self->uvPivot.Get(uvParticle);
        const CVector2D& uvScale = self->uvScale.Get(uvParticle);
        q.v[0].u = (uv0.x - pivot.x) * uvScale.x + 0.5f;
        q.v[0].v = (uv0.y - pivot.y) * uvScale.y + 0.5f;
        q.v[1].u = (uv1.x - pivot.x) * uvScale.x + 0.5f;
        q.v[1].v = (uv1.y - pivot.y) * uvScale.y + 0.5f;
        q.v[2].u = (uv2.x - pivot.x) * uvScale.x + 0.5f;
        q.v[2].v = (uv2.y - pivot.y) * uvScale.y + 0.5f;
        q.v[3].u = (uv3.x - pivot.x) * uvScale.x + 0.5f;
        q.v[3].v = (uv3.y - pivot.y) * uvScale.y + 0.5f;
    }
}
