// Unit 110 (2D geometry): an aligned box against a circle: every side of the box against it, and with `inside`
// a single point when one of the two holds the other.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkCircle2D.h"
#include "game/UnkTU107.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A segment against a circle.
bool fn_71001271d0(const void* b, const UnkCircle2D* a, UnkContactBuffer<2>* out, bool flag);

// Whether an aligned box and a circle touch.
bool fn_710010d0e8(const UnkBox2D* box, const UnkCircle2D* circle);

// One contact point: the position, the normal of each shape and which of them are set.
struct UnkContactPoint_l126bf0 {
    CVector3D point;
    CVector3D normal_a;
    CVector3D normal_b;
    f32 param;
    u32 flags;

    UnkContactPoint_l126bf0() {}
    UnkContactPoint_l126bf0& operator=(const UnkContactPoint_l126bf0& o) {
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
struct UnkContactList_l126bf0 {
    u32 count;
    u8 storage[N * sizeof(UnkContactPoint_l126bf0)];

    UnkContactPoint_l126bf0* Begin() { return reinterpret_cast<UnkContactPoint_l126bf0*>(storage); }

    // The point at `index`; the points up to it are zeroed and counted when it lies past the count.
    UnkContactPoint_l126bf0& At(u32 index) {
        u32 size = index + 1;
        if (count < size) {
            __builtin_memset(&storage[count * sizeof(UnkContactPoint_l126bf0)], 0, (u64)(size - count) * sizeof(UnkContactPoint_l126bf0));
            count = size;
        }
        return Begin()[index];
    }

    // Counts a first point, zeroed.
    void AddFirst() {
        UnkContactPoint_l126bf0* first = Begin();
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

static inline bool Contains(const UnkBox2D* box, const UnkCircle2D* circle) {
    return circle->x >= box->x0 && circle->x <= box->x1 && circle->y >= box->y0 && circle->y <= box->y1;
}

// Whether the circle holds the point.
static inline bool Contains(const UnkCircle2D* circle, const CVector2D& point) {
    return fn_710010f838(circle, reinterpret_cast<const UnkCapsule2D*>(&point), 0.0f);
}

static inline bool Crosses(const UnkSegment2D& side, const UnkCircle2D* circle, UnkContactList_l126bf0<2>* crossed) {
    return fn_71001271d0(&side, circle, reinterpret_cast<UnkContactBuffer<2>*>(crossed), false);
}

bool fn_7100126bf0(const void* b, const UnkCircle2D* circle, UnkContactBuffer<8>* out, bool inside) {
    const UnkBox2D* box = static_cast<const UnkBox2D*>(b);
    UnkContactList_l126bf0<8>* contacts = reinterpret_cast<UnkContactList_l126bf0<8>*>(out);
    if (fn_710010d0e8(box, circle)) {
        UnkContactList_l126bf0<2> crossed;
        crossed.count = 0;
        {
            UnkSegment2D side(AsVector(box->Corner(0)), AsVector(box->Corner(1)));
            if (Crosses(side, circle, &crossed)) {
                for (u32 i = 0; i < crossed.count;)
                    contacts->At(contacts->count) = crossed.Begin()[i++];
            }
        }
        crossed.count = 0;
        {
            UnkSegment2D side(AsVector(box->Corner(1)), AsVector(box->Corner(2)));
            if (Crosses(side, circle, &crossed)) {
                for (u32 i = 0; i < crossed.count;)
                    contacts->At(contacts->count) = crossed.Begin()[i++];
            }
        }
        crossed.count = 0;
        {
            UnkSegment2D side(AsVector(box->Corner(2)), AsVector(box->Corner(3)));
            if (Crosses(side, circle, &crossed)) {
                for (u32 i = 0; i < crossed.count;)
                    contacts->At(contacts->count) = crossed.Begin()[i++];
            }
        }
        crossed.count = 0;
        {
            UnkSegment2D side(AsVector(box->Corner(3)), AsVector(box->Corner(0)));
            if (Crosses(side, circle, &crossed)) {
                for (u32 i = 0; i < crossed.count;)
                    contacts->At(contacts->count) = crossed.Begin()[i++];
            }
        }

        // The circle crosses no side: either one may still hold the other.
        if (contacts->count == 0 && inside) {
            if (Contains(box, circle)) {
                if (contacts->count == 0)
                    contacts->AddFirst();
                contacts->Begin()->SetPoint(CVector3D{circle->x, circle->y, 0.0f});
            } else {
                CVector2D corner = {box->x0, box->y0};
                if (Contains(circle, corner)) {
                    if (contacts->count == 0)
                        contacts->AddFirst();
                    contacts->Begin()->SetPoint(CVector3D{(box->x0 + box->x1) * 0.5f, (box->y0 + box->y1) * 0.5f, 0.0f});
                }
            }
        }
    }
    return contacts->count != 0;
}
