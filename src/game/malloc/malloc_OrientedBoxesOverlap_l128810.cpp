// Unit 110 (2D geometry): two oriented boxes: every side of the second against the first, and with `inside` a
// single point when one box holds the other's centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/COBox2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::spatial::COBox2D;

struct UnkPlacement2D;

// The oriented box's corner by index, and whether a point lies inside it.
UnkVec2Result fn_7100110420(const COBox2D* self, u32 index);
bool fn_7100110794(const COBox2D* self, const CVector2D& point);

// One contact point: the position, the normal of each shape and which of them are set.
struct UnkContactPoint_l128810 {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    f32 param;
    u32 flags;

    UnkContactPoint_l128810() {}
    UnkContactPoint_l128810& operator=(const UnkContactPoint_l128810& o) {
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
struct UnkContactList_l128810 {
    u32 count;
    u8 storage[N * sizeof(UnkContactPoint_l128810)];

    UnkContactPoint_l128810* Begin() { return reinterpret_cast<UnkContactPoint_l128810*>(storage); }

    // The point at `index`; the points up to it are zeroed and counted when it lies past the count.
    UnkContactPoint_l128810& At(u32 index) {
        u32 size = index + 1;
        if (count < size) {
            __builtin_memset(&storage[count * sizeof(UnkContactPoint_l128810)], 0, (u64)(size - count) * sizeof(UnkContactPoint_l128810));
            count = size;
        }
        return Begin()[index];
    }

    // Counts a first point, zeroed.
    void AddFirst() {
        UnkContactPoint_l128810* first = Begin();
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

static inline bool Crosses(const COBox2D* box, const UnkSegment2D& side, UnkContactList_l128810<2>* crossed) {
    return fn_7100127bb0(reinterpret_cast<const UnkOrientedBox2D*>(box), &side,
                         reinterpret_cast<UnkContactList2D*>(crossed), false);
}

bool fn_7100128810(const UnkPlacement2D* a, const UnkPlacement2D* b, UnkContactBuffer<8>* out, bool inside) {
    const COBox2D* first = reinterpret_cast<const COBox2D*>(a);
    const COBox2D* second = reinterpret_cast<const COBox2D*>(b);
    UnkContactList_l128810<8>* contacts = reinterpret_cast<UnkContactList_l128810<8>*>(out);
    UnkContactList_l128810<2> crossed;
    bool hit = false;
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(second, 0)), AsVector(fn_7100110420(second, 1)));
        if (Crosses(first, side, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(second, 1)), AsVector(fn_7100110420(second, 2)));
        if (Crosses(first, side, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(second, 2)), AsVector(fn_7100110420(second, 3)));
        if (Crosses(first, side, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(second, 3)), AsVector(fn_7100110420(second, 0)));
        if (Crosses(first, side, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }

    // No side crosses the first box: either one may still hold the other.
    if (contacts->count == 0 && inside) {
        if (fn_7100110794(first, second->center)) {
            if (contacts->count == 0)
                contacts->AddFirst();
            contacts->Begin()->SetPoint(CVector3D{second->center.x, second->center.y, 0.0f});
        } else if (fn_7100110794(second, first->center)) {
            if (contacts->count == 0)
                contacts->AddFirst();
            contacts->Begin()->SetPoint(CVector3D{first->center.x, first->center.y, 0.0f});
        }
        hit = contacts->count != 0;
    }
    return hit;
}
