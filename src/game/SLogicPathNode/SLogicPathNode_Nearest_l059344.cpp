// SLogicPathNode unit (2657): the nearest point to p on one point list: the segment it lies on, the
// parameter along that segment and (optionally) the distance. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector3D;

struct UnkPathBox {
    CVector3D min;
    CVector3D max;

    void Reset() {
        min.x = 3.4028235e38f;
        min.y = 3.4028235e38f;
        min.z = 3.4028235e38f;
        max.x = -3.4028235e38f;
        max.y = -3.4028235e38f;
        max.z = -3.4028235e38f;
    }
    static CVector3D Min(const CVector3D& a, const CVector3D& b) {
        return {a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z};
    }
    static CVector3D Max(const CVector3D& a, const CVector3D& b) {
        return {a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z};
    }
    void Add(const CVector3D& lo, const CVector3D& hi) {
        min = Min(min, lo);
        max = Max(max, hi);
    }
};

// A point of a list: polymorphic, 0x20 bytes.
struct UnkPathNodePoint {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* GetPos();
    u8 pad_0x8[0x18];
};

// A list of points with cached bounds (slot 7 returns them).
struct UnkPathPoints {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual const UnkPathBox* GetBounds();
    base::global::CRntVector<UnkPathNodePoint> points;
    bool dirty;  // 0x30
    UnkPathBox bounds;  // 0x34
};
static_assert(sizeof(UnkPathPoints) == 0x50, "UnkPathPoints layout");

struct UnkVec3_71001262e0;

// Squared distance from p to the segment a-b; closest point and parameter are optional.
f32 fn_7100076640(const UnkVec3_71001262e0* a, const UnkVec3_71001262e0* b, const UnkVec3_71001262e0* p,
                  UnkVec3_71001262e0* closest, f32* t);

void fn_7101059344(UnkPathPoints* self, const CVector3D* p, s32* segment, f32* t, f32* distance) {
    *segment = -1;
    *t = 0.0f;
    s32 last = self->points.count - 1;
    f32 best = 3.4028235e38f;
    for (s32 i = 0; i < last; ++i) {
        const CVector3D* a = self->points.data[i].GetPos();
        const CVector3D* b = self->points.data[i + 1].GetPos();
        CVector3D closest;
        closest.x = 0.0f;
        closest.y = 0.0f;
        closest.z = 0.0f;
        f32 d = fn_7100076640((const UnkVec3_71001262e0*)a, (const UnkVec3_71001262e0*)b,
                              (const UnkVec3_71001262e0*)p, (UnkVec3_71001262e0*)&closest, nullptr);
        if (d < best) {
            *segment = i;
            best = d;
            f32 length = Distance(*b, *a);
            *t = length > 1.1920929e-7f ? Distance(closest, *a) / length : 0.0f;
        }
    }
    if (distance)
        *distance = best;
}
