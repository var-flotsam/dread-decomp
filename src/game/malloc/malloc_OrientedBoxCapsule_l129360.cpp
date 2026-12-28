// Unit 110 (2D geometry): an oriented box against an upright capsule: every side of the box against it,
// and with `inside` a single point when one of the two holds the other's centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/COBox2D.h"
#include "engine/UnkCapsule2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::spatial::COBox2D;

struct UnkPlacement2D;
struct UnkShape8Geometry;
template <u32 N>
struct UnkContactBuffer;

// A segment against a capsule, and whether a point lies inside one.
bool fn_7100129910(const void* b, const UnkShape8Geometry* a, UnkContactBuffer<4>* out, bool flag);
bool fn_710010f774(const UnkCapsule2D* capsule, const CVector2D* point);

// The oriented box's corner by index, and whether a point lies inside it.
UnkVec2Result fn_7100110420(const COBox2D* self, u32 index);
bool fn_7100110794(const COBox2D* self, const CVector2D& point);

// One contact point: the position, the normal of each shape and which of them are set.
struct UnkContactPoint_l129360 {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    f32 param;
    u32 flags;

    UnkContactPoint_l129360() {}
    UnkContactPoint_l129360& operator=(const UnkContactPoint_l129360& o) {
        point.x = o.point.x;
        point.y = o.point.y;
        point.z = o.point.z;
        normal_a.x = o.normal_a.x;
        normal_a.y = o.normal_a.y;
        normal_a.z = o.normal_a.z;
        normal_b.x = o.normal_b.x;
        normal_b.y = o.normal_b.y;
        normal_b.z = o.normal_b.z;
        param = o.param;
        flags = o.flags;
        return *this;
    }

    void SetPoint(const CVector3D& p) {
        point = p;
        flags |= 8;
    }
};

// Up to N contact points, built in place.
template <u32 N>
struct UnkContactList_l129360 {
    u32 count;
    u8 storage[N * sizeof(UnkContactPoint_l129360)];

    UnkContactPoint_l129360* Begin() { return reinterpret_cast<UnkContactPoint_l129360*>(storage); }

    // The point at `index`; the points up to it are zeroed and counted when it lies past the count.
    UnkContactPoint_l129360& At(u32 index) {
        u32 size = index + 1;
        if (count < size) {
            __builtin_memset(&storage[count * sizeof(UnkContactPoint_l129360)], 0, (u64)(size - count) * sizeof(UnkContactPoint_l129360));
            count = size;
        }
        return Begin()[index];
    }

    // Counts a first point, zeroed.
    void AddFirst() {
        UnkContactPoint_l129360* first = Begin();
        first->point = {};
        first->normal_a = {};
        first->normal_b = {};
        first->param = 0.0f;
        first->flags = 0;
        count = 1;
    }
};

static inline const CVector2D& AsVector(const UnkVec2Result& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

static inline bool Crosses(const UnkSegment2D& side, const UnkCapsule2D* capsule, UnkContactList_l129360<2>* crossed) {
    return fn_7100129910(&side, reinterpret_cast<const UnkShape8Geometry*>(capsule),
                         reinterpret_cast<UnkContactBuffer<4>*>(crossed), false);
}

bool fn_7100129360(const UnkPlacement2D* a, const void* b, UnkContactBuffer<8>* out, bool inside) {
    const COBox2D* box = reinterpret_cast<const COBox2D*>(a);
    const UnkCapsule2D* capsule = static_cast<const UnkCapsule2D*>(b);
    UnkContactList_l129360<8>* contacts = reinterpret_cast<UnkContactList_l129360<8>*>(out);
    UnkContactList_l129360<2> crossed;
    bool hit = false;
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(box, 0)), AsVector(fn_7100110420(box, 1)));
        if (Crosses(side, capsule, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(box, 1)), AsVector(fn_7100110420(box, 2)));
        if (Crosses(side, capsule, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(box, 2)), AsVector(fn_7100110420(box, 3)));
        if (Crosses(side, capsule, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(box, 3)), AsVector(fn_7100110420(box, 0)));
        if (Crosses(side, capsule, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }

    // No side crosses the capsule: either one may still hold the other.
    if (contacts->count == 0 && inside) {
        if (fn_710010f774(capsule, &box->center)) {
            if (contacts->count == 0)
                contacts->AddFirst();
            contacts->Begin()->SetPoint(CVector3D{box->center.x, box->center.y, 0.0f});
        } else if (fn_7100110794(box, AsVector(capsule->center))) {
            if (contacts->count == 0)
                contacts->AddFirst();
            contacts->Begin()->SetPoint(CVector3D{capsule->center.x, capsule->center.y, 0.0f});
        }
        hit = contacts->count != 0;
    }
    return hit;
}
