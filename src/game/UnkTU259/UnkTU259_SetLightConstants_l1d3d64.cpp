// build-flags: debug-info
// Unit 259 (the graphics system's unit): sets one light's shader constants (kind, range, cone,
// position, direction and colour) on the overlay program, by the light's kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/CVector4D.h"
#include "game/UnkTU180.h"
#include "game/UnkTU230.h"
#include "game/UnkTU54.h"
#include "types.h"

#include <math.h>

using base::math::Vector3;

struct UnkLight_l1d3d64 {
    u8 pad_0x0[0x20];
    u32 kind;                         // 0x20
    Vector3 position;                 // 0x24
    Vector3 direction;                // 0x30
    base::math::CVector4D color;      // 0x3c
    u8 pad_0x4c[0x7c - 0x4c];
    f32 range_near;                   // 0x7c
    f32 range_far;                    // 0x80
    f32 angle_inner;                   // 0x84
    f32 angle_outer;                   // 0x88
    u8 pad_0x8c[0xe8 - 0x8c];
    f32 intensity;                    // 0xe8
    f32 intensity_scale;              // 0xec
    u8 pad_0xf0[0x130 - 0xf0];
    void* field_0x130;
    u8 pad_0x138[0x1ba - 0x138];
    bool field_0x1ba;

    u32 IsShadowed() const {
        if (!field_0x1ba)
            return 0;
        return field_0x130 != nullptr;
    }
};
static_assert(__builtin_offsetof(UnkLight_l1d3d64, field_0x1ba) == 0x1ba, "");

struct UnkLightEntry_l1d3d64 {
    UnkLight_l1d3d64* light;
    f32 field_0x8;
};

// The overlay program and the uniform tables its constants go to.
struct UnkOverlay_l1d3d64 {
    UnkUniformTables* state;
    void* program;

    bool Find(u32 id, u64* location) const { return fn_71001aa0b4(program, 1, id, location); }
};

struct UnkGfx_l1d3d64 {
    u8 pad_0x0[0x317af68];
    UnkOverlay_l1d3d64 overlay;  // 0x317af68
    u8 pad_0x317af78[0x318366f - 0x317af78];
    u8 transform_lights;  // 0x318366f
};
static_assert(__builtin_offsetof(UnkGfx_l1d3d64, transform_lights) == 0x318366f, "");

static const f32 kDegToRad = 0.017453292f;

// Two ends in rising order, the upper one kept above the lower.
struct UnkInterval_l1d3d64 {
    f32 low;
    f32 high;

    UnkInterval_l1d3d64(f32 a, f32 b) : low(a < b ? a : b), high(a < b ? b : a + 0.001f) {}
};

static inline f32 CosHalfAngle(f32 degrees) {
    const f32 half = degrees * 0.5f;
    return cosf(half * kDegToRad);
}

void fn_71001d3d64(UnkGfx_l1d3d64* self, u32 index, const UnkLightEntry_l1d3d64* entry,
                   const base::math::Matrix44* matrix) {
    if (!self->overlay.program)
        return;
    u64 location;
    const UnkLight_l1d3d64* light = entry->light;
    f32 param = entry->field_0x8;
    u32 base = index * 9;
    u32 kind = light->kind;
    u32 shadowed = light->IsShadowed();
    if (self->overlay.Find(base + 0xf, &location)) {
        f32 values[4] = {(f32)kind, (f32)(shadowed != 0), param, 1.0f};
        fn_710015e1f0(self->overlay.state, 1, location, 4, values);
    }

    // Points and directions are in view space when the lights are transformed.
    switch (kind) {
    case 1:
        if (self->overlay.Find(base + 0x16, &location)) {
            Vector3 direction = light->direction;
            if (self->transform_lights)
                direction = TransformDirectionByMatrix3x3(*matrix, direction);
            f32 values[4] = {direction.x, direction.y, direction.z, 0.0f};
            fn_710015e1f0(self->overlay.state, 1, location, 4, values);
        }
        break;
    case 2:
        if (self->overlay.Find(base + 0x10, &location)) {
            UnkInterval_l1d3d64 range(light->range_near, light->range_far);
            UnkInterval_l1d3d64 cone(light->angle_inner, light->angle_outer);
            f32 cos_inner = CosHalfAngle(cone.low);
            f32 cos_outer = CosHalfAngle(cone.high);
            f32 values[4] = {range.low, range.high, cos_outer, cos_inner};
            fn_710015e1f0(self->overlay.state, 1, location, 4, values);
        }
        if (self->overlay.Find(base + 0x15, &location)) {
            Vector3 position = light->position;
            if (self->transform_lights)
                position = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(matrix),
                                                                       &position);
            f32 values[4] = {position.x, position.y, position.z, 0.0f};
            fn_710015e1f0(self->overlay.state, 1, location, 4, values);
        }
        if (self->overlay.Find(base + 0x16, &location)) {
            Vector3 direction = light->direction;
            if (self->transform_lights)
                direction = TransformDirectionByMatrix3x3(*matrix, direction);
            f32 values[4] = {direction.x, direction.y, direction.z, 0.0f};
            fn_710015e1f0(self->overlay.state, 1, location, 4, values);
        }
        break;
    case 3:
        if (self->overlay.Find(base + 0x10, &location)) {
            UnkInterval_l1d3d64 range(light->range_near, light->range_far);
            f32 values[4] = {range.low, range.high + 1.0f, 0.0f, 0.0f};
            fn_710015e1f0(self->overlay.state, 1, location, 4, values);
        }
        if (self->overlay.Find(base + 0x15, &location)) {
            Vector3 position = light->position;
            if (self->transform_lights)
                position = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(matrix),
                                                                       &position);
            f32 values[4] = {position.x, position.y, position.z, 0.0f};
            fn_710015e1f0(self->overlay.state, 1, location, 4, values);
        }
        break;
    case 5:
        if (self->overlay.Find(base + 0x10, &location)) {
            UnkInterval_l1d3d64 range(light->range_near, light->range_far);
            f32 values[4] = {range.low, range.high + 1.0f, 0.0f, 0.0f};
            fn_710015e1f0(self->overlay.state, 1, location, 4, values);
        }
        if (self->overlay.Find(base + 0x15, &location)) {
            Vector3 position = light->position;
            if (self->transform_lights)
                position = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(matrix),
                                                                       &position);
            f32 values[4] = {position.x, position.y, position.z, 0.0f};
            fn_710015e1f0(self->overlay.state, 1, location, 4, values);
        }
        // This kind's direction goes through the point transform.
        if (self->overlay.Find(base + 0x16, &location)) {
            Vector3 direction = light->direction;
            if (self->transform_lights)
                direction = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(matrix),
                                                                        &direction);
            f32 values[4] = {direction.x, direction.y, direction.z, 0.0f};
            fn_710015e1f0(self->overlay.state, 1, location, 4, values);
        }
        break;
    }

    f32 intensity = light->intensity;
    f32 scale = light->intensity_scale;
    if (self->overlay.Find(base + 0x11, &location)) {
        base::math::UnkVector4D color = fn_710007b5c0(&light->color, intensity * scale);
        f32 values[4] = {color.x, color.y, color.z, color.w};
        fn_710015e1f0(self->overlay.state, 1, location, 4, values);
    }
}
