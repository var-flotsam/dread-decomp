// UnkTU259: whether a target's probe point lies inside an owner's shape (cone, sphere or capsule).
// Names and layouts are placeholders.
#include <math.h>
#include "types.h"

struct UnkExtents_19fcf0;
f32 fn_710019fcf0(UnkExtents_19fcf0* obj, f32 scale);

struct UnkVec3_1c7830 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkShape_1c7830 {
    u8 pad_0x0[0x20];
    s32 field_0x20;
    UnkVec3_1c7830 field_0x24;
    UnkVec3_1c7830 field_0x30;
    u8 pad_0x3c[0x40];
    f32 field_0x7c;
    f32 field_0x80;

    f32 Radius() const { return field_0x7c < field_0x80 ? field_0x80 : field_0x7c + 0.001f; }
};
static_assert(__builtin_offsetof(UnkShape_1c7830, field_0x7c) == 0x7c, "");

struct UnkOwner_1c7830 {
    u8 pad_0x0[0x78];
    UnkShape_1c7830* field_0x78;
};

struct UnkTarget_1c7830 {
    u8 pad_0x0[0x80];
    f32 field_0x80;
    f32 field_0x84;
    u8 pad_0x88[0x4];
    f32 field_0x8c;
    u8 pad_0x90[0x18];
    UnkVec3_1c7830 field_0xa8;
    UnkVec3_1c7830 field_0xb4;
};
static_assert(__builtin_offsetof(UnkTarget_1c7830, field_0xa8) == 0xa8, "");

bool fn_71001c7830(UnkOwner_1c7830* owner, UnkTarget_1c7830* target) {
    UnkShape_1c7830* shape = owner->field_0x78;
    const UnkVec3_1c7830 origin = target->field_0xa8;
    bool inside = true;
    switch (shape->field_0x20) {
    default:
        return false;
    case 1:
    case 4:
        break;
    case 2: {
        f32 reach = target->field_0x8c;
        const UnkVec3_1c7830& dir = target->field_0xb4;
        UnkVec3_1c7830 tip;
        tip.x = reach * dir.x * 1.206f + origin.x;
        tip.y = reach * dir.y * 1.206f + origin.y;
        tip.z = reach * dir.z * 1.206f + origin.z;
        const UnkVec3_1c7830& center = shape->field_0x24;
        const UnkVec3_1c7830& axis = shape->field_0x30;
        f32 dx = tip.x - center.x;
        f32 dy = tip.y - center.y;
        f32 dz = tip.z - center.z;
        f32 radius = shape->Radius();
        f32 dist = sqrtf(dx * dx + dy * dy + dz * dz);
        const UnkVec3_1c7830& curAxis = owner->field_0x78->field_0x30;
        f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
        f32 along = curAxis.x * (dx * inv) + curAxis.y * (dy * inv) + curAxis.z * (dz * inv);
        f32 cosHalf = fn_710019fcf0(reinterpret_cast<UnkExtents_19fcf0*>(shape), 1.206f);
        if (dist >= 0.0f) {
            f32 front = dx * axis.x + dy * axis.y + dz * axis.z;
            f32 back = axis.x * (tip.x - (center.x + axis.x * radius)) +
                       axis.y * (tip.y - (center.y + axis.y * radius)) +
                       axis.z * (tip.z - (center.z + radius * axis.z));
            inside = front >= 0.0f && back <= 0.0f && along > cosHalf;
        }
        break;
    }
    case 3: {
        f32 reach = target->field_0x8c;
        const UnkVec3_1c7830& dir = target->field_0xb4;
        const UnkVec3_1c7830& center = shape->field_0x24;
        f32 dx = center.x - (reach * dir.x * 1.2f + origin.x);
        f32 dy = center.y - (reach * dir.y * 1.2f + origin.y);
        f32 dz = center.z - (reach * dir.z * 1.2f + origin.z);
        f32 dist = sqrtf(dx * dx + dy * dy + dz * dz);
        f32 width = target->field_0x8c * tanf(target->field_0x80);
        f32 height = target->field_0x8c * tanf(target->field_0x84);
        f32 limit = sqrtf(width * width + height * height) + owner->field_0x78->Radius() * 1.168f;
        inside = dist <= limit;
        break;
    }
    case 5: {
        const UnkVec3_1c7830& center = shape->field_0x24;
        const UnkVec3_1c7830& axis = shape->field_0x30;
        f32 len = sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
        f32 radius = owner->field_0x78->Radius();
        f32 inv = 1.0f / (len + 0.0001f);
        f32 ex = axis.x * inv * radius;
        f32 ey = axis.y * inv * radius;
        f32 ez = inv * axis.z * radius;
        UnkVec3_1c7830 start;
        start.x = center.x - axis.x - ex;
        start.y = center.y - axis.y - ey;
        start.z = center.z - axis.z - ez;
        UnkVec3_1c7830 end;
        end.x = axis.x + center.x + ex;
        end.y = axis.y + center.y + ey;
        end.z = ez + (axis.z + center.z);
        f32 sx = end.x - start.x;
        f32 sy = end.y - start.y;
        f32 sz = end.z - start.z;
        f32 vx = origin.x - start.x;
        f32 vy = origin.y - start.y;
        f32 vz = origin.z - start.z;
        if (vx * sx + vy * sy + vz * sz >= 0.0f &&
            (origin.x - end.x) * (start.x - end.x) + (origin.y - end.y) * (start.y - end.y) +
                    (origin.z - end.z) * (start.z - end.z) >=
                0.0f) {
            f32 cx = vy * sz - sy * vz;
            f32 cy = sx * vz - vx * sz;
            f32 cz = sy * vx - vy * sx;
            f32 crossLen = sqrtf(cx * cx + cy * cy + cz * cz);
            f32 segLen = sqrtf(sx * sx + sy * sy + sz * sz);
            inside = crossLen <= segLen * owner->field_0x78->Radius();
        }
        break;
    }
    }
    return inside;
}
