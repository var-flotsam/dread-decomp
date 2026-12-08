// The camera rail's unit (SCameraRailNode): a rail holds an array of 0x58-byte polymorphic nodes
// whose vf_0x18 gives the node's position. fn_7100c03dd0 finds the rail segment closest to a point.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector3D;

extern "C" f32 sqrtf(f32);

struct UnkVec3_71001262e0;

// Squared distance from p to the segment a-b; closest point and parameter are optional.
f32 fn_7100076640(const UnkVec3_71001262e0* a, const UnkVec3_71001262e0* b, const UnkVec3_71001262e0* p,
                  UnkVec3_71001262e0* closest, f32* t);

struct UnkCameraRailNode {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* vf_0x18();  // the position
    u8 pad_0x8[0x50];
};
static_assert(sizeof(UnkCameraRailNode) == 0x58, "UnkCameraRailNode layout");

struct UnkCameraRail {
    void** vtable;
    base::global::CRntVector<UnkCameraRailNode> nodes;
};

// For the segment of the rail nearest to `point` (degenerate segments skipped): its first node's
// index, the fraction along it, the closest point on it and (optionally) its distance measure.
void fn_7100c03dd0(UnkCameraRail* self, const CVector3D* point, s32* outIndex, f32* outFraction,
                   CVector3D* outClosest, f32* outDistance) {
    *outIndex = -1;
    *outFraction = 0.0f;
    f32 best = 3.4028235e38f;
    s32 last = self->nodes.count - 1;
    for (s32 i = 0; i < last; ++i) {
        const CVector3D* a = self->nodes.data[i].vf_0x18();
        const CVector3D* b = self->nodes.data[i + 1].vf_0x18();
        const f32 eps = 1.1920929e-7f;
        if (__builtin_fabsf(a->x - b->x) < eps && __builtin_fabsf(a->y - b->y) < eps &&
            __builtin_fabsf(a->z - b->z) < eps)
            continue;
        CVector3D closest;
        closest.x = 0.0f;
        closest.y = 0.0f;
        closest.z = 0.0f;
        f32 dist = fn_7100076640((const UnkVec3_71001262e0*)a, (const UnkVec3_71001262e0*)b,
                                 (const UnkVec3_71001262e0*)point, (UnkVec3_71001262e0*)&closest, nullptr);
        if (dist < best) {
            *outIndex = i;
            outClosest->x = closest.x;
            outClosest->y = closest.y;
            outClosest->z = closest.z;
            f32 length = Distance(*b, *a);
            *outFraction = Distance(closest, *a) / length;
            best = dist;
        }
    }
    if (outDistance)
        *outDistance = best;
}
