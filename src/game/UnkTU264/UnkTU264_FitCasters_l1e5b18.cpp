// Unit 264: fits the vector light pass around a focus point. Takes a basis from the light's direction, gathers the
// casters, bounds a fixed box around the focus in that basis, and gives the light's position, depth range and
// extents.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>

#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkLightOwner_l1e54e4.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU251.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkFitLight_l1e5b18 {
    u8 pad_0x0[0x30];
    Vector3 direction;  // 0x30
    u8 pad_0x3c[0x40];
    f32 field_0x7c;
    f32 field_0x80;
    u8 pad_0x84[0x134];
    bool field_0x1b8;
};
static_assert(__builtin_offsetof(UnkFitLight_l1e5b18, field_0x1b8) == 0x1b8, "UnkFitLight_l1e5b18 layout");

struct UnkFitLightHolder_l1e5b18 {
    u8 pad_0x0[0x78];
    UnkFitLight_l1e5b18* light;  // 0x78
};

struct UnkFitCasterInfo_l1e5b18 {
    u8 pad_0x0[0x35c];
    bool field_0x35c;
};

struct UnkFitCaster_l1e5b18 {
    UnkFitCasterInfo_l1e5b18* info;
};

struct UnkFitCasterList_l1e5b18 {
    UnkFitCaster_l1e5b18** data;
    u32 count;
};

// The pass's owner (UnkLightOwner_l1e54e4) with its caster lists typed.
struct UnkFitOwner_l1e5b18 {
    u8 pad_0x0[0x10];
    UnkFitLightHolder_l1e5b18* holder;  // 0x10
    u8 pad_0x18[0x20];
    UnkFitCasterList_l1e5b18 field_0x38;
    UnkFitCasterList_l1e5b18 field_0x48;
    u8 pad_0x58[0x60];
    f32 near_dist;  // 0xb8
    f32 far_dist;   // 0xbc
    u8 pad_0xc0[0x18];
    base::global::CRntVector<UnkFitCaster_l1e5b18*> field_0xd8;
    base::global::CRntVector<UnkFitCaster_l1e5b18*> field_0x100;
};
static_assert(__builtin_offsetof(UnkFitOwner_l1e5b18, near_dist) == 0xb8, "UnkFitOwner_l1e5b18 layout");
static_assert(__builtin_offsetof(UnkFitOwner_l1e5b18, field_0x100) == 0x100, "UnkFitOwner_l1e5b18 layout");

struct UnkFitFocus_l1e5b18 {
    u8 pad_0x0[0xa8];
    f32 x;  // 0xa8
    f32 y;  // 0xac
};

static inline bool IsNearZero_l1e5b18(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

static inline Matrix44 Zero_l1e5b18() {
    Matrix44 m;
    for (int i = 0; i < 16; i++) m.m[i] = 0.0f;
    m.m[15] = 1.0f;
    return m;
}

static inline Vector3 Transformed_l1e5b18(const Matrix44& m, const Vector3& v) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), &v);
}

// The box around the points included so far.
struct UnkFitBounds_l1e5b18 {
    Vector3 min;
    Vector3 max;

    UnkFitBounds_l1e5b18() {
        max = Vector3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        min = Vector3(FLT_MAX, FLT_MAX, FLT_MAX);
    }

    void Include(f32 x, f32 y, f32 z) {
        if (x > max.x)
            max.x = x;
        if (y > max.y)
            max.y = y;
        if (z > max.z)
            max.z = z;
        if (x < min.x)
            min.x = x;
        if (y < min.y)
            min.y = y;
        if (z < min.z)
            min.z = z;
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001e5b18(UnkLightOwner_l1e54e4* owner, void* data, Vector3* position, f32* near_dist, f32* far_dist,
                   f32* width, f32* height) {
    UnkFitOwner_l1e5b18* self = reinterpret_cast<UnkFitOwner_l1e5b18*>(owner);
    const UnkFitFocus_l1e5b18* focus = static_cast<const UnkFitFocus_l1e5b18*>(data);

    // The sideways axis is square to the direction and to an axis that isn't along it.
    Vector3 forward = Normalized(self->holder->light->direction);
    Vector3 side;
    if (IsNearZero_l1e5b18(forward.y))
        side = Normalized(Cross(Vector3(0.0f, 1.0f, 0.0f), forward));
    else if (IsNearZero_l1e5b18(forward.x))
        side = Normalized(Cross(Vector3(1.0f, 0.0f, 0.0f), forward));
    else
        side = Normalized(Cross(Vector3(0.0f, 0.0f, 1.0f), forward));
    Vector3 up = Normalized(Cross(forward, side));

    Matrix44 view = Zero_l1e5b18();
    view.m[0] = side.x;
    view.m[4] = up.x;
    view.m[8] = forward.x;
    view.m[1] = side.y;
    view.m[5] = up.y;
    view.m[9] = forward.y;
    view.m[2] = side.z;
    view.m[6] = up.z;
    view.m[10] = forward.z;

    f32 x = focus->x;
    f32 y = focus->y;

    u32 count = self->field_0x38.count;
    for (u32 i = 0; i < count; ++i) {
        UnkFitCaster_l1e5b18* caster = self->field_0x38.data[i];
        self->field_0xd8.PushBack(caster);
    }

    count = self->field_0x48.count;
    for (u32 i = 0; i < count; ++i) {
        UnkFitCaster_l1e5b18* caster = self->field_0x48.data[i];
        if (caster && caster->info->field_0x35c)
            self->field_0x100.PushBack(caster);
    }

    Vector3 corners[8] = {
        Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f),
        Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f),
    };
    f32 right = x + 2000.0f;
    f32 left = x - 2000.0f;
    f32 top = y + 500.0f;
    f32 bottom = y - 500.0f;
    corners[0] = Transformed_l1e5b18(view, Vector3(right, top, 500.0f));
    corners[1] = Transformed_l1e5b18(view, Vector3(right, top, -1000.0f));
    corners[2] = Transformed_l1e5b18(view, Vector3(right, bottom, 500.0f));
    corners[3] = Transformed_l1e5b18(view, Vector3(right, bottom, -1000.0f));
    corners[4] = Transformed_l1e5b18(view, Vector3(left, top, 500.0f));
    corners[5] = Transformed_l1e5b18(view, Vector3(left, top, -1000.0f));
    corners[6] = Transformed_l1e5b18(view, Vector3(left, bottom, 500.0f));
    corners[7] = Transformed_l1e5b18(view, Vector3(left, bottom, -1000.0f));

    // Only the first six corners count.
    UnkFitBounds_l1e5b18 bounds;
    for (int i = 0; i < 6; ++i)
        bounds.Include(corners[i].x, corners[i].y, corners[i].z);

    UnkFitLightHolder_l1e5b18* holder = self->holder;
    UnkFitLight_l1e5b18* light = holder->light;
    light->field_0x80 = 3800.0f;
    light->field_0x1b8 = true;
    fn_71001bdc3c(holder);

    self->holder->light->field_0x7c = 3500.0f;
    *width = bounds.max.x - bounds.min.x;
    *height = bounds.max.y - bounds.min.y;
    f32 depth = bounds.max.z - bounds.min.z;
    self->near_dist = 200.0f;
    self->far_dist = depth + 200.0f;
    *near_dist = self->near_dist;
    *far_dist = self->far_dist > 50000.0f ? self->far_dist : 50000.0f;

    // The middle of the box, moved back along the direction past its near face.
    *position = side * 0.5f * (bounds.min.x + bounds.max.x) + up * 0.5f * (bounds.min.y + bounds.max.y) +
                forward * 0.5f * (bounds.min.z + bounds.max.z) - forward * (depth * 0.5f + 400.0f);
}
