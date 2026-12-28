// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, for emitters whose size, rotation, colour, alpha, texture pivot, scale
// and angle are all per particle.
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

void fn_71001708fc(UnkParticleEmitter* self, const base::math::Vector3& direction) {
    UnkParticleQuad* quads = static_cast<UnkParticleQuad*>(g_unk_716e34c3d0);
    CVector3D side;
    side.x = 1.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 1.0f;
    fwd.z = 0.0f;
    base::math::Vector3 dir = direction;
    if (!self->directionIsLocal) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    // The quad's size factors: the two sizes added, multiplied, or both, as the flags say, then scaled.
    s32 flags = self->sizeFlags;
    f32 add = flags & 2;
    f32 scaleX = self->scale.x;
    f32 scaleY = self->scale.y;
    f32 addX = scaleX * add;
    f32 addY = scaleY * add;
    f32 mul = flags & 1;
    f32 mulX = scaleX * mul;
    f32 mulY = scaleY * mul;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        UnkParticleQuad& q = quads[i];

        const CVector3D* positions = self->position.values;
        const UnkParticleColor& color = self->color.Get(particle);
        const u32& alpha = self->alpha.Get(particle);
        const CVector2D& pivot = self->uvPivot.Get(particle);
        const CVector2D& uvScale = self->uvScale.Get(particle);
        const CVector3D& a = self->sizeA.Get(particle);
        const CVector3D& b = self->sizeB.Get(particle);
        f32 sumX = a.x + b.x;
        f32 sumPartY = addY * (a.y + b.y);
        f32 sumPartX = addX * sumX;
        f32 productPartX = mulX * (a.x * b.x);
        f32 productPartY = mulY * (a.y * b.y);
        f32 width = sumPartX + productPartX;
        f32 height = sumPartY + productPartY;
        fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation.Get(particle),
                      &side, &fwd);
        const CVector3D& p = positions[particle];
        CVector3D across = fwd * width;
        CVector3D up = side * height;

        // The four corners: the particle's position moved along the two quad axes.
        q.v[0].x = p.x + across.x * self->corners[0].x + up.x * self->corners[0].y;
        q.v[1].x = p.x + across.x * self->corners[1].x + up.x * self->corners[1].y;
        q.v[2].x = p.x + across.x * self->corners[2].x + up.x * self->corners[2].y;
        q.v[3].x = p.x + across.x * self->corners[3].x + up.x * self->corners[3].y;
        q.v[0].y = p.y + across.y * self->corners[0].x + up.y * self->corners[0].y;
        q.v[1].y = p.y + across.y * self->corners[1].x + up.y * self->corners[1].y;
        q.v[2].y = p.y + across.y * self->corners[2].x + up.y * self->corners[2].y;
        q.v[3].y = p.y + across.y * self->corners[3].x + up.y * self->corners[3].y;
        q.v[0].z = p.z + across.z * self->corners[0].x + up.z * self->corners[0].y;
        q.v[1].z = p.z + across.z * self->corners[1].x + up.z * self->corners[1].y;
        q.v[2].z = p.z + across.z * self->corners[2].x + up.z * self->corners[2].y;
        q.v[3].z = p.z + across.z * self->corners[3].x + up.z * self->corners[3].y;

        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        // The texture's corners (+-0.5, +-0.5), turned by the particle's angle, scaled about the pivot.
        f32 angle = self->angle.Get(indices[i]);
        f32 negSin = -sinf(angle);
        f32 c = cosf(angle);
        f32 uu = c * uvScale.x;
        f32 uv = uvScale.x * negSin;
        f32 offsetU = uvScale.x * pivot.x - 0.5f;
        f32 vu = uvScale.y * negSin;
        f32 vv = c * uvScale.y;
        f32 offsetV = uvScale.y * pivot.y - 0.5f;
        q.v[0].u = uu * 0.5f - uv * -0.5f - offsetU;
        q.v[1].u = uu * -0.5f - uv * -0.5f - offsetU;
        q.v[2].u = uu * 0.5f - uv * 0.5f - offsetU;
        q.v[3].u = uu * -0.5f - uv * 0.5f - offsetU;
        q.v[0].v = vu * 0.5f + vv * -0.5f - offsetV;
        q.v[1].v = vu * -0.5f + vv * -0.5f - offsetV;
        q.v[2].v = vu * 0.5f + vv * 0.5f - offsetV;
        q.v[3].v = vu * -0.5f + vv * 0.5f - offsetV;
    }
}
