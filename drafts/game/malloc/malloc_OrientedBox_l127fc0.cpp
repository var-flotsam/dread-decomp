// malloc unit (tools/tu_map.py unit 110): an oriented box against an aligned box, side by side, and the
// fallback contact at a centre when no side hits. Names and layouts are placeholders.
#include "base/math/UnkSegment2D.h"
#include "base/spatial/COBox2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::spatial::COBox2D;

// The oriented box as src/game/UnkCollisionContacts.cpp names it.
struct UnkPlacement2D;

// Corner `index` of the box and whether a point lies inside it (src/base/spatial/COBox2D.cpp).
UnkVec2Result fn_7100110420(const COBox2D* self, u32 index);
bool fn_7100110794(const COBox2D* self, const CVector2D& point);
// An aligned box against a segment.
bool fn_7100128510(const UnkBox2D* a, const UnkSegment2D* b, UnkContactBuffer<2>* out, bool flag);

// A count and up to N contacts.
template <u32 N>
struct UnkContactArray {
    u32 count;
    UnkContact2D items[N];

    UnkContact2D& At(u32 index) {
        if (count <= index) {
            u32 n = index + 1;
            __builtin_memset(&items[count], 0, (u64)(n - count) * sizeof(UnkContact2D));
            count = n;
        }
        return items[index];
    }
    UnkContact2D& Last() {
        UnkContact2D* end = &items[count];
        return end[-1];
    }
};

static inline const CVector2D& AsVector(const UnkVec2Result& v) {
    return reinterpret_cast<const CVector2D&>(v);
}

// Appends a contact, its normals swapped (the box test names the aligned box first).
static inline void AppendSwapped(UnkContactArray<8>* out, const UnkContact2D& src) {
    UnkContact2D* dst = &out->items[out->count];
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
    out->count++;
    UnkContact2D& c = out->Last();
    CVector3D tmp = c.normal_a;
    c.normal_a = c.normal_b;
    c.normal_b = tmp;
}

// Each side, from one corner to the next, against the aligned box; their contacts go to `out`.
bool fn_7100127fc0(const UnkPlacement2D* a, const void* b, UnkContactBuffer<8>* buffer, bool flag) {
    const COBox2D* obox = reinterpret_cast<const COBox2D*>(a);
    const UnkBox2D* box = static_cast<const UnkBox2D*>(b);
    UnkContactArray<8>* out = reinterpret_cast<UnkContactArray<8>*>(buffer);
    UnkContactArray<2> found;
    bool hit = false;

    found.count = 0;
    {
        UnkVec2Result from = fn_7100110420(obox, 0);
        UnkVec2Result to = fn_7100110420(obox, 1);
        UnkSegment2D side(AsVector(from), AsVector(to));
        if (fn_7100128510(box, &side, reinterpret_cast<UnkContactBuffer<2>*>(&found), false)) {
            for (u64 i = 0; i < found.count; ++i)
                AppendSwapped(out, found.items[i]);
            hit = true;
        }
    }

    found.count = 0;
    {
        UnkVec2Result from = fn_7100110420(obox, 1);
        UnkVec2Result to = fn_7100110420(obox, 2);
        UnkSegment2D side(AsVector(from), AsVector(to));
        if (fn_7100128510(box, &side, reinterpret_cast<UnkContactBuffer<2>*>(&found), false)) {
            for (u64 i = 0; i < found.count; ++i)
                AppendSwapped(out, found.items[i]);
            hit = true;
        }
    }

    found.count = 0;
    {
        UnkVec2Result from = fn_7100110420(obox, 2);
        UnkVec2Result to = fn_7100110420(obox, 3);
        UnkSegment2D side(AsVector(from), AsVector(to));
        if (fn_7100128510(box, &side, reinterpret_cast<UnkContactBuffer<2>*>(&found), false)) {
            for (u64 i = 0; i < found.count; ++i)
                AppendSwapped(out, found.items[i]);
            hit = true;
        }
    }

    found.count = 0;
    {
        UnkVec2Result from = fn_7100110420(obox, 3);
        UnkVec2Result to = fn_7100110420(obox, 0);
        UnkSegment2D side(AsVector(from), AsVector(to));
        if (fn_7100128510(box, &side, reinterpret_cast<UnkContactBuffer<2>*>(&found), false)) {
            for (u64 i = 0; i < found.count; ++i)
                AppendSwapped(out, found.items[i]);
            hit = true;
        }
    }

    if (out->count != 0 || !flag)
        return hit;
    if (obox->center.x >= box->x0 && obox->center.x <= box->x1 && obox->center.y >= box->y0 &&
        obox->center.y <= box->y1) {
        out->At(0).SetPoint(obox->center.x, obox->center.y);
    } else {
        if (!fn_7100110794(obox, CVector2D{box->x0, box->y0}))
            return out->count != 0;
        out->At(0).SetPoint((box->x0 + box->x1) * 0.5f, (box->y0 + box->y1) * 0.5f);
    }
    return out->count != 0;
}
