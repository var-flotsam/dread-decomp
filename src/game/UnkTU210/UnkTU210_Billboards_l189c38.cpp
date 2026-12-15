// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, for emitters with one rotation, alpha, angle and texture pivot, and a
// per-particle size, colour and texture scale. Names and layouts are placeholders.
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
void fn_7100189c38(UnkParticleEmitter* self, const base::math::Vector3& direction) {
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

    // The texture's corners (+-0.5, +-0.5), turned by the angle about the pivot.
    f32 cosHalf = c * 0.5f;
    f32 sinHalf = s * 0.5f;
    f32 sinNegHalf = s * -0.5f;
    f32 cosNegHalf = c * -0.5f;
    f32 pivotX = self->uvPivot.value.x;
    f32 pivotY = self->uvPivot.value.y;
    f32 u0 = cosHalf - sinHalf - pivotX;
    f32 v0 = sinNegHalf + cosNegHalf - pivotY;
    f32 u1 = cosNegHalf - sinHalf - pivotX;
    f32 v1 = sinHalf + cosNegHalf - pivotY;
    f32 u2 = cosHalf - sinNegHalf - pivotX;
    f32 v2 = sinNegHalf + cosHalf - pivotY;
    f32 u3 = cosNegHalf - sinNegHalf - pivotX;
    f32 v3 = sinHalf + cosHalf - pivotY;

    for (u32 i = 0, left = self->count; left != 0; left--, i++) {
        const u32* indices = self->indices;
        UnkParticleQuad& q = quads[i];

        const CVector3D& p = self->position.values[indices[i]];
        const CVector3D& a = self->sizeA.Get(indices[i]);
        const CVector3D& b = self->sizeB.Get(indices[i]);
        f32 sumX = a.x + b.x;
        f32 sumPartY = addY * (a.y + b.y);
        f32 sumPartX = addX * sumX;
        f32 productY = a.y * b.y;
        f32 productX = a.x * b.x;
        f32 productPartX = mulX * productX;
        f32 productPartY = mulY * productY;
        f32 width = sumPartX + productPartX;
        f32 height = sumPartY + productPartY;
        f32 rx = fwd.x * width;
        f32 ry = width * fwd.y;
        f32 rz = width * fwd.z;
        f32 ux = height * side.x;
        f32 uy = height * side.y;
        f32 uz = height * side.z;

        // The four corners: the particle's position moved along the two quad axes.
        q.v[0].x = p.x + rx * self->corners[0].x + ux * self->corners[0].y;
        q.v[0].y = p.y + ry * self->corners[0].x + uy * self->corners[0].y;
        q.v[0].z = p.z + rz * self->corners[0].x + uz * self->corners[0].y;
        q.v[1].x = p.x + rx * self->corners[1].x + ux * self->corners[1].y;
        q.v[1].y = p.y + ry * self->corners[1].x + uy * self->corners[1].y;
        q.v[1].z = p.z + rz * self->corners[1].x + uz * self->corners[1].y;
        q.v[2].x = p.x + rx * self->corners[2].x + ux * self->corners[2].y;
        q.v[2].y = p.y + ry * self->corners[2].x + uy * self->corners[2].y;
        q.v[2].z = p.z + rz * self->corners[2].x + uz * self->corners[2].y;
        q.v[3].x = p.x + rx * self->corners[3].x + ux * self->corners[3].y;
        q.v[3].y = p.y + ry * self->corners[3].x + uy * self->corners[3].y;
        q.v[3].z = p.z + rz * self->corners[3].x + uz * self->corners[3].y;

        const UnkParticleColor& color = self->color.Get(indices[i]);
        q.v[0].color[0] = q.v[1].color[0] = q.v[2].color[0] = q.v[3].color[0] = color.rgb[0];
        q.v[0].color[1] = q.v[1].color[1] = q.v[2].color[1] = q.v[3].color[1] = color.rgb[1];
        q.v[0].color[2] = q.v[1].color[2] = q.v[2].color[2] = q.v[3].color[2] = color.rgb[2];
        q.v[0].color[3] = q.v[1].color[3] = q.v[2].color[3] = q.v[3].color[3] = self->alpha.value;

        const CVector2D& uvScale = self->uvScale.Get(indices[i]);
        q.v[0].u = u0 * uvScale.x + 0.5f;
        q.v[0].v = v0 * uvScale.y + 0.5f;
        q.v[1].u = u1 * uvScale.x + 0.5f;
        q.v[1].v = v1 * uvScale.y + 0.5f;
        q.v[2].u = u2 * uvScale.x + 0.5f;
        q.v[2].v = v2 * uvScale.y + 0.5f;
        q.v[3].u = u3 * uvScale.x + 0.5f;
        q.v[3].v = v3 * uvScale.y + 0.5f;
    }
}
