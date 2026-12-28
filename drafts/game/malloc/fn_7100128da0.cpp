// malloc unit: a circle against an oriented box. Tests the circle against each of the box's four sides
// and merges the contacts into the caller's list; with none and `flag` set, gives a contact at the
// box's centre or the circle's centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "base/spatial/COBox2D.h"
#include "game/UnkCircle2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkTU107.h"
#include "game/malloc.h"
#include "types.h"

#include <string.h>

using base::math::CVector2D;
using base::math::CVector3D;
using base::spatial::COBox2D;

// A list of contacts, filled by the tests that can report several.
struct UnkContactList2D {
    u32 count;
    UnkContact2D items[1];  // the real capacity is unknown

    u32 Add() {
        u32 i = count;
        if (i != 0xFFFFFFFF) {
            items[i] = UnkContact2D();
            count = i + 1;
        }
        return i;
    }
};

template <u32 N>
struct UnkContactArray2D {
    u32 count;
    UnkContact2D items[N];
};

UnkVec2Result fn_7100110420(const COBox2D* self, u32 index);
bool fn_7100110794(const COBox2D* self, const CVector2D& point);
bool fn_71001271d0(const void* b, const UnkCircle2D* a, UnkContactBuffer<2>* out, bool flag);

static inline void UnkCopyContact(UnkContact2D* dst, const UnkContact2D& src) {
    dst->point.x = src.point.x;
    dst->point.y = src.point.y;
    dst->point.z = src.point.z;
    dst->normal_a.x = src.normal_a.x;
    dst->normal_a.y = src.normal_a.y;
    dst->normal_a.z = src.normal_a.z;
    dst->normal_b.x = src.normal_b.x;
    dst->normal_b.y = src.normal_b.y;
    dst->normal_b.z = src.normal_b.z;
    dst->param = src.param;
    dst->flags = src.flags;
}

// A segment between two corners of the box (the corners are read in place as 2D points).
static inline UnkSegment2D BoxSide(const COBox2D* box, u32 from, u32 to) {
    UnkVec2Result a = fn_7100110420(box, from);
    UnkVec2Result b = fn_7100110420(box, to);
    return UnkSegment2D(reinterpret_cast<const CVector2D&>(a), reinterpret_cast<const CVector2D&>(b));
}

static inline void UnkMergeAll(UnkContactList2D* out, const UnkContactArray2D<2>& list) {
    for (u32 i = 0; i < list.count; ++i)
        UnkCopyContact(&out->items[out->Add()], list.items[i]);
}

bool fn_7100128da0(const COBox2D* box, const UnkCircle2D* circle, UnkContactBuffer<4>* buffer, bool flag) {
    UnkContactList2D* out = reinterpret_cast<UnkContactList2D*>(buffer);
    UnkContactArray2D<2> list;
    bool hit = false;
    list.count = 0;
    {
        UnkSegment2D side = BoxSide(box, 0, 1);
        if (fn_71001271d0(&side, circle, reinterpret_cast<UnkContactBuffer<2>*>(&list), false)) {
            hit = true;
            UnkMergeAll(out, list);
        }
    }
    list.count = 0;
    {
        UnkSegment2D side = BoxSide(box, 1, 2);
        if (fn_71001271d0(&side, circle, reinterpret_cast<UnkContactBuffer<2>*>(&list), false)) {
            hit = true;
            UnkMergeAll(out, list);
        }
    }
    list.count = 0;
    {
        UnkSegment2D side = BoxSide(box, 2, 3);
        if (fn_71001271d0(&side, circle, reinterpret_cast<UnkContactBuffer<2>*>(&list), false)) {
            hit = true;
            UnkMergeAll(out, list);
        }
    }
    list.count = 0;
    {
        UnkSegment2D side = BoxSide(box, 3, 0);
        if (fn_71001271d0(&side, circle, reinterpret_cast<UnkContactBuffer<2>*>(&list), false)) {
            hit = true;
            UnkMergeAll(out, list);
        }
    }
    if (out->count != 0 || !flag)
        return hit;
    if (fn_710010f838(reinterpret_cast<const UnkCircle2D*>(circle), reinterpret_cast<const UnkCapsule2D*>(box), 0.0f)) {
        if (out->count == 0)
            out->Add();
        out->items[0].SetPoint(CVector3D{box->center.x, box->center.y, 0.0f});
    } else {
        if (!fn_7100110794(box, *reinterpret_cast<const CVector2D*>(circle)))
            return out->count != 0;
        if (out->count == 0)
            out->Add();
        out->items[0].SetPoint(CVector3D{circle->x, circle->y, 0.0f});
    }
    return out->count != 0;
}
