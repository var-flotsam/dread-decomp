// Unit 442: where two 2D paths meet. Returns the end point of a leg of `a` that lies on an unflagged leg of
// `b` and is nearest the position (the position itself when there is none), and writes that leg.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A 2D point returned in memory: its copy constructor is user-written.
struct UnkPoint2D_l35f248 : CVector2D {
    UnkPoint2D_l35f248() {}
    explicit UnkPoint2D_l35f248(const CVector3D* v) { fn_710007b430(this, v); }
    UnkPoint2D_l35f248(const UnkPoint2D_l35f248& o) {
        x = o.x;
        y = o.y;
    }
    void Set(const CVector2D& o) {
        x = o.x;
        y = o.y;
    }
};

struct UnkPathPoint_l35f248 {
    CVector2D pos;
    u32 kind;
};

struct UnkPath_l35f248 {
    UnkPathPoint_l35f248* points;
    u32 count;
    u8 unk_0xc[0x20];
    u8 closed;  // 0x2c

    u32 Legs() const { return count - (!closed & (count != 0)); }
    UnkSegment2D Leg(u32 i) const {
        return UnkSegment2D(points[i].pos, i == count - 1 ? points[0].pos : points[i + 1].pos);
    }
};

static inline bool Near(f32 a, f32 b, f32 eps) {
    return a - eps <= b && a + eps >= b;
}

static inline f32 DistSq(const CVector2D& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

UnkPoint2D_l35f248 fn_710035f248(const UnkPath_l35f248* a, const UnkPath_l35f248* b, const CVector3D* pos,
                                 UnkSegment2D* edge) {
    UnkPoint2D_l35f248 result(pos);
    if (a->Legs() != 0) {
        UnkSegment2D first = a->Leg(0);
        fn_7100125b44(edge, &first);
    }
    if (b == nullptr || b->Legs() == 0)
        return result;

    f32 best = -1.0f;
    u32 legs = a->Legs();
    for (u32 i = 0; i < legs; ++i) {
        UnkSegment2D leg = a->Leg(i);
        u32 others = b->Legs();
        for (u32 j = 0; j < others; ++j) {
            if (b->points[j].kind != 0)
                continue;
            UnkSegment2D other = b->Leg(j);
            if (fn_7100125c64(&other, &leg.start, false, 1.0f)) {
                f32 distance = DistSq(UnkPoint2D_l35f248(pos), leg.start);
                if (Near(best, -1.0f, 0.1f) || distance < best) {
                    result.Set(leg.start);
                    fn_7100125b44(edge, &leg);
                    best = distance;
                }
            } else if (fn_7100125c64(&other, &leg.end, false, 1.0f)) {
                f32 distance = DistSq(UnkPoint2D_l35f248(pos), leg.end);
                if (Near(best, -1.0f, 0.1f) || distance < best) {
                    result.Set(leg.end);
                    fn_7100125b44(edge, &leg);
                    best = distance;
                }
            }
        }
    }
    return result;
}
