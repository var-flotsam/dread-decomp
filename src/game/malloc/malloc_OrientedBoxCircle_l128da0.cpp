// Unit 110 (2D geometry): an oriented box against a circle: every side of the box against it,
// and with `inside` a single point when one of the two holds the other's centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/COBox2D.h"
#include "game/UnkCircle2D.h"
#include "game/UnkContactList.h"
#include "game/UnkTU107.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::spatial::COBox2D;

struct UnkPlacement2D;
template <u32 N>
struct UnkContactBuffer;

// A segment against a circle.
bool fn_71001271d0(const void* b, const UnkCircle2D* a, UnkContactBuffer<2>* out, bool flag);

// The oriented box's corner by index, and whether a point lies inside it.
UnkVec2Result fn_7100110420(const COBox2D* self, u32 index);
bool fn_7100110794(const COBox2D* self, const CVector2D& point);

static inline const CVector2D& AsVector(const UnkVec2Result& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

static inline const CVector2D& Center(const UnkCircle2D& circle) {
    return reinterpret_cast<const CVector2D&>(circle);
}

// Whether the circle holds the point.
static inline bool Contains(const UnkCircle2D& circle, const CVector2D& point) {
    return fn_710010f838(&circle, reinterpret_cast<const UnkCapsule2D*>(&point), 0.0f);
}

static inline bool Crosses(const UnkSegment2D& side, const UnkCircle2D& circle, UnkShapeContactList<2>* crossed) {
    return fn_71001271d0(&side, &circle, reinterpret_cast<UnkContactBuffer<2>*>(crossed), false);
}

bool fn_7100128da0(const UnkPlacement2D* a, const UnkCircle2D& circle, UnkContactBuffer<8>* out, bool inside) {
    const COBox2D* box = reinterpret_cast<const COBox2D*>(a);
    UnkShapeContactList<8>* contacts = reinterpret_cast<UnkShapeContactList<8>*>(out);
    UnkShapeContactList<2> crossed;
    bool hit = false;
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(box, 0)), AsVector(fn_7100110420(box, 1)));
        if (Crosses(side, circle, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(box, 1)), AsVector(fn_7100110420(box, 2)));
        if (Crosses(side, circle, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(box, 2)), AsVector(fn_7100110420(box, 3)));
        if (Crosses(side, circle, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }
    crossed.count = 0;
    {
        UnkSegment2D side(AsVector(fn_7100110420(box, 3)), AsVector(fn_7100110420(box, 0)));
        if (Crosses(side, circle, &crossed)) {
            for (u64 i = 0; i < crossed.count;)
                contacts->At(contacts->count) = crossed.Begin()[i++];
            hit = true;
        }
    }

    // No side crosses the circle: either one may still hold the other.
    if (contacts->count == 0 && inside) {
        if (Contains(circle, box->center)) {
            if (contacts->count == 0)
                contacts->AddFirst();
            contacts->Begin()->SetPoint(CVector3D{box->center.x, box->center.y, 0.0f});
        } else if (fn_7100110794(box, Center(circle))) {
            if (contacts->count == 0)
                contacts->AddFirst();
            contacts->Begin()->SetPoint(CVector3D{circle.x, circle.y, 0.0f});
        }
        hit = contacts->count != 0;
    }
    return hit;
}
