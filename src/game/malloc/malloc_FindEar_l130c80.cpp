// malloc unit (tools/tu_map.py unit 110): finds an ear of a polygon for ear clipping, the corner with the
// smallest angle whose triangle holds no other vertex (corners that fail are set aside and the next
// smallest tried); 0xffff when there is none.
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

// The first storage of an empty list: nothing to move or free.
static inline void ReserveFirst_l130c80(CRntVector<u32>* list, u32 n) {
    if (list->capacity < n) {
        list->data = static_cast<u32*>(list->allocator->Allocate((u64)n * sizeof(u32), 8, list->flags));
        list->capacity = n;
    }
}

// The index after `index`, wrapping round.
static inline u32 NextCorner_l130c80(u16 index, u16 count) {
    if (index == count - 1)
        return 0;
    return ++index;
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
    ReserveFirst_l130c80(&rejected, n);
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
        u32 before_index = cur == 0 ? n - 1 : cur - 1;
        const CVector3D* before = fn_7100130ab0(self, before_index)->pos;
        const CVector3D* after = fn_7100130ab0(self, cur == n - 1 ? 0 : cur + 1)->pos;
        u16 prev = before_index;
        u32 next = NextCorner_l130c80(cur, n);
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
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
