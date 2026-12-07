// Unit 244: whether a sphere may be seen by a view: a cone test about the view direction first, then
// the six frustum planes. Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkCullPlane_l1b9f68 {
    f32 a, b, c, d;
};

struct UnkCullView_l1b9f68 {
    u8 pad_0x0[0xa8];
    base::math::Vector3 eye;  // 0xa8
    base::math::Vector3 dir;  // 0xb4, unit length
    u8 pad_0xc0[0xb8];
    UnkCullPlane_l1b9f68 planes[6];  // 0x178
    u8 pad_0x1d8[0x94];
    f32 cos_cull;  // 0x26c
    u8 pad_0x270[0x8];
    f32 tan_cull;  // 0x278
};
static_assert(__builtin_offsetof(UnkCullView_l1b9f68, planes) == 0x178, "");
static_assert(__builtin_offsetof(UnkCullView_l1b9f68, cos_cull) == 0x26c, "");
static_assert(__builtin_offsetof(UnkCullView_l1b9f68, tan_cull) == 0x278, "");

// 1 / sqrt(v), by the bit trick and one Newton step.
static inline f32 FastInvSqrt(f32 v) {
    s32 bits = *reinterpret_cast<s32*>(&v);
    s32 guess_bits = 0x5f375a86 - (bits >> 1);
    f32 y = *reinterpret_cast<f32*>(&guess_bits);
    return (v * -0.5f * y * y + 1.5f) * y;
}

// Whether the sphere reaches no farther than `radius` outside the plane.
static inline bool Inside(const UnkCullPlane_l1b9f68& p, f32 x, f32 y, f32 z, f32 radius) {
    return p.d + (p.a * x + p.b * y + p.c * z) <= radius;
}

bool fn_71001b9f68(UnkCullView_l1b9f68* self, f32 x, f32 y, f32 z, f32 radius) {
    if (radius < 0.0001f)
        return true;

    // The sphere's distance along the view direction and from the view axis.
    f32 dx = x - self->eye.x;
    f32 dy = y - self->eye.y;
    f32 dz = z - self->eye.z;
    f32 along = dx * self->dir.x + dy * self->dir.y + dz * self->dir.z;
    f32 off2 = dx * dx + dy * dy + dz * dz - along * along;
    off2 = !(off2 < 0.0f) ? off2 : 0.0f;
    f32 off = 1.0f / FastInvSqrt(off2);
    f32 cone = self->cos_cull * (off - self->tan_cull * along);
    if (cone > radius)
        return false;
    if (cone < -radius)
        return true;

    bool inside = true;
    for (s32 i = 0; i < 6 && inside; i++)
        inside = Inside(self->planes[i], x, y, z, radius);
    return inside;
}
