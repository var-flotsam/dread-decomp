// Unit 110 (2D geometry): two oriented boxes: every side of the second against the first, and with `inside` a
// single point when one box holds the other's centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/COBox2D.h"
#include "game/UnkContactList.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::spatial::COBox2D;

struct UnkPlacement2D;

// The oriented box's corner by index, and whether a point lies inside it.
UnkVec2Result fn_7100110420(const COBox2D* self, u32 index);
bool fn_7100110794(const COBox2D* self, const CVector2D& point);

static inline const CVector2D& AsVector(const UnkVec2Result& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

static inline bool Crosses(const COBox2D* box, const UnkSegment2D& side, UnkShapeContactList<2>* crossed) {
    return fn_7100127bb0(reinterpret_cast<const UnkOrientedBox2D*>(box), &side,
                         reinterpret_cast<UnkContactList2D*>(crossed), false);
}

bool fn_7100128810(const UnkPlacement2D* a, const UnkPlacement2D* b, UnkContactBuffer<8>* out, bool inside) {
    const COBox2D* first = reinterpret_cast<const COBox2D*>(a);
    const COBox2D* second = reinterpret_cast<const COBox2D*>(b);
    UnkShapeContactList<8>* contacts = reinterpret_cast<UnkShapeContactList<8>*>(out);
    UnkShapeContactList<2> crossed;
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
