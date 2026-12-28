// UnkTU259: whether a light's volume (cone, sphere or capsule; the other kinds reach everything) may touch
// what a view sees.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkExtents_19fcf0;
f32 fn_710019fcf0(UnkExtents_19fcf0* obj, f32 scale);

struct UnkLight_l1c7830 {
    u8 pad_0x0[0x20];
    u32 kind;       // 0x20
    Vector3 pos;    // 0x24
    Vector3 axis;   // 0x30
    u8 pad_0x3c[0x40];
    f32 field_0x7c;
    f32 field_0x80;

    f32 Radius() const { return field_0x7c < field_0x80 ? field_0x80 : field_0x7c + 0.001f; }
};
static_assert(__builtin_offsetof(UnkLight_l1c7830, field_0x7c) == 0x7c, "layout");

struct UnkLightOwner_l1c7830 {
    u8 pad_0x0[0x78];
    UnkLight_l1c7830* light;  // 0x78
};

struct UnkView_l1c7830 {
    u8 pad_0x0[0x80];
    f32 half_angle_x;  // 0x80
    f32 half_angle_y;  // 0x84
    u8 pad_0x88[0x4];
    f32 reach;  // 0x8c
    u8 pad_0x90[0x18];
    Vector3 pos;  // 0xa8
    Vector3 dir;  // 0xb4

    // The distance from the axis to a corner of the view's far plane.
    f32 FarRadius() const {
        const f32 length = reach;
        const f32 half_width = length * tanf(half_angle_x);
        const f32 half_height = length * tanf(half_angle_y);
        return sqrtf(half_width * half_width + half_height * half_height);
    }
};
static_assert(__builtin_offsetof(UnkView_l1c7830, pos) == 0xa8, "layout");

// How far a point lies past the plane `offset` along the axis from `origin`.
inline f32 DistancePast(const Vector3& axis, const Vector3& point, const Vector3& origin, f32 offset) {
    return axis.x * (point.x - (origin.x + axis.x * offset)) + axis.y * (point.y - (origin.y + axis.y * offset)) +
           axis.z * (point.z - (origin.z + axis.z * offset));
}

bool fn_71001c7830(UnkLightOwner_l1c7830* owner, UnkView_l1c7830* view) {
    UnkLight_l1c7830* light = owner->light;
    const Vector3 pos = view->pos;
    switch (light->kind) {
    case 1:
    case 4:
        return true;
    case 2: {
        const Vector3 tip = pos + view->dir * view->reach * 1.206f;
        const Vector3 center = light->pos;
        const Vector3 delta = tip - center;
        const f32 radius = light->Radius();
        const Vector3 axis = light->axis;
        const f32 distance = Length(delta);
        const f32 along = Dot(owner->light->axis, Normalized(delta));
        const f32 edge = fn_710019fcf0(reinterpret_cast<UnkExtents_19fcf0*>(light), 1.206f);
        if (!(distance >= 0.0f))
            return false;
        const bool inside = along > edge;
        const f32 along_axis = Dot(delta, axis);
        const bool before_end = DistancePast(axis, tip, center, radius) <= 0.0f;
        const bool past_start = along_axis >= 0.0f;
        return past_start & before_end & inside;
    }
    case 3: {
        const Vector3 tip = pos + view->dir * view->reach * 1.2f;
        return Distance(light->pos, tip) <= view->FarRadius() + owner->light->Radius() * 1.168f;
    }
    case 5: {
        const Vector3 dir = Normalized(light->axis);
        const f32 radius = owner->light->Radius();
        const Vector3 cap = dir * radius;
        const Vector3 start = light->pos - light->axis - cap;
        const Vector3 end = light->pos + light->axis + cap;
        const Vector3 segment = end - start;
        const Vector3 offset = pos - start;
        const Vector3 back = start - end;
        if (Dot(offset, segment) >= 0.0f && Dot(pos - end, back) >= 0.0f)
            return Length(Cross(offset, segment)) <= Length(segment) * owner->light->Radius();
        return false;
    }
    default:
        return false;
    }
}
