// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer. This variant has one rotation and texture scale for all particles,
// and a per-particle size, colour, alpha, texture pivot and texture angle.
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

void fn_7100174fb4(UnkParticleEmitter* self, const base::math::Vector3& direction) {
    UnkParticleQuad* quads = static_cast<UnkParticleQuad*>(g_unk_716e34c3d0);
    CVector3D side;
    side.x = 0.0f;
    side.y = 0.0f;
    side.z = 0.0f;
    CVector3D fwd;
    fwd.x = 0.0f;
    fwd.y = 0.0f;
    fwd.z = 0.0f;
    base::math::Vector3 dir = direction;
    if (!self->directionIsLocal) {
        dir = TransformDirectionByMatrix3x3(self->matrix, dir);
        f32 inv = 1.0f / (sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir.x = dir.x * inv;
        dir.y = inv * dir.y;
        dir.z = inv * dir.z;
    }
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation.value, &side, &fwd);

    // The quad's size factors: the two sizes added, multiplied, or both, as the flags say, then scaled.
    s32 flags = self->sizeFlags;
    f32 scaleX = self->scale.x;
    f32 scaleY = self->scale.y;
    f32 add = flags & 2;
    f32 addX = scaleX * add;
    f32 addY = scaleY * add;
    f32 mul = flags & 1;
    f32 mulX = scaleX * mul;
    f32 mulY = scaleY * mul;
    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        u32 particle = indices[i];
        UnkParticleQuad& q = quads[i];

        // The four corners: the particle's position moved along the two axes by its own size.
        const CVector3D& p = self->position.values[particle];
        const CVector3D& a = self->sizeA.Get(particle);
        const CVector3D& b = self->sizeB.Get(particle);
        f32 sumX = a.x + b.x;
        f32 sumPartY = addY * (a.y + b.y);
        f32 sumPartX = addX * sumX;
        f32 productPartX = a.x * b.x * mulX;
        f32 productPartY = a.y * b.y * mulY;
        f32 width = sumPartX + productPartX;
        f32 height = sumPartY + productPartY;
        f32 acrossX = fwd.x * width;
        f32 acrossY = width * fwd.y;
        f32 acrossZ = width * fwd.z;
        f32 upX = height * side.x;
        f32 upY = height * side.y;
        f32 upZ = height * side.z;
        q.v[0].x = p.x + acrossX * self->corners[0].x + upX * self->corners[0].y;
        q.v[0].y = p.y + acrossY * self->corners[0].x + upY * self->corners[0].y;
        q.v[0].z = p.z + acrossZ * self->corners[0].x + upZ * self->corners[0].y;
        q.v[1].x = p.x + acrossX * self->corners[1].x + upX * self->corners[1].y;
        q.v[1].y = p.y + acrossY * self->corners[1].x + upY * self->corners[1].y;
        q.v[1].z = p.z + acrossZ * self->corners[1].x + upZ * self->corners[1].y;
        q.v[2].x = p.x + acrossX * self->corners[2].x + upX * self->corners[2].y;
        q.v[2].y = p.y + acrossY * self->corners[2].x + upY * self->corners[2].y;
        q.v[2].z = p.z + acrossZ * self->corners[2].x + upZ * self->corners[2].y;
        q.v[3].x = p.x + acrossX * self->corners[3].x + upX * self->corners[3].y;
        q.v[3].y = p.y + acrossY * self->corners[3].x + upY * self->corners[3].y;
        q.v[3].z = p.z + acrossZ * self->corners[3].x + upZ * self->corners[3].y;

        const UnkParticleColor& color = self->color.Get(indices[i]);
        const u32& alpha = self->alpha.Get(indices[i]);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        // The texture's corners (+-0.5, +-0.5), turned by the particle's angle about its pivot.
        const CVector2D& pivot = self->uvPivot.Get(indices[i]);
        f32 angle = self->angle.Get(indices[i]);
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        f32 sinHalf = s * 0.5f;
        f32 sinNegHalf = s * -0.5f;
        f32 cosHalf = c * 0.5f;
        f32 cosNegHalf = c * -0.5f;
        const CVector2D& uvScale = self->uvScale.value;
        q.v[0].u = (cosHalf - sinHalf - pivot.x) * uvScale.x + 0.5f;
        q.v[0].v = 0.5f + (sinNegHalf + cosNegHalf - pivot.y) * uvScale.y;
        q.v[1].u = (cosNegHalf - sinHalf - pivot.x) * uvScale.x + 0.5f;
        q.v[1].v = 0.5f + (sinHalf + cosNegHalf - pivot.y) * uvScale.y;
        q.v[2].u = (cosHalf - sinNegHalf - pivot.x) * uvScale.x + 0.5f;
        q.v[2].v = (sinNegHalf + cosHalf - pivot.y) * uvScale.y + 0.5f;
        q.v[3].u = (cosNegHalf - sinNegHalf - pivot.x) * uvScale.x + 0.5f;
        q.v[3].v = (sinHalf + cosHalf - pivot.y) * uvScale.y + 0.5f;
    }
}
