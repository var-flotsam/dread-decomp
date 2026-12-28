// Unit 275: rebuilds a ribbon trail for the frame: drops points from the last one to the current position,
// keeps the newest ones that are far enough apart, turns each into a pair of vertices either side of the
// trail and hands the strip to the model's hidden buffer, then swaps the two buffers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "engine/UnkGfxData252.h"
#include "engine/UnkGfxSlots252.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU275.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::color::CColor4F;
using base::math::UnkVector4D;
using base::math::Vector3;

struct UnkTimedEffect_ovo0303;

bool fn_71001c02e8(UnkGfxSlots252* self, u32 index, const UnkGfxData252* vertices, const UnkGfxData252* records,
                   const UnkGfxData252* extra);

// `a` at 1 and above, `b` below 0, linear in between.
inline f32 BlendClamped_l1f530c(f32 t, f32 a, f32 b) {
    if (t >= 1.0f)
        return a;
    if (t < 0.0f)
        return b;
    f32 inverse = 1.0f - t;
    return a * t + b * inverse;
}

inline bool IsNear_l1f530c(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

inline f32 SignOf_l1f530c(f32 v) {
    return (f32)((s32)(v > 0.0f) - (s32)(v < 0.0f));
}

inline f32 NonNegative_l1f530c(f32 v) {
    return !(v <= 0.0f) ? v : 0.0f;
}

inline const UnkGfxData252* AsGfxData_l1f530c(const UnkSceneSpan& span) {
    return reinterpret_cast<const UnkGfxData252*>(&span);
}

void fn_71001f530c(UnkTimedEffect_ovo0303* effect) {
    UnkTrail275* self = reinterpret_cast<UnkTrail275*>(effect);
    if (self->points.count == 0)
        self->points.Append(UnkTrailPoint275(0.0f, self->Position()));

    Vector3 last = TrailPointAt275(self->points, self->points.count - 1).position;
    Vector3 delta = self->Position() - last;
    f32 distance = Length(delta);
    s32 steps = (s32)ceilf(distance / self->spacing);
    Vector3 step(delta.x / (f32)steps, delta.y / (f32)steps, delta.z / (f32)steps);
    for (s32 i = 0; i < steps - 1; ++i) {
        last = step + last;
        self->travelled = distance + self->travelled;
        self->points.Append(UnkTrailPoint275(self->travelled, last));
    }

    UnkScopedVector275<UnkTrailPoint275> strip(self->max_points);
    UnkScopedVector275<Vector3> vertices(self->max_points * 2);
    UnkScopedVector275<UnkVector4D> colors(self->max_points * 2);
    UnkScopedVector275<UnkTexCoord275> texcoords(self->max_points * 2);
    s32 point_count = self->points.count;
    if (point_count <= 1)
        return;

    // The newest points first; a point closer to the last one kept than the threshold is left out.
    s32 kept = point_count - 1;
    s32 index = point_count - 1;
    for (s32 i = 0; i < point_count && i < (s32)self->max_points; ++i, --index) {
        if (index < point_count - 1) {
            f32 here = TrailPointAt275(self->points, index).distance;
            if (fabsf(here - TrailPointAt275(self->points, kept).distance) < 0.05f)
                continue;
        }
        strip.PushBackCopy(TrailPointAt275(self->points, index));
        kept = index;
    }

    u32 count = strip.count;
    if ((s32)count > 1) {
        // Pairs for the points the trail doesn't have yet, all at the newest one.
        CColor4F blank(0.0f, 1.0f, 1.0f, 1.0f);
        Vector3 position = TrailPointAt275(strip, 0).position;
        for (u32 i = 0; i < self->max_points - count; ++i) {
            vertices.PushBackCopy(position);
            vertices.PushBackCopy(position);
            colors.PushBackCopy(fn_7100030878(&blank));
            colors.PushBackCopy(fn_7100030878(&blank));
            texcoords.PushBackCopy(TexCoordOrigin275());
            texcoords.PushBackCopy(TexCoordOrigin275());
        }

        CColor4F tint(self->color);
        for (s32 i = 0; i < (s32)count; ++i) {
            Vector3 center = TrailPointAt275(strip, i).position;
            Vector3 direction;
            if (i != 0) {
                direction = center - TrailPointAt275(strip, i - 1).position;
            } else {
                direction = TrailPointAt275(strip, 1).position - center;
                if (IsNear_l1f530c(self->facing, 0.0f))
                    self->facing = SignOf_l1f530c(direction.x);
            }
            f32 tile = TrailPointAt275(strip, i).distance / self->texture_length;

            direction = Normalized(direction);
            Vector3 normal = self->facing > 0.0f ? -Vector3(0.0f, 0.0f, 1.0f) : Vector3(0.0f, 0.0f, 1.0f);
            Vector3 side = Cross(-normal, direction);
            f32 scale = BlendClamped_l1f530c(fabsf(Dot(side, Vector3(0.0f, 1.0f, 0.0f))), 1.0f, 0.5f);
            vertices.PushBackCopy(center - side * self->width * scale);
            vertices.PushBackCopy(center + side * self->width * scale);

            f32 along = (f32)i / (f32)(count - 1);
            f32 v = along;
            if (self->tiled)
                v = tile;
            tint.a = NonNegative_l1f530c(along);
            colors.PushBackCopy(fn_7100030878(&tint));
            colors.PushBackCopy(fn_7100030878(&tint));
            texcoords.PushBackCopy(UnkTexCoord275(0.0f, v));
            texcoords.PushBackCopy(UnkTexCoord275(1.0f, v));

            fn_71001c02e8(reinterpret_cast<UnkGfxSlots252*>(self->model), self->layer,
                          AsGfxData_l1f530c(UnkSceneSpan{vertices.data, vertices.count}),
                          AsGfxData_l1f530c(UnkSceneSpan{colors.data, colors.count}),
                          AsGfxData_l1f530c(UnkSceneSpan{texcoords.data, texcoords.count}));
        }

        fn_71001be430(reinterpret_cast<UnkSceneObjectSub*>(self->model), self->layer, true);
        self->layer = self->layer == 0;
        fn_71001be430(reinterpret_cast<UnkSceneObjectSub*>(self->model), self->layer, false);
    }
}
