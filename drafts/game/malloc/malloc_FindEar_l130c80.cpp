// malloc unit (tools/tu_map.py unit 110): finds an ear of a polygon for ear clipping, the corner with the
// smallest angle whose triangle holds no other vertex (corners that fail are set aside and the next
// smallest tried); 0xffff when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector3D;

// A polygon's vertex record: its angle and its position.
struct UnkPolygonVertex {
    u32 field_0x0;
    f32 angle;  // the angle at the vertex, in [0, 2 pi)
    const CVector3D* pos;
};

// A polygon of the same unit: its vertices (fn_7100130ab0, growing the storage on demand) and
// their count at +8.
struct UnkPolygon {
    u8 pad_0x0[0x8];
    u32 count;
};

UnkPolygonVertex* fn_7100130ab0(UnkPolygon* self, u32 index);
void fn_71001306b0(UnkPolygon* self);

static inline bool Contains(const CRntVector<u32>& v, u32 value) {
    for (u32 i = 0; i < v.count; ++i)
        if (v.data[i] == value)
            return true;
    return false;
}

// Whether p lies inside the triangle p0, p1, p2 (either winding), by its barycentric coordinates.
inline bool IsInTriangle(const CVector3D& p, const CVector3D& p0, const CVector3D& p1, const CVector3D& p2) {
    f32 s = p0.y * p2.x - p0.x * p2.y + (p2.y - p0.y) * p.x + (p0.x - p2.x) * p.y;
    f32 t = p0.x * p1.y - p0.y * p1.x + (p0.y - p1.y) * p.x + (p1.x - p0.x) * p.y;
    if ((s < 0.0f) != (t < 0.0f))
        return false;
    f32 area = -p1.y * p2.x + p0.y * (p2.x - p1.x) + p0.x * (p1.y - p2.y) + p1.x * p2.y;
    if (area < 0.0f) {
        s = -s;
        t = -t;
        area = -area;
    }
    return s > 0.0f && t > 0.0f && s + t <= area;
}

u16 fn_7100130c80(UnkPolygon* self) {
    fn_71001306b0(self);
    u16 n = self->count;
    CRntVector<u32> rejected(0xf);
    rejected.Reserve(n);
    u16 result = 0xffff;
    while (rejected.count < n) {
        // The smallest corner not tried yet.
        f32 best = FLT_MAX;
        u16 cur = 0;
        for (u16 i = 0; i < n; ++i) {
            if (best > fn_7100130ab0(self, i)->angle && !Contains(rejected, i)) {
                best = fn_7100130ab0(self, i)->angle;
                cur = i;
            }
        }
        const CVector3D* corner = fn_7100130ab0(self, cur)->pos;
        // Its neighbours, wrapping round.
        u16 prev;
        const CVector3D* before;
        if (cur == 0) {
            before = fn_7100130ab0(self, n - 1)->pos;
            prev = n - 1;
        } else {
            before = fn_7100130ab0(self, cur - 1)->pos;
            prev = cur - 1;
        }
        u16 next;
        const CVector3D* after;
        if (cur == n - 1) {
            after = fn_7100130ab0(self, 0)->pos;
            next = 0;
        } else {
            after = fn_7100130ab0(self, cur + 1)->pos;
            next = cur + 1;
        }
        bool ear = true;
        for (u16 i = 0; i < n; ++i) {
            if (i == prev || i == cur || i == next)
                continue;
            if (IsInTriangle(*fn_7100130ab0(self, i)->pos, *corner, *before, *after)) {
                ear = false;
                break;
            }
        }
        if (ear) {
            result = cur;
            break;
        }
        rejected.PushBackCopy(cur);
    }
    rejected.Free();
    return result;
}
