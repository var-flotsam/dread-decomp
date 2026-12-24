// Unit 300: fits a sphere around a bounded object's box: centres it on the object and
// widens it to take in all eight corners of the box.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/Vector3.h"
#include "game/UnkBounded.h"
#include "game/UnkSphere.h"

// A bounded object that also reports its centre (the slot after GetMax).
struct UnkBoundedCentred : UnkBounded {
    virtual base::math::Vector3 GetCenter();
};

void fn_7100211c44(UnkBoundedCentred* bounded, UnkSphere* sphere) {
    using base::math::Vector3;
    if (sphere == nullptr) {
        return;
    }
    {
        Vector3 center = bounded->GetCenter();
        fn_7100216978(sphere, &center);
    }

    {
        Vector3 lo = bounded->GetMin();
        Vector3 hi = bounded->GetMax();
        Vector3 corner(lo.x, lo.y, lo.z);
        fn_71002169e0(sphere, &corner);
    }
    {
        Vector3 lo = bounded->GetMin();
        Vector3 hi = bounded->GetMax();
        Vector3 corner(hi.x, lo.y, lo.z);
        fn_71002169e0(sphere, &corner);
    }
    {
        Vector3 lo = bounded->GetMin();
        Vector3 hi = bounded->GetMax();
        Vector3 corner(lo.x, hi.y, lo.z);
        fn_71002169e0(sphere, &corner);
    }
    {
        Vector3 lo = bounded->GetMin();
        Vector3 hi = bounded->GetMax();
        Vector3 corner(hi.x, hi.y, lo.z);
        fn_71002169e0(sphere, &corner);
    }
    {
        Vector3 lo = bounded->GetMin();
        Vector3 hi = bounded->GetMax();
        Vector3 corner(lo.x, lo.y, hi.z);
        fn_71002169e0(sphere, &corner);
    }
    {
        Vector3 lo = bounded->GetMin();
        Vector3 hi = bounded->GetMax();
        Vector3 corner(hi.x, lo.y, hi.z);
        fn_71002169e0(sphere, &corner);
    }
    {
        Vector3 lo = bounded->GetMin();
        Vector3 hi = bounded->GetMax();
        Vector3 corner(lo.x, hi.y, hi.z);
        fn_71002169e0(sphere, &corner);
    }
    {
        Vector3 lo = bounded->GetMin();
        Vector3 hi = bounded->GetMax();
        Vector3 corner(hi.x, hi.y, hi.z);
        fn_71002169e0(sphere, &corner);
    }
}
