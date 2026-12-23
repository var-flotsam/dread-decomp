// CAbilityShinespark's unit: on a contact steep enough against the ability's direction, finds where the
// move crosses the contact polygon's edge and stops the movement when that point is off by more than the
// tolerance. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkPool_0x48.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A probe's result point; copied through a user copy constructor, so it comes back in memory.
struct UnkProbePoint_l9e6684 {
    f32 x;
    f32 y;
    UnkProbePoint_l9e6684(const UnkProbePoint_l9e6684& o) : x(o.x), y(o.y) {}
};

struct UnkEdgePoint_l32e678 {
    CVector2D pos;
    f32 field_0x8;
};

struct UnkPolygon_l32e678 {
    UnkEdgePoint_l32e678* points;
    u32 count;
};

struct UnkPolygons_l32e678 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetType();
    u8 pad_0x8[0xa0];
    UnkPool_0x48 pool;  // 0xa8
};

struct UnkShape_l32e678 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const base::math::Matrix44* GetTransform();
    u8 pad_0x8[0x150];
    UnkPolygons_l32e678* polygons;  // 0x158
};

struct UnkContactOwner_l32e678 {
    u8 pad_0x0[0x10];
    UnkShape_l32e678* shape;
};

// The contact: its owner, the polygon and edge it is on, where it is and the surface normal.
struct UnkContact_l32e678 {
    UnkContactOwner_l32e678* owner;
    u8 pad_0x8[0x8];
    u32 polygon;     // 0x10; the low half is the edge
    CVector3D pos;   // 0x14
    u8 pad_0x20[0xc];
    CVector3D normal;  // 0x2c
};

struct UnkShinespark_l32e678 {
    u8 pad_0x0[0x3ac];
    CVector3D pos;  // 0x3ac
};

struct UnkShinesparkMove_l32e678 {
    u8 pad_0x0[0x14];
    CVector3D velocity;  // 0x14
};

// A 3D point's x and y, as a temporary.
struct UnkPlanePoint_l32e678 : CVector2D {
    explicit UnkPlanePoint_l32e678(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline base::math::Vector3 Translation(const base::math::Matrix44& m) {
    return base::math::Vector3(m.m[3], m.m[7], m.m[11]);
}

inline bool IsNear_l32e678(const CVector2D& a, const CVector2D& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710032e678(void* owner, UnkShinesparkMotion* motion, UnkShinesparkInput* input, const void* table,
                   f32 target, f32 height, f32 rate) {
    UnkShinespark_l32e678* self = static_cast<UnkShinespark_l32e678*>(owner);
    UnkShinesparkMove_l32e678* move = reinterpret_cast<UnkShinesparkMove_l32e678*>(motion);
    const UnkContact_l32e678* contact = reinterpret_cast<const UnkContact_l32e678*>(input);
    const CVector2D* dir = static_cast<const CVector2D*>(table);

    // The direction's side vector.
    const CVector3D up = {0.0f, 0.0f, 1.0f};
    const CVector3D cross = Cross(self->pos, up);
    const f32 inv = 1.0f / (sqrtf(cross.z * cross.z + (cross.x * cross.x + cross.y * cross.y)) + 0.0001f);
    const CVector3D side = cross * inv;
    f32 angle = acosf(fabsf(Dot(contact->normal, side)));
    if (!(angle >= rate))
        return;

    UnkPolygons_l32e678* polygons = contact->owner->shape->polygons;
    if (!polygons || polygons->GetType() != 16)
        return;
    UnkPolygon_l32e678* polygon =
        reinterpret_cast<UnkPolygon_l32e678*>(ResolveHandleToPoolSlot(&polygons->pool, contact->polygon));
    u16 edge = static_cast<u16>(contact->polygon);
    UnkEdgePoint_l32e678* points = polygon->points;
    UnkSegment2D segment(points[edge].pos,
                         polygon->count - 1 == edge ? points[0].pos : points[static_cast<u32>(edge + 1)].pos);
    if (IsNear_l32e678(UnkPlanePoint_l32e678(contact->pos), segment.start) ||
        IsNear_l32e678(UnkPlanePoint_l32e678(contact->pos), segment.end))
        return;

    UnkProbePoint_l9e6684 hit = fn_71001182bc(
        reinterpret_cast<UnkStruct_0x48*>(polygon), 0.001f, UnkPlanePoint_l32e678(contact->pos),
        UnkPlanePoint_l32e678(self->pos),
        BuildTranslationMatrixFromVec3(Translation(*contact->owner->shape->GetTransform())));
    if (fabsf(hit.x * dir->x + hit.y * dir->y - target) > height) {
        move->velocity.x = 0.0f;
        move->velocity.y = 0.0f;
        move->velocity.z = 0.0f;
    }
}
