// A unit with no known name (unit 210): writes one quad per live particle of an emitter into the frame's
// vertex buffer, for emitters with a per-particle size, colour, alpha and texture pivot, with one rotation,
// angle and texture scale.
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

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710017cfac(UnkParticleEmitter* self, const base::math::Vector3& direction) {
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

    f32 angle = self->angle.value;
    f32 scaleX = self->scale.x;
    f32 scaleY = self->scale.y;
    s32 flags = self->sizeFlags;
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    if (self->count == 0)
        return;

    // The quad's size factors: the two sizes added, multiplied, or both, as the flags say, then scaled.
    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 addX = scaleX * add;
    f32 addY = scaleY * add;
    f32 mulX = scaleX * mul;
    f32 mulY = scaleY * mul;
    // The texture's corners (+-0.5, +-0.5), turned by the angle (the pivot comes off per particle).
    f32 cosHalf = c * 0.5f;
    f32 sinHalf = s * 0.5f;
    f32 u0 = cosHalf - sinHalf;
    f32 sinNegHalf = s * -0.5f;
    f32 cosNegHalf = c * -0.5f;
    f32 v0 = sinNegHalf + cosNegHalf;
    f32 u1 = cosNegHalf - sinHalf;
    f32 v1 = sinHalf + cosNegHalf;
    f32 u2 = cosHalf - sinNegHalf;
    f32 v2 = sinNegHalf + cosHalf;
    f32 u3 = cosNegHalf - sinNegHalf;
    f32 v3 = sinHalf + cosHalf;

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
        f32 acrossX = fwd.x * width;
        f32 acrossY = width * fwd.y;
        f32 acrossZ = width * fwd.z;
        f32 upX = height * side.x;
        f32 upY = height * side.y;
        f32 upZ = height * side.z;
        for (u32 k = 0; k < 4; ++k) {
            q.v[k].x = p.x + acrossX * self->corners[k].x + upX * self->corners[k].y;
            q.v[k].y = p.y + acrossY * self->corners[k].x + upY * self->corners[k].y;
            q.v[k].z = p.z + acrossZ * self->corners[k].x + upZ * self->corners[k].y;
        }

        const UnkParticleColor& color = self->color.Get(indices[i]);
        const u32& alpha = self->alpha.Get(indices[i]);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = alpha;

        const CVector2D& pivot = self->uvPivot.Get(indices[i]);
        const CVector2D& uvScale = self->uvScale.value;
        q.v[0].u = (u0 - pivot.x) * uvScale.x + 0.5f;
        q.v[0].v = (v0 - pivot.y) * uvScale.y + 0.5f;
        q.v[1].u = (u1 - pivot.x) * uvScale.x + 0.5f;
        q.v[1].v = (v1 - pivot.y) * uvScale.y + 0.5f;
        q.v[2].u = (u2 - pivot.x) * uvScale.x + 0.5f;
        q.v[2].v = (v2 - pivot.y) * uvScale.y + 0.5f;
        q.v[3].u = (u3 - pivot.x) * uvScale.x + 0.5f;
        q.v[3].v = (v3 - pivot.y) * uvScale.y + 0.5f;
    }
}
