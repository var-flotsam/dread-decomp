// Unit 110 (2D geometry): an oriented box against an aligned one: every side of the first against the second,
// and with `inside` a single point when one box holds the other.
#include <new>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/COBox2D.h"
#include "game/UnkBox2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::spatial::COBox2D;

struct UnkPlacement2D;
template <u32 N>
struct UnkContactBuffer;

bool fn_7100128510(const UnkBox2D* a, const UnkSegment2D* b, UnkContactBuffer<2>* out, bool flag);
// The oriented box's corner by index, and whether a point lies inside it.
UnkVec2Result fn_7100110420(const COBox2D* self, u32 index);
bool fn_7100110794(const COBox2D* self, const CVector2D& point);

// One contact point: the position, the normal of each shape and which of them are set.
struct UnkContactPoint_l127fc0 {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    f32 param;
    u32 flags;

    UnkContactPoint_l127fc0() {}
    UnkContactPoint_l127fc0(const UnkContactPoint_l127fc0& o)
        : point{o.point.x, o.point.y, o.point.z},
          normal_a{o.normal_a.x, o.normal_a.y, o.normal_a.z},
          normal_b{o.normal_b.x, o.normal_b.y, o.normal_b.z},
          param(o.param),
          flags(o.flags) {}

    void SetPoint(f32 x, f32 y) {
        point.x = x;
        point.y = y;
        point.z = 0.0f;
        flags |= 8;
    }

    void SwapNormals() {
        f32 x = normal_a.x, y = normal_a.y, z = normal_a.z;
        normal_a.x = normal_b.x;
        normal_a.y = normal_b.y;
        normal_a.z = normal_b.z;
        normal_b.x = x;
        normal_b.y = y;
        normal_b.z = z;
    }
};

// Up to N contact points, built in place.
template <u32 N>
struct UnkContactList_l127fc0 {
    u32 count;
    u8 storage[N * sizeof(UnkContactPoint_l127fc0)];

    UnkContactPoint_l127fc0* Begin() { return reinterpret_cast<UnkContactPoint_l127fc0*>(storage); }
    UnkContactPoint_l127fc0* End() { return Begin() + count; }
    UnkContactPoint_l127fc0& Back() { return *(End() - 1); }

    void PushBack(const UnkContactPoint_l127fc0& p) {
        new (End()) UnkContactPoint_l127fc0(p);
        count++;
    }

    // Adds a point as seen from the other shape.
    void PushSwapped(const UnkContactPoint_l127fc0& p) {
        PushBack(p);
        Back().SwapNormals();
    }

    // Counts a first point, zeroed.
    void AddFirst() {
        UnkContactPoint_l127fc0* first = Begin();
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

static inline bool Contains(const UnkBox2D* box, const CVector2D& p) {
    return p.x >= box->x0 && p.x <= box->x1 && p.y >= box->y0 && p.y <= box->y1;
}

static inline bool Crosses(const UnkBox2D* box, const UnkSegment2D& side, UnkContactList_l127fc0<2>* crossed) {
    return fn_7100128510(box, &side, reinterpret_cast<UnkContactBuffer<2>*>(crossed), false);
}

bool fn_7100127fc0(const UnkPlacement2D* a, const void* b, UnkContactBuffer<8>* out, bool inside) {
    const COBox2D* oriented = reinterpret_cast<const COBox2D*>(a);
    const UnkBox2D* box = static_cast<const UnkBox2D*>(b);
    UnkContactList_l127fc0<8>* contacts = reinterpret_cast<UnkContactList_l127fc0<8>*>(out);
    UnkContactList_l127fc0<2> crossed;
    bool hit = false;
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(oriented, 0)), AsVector(fn_7100110420(oriented, 1)));
        if (Crosses(box, side, &crossed)) {
            for (u64 i = 0; i < crossed.count; i++)
                contacts->PushSwapped(crossed.Begin()[i]);
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(oriented, 1)), AsVector(fn_7100110420(oriented, 2)));
        if (Crosses(box, side, &crossed)) {
            for (u64 i = 0; i < crossed.count; i++)
                contacts->PushSwapped(crossed.Begin()[i]);
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(oriented, 2)), AsVector(fn_7100110420(oriented, 3)));
        if (Crosses(box, side, &crossed)) {
            for (u64 i = 0; i < crossed.count; i++)
                contacts->PushSwapped(crossed.Begin()[i]);
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(oriented, 3)), AsVector(fn_7100110420(oriented, 0)));
        if (Crosses(box, side, &crossed)) {
            for (u64 i = 0; i < crossed.count; i++)
                contacts->PushSwapped(crossed.Begin()[i]);
            hit = true;
        }
    }

    // No side crosses the box: either one may still hold the other.
    if (contacts->count == 0 && inside) {
        if (Contains(box, oriented->center)) {
            if (contacts->count == 0)
                contacts->AddFirst();
            contacts->Begin()->SetPoint(oriented->center.x, oriented->center.y);
        } else if (fn_7100110794(oriented, CVector2D{box->x0, box->y0})) {
            if (contacts->count == 0)
                contacts->AddFirst();
            contacts->Begin()->SetPoint((box->x0 + box->x1) * 0.5f, (box->y0 + box->y1) * 0.5f);
        }
        hit = contacts->count != 0;
    }
    return hit;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
