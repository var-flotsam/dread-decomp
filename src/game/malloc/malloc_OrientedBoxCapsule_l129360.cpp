// Unit 110 (2D geometry): an oriented box against an upright capsule: every side of the box against it,
// and with `inside` a single point when one of the two holds the other's centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/COBox2D.h"
#include "engine/UnkCapsule2D.h"
#include "game/UnkContactList.h"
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

static inline const CVector2D& AsVector(const UnkVec2Result& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

static inline bool Crosses(const UnkSegment2D& side, const UnkCapsule2D* capsule, UnkShapeContactList<2>* crossed) {
    return fn_7100129910(&side, reinterpret_cast<const UnkShape8Geometry*>(capsule),
                         reinterpret_cast<UnkContactBuffer<4>*>(crossed), false);
}

bool fn_7100129360(const UnkPlacement2D* a, const void* b, UnkContactBuffer<8>* out, bool inside) {
    const COBox2D* box = reinterpret_cast<const COBox2D*>(a);
    const UnkCapsule2D* capsule = static_cast<const UnkCapsule2D*>(b);
    UnkShapeContactList<8>* contacts = reinterpret_cast<UnkShapeContactList<8>*>(out);
    UnkShapeContactList<2> crossed;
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
