// A unit with no known name (unit 210): writes one camera-facing quad per live particle of an emitter
// into the frame's vertex buffer, with one size, texture angle and texture scale and a per-particle
// colour, alpha and texture pivot.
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

void fn_710017d4d4(UnkParticleEmitter* self, const base::math::Vector3& direction) {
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
    f32 scaleX = self->scale.x;
    f32 scaleY = self->scale.y;
    s32 flags = self->sizeFlags;
    // The quad's size factors: the two sizes added, multiplied, or both, as the flags say, then scaled.
    f32 add = flags & 2;
    f32 mul = flags & 1;
    f32 addX = scaleX * add;
    f32 addY = scaleY * add;
    f32 mulX = scaleX * mul;
    f32 mulY = scaleY * mul;
    fn_710016fa84((UnkOwner_710016fa84*)self, (const CVector3D*)&dir, &self->rotation.value, &side, &fwd);

    // Every particle has the same size, so the corner offsets are the same for all.
    const CVector3D a = self->sizeA.value;
    f32 bY = self->sizeB.value.y;
    f32 bX = self->sizeB.value.x;
    f32 angle = self->angle.value;
    f32 sumX = a.x + bX;
    f32 sumY = a.y + bY;
    f32 productX = a.x * bX;
    f32 productY = a.y * bY;
    f32 sumPartX = addX * sumX;
    f32 sumPartY = addY * sumY;
    f32 productPartX = mulX * productX;
    f32 productPartY = mulY * productY;
    f32 width = sumPartX + productPartX;
    f32 height = sumPartY + productPartY;
    CVector3D across = {fwd.x * width, width * fwd.y, width * fwd.z};
    CVector3D up = side * height;
    CVector3D offset0 = across * self->corners[0].x + up * self->corners[0].y;
    CVector3D offset1 = across * self->corners[1].x + up * self->corners[1].y;
    CVector3D offset2 = across * self->corners[2].x + up * self->corners[2].y;
    CVector3D offset3 = across * self->corners[3].x + up * self->corners[3].y;

    f32 s = sinf(angle);
    f32 c = cosf(angle);
    if (self->count == 0)
        return;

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

        // The four corners: the particle's position moved by the shared offsets.
        const CVector3D& p = self->position.values[particle];
        q.v[0].x = offset0.x + p.x;
        q.v[0].y = offset0.y + p.y;
        q.v[0].z = offset0.z + p.z;
        q.v[1].x = offset1.x + p.x;
        q.v[1].y = offset1.y + p.y;
        q.v[1].z = offset1.z + p.z;
        q.v[2].x = offset2.x + p.x;
        q.v[2].y = offset2.y + p.y;
        q.v[2].z = offset2.z + p.z;
        q.v[3].x = offset3.x + p.x;
        q.v[3].y = offset3.y + p.y;
        q.v[3].z = offset3.z + p.z;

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
