// build-flags: debug-info
// From unit 244 of tools/tu_map.py (0x71001b76ec-0x71001bb60c, no reflected class): a view
// frustum's six planes (at +0x178 of the view object) tested against a bounding sphere. The sphere
// remembers the plane that last rejected it and the test starts there, walking the planes in the
// order a next-plane table gives. Holds fn_71001bab30 and the frustum's update, fn_71001b83f8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPlane.h"
#include "game/UnkObject196.h"
#include "game/UnkPoolBox.h"
#include "game/UnkTU204.h"
#include "game/UnkTU225.h"
#include "game/UnkTU244.h"
#include "game/UnkTU270.h"
#include "game/UnkTU307.h"
#include "game/UnkTU308.h"
#include "types.h"

struct UnkFrustumView {
    u8 pad_0x0[0x178];
    UnkPlane planes[6];
};

// A plane's index (0..5). An enum type: its stores don't alias the sphere's floats.
enum class UnkPlaneIndex : u8 {};

struct UnkBoundSphere {
    u8 pad_0x0[0x8];
    f32 radius;
    u8 pad_0xc[0xc];
    f32 center_x;
    f32 center_y;
    f32 center_z;
    u8 pad_0x24[0x29];
    UnkPlaneIndex plane;  // the plane the test starts with
};
static_assert(__builtin_offsetof(UnkBoundSphere, plane) == 0x4d, "UnkBoundSphere placeholder layout");

// The plane tested after each plane.
extern const u8 g_unk_71015e9322[6] __attribute__((visibility("hidden")));

// 1 when the sphere is outside a plane, -1 when it is inside all six (or too small to test),
// 0 when it crosses one. The sphere's start plane moves on with every plane tested. Callers pass null as the
// third argument, which is never read.
// NON_MATCHING(minor): the original computes the fifth plane's inside test (cset) first; the same
// six compares and ands, scheduled in another order.
s32 fn_71001bab30(const UnkFrustumView* self, UnkBoundSphere* sphere, void*) {
    f32 r = sphere->radius;
    if (r < 0.0001f)
        return -1;
    u32 index = (u32)sphere->plane;
    bool inside = true;
    for (u32 i = 0; i < 6; ++i) {
        const UnkPlane& p = self->planes[index];
        f32 dist = p.x * sphere->center_x + p.y * sphere->center_y + p.z * sphere->center_z + p.d;
        if (dist > sphere->radius)
            return 1;
        if (dist > -r)
            inside = false;
        index = g_unk_71015e9322[index];
        sphere->plane = (UnkPlaneIndex)index;
    }
    return inside ? -1 : 0;
}

// ---- The view's cull object (fn_71001b7a60) ----

#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "game/UnkSphere.h"
#include "game/UnkVec3fOps.h"

// The registry every view's cull object is entered in: a chained hash set of pointers at +8 (the
// layout of base/UnkHashMap.h: buckets indexed by the key's low 32 bits modulo the capacity, and a
// list of all nodes). src/game_lo/fn_710019e100.cpp removes a key from it.
struct UnkKeyOwner;

struct UnkCullRegistry {
    u8 pad_0x0[0x8];
    base::global::CRntDictionary<u64, u64> objects;  // +0x8: each object its own value
};

// The 0xb8-byte cull object.
struct UnkCullObject;
void fn_71001691ac(UnkCullObject* self);  // its constructor

// ---- The view's constructor (fn_71001b76ec) ----

// A box and its corners quantised to tenths (0x38 bytes).
struct UnkViewBox {
    UnkPoolBox box;
    s32 cellMin[3];  // 0x20
    s32 cellMax[3];  // 0x2c
};
static_assert(sizeof(UnkViewBox) == 0x38, "UnkViewBox layout");

// Constructors of three small members (other units).
void fn_710016931c(void* self);  // +0x128 (0x24 bytes)
void fn_71001695ec(void* self);  // +0x14c (0x10 bytes)
void fn_710016947c(void* self);  // +0x15c (0x14 bytes)

extern "C" f32 sinf(f32);
extern "C" f32 cosf(f32);

struct UnkQuantPlane {
    s32 x, y, z;  // the normal, in thousandths
    u32 pad_0xc;
    s64 d;        // the distance term, in ten-thousandths
};
static_assert(sizeof(UnkQuantPlane) == 0x18, "UnkQuantPlane placeholder layout");

// A plane of the view: its normal and its distance term.
struct UnkViewPlane {
    base::math::Vector3 normal;
    f32 d;
};
static_assert(sizeof(UnkViewPlane) == 0x10, "UnkViewPlane layout");

// The view object (UnkFrustumView above: the frustum planes at +0x178). The defaults suggest a
// camera: a 45-degree field of view at +0x80, near/far-like distances (100, 100000, 1000) and a
// 1280x720 viewport at +0xa0.
struct UnkCullView {
    u32 field_0x0;
    u32 field_0x4;
    s32 field_0x8;
    u32 field_0xc;
    UnkCullView* field_0x10;
    u32 field_0x18;
    u32 field_0x1c;
    UnkSphere sphere;  // 0x20
    bool field_0x70;
    f32 field_0x74;
    f32 field_0x78;
    f32 field_0x7c;
    f32 fov;  // 0x80, degrees
    f32 field_0x84;
    f32 field_0x88;
    f32 field_0x8c;
    f32 field_0x90;
    f32 field_0x94;
    f32 field_0x98;
    f32 field_0x9c;
    u32 width;   // 0xa0
    u32 height;  // 0xa4
    base::math::Vector3 field_0xa8;
    base::math::Vector3 field_0xb4;
    base::math::Vector3 field_0xc0;
    base::math::Vector3 field_0xcc;
    f32 field_0xd8;
    f32 field_0xdc;
    f32 field_0xe0;
    f32 field_0xe4[14];  // 0xe4
    u32 field_0x11c;
    f32 field_0x120;
    f32 field_0x124;
    u8 field_0x128[0x24];
    u8 field_0x14c[0x10];
    f32 field_0x15c;
    f32 field_0x160;
    f32 field_0x164;
    f32 field_0x168;
    u8 pad_0x16c[4];
    UnkObject196_b68a1* cull;  // 0x170, entered in g_unk_716e34c2e0
    UnkViewPlane planes[6];  // 0x178
    UnkQuantPlane field_0x1d8[6];
    f32 sinHalfFov;     // 0x268
    f32 cosHalfFov;     // 0x26c
    f32 invCosHalfFov;  // 0x270
    f32 cosHalfFovSq;   // 0x274
    f32 tanHalfFov;     // 0x278
    u16 field_0x27c;
    u8 field_0x27e;
    base::math::Vector3 field_0x280[4];
    base::math::Vector3 field_0x2b0[4];
    bool field_0x2e0;
    UnkViewBox boxes[9];  // 0x2e8
};
static_assert(__builtin_offsetof(UnkCullView, cull) == 0x170, "UnkCullView layout");
static_assert(__builtin_offsetof(UnkCullView, sinHalfFov) == 0x268, "UnkCullView layout");
static_assert(sizeof(UnkCullView) == 0x4e0, "UnkCullView layout");

// The constructor: defaults, the sphere and three members, zeroed planes, nine empty boxes with
// their quantised corners, then the half field of view's sine, cosine and tangent.
// NON_MATCHING(minor): of the fourteen 8-byte zero stores to +0x268..+0x2d8, the one to +0x270 gets
// its address register (x10) before the others where the original computes it second (in x8); same
// stores, nothing between them.
void fn_71001b76ec(UnkCullView* self) {
    self->field_0x0 = 0;
    self->field_0x4 = 0;
    self->field_0x8 = -1;
    self->field_0x18 = 0;
    self->field_0x10 = nullptr;
    fn_710021685c(&self->sphere);
    self->field_0x70 = false;
    self->field_0x74 = 1000.0f;
    self->field_0x78 = 0.0f;
    self->field_0x7c = 0.0f;
    self->fov = 45.0f;
    self->field_0x84 = 45.0f;
    self->field_0x88 = 100000.0f;
    self->field_0x8c = 100.0f;
    self->field_0x90 = 0.0f;
    self->field_0x94 = 1.0f;
    self->field_0x98 = 1.0f;
    self->field_0x9c = 1000.0f;
    self->field_0xa8.x = 0.0f;
    self->field_0xa8.y = 0.0f;
    self->field_0xa8.z = 0.0f;
    self->field_0xb4.x = 0.0f;
    self->field_0xb4.y = 0.0f;
    self->field_0xb4.z = 1.0f;
    self->field_0xc0.x = 0.0f;
    self->field_0xc0.y = 1.0f;
    self->field_0xc0.z = 0.0f;
    self->field_0xcc.x = 1.0f;
    self->field_0xcc.y = 0.0f;
    self->field_0xcc.z = 0.0f;
    self->field_0xd8 = 0.0f;
    self->field_0xdc = 0.0f;
    self->field_0xe0 = 1.0f;
    for (f32& f : self->field_0xe4)
        f = 0.0f;
    self->field_0x11c = 0;
    self->field_0x120 = 1.0f;
    self->field_0x124 = 0.0f;
    fn_710016931c(self->field_0x128);
    fn_71001695ec(self->field_0x14c);
    fn_710016947c(&self->field_0x15c);
    self->cull = nullptr;
    for (UnkViewPlane& p : self->planes) {
        p.normal.x = 0.0f;
        p.normal.y = 0.0f;
        p.normal.z = 0.0f;
    }
    self->field_0x27c = 0;
    self->field_0x27e = 0;
    self->sinHalfFov = 0.0f;
    self->cosHalfFov = 0.0f;
    self->invCosHalfFov = 0.0f;
    self->cosHalfFovSq = 0.0f;
    for (base::math::Vector3& corner : self->field_0x280) {
        corner.x = 0.0f;
        corner.y = 0.0f;
        corner.z = 0.0f;
    }
    for (base::math::Vector3& corner : self->field_0x2b0) {
        corner.x = 0.0f;
        corner.y = 0.0f;
        corner.z = 0.0f;
    }
    self->field_0x2e0 = true;
    for (UnkViewBox& b : self->boxes) {
        UnkPoolBox* box = &b.box;
        {
            base::math::Vector3 min(0.0f, 0.0f, 0.0f);
            base::math::Vector3 max(0.0f, 0.0f, 0.0f);
            fn_7100215dcc(box, &min, &max);
        }
        *reinterpret_cast<const char**>(box) = g_unk_7101a20090 + 0x10;
        base::math::Vector3 min = box->GetMin();
        base::math::Vector3 max = box->GetMax();
        b.cellMin[0] = (s32)(min.x * 10.0f);
        b.cellMin[1] = (s32)(min.y * 10.0f);
        b.cellMin[2] = (s32)(min.z * 10.0f);
        b.cellMax[0] = (s32)(max.x * 10.0f);
        b.cellMax[1] = (s32)(max.y * 10.0f);
        b.cellMax[2] = (s32)(max.z * 10.0f);
    }
    self->field_0x0 = 8;
    self->field_0x4 = 1;
    f32 half = (f32)(self->fov * 3.141592653589793 / 180.0) * 0.5f;
    self->field_0x10 = self;
    self->sinHalfFov = sinf(half);
    f32 c = cosf(half);
    self->cosHalfFov = c;
    self->cosHalfFovSq = c * c;
    self->invCosHalfFov = 1.0f / c;
    self->width = 1280;
    self->height = 720;
    self->tanHalfFov = self->invCosHalfFov * self->sinHalfFov;
}

// Replaces the view's cull object with a new one, entered in the registry.
void fn_71001b7a60(UnkCullView* self) {
    if (self->cull) {
        fn_710019e100(static_cast<UnkKeyOwner*>(g_unk_716e34c2e0), (u64)self->cull);
        self->cull = nullptr;
    }
    auto* registry = static_cast<UnkCullRegistry*>(g_unk_716e34c2e0);
    auto* cull = static_cast<UnkCullObject*>(AllocateObject(0xb8, 0x34));
    fn_71001691ac(cull);
    if (cull)
        registry->objects.InsertChecked((u64)cull, (u64)cull);
    self->cull = reinterpret_cast<UnkObject196_b68a1*>(cull);
}

// ---- fn_71001ba864: aiming the view at a point ----

#include "game/UnkLookAtView.h"
#include "game/UnkXformNode.h"

// Aims the view at `pos`: the direction from the eye, its length (at least 1) and the target.
void fn_71001ba864(UnkXformTarget* target, const base::math::Vector3* pos) {
    auto* self = reinterpret_cast<UnkLookAtView*>(target);
    // With field_0x27e set and field_0x27c clear, the view keeps its aim.
    if (self->field_0x27e && !self->field_0x27c)
        return;
    f32 dx = pos->x - self->field_0xa8.x;
    f32 dy = pos->y - self->field_0xa8.y;
    f32 dz = pos->z - self->field_0xa8.z;
    self->dir.x = dx;
    self->dir.y = dy;
    self->dir.z = dz;
    f32 d = sqrtf(dx * dx + dy * dy + dz * dz);
    self->distance = fmaxf(d, 1.0f);
    f32 inv = 1.0f / (sqrtf(self->dir.x * self->dir.x + self->dir.y * self->dir.y + self->dir.z * self->dir.z) +
                      0.0001f);
    f32 x = self->dir.x * inv;
    f32 y = self->dir.y * inv;
    f32 z = inv * self->dir.z;
    self->dir.x = x;
    self->dir.y = y;
    self->dir.z = z;
    self->field_0xd8.x = pos->x;
    self->field_0xd8.y = pos->y;
    self->field_0xd8.z = pos->z;
    fn_71001b7eb4(self);
}

// ---- The frustum's update (fn_71001b83f8) ----
// The view's fields this update reads and writes: the eye at +0xa8, its forward axis and the two axes across
// it after that, the corners of the two cross-sections at +0x280 (the one at +0x8c's distance) and +0x2b0
// (+0x88's), and the orthographic size at +0x15c.

using base::math::Vector3;

// Rounded toward zero by floor or ceiling, as the original does.
inline s32 Quantise_l1b83f8(f32 v, f32 scale) {
    f32 x = v * scale;
    return (s32)(x > 0.0f ? floorf(x) : ceilf(x));
}

// The plane through p0, a and b (its normal cross(a - p0, b - p0), normalised).
inline void PlaneFrom_l1b83f8(UnkViewPlane* plane, const Vector3& p0, const Vector3& a, const Vector3& b) {
    plane->normal = Cross(a - p0, b - p0);
    plane->normal = Normalized(plane->normal);
    plane->d = -Dot(plane->normal, p0);
}

// Empties `box`: its minimum above every point, its maximum below.
inline void ResetBox_l1b83f8(UnkPoolBox* box) {
    Vector3 lo(__FLT_MAX__, __FLT_MAX__, __FLT_MAX__);
    Vector3 hi(-__FLT_MAX__, -__FLT_MAX__, -__FLT_MAX__);
    box->SetMin(&lo);
    box->SetMax(&hi);
}

// Extends `box` to hold `p`. The box's value wins a comparison with a NaN.
static inline void Extend(UnkPoolBox* box, const Vector3& p) {
    {
        Vector3 m;
        Vector3 cur = box->GetMin();
        m.x = cur.x < p.x ? cur.x : p.x;
        m.y = cur.y < p.y ? cur.y : p.y;
        m.z = cur.z < p.z ? cur.z : p.z;
        box->SetMin(&m);
    }
    {
        Vector3 m;
        Vector3 cur = box->GetMax();
        m.x = cur.x > p.x ? cur.x : p.x;
        m.y = cur.y > p.y ? cur.y : p.y;
        m.z = cur.z > p.z ? cur.z : p.z;
        box->SetMax(&m);
    }
}

// Rebuilds the frustum from the view: the two cross-sections' corners (perspective, from the
// distances at +0x88 and +0x8c and the half-size factors at +0x78/+0x7c; orthographic when the cull
// object's flag at +0xb0 is set, from the size at +0x15c), the six planes and their quantised copies,
// then the nine boxes, each bounding a ninth of the frustum along its depth. Both branches hold the whole
// of it, as the original's do.
void fn_71001b83f8(UnkCullView* self) {
    Vector3* far = self->field_0x280;
    Vector3* near = self->field_0x2b0;
    f32 near_d = self->field_0x88;
    if (self->cull->field_0xb0) {
        Vector3 center = self->field_0xa8 + self->field_0xb4 * near_d;
        Vector3 right = self->field_0xcc * self->field_0x15c * 0.5f;
        Vector3 up = self->field_0xc0 * self->field_0x160 * 0.5f;
        near[0] = center + up - right;
        near[1] = center + up + right;
        near[2] = center - up - right;
        near[3] = center - up + right;
        f32 far_d = self->field_0x8c;
        Vector3 far_center = self->field_0xa8 + self->field_0xb4 * far_d;
        far[0] = far_center + up - right;
        far[1] = far_center + up + right;
        far[2] = far_center - up - right;
        far[3] = far_center - up + right;

        PlaneFrom_l1b83f8(&self->planes[0], far[0], near[1], near[0]);
        PlaneFrom_l1b83f8(&self->planes[1], far[2], near[2], near[3]);
        PlaneFrom_l1b83f8(&self->planes[2], far[2], near[0], near[2]);
        PlaneFrom_l1b83f8(&self->planes[3], far[1], near[3], near[1]);
        PlaneFrom_l1b83f8(&self->planes[4], near[0], near[1], near[3]);
        PlaneFrom_l1b83f8(&self->planes[5], far[1], far[0], far[2]);
        for (u32 i = 0; i < 6; ++i) {
            self->field_0x1d8[i].x = Quantise_l1b83f8(self->planes[i].normal.x, 1000.0f);
            self->field_0x1d8[i].y = Quantise_l1b83f8(self->planes[i].normal.y, 1000.0f);
            self->field_0x1d8[i].z = Quantise_l1b83f8(self->planes[i].normal.z, 1000.0f);
            self->field_0x1d8[i].d = Quantise_l1b83f8(self->planes[i].d, 10000.0f);
        }

        // The frustum's four edges, from the far corners to the near ones, cut into nine slabs.
        Vector3 step0 = (near[0] - far[0]) * 0.11111111f;
        Vector3 step1 = (near[1] - far[1]) * 0.11111111f;
        Vector3 step2 = (near[2] - far[2]) * 0.11111111f;
        Vector3 step3 = (near[3] - far[3]) * 0.11111111f;
        for (u32 i = 0; i < 9; ++i) {
            UnkPoolBox* box = &self->boxes[i].box;
            Vector3 points[8] = {
                far[0] + step0 * (f32)i,       far[2] + step2 * (f32)i,       far[1] + step1 * (f32)i,
                far[3] + step3 * (f32)i,       far[0] + step0 * (f32)(i + 1), far[2] + step2 * (f32)(i + 1),
                far[1] + step1 * (f32)(i + 1), far[3] + step3 * (f32)(i + 1),
            };
            ResetBox_l1b83f8(box);
            for (u32 k = 0; k < 8; ++k)
                Extend(box, points[k]);
        }
    } else {
        f32 near_w = near_d * self->field_0x7c;
        f32 near_h = near_d * self->field_0x78;
        Vector3 center = self->field_0xa8 + self->field_0xb4 * near_d;
        Vector3 right = self->field_0xcc * near_w;
        Vector3 up = self->field_0xc0 * near_h;
        near[0] = center + up - right;
        near[1] = center + up + right;
        near[2] = center - up - right;
        near[3] = center - up + right;
        f32 far_d = self->field_0x8c;
        f32 far_w = far_d * self->field_0x7c;
        f32 far_h = far_d * self->field_0x78;
        Vector3 far_center = self->field_0xa8 + self->field_0xb4 * far_d;
        Vector3 far_right = self->field_0xcc * far_w;
        Vector3 far_up = self->field_0xc0 * far_h;
        far[0] = far_center + far_up - far_right;
        far[1] = far_center + far_up + far_right;
        far[2] = far_center - far_up - far_right;
        far[3] = far_center - far_up + far_right;

        PlaneFrom_l1b83f8(&self->planes[0], far[0], near[1], near[0]);
        PlaneFrom_l1b83f8(&self->planes[1], far[2], near[2], near[3]);
        PlaneFrom_l1b83f8(&self->planes[2], far[2], near[0], near[2]);
        PlaneFrom_l1b83f8(&self->planes[3], far[1], near[3], near[1]);
        PlaneFrom_l1b83f8(&self->planes[4], near[0], near[1], near[3]);
        PlaneFrom_l1b83f8(&self->planes[5], far[1], far[0], far[2]);
        for (u32 i = 0; i < 6; ++i) {
            self->field_0x1d8[i].x = Quantise_l1b83f8(self->planes[i].normal.x, 1000.0f);
            self->field_0x1d8[i].y = Quantise_l1b83f8(self->planes[i].normal.y, 1000.0f);
            self->field_0x1d8[i].z = Quantise_l1b83f8(self->planes[i].normal.z, 1000.0f);
            self->field_0x1d8[i].d = Quantise_l1b83f8(self->planes[i].d, 10000.0f);
        }

        Vector3 step0 = (near[0] - far[0]) * 0.11111111f;
        Vector3 step1 = (near[1] - far[1]) * 0.11111111f;
        Vector3 step2 = (near[2] - far[2]) * 0.11111111f;
        Vector3 step3 = (near[3] - far[3]) * 0.11111111f;
        for (u32 i = 0; i < 9; ++i) {
            UnkPoolBox* box = &self->boxes[i].box;
            Vector3 points[8] = {
                far[0] + step0 * (f32)i,       far[2] + step2 * (f32)i,       far[1] + step1 * (f32)i,
                far[3] + step3 * (f32)i,       far[0] + step0 * (f32)(i + 1), far[2] + step2 * (f32)(i + 1),
                far[1] + step1 * (f32)(i + 1), far[3] + step3 * (f32)(i + 1),
            };
            ResetBox_l1b83f8(box);
            for (u32 k = 0; k < 8; ++k)
                Extend(box, points[k]);
        }
    }
}
